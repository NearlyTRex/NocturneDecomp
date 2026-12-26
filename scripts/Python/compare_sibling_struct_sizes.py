#!/usr/bin/env python3
"""Attribute every nocedit-vs-nocturne class size difference to the class that caused it.

Both binaries carry Watcom RTTI, and `WatcomTypeInfo.instance_size` is the
compiler's own record of how big an object is. The annotation export writes it
out verbatim as `typeinfo_size` in type_info.json -- note that the generated
globals_*.cpp render the same field as `(int)sizeof(T)` for 64-bit portability,
so the JSON, not the C, is the source of truth for the original 32-bit sizes.

That gives a direct measurement for both builds and turns "which structs differ"
into arithmetic rather than inference.

The useful question is not *which* classes differ -- most of them do, because
sizes propagate -- but which classes differ *for their own reasons*. A class
grows when a base class grows, when an embedded member grows, or when its own
fields changed. The first two are bookkeeping. Only the third is a real edit.

So: walk the type graph bottom-up, and for each class subtract what its members
already account for. The remainder is that class's own change. Everything with a
zero remainder needs no attention -- fix the roots and it follows.

Classes without RTTI of their own (CHero, CMotionList, ...) are assumed to carry
only their members' deltas. That assumption is then checked against their
RTTI-bearing subclasses, and any contradiction is reported rather than hidden.

Usage:
    compare_sibling_struct_sizes.py
    compare_sibling_struct_sizes.py --json drift.json
    compare_sibling_struct_sizes.py --class CDemonActor
"""

import argparse
import json
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.realpath(__file__))))
ANNOTATIONS = os.path.join(REPO, "annotations")

ARRAY_SUFFIX = re.compile(r"^(.*?)\s*((?:\[\d+\])+)$")


def load_type_info_sizes(program):
    """name -> WatcomTypeInfo.instance_size, the binary's own record."""
    path = os.path.join(ANNOTATIONS, program, "type_info", "type_info.json")
    with open(path, encoding="utf-8") as handle:
        data = json.load(handle)
    return {entry["name"]: entry["typeinfo_size"]
            for entry in data["type_info"] if "typeinfo_size" in entry}


def load_layouts(program):
    """name -> struct definition, for the field lists that drive propagation."""
    path = os.path.join(ANNOTATIONS, program, "data_types", "data_types.json")
    with open(path, encoding="utf-8") as handle:
        data = json.load(handle)
    layouts = {s["name"]: s for s in data["structs"]}
    for union in data.get("unions", []):
        layouts.setdefault(union["name"], union)
    typedefs = {t["name"]: t.get("base") or t.get("type")
                for t in data.get("typedefs", [])}
    return layouts, typedefs


def resolve_layout_alias(rtti_name, layouts, rtti_size):
    """Find the layout for an RTTI class that was renamed in Ghidra.

    The RTTI name comes from the binary's own class_name string, so it is fixed.
    A struct renamed in the DB (SfxSample -> CSfxSample) still has to be the same
    object, so only accept a candidate whose size matches the value that same
    binary recorded -- that validates the pairing rather than trusting the name.
    """
    if rtti_name in layouts:
        return rtti_name
    if rtti_size is None:
        return None
    for prefix in ("C", "S", "_"):
        candidate = prefix + rtti_name
        if candidate in layouts and layouts[candidate]["len"] == rtti_size:
            return candidate
    matches = [n for n, s in layouts.items()
               if s["len"] == rtti_size and n.lower().endswith(rtti_name.lower())]
    return matches[0] if len(matches) == 1 else None


class DeltaModel:
    """Propagates size deltas bottom-up through the type graph."""

    def __init__(self, truth, layouts, typedefs):
        self.truth = truth
        self.layouts = layouts
        self.typedefs = typedefs
        self.delta = {}
        self.residual = {}
        self.contributors = {}
        self._active = set()

    def resolve_field_type(self, field_type):
        """(struct name, element count) for a field, or (None, 0) if it holds no delta."""
        if "*" in field_type:
            return None, 0                      # pointers are 4 bytes in both builds
        count = 1
        match = ARRAY_SUFFIX.match(field_type)
        if match:
            field_type = match.group(1).strip()
            for dim in re.findall(r"\[(\d+)\]", match.group(2)):
                count *= int(dim)
        for _ in range(8):                      # chase typedef chains to a struct
            if field_type in self.layouts or field_type not in self.typedefs:
                break
            field_type = self.typedefs[field_type]
        if field_type not in self.layouts:
            return None, 0
        return field_type, count

    def compute(self, name):
        if name in self.delta:
            return self.delta[name]
        if name in self._active:                # self-referential type, cannot recurse
            return self.truth.get(name, 0)
        self._active.add(name)

        accounted, parts = 0, []
        for field in self.layouts.get(name, {}).get("fields", []):
            base, count = self.resolve_field_type(field.get("type", ""))
            if not base or base == name:
                continue
            carried = self.compute(base) * count
            if carried:
                accounted += carried
                parts.append({
                    "field": field.get("name"),
                    "type": base,
                    "count": count,
                    "delta": carried,
                    "offset": field.get("offset", 0),
                })

        self._active.discard(name)
        self.contributors[name] = parts
        if name in self.truth:
            self.residual[name] = self.truth[name] - accounted
            self.delta[name] = self.truth[name]
        else:
            self.residual[name] = None          # no RTTI: assume no change of its own
            self.delta[name] = accounted
        return self.delta[name]

    def subclasses_of(self, name):
        """Classes whose base (the field at offset 0) is `name`."""
        out = []
        for other, layout in self.layouts.items():
            fields = layout.get("fields") or []
            if fields and fields[0].get("offset") == 0 and fields[0].get("type") == name:
                out.append(other)
        return out


class Comparison:
    """The class sizes of two programs, and what explains each difference.

    The truth is the size each binary records for itself, keyed by the layout's
    Ghidra name, since that is what the fields hang off and what the user edits.
    """

    def __init__(self, from_program, to_program):
        self.from_program, self.to_program = from_program, to_program
        self.from_sizes = load_type_info_sizes(from_program)
        self.to_sizes = load_type_info_sizes(to_program)
        self.layouts, typedefs = load_layouts(from_program)

        # The names of the classes both binaries measure, and of those with only a Ghidra layout to go by
        self.truth, self.measured, self.assumed = {}, [], []
        # RTTI name -> the layout's, where it was renamed in Ghidra
        self.aliases = {}
        for name, to_size in self.to_sizes.items():
            self.add_class(name, to_size)
        # Sizes are keyed by RTTI name, everything else by layout name
        self.rtti_of = {layout: rtti for rtti, layout in self.aliases.items()}

        self.model = DeltaModel(self.truth, self.layouts, typedefs)
        for name in list(self.layouts) + list(self.truth):
            self.model.compute(name)

        # A class with no layout on the exporting side cannot be decomposed at all
        self.unlayouted = sorted(n for n, size in self.truth.items() if size and n not in self.layouts)
        self.differing = [n for n, size in self.truth.items() if size and n in self.layouts]
        self.roots = sorted((n for n in self.differing if self.model.residual.get(n)),
                            key=lambda n: -abs(self.model.residual[n]))
        self.derived = sorted(n for n in self.differing if not self.model.residual.get(n))

    def add_class(self, name, to_size):
        """Record how much a class's size differs. Falls back to the Ghidra layout where there is no RTTI."""
        layout_name = resolve_layout_alias(name, self.layouts, self.from_sizes.get(name))
        key = layout_name or name
        if key != name:
            self.aliases[name] = key
        if name in self.from_sizes:
            self.truth[key] = self.from_sizes[name] - to_size
            self.measured.append(key)
        elif layout_name:
            self.truth[key] = self.layouts[layout_name]["len"] - to_size
            self.assumed.append(key)

    def from_size(self, layout_name, default=None):
        """A class's size in the exporting program, from its layout when the binary has no RTTI for it."""
        return (self.from_sizes.get(self.rtti_of.get(layout_name, layout_name))
                or self.layouts.get(layout_name, {}).get("len", default))

    def to_size(self, layout_name):
        return self.to_sizes.get(self.rtti_of.get(layout_name, layout_name))

    def suspect_layouts(self):
        """(layout, its size, the RTTI's) where the exporting build's Ghidra struct disagrees with
        its own RTTI: its layout is wrong and every delta derived through it inherits that error."""
        suspect = []
        for name, size in self.from_sizes.items():
            layout_name = resolve_layout_alias(name, self.layouts, size)
            if layout_name and self.layouts[layout_name]["len"] != size:
                suspect.append((layout_name, self.layouts[layout_name]["len"], size))
        return sorted(suspect)

    def as_json(self):
        contributors, residual = self.model.contributors, self.model.residual
        return {
            "from": self.from_program,
            "to": self.to_program,
            "roots": [{
                "name": n,
                "delta": self.truth[n],
                "own_delta": residual[n],
                "from_size": self.from_size(n),
                "to_size": self.to_size(n),
                "explained_by": contributors[n],
            } for n in self.roots],
            "explained": {n: {"delta": self.truth[n], "explained_by": contributors[n]} for n in self.derived},
            "suspect_layouts": self.suspect_layouts(),
        }


def measured_model(from_program, to_program):
    """The delta model of the two programs, computed for every struct and measured class."""
    from_sizes = load_type_info_sizes(from_program)
    to_sizes = load_type_info_sizes(to_program)
    layouts, typedefs = load_layouts(from_program)

    truth = {}
    for name, to_size in to_sizes.items():
        layout_name = resolve_layout_alias(name, layouts, from_sizes.get(name))
        if name in from_sizes:
            truth[layout_name or name] = from_sizes[name] - to_size

    model = DeltaModel(truth, layouts, typedefs)
    for name in list(layouts) + list(truth):
        model.compute(name)
    return model


def print_parts(parts, indent, width):
    """What the parts of a class contribute to its change."""
    for part in parts:
        print("%svia %-*s %+8d  %s%s @0x%x" % (
            indent, width, part["type"], part["delta"], part["field"],
            ("[%d]" % part["count"]) if part["count"] > 1 else "", part["offset"]))


def print_class(comparison, name):
    """Explain a single class in detail."""
    model = comparison.model
    rtti = comparison.rtti_of.get(name)
    print("%s: %s=%s  %s=%s  delta=%+d" % (
        "%s (RTTI %s)" % (name, rtti) if rtti else name, comparison.from_program, comparison.from_size(name, "?"),
        comparison.to_program, comparison.to_size(name) or "?", model.delta[name]))
    print("  own change: %+d" % (model.residual[name] or 0))
    print_parts(model.contributors[name], "  ", 26)
    subs = model.subclasses_of(name)
    if subs:
        print("  %d subclass(es) inherit this: %s" % (len(subs), ", ".join(sorted(subs))))


def print_roots(comparison):
    """The classes that changed on their own."""
    model = comparison.model
    print("\nROOT CAUSES -- fix these and the rest follows\n")
    print("  %-24s %10s %10s   %s" % ("class", "delta", "own", "from -> to"))
    for name in comparison.roots:
        print("  %-24s %10d %10d   0x%x -> 0x%x"
              % (name, comparison.truth[name], model.residual[name], comparison.from_size(name, 0), comparison.to_size(name)))
        if name in comparison.rtti_of:
            print("        renamed in Ghidra, RTTI calls it %s" % comparison.rtti_of[name])
        print_parts(model.contributors[name], "        ", 24)


def print_inferred(comparison):
    """The classes without RTTI whose subclasses don't confirm the change their members give them."""
    model, truth = comparison.model, comparison.truth
    print("\nINFERRED -- classes with no RTTI, checked against their subclasses\n")
    for name in sorted(n for n in comparison.layouts if n not in truth and model.delta.get(n)):
        subs = [s for s in model.subclasses_of(name) if s in truth]
        bad = ["%s %+d" % (s, model.residual[s]) for s in subs if model.residual.get(s)]
        if bad or not subs:
            note = "CONTRADICTED by %s" % ", ".join(bad) if bad else "no RTTI subclasses to check it against"
            print("  %-26s %+9d   %s" % (name, model.delta[name], note))


def print_layout_problems(comparison):
    """The classes whose layout is missing or wrong."""
    if comparison.unlayouted:
        print("\nUNDECOMPOSABLE -- differ in size but %s has no layout for them\n" % comparison.from_program)
        for name in comparison.unlayouted:
            print("  %-26s %+9d   (%s -> %s)"
                  % (name, comparison.truth[name], comparison.from_size(name), comparison.to_size(name)))
    suspect = comparison.suspect_layouts()
    if suspect:
        print("\nSUSPECT -- %s's Ghidra layout disagrees with its own RTTI\n" % comparison.from_program)
        for name, ghidra_size, rtti_size in suspect:
            print("  %-26s ghidra=%-9d rtti=%-9d (%+d)"
                  % (name, ghidra_size, rtti_size, ghidra_size - rtti_size))


def print_explained(comparison):
    """The classes that changed only through their members, by what drives them."""
    print("\nEXPLAINED -- no edit needed, grouped by what drives them\n")
    groups = {}
    for name in comparison.derived:
        cause = ", ".join("%s%s" % (p["type"], ("x%d" % p["count"]) if p["count"] > 1 else "")
                          for p in comparison.model.contributors[name]) or "(nothing)"
        groups.setdefault((cause, comparison.truth[name]), []).append(name)
    for (cause, delta), names in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        print("  %+d from %s  (%d classes)" % (delta, cause, len(names)))
        names = sorted(names)
        for i in range(0, len(names), 5):
            print("      " + "  ".join("%-22s" % n for n in names[i:i + 5]))


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Attribute sibling-build struct size differences to their root causes",
        formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--from-program", default="nocedit.exe",
                        help="build supplying the field layouts (default: nocedit.exe)")
    parser.add_argument("--to-program", default="nocturne.exe",
                        help="build being compared against (default: nocturne.exe)")
    parser.add_argument("--class", dest="only", metavar="NAME",
                        help="explain a single class in detail")
    parser.add_argument("--json", metavar="PATH", help="also write the findings as JSON")
    args = parser.parse_args(argv)

    comparison = Comparison(args.from_program, args.to_program)
    if args.only:
        name = comparison.aliases.get(args.only, args.only)
        if name not in comparison.model.delta:
            print("No layout for %s" % args.only)
            return 1
        print_class(comparison, name)
        return 0

    print("=" * 78)
    print("%s -> %s" % (args.from_program, args.to_program))
    print("%d classes measured on both sides, %d via %s's Ghidra layout"
          % (len(comparison.measured), len(comparison.assumed), args.from_program))
    print("%d differ in size: %d explained by members, %d changed on their own"
          % (len(comparison.differing), len(comparison.derived), len(comparison.roots)))
    print("=" * 78)
    print_roots(comparison)
    print_inferred(comparison)
    print_layout_problems(comparison)
    print_explained(comparison)

    if args.json:
        with open(args.json, "w", encoding="utf-8") as handle:
            json.dump(comparison.as_json(), handle, indent=2)
        print("\nWrote %s" % args.json)
    return 0


if __name__ == "__main__":
    sys.exit(main())
