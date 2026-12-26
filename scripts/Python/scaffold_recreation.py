#!/usr/bin/env python3
"""Scaffold the pass-1 public API of the source recreation.

Reads the `recreation` export of nocedit.exe and the verified sibling mapping,
and writes into recreation/:

  <module>/fwd.h                         forward declarations and opaque enums
  <module>/<tu>/<class>.h                one header per class, public API only
  <module>/<tu>/<tu>.h                   the TU's public free functions
  tests/<module>/<tu>/<header>_test.cpp  interface tests for each header

Scope is game code: a function is included when its TU exists in nocturne.exe
and the function itself is paired with a nocturne.exe function. A method is
public when something outside its class calls it, takes its address, or
dispatches it through a vtable; a free function when something outside its TU
does.

Existing files are never overwritten unless --force is given, and platform/ is
never written at all. Originals that stay outside game code are listed in
PLATFORM_BOUNDARY with where their job went. Everything else the scaffold could
not express (unmapped OS types, slot-name disagreements, foreign vtable slots)
is printed as a report: a Ghidra correction, or a new PLATFORM_BOUNDARY entry.

Run from anywhere:
    python3 scripts/Python/scaffold_recreation.py --report-only
    python3 scripts/Python/scaffold_recreation.py
"""

import argparse
import collections
import glob
import json
import os
import re
import shutil
import subprocess
import sys

import command_line
from declared_functions import parameter_key, pointer_join, void_pointer_count
from scaffold_boundary import (
    DROPPED_PARAMS, HAND_WRITTEN_CLASSES, HAND_WRITTEN_DIRS, PLATFORM_BOUNDARY, PLATFORM_MODULE, PLATFORM_TYPES,
    boundary_destination, boundary_keys
)
from scaffold_class import ClassHeader, is_destructor
from scaffold_declarations import CPP_KEYWORDS, Declarations, Unmappable, module_of

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ANNOTATIONS = os.path.join(ROOT, "annotations")
OUTPUT = os.path.join(ROOT, "recreation")

SKIPPED_MODULES = {"crt", "globals", "entry"}

# Lowest first. A module may name types from modules before it, never after.
MODULE_LAYERS = ["common", "platform", "engine", "sound", "support", "cockpit", "shape", "core", "wincore"]

MATH_TYPE = re.compile(r"^(C(Vector|Matrix|Quaternion)\d\w*|UOrientationVector)$")
MATH_HOME = "common/math.cpp"
ARTIFACT_METHOD = re.compile(r"^arr(c|d)tor\d*$")
SPECIAL_METHOD = re.compile(r"^(ctor|dtor|copy)\d*$")

def load_buckets(program, part):
    items = []
    for path in sorted(glob.glob(os.path.join(ANNOTATIONS, program, "recreation", part,
                                              "%s_bucket_*.json" % part))):
        with open(path, encoding="utf-8") as f:
            items.extend(json.load(f))
    return items


def module_layer(module):
    return MODULE_LAYERS.index(module) if module in MODULE_LAYERS else len(MODULE_LAYERS)


def tu_stem(tu):
    return os.path.splitext(os.path.basename(tu))[0]


def header_stem(name):
    """`CDemonActor` -> `demonactor`, `SDamageInfo` -> `damageinfo`."""
    return (name[1:] if re.match(r"^[CSUE][A-Z0-9]", name) else name).lower()


class Model:
    def __init__(self):
        self.types = {t["name"]: t for t in load_buckets("nocedit.exe", "types")}
        self.functions = {f["addr"]: f for f in load_buckets("nocedit.exe", "functions")}
        self.vtables = load_buckets("nocedit.exe", "vtables")
        self.descriptors = load_buckets("nocedit.exe", "descriptors")

        self.report = collections.defaultdict(list)
        self.in_scope = {}
        self.replaced = {}
        self.assign_scope()
        for f in self.in_scope.values():
            dropped = DROPPED_PARAMS.get("%s:%s" % (f["tu"], f["method"]))
            if dropped:
                f["params"] = [p for p in f.get("params", []) if p["name"] not in dropped]
        self.replaced_classes = {f["cls"] for f in self.replaced.values() if f.get("cls")}
        self.report_unmatched_boundary()

        # Table entries are data references too; they are not address-taken uses.
        self.slot_addrs = {"%08x" % (int(table["addr"], 16) + slot["offset"])
                           for table in self.vtables for slot in table["slots"]}
        self.slot_addrs |= {"%08x" % (int(table["addr"], 16) + 4 * i) for table in self.descriptors for i in range(3)}
        self.copy_ctors = {d["slots"]["copy"] for d in self.descriptors if "copy" in d["slots"]}

    def is_generated(self, f):
        """True for the functions the compiler makes: array helpers, and a struct's member-wise specials."""
        cls = f.get("cls")
        if not cls:
            return False
        is_struct = self.types.get(cls, {}).get("kind") == "struct"
        return bool(ARTIFACT_METHOD.match(f["method"]) or (is_struct and SPECIAL_METHOD.match(f["method"])))

    def assign_scope(self):
        """Sort the game's own functions into those recreated and those a platform adapter replaces."""
        game_tus = {f["tu"] for f in load_buckets("nocturne.exe", "functions")}
        mapping_path = os.path.join(ANNOTATIONS, "nocturne.exe", "reports",
                                    "sibling_verified_mapping.json")
        with open(mapping_path, encoding="utf-8") as f:
            paired = {p["a"] for p in json.load(f)["pairs"]}

        for addr, f in self.functions.items():
            in_game = module_of(f["tu"]) not in SKIPPED_MODULES and f["tu"] in game_tus and addr in paired
            if not in_game or self.is_generated(f):
                continue
            destination = boundary_destination(f)
            if destination:
                self.replaced[addr] = f
                self.report["not recreated as game code (not an error)"].append(
                    "%s -> %s" % (f["name"], destination))
            else:
                self.in_scope[addr] = f

    def report_unmatched_boundary(self):
        matched = set()
        for f in self.replaced.values():
            matched.update(boundary_keys(f))
        for key in sorted(set(PLATFORM_BOUNDARY) - matched):
            self.report["platform boundary entry matches nothing in scope"].append(key)

    def parent(self, name):
        return self.types.get(name, {}).get("parent")

    def ancestors(self, name):
        chain, p = [], self.parent(name)
        while p and p != name and p not in chain:
            chain.insert(0, p)
            p = self.parent(p)
        return chain

    def type_usage(self):
        """{type: how many times each TU's signatures use it}."""
        usage = collections.defaultdict(collections.Counter)
        for f in self.in_scope.values():
            for ref in [f["ret"]] + [p["type"] for p in f.get("params", [])]:
                usage[ref["name"]][f["tu"]] += 1
        return usage

    def is_external_caller(self, caller_addr, f):
        caller = self.functions.get(caller_addr)
        if caller is None:
            return False
        if module_of(caller["tu"]) not in SKIPPED_MODULES and caller_addr not in self.in_scope:
            return False
        if f.get("cls"):
            return caller.get("cls") != f["cls"]
        return caller["tu"] != f["tu"]

    def is_public(self, f):
        # A TU's static initializer is only the CRT's to call. Its logic goes to the constructor
        # or owner that covers it, which takes its address line, so it is never declared.
        if f["method"] == "staticInit" and not f.get("cls"):
            return False
        if any(self.is_external_caller(c, f) for c in f.get("callers", [])):
            return True
        return any(ref not in self.slot_addrs for ref in f.get("data_refs", []))


class Scaffold:
    def __init__(self, model):
        self.model = model
        self.report = model.report
        self.methods = collections.defaultdict(list)   # cls -> [function]
        self.free = collections.defaultdict(list)      # tu -> [function]
        for f in model.in_scope.values():
            if f.get("cls"):
                self.methods[f["cls"]].append(f)
            else:
                self.free[f["tu"]].append(f)
        self.vtable_of = self.primary_vtables()
        self.add_abstract_tables()
        self.classes = self.select_classes()
        self.type_home = self.assign_homes()
        self.header_files = self.assign_header_files()
        self.funcdef_alias = {}
        # What plan_virtuals decides, by (introducing class, slot offset): each slot's (name, the
        # function its signature is from), its implementations, and the slots only the editor has
        self.virtual_decl = {}
        self.virtual_impls = {}
        self.editor_slots = set()

    # -- vtables ----------------------------------------------------------

    def primary_vtables(self):
        tables = collections.defaultdict(list)
        for table in self.model.vtables:
            tables[table["owner"]].append(table)
        primary = {}
        for owner, owned in tables.items():
            owned.sort(key=lambda t: -len(t["slots"]))
            primary[owner] = owned[0]
            for extra in owned[1:]:
                self.report["secondary vtable ignored"].append(
                    "%s: %s (%d slots) besides %s" % (owner, extra["addr"], len(extra["slots"]), owned[0]["addr"]))
        return primary

    def shared_offsets(self, tables):
        """The slot offsets all the tables have, their destructors' aside."""
        shared = []
        for table in tables:
            offsets = set()
            for slot in table["slots"]:
                f = self.slot_method(slot)
                if f is None or not is_destructor(f["method"]):
                    offsets.add(slot["offset"])
            shared.append(offsets)
        return set.intersection(*shared)

    def add_abstract_tables(self):
        """Give a table-less base the slots all its derived tables share.

        Watcom emits no vtable for an abstract class that is never
        instantiated, so its virtuals are visible only in the derived tables.
        Two or more derived classes agreeing on a slot is the evidence that
        the base introduced it; destructor slots are left to the destructor.
        Only derived classes with in-scope methods count.
        """
        children = collections.defaultdict(list)
        for owner, table in self.vtable_of.items():
            parent = self.model.parent(owner)
            in_scope = self.methods.get(owner) or owner in self.model.replaced_classes
            if parent and parent not in self.vtable_of and in_scope:
                children[parent].append(table)
        for base, tables in sorted(children.items()):
            if len(tables) < 2:
                continue
            shared = self.shared_offsets(tables)
            if shared:
                self.vtable_of[base] = {"addr": None, "owner": base, "synthetic": True,
                                        "slots": [{"addr": None, "offset": o, "pure": True} for o in sorted(shared)]}

    def slot_method(self, slot):
        return self.model.functions.get(slot["addr"])

    def introducer(self, cls, offset):
        """The highest class whose table holds `offset`; `cls` itself holds every offset asked about."""
        return next(c for c in self.model.ancestors(cls) + [cls]
                    if any(s["offset"] == offset for s in self.vtable_of.get(c, {}).get("slots", [])))

    def struct_slot_name(self, intro, offset):
        """The slot's field name in Ghidra's <intro>_vtable struct, if it has one.

        A class's struct covers only the slots it introduces, so its offsets
        start where the tables of the ancestors' structs end.
        """
        table = self.model.types.get(intro + "_vtable", {}).get("vtable_slots")
        if not table:
            return None
        start = sum(4 * len(self.model.types.get(a + "_vtable", {}).get("vtable_slots", []))
                    for a in self.model.ancestors(intro))
        return next((s["name"] for s in table if s["offset"] == offset - start), None)

    def slot_implementations(self):
        """-> (the functions that fill each (introducing class, slot), the names they vote for)."""
        votes = collections.defaultdict(collections.Counter)
        impls = collections.defaultdict(list)
        # Implementations replaced by platform adapters still name and type the
        # slots they fill.
        for owner in sorted((self.classes | self.model.replaced_classes) & self.vtable_of.keys()):
            table = self.vtable_of[owner]
            filled = collections.Counter(s["addr"] for s in table["slots"])
            for slot in table["slots"]:
                f = self.slot_method(slot)
                if slot.get("pure") or f is None or is_destructor(f["method"]):
                    continue
                if f.get("cls") != owner and not slot.get("foreign"):
                    continue
                key = (self.introducer(owner, slot["offset"]), slot["offset"])
                impls[key].append(f)
                if filled[slot["addr"]] == 1 and not slot.get("foreign"):
                    votes[key][f["method"]] += 1
        return impls, votes

    def slot_name(self, key, votes, taken):
        """The name of a slot, or None. `taken` holds the names each class's slots have so far."""
        intro, offset = key
        name = self.struct_slot_name(intro, offset)
        if name:
            for method in sorted(votes):
                if method != name:
                    renamed = sorted(f["name"] for f in self.virtual_impls[key] if f["method"] == method)
                    self.report["slot implementation named differently from its vtable field (rename in Ghidra)"].append(
                        "%s+%d field %s: %s" % (intro, offset, name, ", ".join(renamed)))
            return name
        used = set(taken[intro]).union(*(taken[a] for a in self.model.ancestors(intro)))
        ranked = [n for n, _ in votes.most_common()] or [f["method"] for f in self.virtual_impls[key]]
        name = next((n for n in ranked if n not in used), None)
        if len(votes) > 1 or name != ranked[0]:
            self.report["virtual slot named inconsistently, no vtable struct (rename in Ghidra)"].append(
                "%s+%d: %s -> %s" % (intro, offset, ", ".join("%s x%d" % kv for kv in votes.most_common()), name))
        return name

    def plan_virtuals(self):
        """One name and one signature per (introducing class, slot).

        The name is the field name in Ghidra's vtable struct for the
        introducing class. Without one, every implementation votes once and
        names already used higher in the hierarchy are skipped, so two slots
        never collapse into one declaration. The signature is taken from an
        implementation bearing that name: the one with the fewest void *
        parameters, then the introducer's own. A body that fills several slots carries only one of their
        names, so it is not counted as a disagreement.

        A slot none of whose implementations is in scope belongs to the
        editor (retail's tables omit it) and is not declared.
        """
        impls, votes = self.slot_implementations()
        self.virtual_impls = impls
        game = self.model.in_scope.keys() | self.model.replaced.keys()
        self.editor_slots = {key for key, fs in impls.items() if not any(f["addr"] in game for f in fs)}
        taken = collections.defaultdict(set)
        for key in sorted(impls.keys() - self.editor_slots, key=lambda k: (len(self.model.ancestors(k[0])), k[0], k[1])):
            name = self.slot_name(key, votes[key], taken)
            if name is None:
                continue
            taken[key[0]].add(name)
            # A body shared by several slots carries one slot's prototype, so the
            # signature comes from an implementation that bears the slot's name.
            # Ghidra types some parameters void * where the decompiled output reads
            # better that way; the most specific prototype wins, then the introducer's.
            named = [f for f in impls[key] if f["method"] == name] or impls[key]
            source = min(named, key=lambda f, introducer=key[0]: (void_pointer_count(f), f["cls"] != introducer))
            self.virtual_decl[key] = (name, source)

    def virtuals_above(self, cls):
        """Base virtual name -> parameter keys, for the classes above `cls`."""
        above = collections.defaultdict(set)
        for (intro, _), (name, source) in self.virtual_decl.items():
            if intro in self.model.ancestors(cls):
                above[name].add(parameter_key(source))
        return above

    # -- classes and homes ------------------------------------------------

    def select_classes(self):
        classes = set(self.methods)
        for owner in self.vtable_of:
            if owner in classes or any(c in classes for c in self.descendants(owner)):
                classes.add(owner)
        for cls in list(classes):
            classes.update(self.model.ancestors(cls))
        return {c for c in classes if self.model.types.get(c, {}).get("kind") in ("class", "struct")}

    def descendants(self, cls):
        return [c for c in self.model.types if cls in self.model.ancestors(c)]

    def class_home(self, cls, scope_tus):
        """The TU a class with methods, or a source file in its RTTI, lives in; else None."""
        counts = collections.Counter(f["tu"] for f in self.methods.get(cls, []))
        if counts:
            ctor_tus = {f["tu"] for f in self.methods[cls] if f["method"].startswith("ctor")}
            return max(sorted(counts), key=lambda tu: (counts[tu], tu in ctor_tus))
        rtti = self.model.types[cls].get("rtti_file")
        return rtti if rtti in scope_tus else None

    def assign_homes(self):
        """Home TU per type, keeping module dependencies one-way.

        Math value types go to common/math: their only bodies are inline
        copies scattered across core. A class with methods lives in the TU
        holding most of them. Any other type lives in the lowest-layer module
        whose signatures use it, so a lower module never names a higher one.
        """
        homes = {name: MATH_HOME for name in self.model.types if MATH_TYPE.match(name)}
        for name, home in PLATFORM_TYPES.items():
            if name in self.model.types:
                homes[name] = home
            else:
                self.report["platform type missing from the export (renamed in Ghidra?)"].append(name)
        scope_tus = {f["tu"] for f in self.model.in_scope.values()}
        found = {cls: self.class_home(cls, scope_tus) for cls in self.classes if cls not in homes}
        homes.update((cls, home) for cls, home in found.items() if home)
        usage = self.model.type_usage()
        for name, t in self.model.types.items():
            if name in homes or name not in usage or t["kind"] not in ("class", "struct", "union", "enum", "funcdef"):
                continue
            lowest = min({module_of(tu) for tu in usage[name]}, key=module_layer)
            tus = [tu for tu in sorted(usage[name]) if module_of(tu) == lowest]
            homes[name] = max(tus, key=usage[name].__getitem__)
        homes = {name: home for name, home in homes.items()
                 if home != MATH_HOME or name in self.classes or name in usage}
        for cls in sorted(self.classes - homes.keys()):
            fallback = next((homes[d] for d in self.descendants(cls) if d in homes), None)
            if fallback:
                homes[cls] = fallback
            else:
                self.report["class without a home TU"].append(cls)
        return homes

    def assign_header_files(self):
        files = {}
        by_dir = collections.defaultdict(list)
        for cls in sorted(self.classes):
            if cls in self.type_home:
                by_dir[os.path.splitext(self.type_home[cls])[0]].append(cls)
        for directory, classes in by_dir.items():
            stems = collections.Counter(header_stem(c) for c in classes)
            for cls in classes:
                stem = header_stem(cls) if stems[header_stem(cls)] == 1 else cls.lower()
                files[cls] = os.path.join(directory, stem + ".h")
        return files

    def tu_header(self, tu):
        directory = os.path.splitext(tu)[0]
        stem = tu_stem(tu)
        taken = {os.path.basename(p) for c, p in self.header_files.items()
                 if os.path.dirname(p) == directory}
        name = stem + ".h" if stem + ".h" not in taken else stem + "_functions.h"
        return os.path.join(directory, name)

    # -- rendering --------------------------------------------------------

    def render(self, emit, root=OUTPUT):
        self.plan_virtuals()
        self.plan_funcdefs()
        polymorphic = {c for c in self.classes
                       if c in self.vtable_of or any(a in self.vtable_of for a in self.model.ancestors(c))}
        for cls in sorted(self.classes):
            if cls in self.header_files:
                self.render_class(cls, polymorphic, emit)
        for tu in sorted(self.free):
            self.render_tu(tu, emit)
        self.render_fwd(emit, root)

    def plan_funcdefs(self):
        for name, t in self.model.types.items():
            if t["kind"] != "funcdef" or name not in self.type_home:
                continue
            owner, _, rest = name.partition("_")
            if rest and owner in self.header_files:
                self.funcdef_alias[name] = ("%s::%s" % (owner, rest), self.header_files[owner])
            else:
                self.funcdef_alias[name] = (name, self.tu_header(self.type_home[name]))
        # A funcdef whose own `using` cannot be spelled gets no alias, so whatever names it is
        # left out as unmappable instead of naming an alias that is never declared. Dropping one
        # can strand a funcdef that names it, hence the repeat.
        dropped = True
        while dropped:
            dropped = False
            for name, (alias, header) in sorted(self.funcdef_alias.items()):
                try:
                    self.funcdef_using(Declarations(self, module_of(header)), name, alias)
                except Unmappable as exc:
                    del self.funcdef_alias[name]
                    self.report["left out: unmappable type"].append("funcdef %s (%s)" % (name, exc))
                    dropped = True

    def funcdef_using(self, decls, name, alias):
        t = self.model.types[name]
        params = decls.types_only(t.get("params", []))
        if t.get("variadic"):
            params.append("...")
        return "using %s = %s(%s);" % (alias, decls.type_ref(t["ret"]), ", ".join(params))

    def render_class(self, cls, polymorphic, emit):
        header = ClassHeader(self, cls, polymorphic)
        lines = header.member_lines()
        # Nothing public to declare yet: fwd.h names it, and an empty definition
        # would claim a complete type before its members exist. A base class
        # still needs one for its derived classes.
        if not lines and not any(self.model.parent(c) == cls for c in self.classes):
            return
        emit(header.path, self.header_text(header.decls, header.path, header.module, header.definition(lines)))
        self.emit_class_test(emit, header.path, header.module, header.declared())

    def render_tu(self, tu, emit):
        path = self.tu_header(tu)
        module = module_of(tu)
        decls = Declarations(self, module)
        lines, seen, entries = [], set(), []
        for alias_name, (alias, header) in sorted(self.funcdef_alias.items()):
            if header == path and "::" not in alias:
                lines.append(self.funcdef_using(decls, alias_name, alias))
        if lines:
            lines.append("")
        for f in sorted(self.free[tu], key=lambda f: f["addr"]):
            if not self.model.is_public(f):
                continue
            try:
                ret, params, types = decls.signature(f)
            except Unmappable as exc:
                self.report["left out: unmappable type"].append("%s (%s)" % (f["name"], exc))
                continue
            name = f["method"]
            if name in CPP_KEYWORDS:
                self.report["name is a C++ keyword (rename in Ghidra)"].append(f["name"])
                continue
            key = (name, tuple(types))
            if key in seen:
                continue
            seen.add(key)
            entries.append({"name": name, "ret": ret, "types": types, "static": True})
            lines.append("%s%s(%s);" % (pointer_join(ret), name, ", ".join(params)))
        if not entries and not lines:
            return
        emit(path, self.header_text(decls, path, module, lines))
        self.emit_tu_test(emit, tu, path, module, entries)

    def header_text(self, decls, path, module, body):
        includes = sorted(h for h in decls.headers if h != path)
        fwd = sorted("%s/fwd.h" % m for m in decls.fwd_modules)
        project = sorted(set(includes + fwd))
        out = ["#pragma once", ""]
        if project:
            out += ['#include "%s"' % h for h in project] + [""]
        if decls.system_includes:
            out += ["#include %s" % h for h in sorted(decls.system_includes)] + [""]
        out += ["namespace nocturne::%s {" % module, ""] + body + ["", "} // namespace nocturne::%s" % module]
        return "\n".join(out) + "\n"

    def render_fwd(self, emit, root):
        by_module = collections.defaultdict(list)
        for name, home in self.type_home.items():
            kind = self.model.types[name]["kind"]
            if kind in ("class", "struct", "union", "enum"):
                by_module[module_of(home)].append(name)
        for module, names in sorted(by_module.items()):
            if module == PLATFORM_MODULE:
                self.check_platform_fwd(names, root)
                continue
            lines, needs_cstdint = [], False
            hand_written = HAND_WRITTEN_CLASSES.get(module, {})
            for name in sorted(set(names) | set(hand_written)):
                if name in hand_written:
                    lines.append(hand_written[name].format(name))
                    needs_cstdint = needs_cstdint or "std::" in hand_written[name]
                    continue
                t = self.model.types[name]
                if t["kind"] == "enum":
                    width = {1: "std::int8_t", 2: "std::int16_t"}.get(t.get("size"), "std::int32_t")
                    lines.append("enum class %s : %s;" % (name, width))
                    needs_cstdint = True
                else:
                    lines.append("%s %s;" % (t["kind"], name))
            out = ["#pragma once", ""]
            if needs_cstdint:
                out += ["#include <cstdint>", ""]
            out += ["namespace nocturne::%s {" % module, ""] + lines + ["", "} // namespace nocturne::%s" % module]
            emit(os.path.join(module, "fwd.h"), "\n".join(out) + "\n")

    def check_platform_fwd(self, names, root):
        path = os.path.join(root, PLATFORM_MODULE, "fwd.h")
        text = ""
        if os.path.exists(path):
            with open(path, encoding="utf-8") as f:
                text = f.read()
        for name in sorted(names):
            if not re.search(r"\b(class|struct|union|enum class)\s+%s\b" % re.escape(name), text):
                self.report["homed in platform/ but not declared in platform/fwd.h"].append(name)

    # -- tests ------------------------------------------------------------

    def signature_check(self, owner, e, overloaded):
        params = ", ".join(e["types"])
        if e.get("static"):
            pointer = "%s(*)(%s)" % (pointer_join(e["ret"]), params)
            target = "&%s%s" % (owner + "::" if owner else "", e["name"])
        else:
            pointer = "%s(%s::*)(%s)" % (pointer_join(e["ret"]), owner, params)
            target = "&%s::%s" % (owner, e["name"])
        if overloaded:
            # A template argument of the pointer's type picks the overload, as a cast would.
            return "static_assert(std::is_same_v<std::integral_constant<%s, %s>::value_type, %s>);" % (
                pointer, target, pointer)
        return "static_assert(std::is_same_v<decltype(%s), %s>);" % (target, pointer)

    @staticmethod
    def constructor_checks(name, ctors):
        """A static_assert for each constructor whose parameters a test can name."""
        checks = []
        for e in ctors:
            if "..." in e["types"] or any(not t.endswith("*") and "::" not in t and t[:1].isupper() for t in e["types"]):
                continue
            checks.append("static_assert(std::is_constructible_v<%s>);" % ", ".join([name] + e["types"]))
        return checks

    def emit_class_test(self, emit, path, module, declared):
        cls, ctors = declared.name, declared.ctors
        cases = []
        if declared.parent:
            cases.append(("DerivesFrom%s" % declared.parent,
                          ["static_assert(std::is_base_of_v<%s, %s>);" % (declared.base_spelled, cls)]))
        if declared.is_poly:
            cases.append(("HasVirtualDestructor", ["static_assert(std::has_virtual_destructor_v<%s>);" % cls]))
        cases.append(("IsAbstract" if declared.abstract else "IsConcrete",
                      ["static_assert(%sstd::is_abstract_v<%s>);" % ("" if declared.abstract else "!", cls)]))
        if ctors and not declared.abstract:
            checks = self.constructor_checks(cls, ctors)
            if checks:
                cases.append(("Constructors", checks))
        if declared.members:
            cases.append(("PublicInterface", [self.signature_check(cls, e, declared.overloads[e["name"]] > 1)
                                              for e in declared.members]))
        self.emit_test(emit, path, module, cls, cases)

    def emit_tu_test(self, emit, tu, path, module, entries):
        names = collections.Counter(e["name"] for e in entries)
        checks = [self.signature_check(None, e, names[e["name"]] > 1) for e in entries]
        # Module-prefixed so a stem such as `3d` still makes a valid identifier.
        parts = [module] + re.split(r"[^A-Za-z0-9]", tu_stem(tu))
        suite = "".join(part[:1].upper() + part[1:] for part in parts if part) + "Functions"
        self.emit_test(emit, path, module, suite, [("PublicInterface", checks)])

    def emit_test(self, emit, path, module, suite, cases):
        out = ['#include "%s"' % path, "", "#include <gtest/gtest.h>", "", "#include <type_traits>", "",
               "namespace nocturne::%s {" % module, "namespace {", ""]
        for name, checks in cases:
            out.append("TEST(%s, %s) {" % (suite, name))
            out += ["    " + c for c in checks]
            out += ["}", ""]
        out += ["} // namespace", "} // namespace nocturne::%s" % module]
        test_path = os.path.join("tests", os.path.splitext(path)[0] + "_test.cpp")
        emit(test_path, "\n".join(out) + "\n")


def stale_files(root, planned):
    """Generated files under the module trees that nothing plans any more.

    Only headers and interface tests are candidates; implementation files,
    platform/, the hand-written directories and fwd.h, which also declares
    classes added by hand, are never touched. Neither is a header the
    recreation's own code includes, nor a test whose implementation file
    exists: both are ported code the scaffold never planned. A test is an
    interface test only in the shape the scaffold writes, including nothing
    of the project's but the header it mirrors, and it goes only with that
    header.
    """
    included = included_headers(root)

    def candidates(base, suffix):
        for module in MODULE_LAYERS:
            if module == PLATFORM_MODULE:
                continue
            for dirpath, _, filenames in os.walk(os.path.join(root, base, module)):
                for name in filenames:
                    relpath = os.path.relpath(os.path.join(dirpath, name), root)
                    if (name.endswith(suffix) and name != "fwd.h" and relpath not in planned
                            and os.path.dirname(relpath) not in HAND_WRITTEN_DIRS):
                        yield relpath

    headers = {h for h in candidates("", ".h") if h not in included}
    tests = set()
    for relpath in candidates("tests", "_test.cpp"):
        header = tested_source(relpath)[:-len(".cpp")] + ".h"
        if os.path.exists(os.path.join(root, tested_source(relpath))) or header in planned:
            continue
        with open(os.path.join(root, relpath), encoding="utf-8") as f:
            project_includes = re.findall(r'^#include "([^"]+)"', f.read(), re.M)
        if project_includes == [header] and (header in headers or not os.path.exists(os.path.join(root, header))):
            tests.add(relpath)
    return sorted(headers | tests)


def tested_source(relpath):
    """The implementation file a test mirrors: tests/a/b_test.cpp tests a/b.cpp."""
    if not relpath.startswith("tests/") or not relpath.endswith("_test.cpp"):
        return relpath
    return relpath[len("tests/"):-len("_test.cpp")] + ".cpp"


def included_headers(root):
    """Headers included by any header or source outside tests/."""
    included = set()
    for dirpath, dirnames, filenames in os.walk(root):
        relative = os.path.relpath(dirpath, root)
        if relative == "tests" or relative.startswith("tests" + os.sep):
            dirnames[:] = []
            continue
        for name in filenames:
            if name.endswith((".h", ".cpp")):
                with open(os.path.join(dirpath, name), encoding="utf-8") as f:
                    included.update(re.findall(r'^#include "([^"]+)"', f.read(), re.M))
    return included


def find_clang_format():
    """The clang-format of the LLVM release the recreation's presets build with.

    Releases format the same file differently, so the scaffold must write what
    the recreation's format-check accepts. None when that release isn't installed.
    """
    with open(os.path.join(OUTPUT, "CMakePresets.json"), encoding="utf-8") as f:
        presets = json.load(f)
    default = next(p for p in presets["configurePresets"] if p["name"] == "default")
    version = default["environment"]["NOCTURNE_LLVM_VERSION"]
    return shutil.which("clang-format-%s" % version)


def main(argv=None):
    parser = argparse.ArgumentParser(description=command_line.summary(__doc__, "\n\n"))
    parser.add_argument("--report-only", action="store_true", help="print the report, write nothing")
    parser.add_argument("--force", action="store_true", help="overwrite files that already exist")
    parser.add_argument("--prune", action="store_true",
                        help="delete generated headers and tests the scaffold no longer plans")
    parser.add_argument("--output", default=OUTPUT, help="recreation root (default: %(default)s)")
    args = parser.parse_args(argv)

    model = Model()
    scaffold = Scaffold(model)
    written, skipped, planned = [], [], []

    def emit(relpath, text):
        planned.append(relpath)
        if args.report_only:
            return
        path = os.path.join(args.output, relpath)
        if os.path.exists(path) and not args.force:
            skipped.append(relpath)
            return
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
        written.append(relpath)

    scaffold.render(emit, args.output)
    stale = stale_files(args.output, set(planned))
    pruned = []
    if args.prune and not args.report_only:
        for relpath in stale:
            os.remove(os.path.join(args.output, relpath))
        pruned = stale
    elif stale:
        model.report["stale generated files (remove with --prune)"].extend(stale)
    if written:
        clang_format = find_clang_format()
        if clang_format is None:
            print("WARNING: the recreation's clang-format not found; written files are unformatted")
        else:
            paths = [os.path.join(args.output, p) for p in written]
            for i in range(0, len(paths), 200):
                subprocess.run([clang_format, "-i", "--style=file"] + paths[i:i + 200], check=True)

    headers = [p for p in planned if p.endswith(".h")]
    tests = [p for p in planned if p.endswith("_test.cpp")]
    print("in scope: %d functions, %d classes" % (len(model.in_scope), len(scaffold.classes)))
    print("files: %d headers, %d tests" % (len(headers), len(tests)))
    if not args.report_only:
        print("written: %d, skipped (exists): %d, pruned: %d" % (len(written), len(skipped), len(pruned)))
    for section, items in sorted(model.report.items()):
        print("\n## %s (%d)" % (section, len(items)))
        for item in sorted(items):
            print("  " + item)
    return 0


if __name__ == "__main__":
    sys.exit(main())
