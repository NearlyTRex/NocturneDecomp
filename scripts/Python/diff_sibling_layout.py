#!/usr/bin/env python3
"""Locate the fields a sibling build removed, by diffing matched method pairs.

derive_struct_drift.py measures *how far* a class's fields moved. It cannot say
which field left, for a structural reason: it only compares method pairs whose
instruction streams are the same length, and a removed field usually means a
removed instruction. The pairs that would answer the question are exactly the
ones it discards.

This aligns the two streams with difflib instead of zipping them, so a dropped
instruction is visible as such. A field initialised in nocedit's constructor with
no counterpart in nocturne's is a field that does not exist in nocturne. That is
what pinned CDemonActor's `is_editor_hidden`.

Three operand classes are excluded, each for a reason learned the hard way:

  [esp/ebp + N]   a stack slot, not a field. Watcom has no frame pointer, so
                  these look identical to field accesses and are ~47% of all
                  memory operands.
  call/jmp [r+N]  a virtual dispatch. The displacement indexes the vtable, not
                  the object.
  offsets >= sizeof(class)   some other object the method also touched.

Usage:
    diff_sibling_layout.py mapping.json --class CDemonActor
    diff_sibling_layout.py mapping.json --roots            # every root class
    diff_sibling_layout.py mapping.json --class CPickList --show-pairs
"""

import argparse
import difflib
import json
import re
import sys
from collections import Counter, defaultdict
from itertools import accumulate

from capstone import Cs, CS_ARCH_X86, CS_MODE_32


import sibling_match as sm  # noqa: E402
from compare_sibling_struct_sizes import measured_model

_MD = Cs(CS_ARCH_X86, CS_MODE_32)
_MD.detail = False

# A displacement off a register that is not the stack pointer.
# Capstone writes a displacement under 10 in decimal: [ecx + 4], [ecx + 0xc].
_FIELD_OP = re.compile(r"\[(?!esp|ebp)(e[a-z]{2}) \+ (0x[0-9a-f]+|[0-9])\]")
_CLASS_TOKEN = re.compile(r"_(C[A-Z][A-Za-z0-9]*)_")


def disassemble(image, addr):
    func = image.by_addr.get(addr)
    if not func:
        return None
    out = []
    for start, end in sorted((int(b["start"], 16), int(b["end"], 16))
                             for b in func.get("body") or []):
        off = image.va2off(start)
        if off is None:
            return None
        out.extend("%s %s" % (i.mnemonic, i.op_str)
                   for i in _MD.disasm(image.data[off:off + (end - start + 1)], start))
    return out


def align(a_insns, b_insns):
    """nocedit instruction index -> nocturne instruction, or None if dropped."""
    mapped = {}
    matcher = difflib.SequenceMatcher(a=a_insns, b=b_insns, autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal" or (tag == "replace" and (i2 - i1) == (j2 - j1)):
            for k in range(i1, i2):
                mapped[k] = b_insns[j1 + k - i1]
        else:
            for k in range(i1, i2):
                mapped[k] = None
    return mapped


def field_path(layouts, cls, off, depth=0):
    """Dotted path of the field containing `off`, or None."""
    entry = layouts.get(cls)
    if not entry:
        return None
    for field in entry.get("fields", []):
        start = field.get("offset", 0)
        if start <= off < start + max(field.get("len", 0), 1):
            inner = field.get("type", "").split("[")[0].strip()
            if depth < 4 and inner in layouts and layouts[inner].get("fields"):
                sub = field_path(layouts, inner, off - start, depth + 1)
                if sub:
                    return "%s.%s" % (field.get("name"), sub)
            return "%s : %s @0x%x" % (field.get("name"), field.get("type"), start)
    return None


def _field_moves(insns_a, insns_b, size):
    """(nocedit offset, nocturne offset or None for a removed field) of each field the first function touches."""
    mapped = align(insns_a, insns_b)
    # "No counterpart" only means a removed field if the rest of the two
    # streams actually line up. When a class's offsets have moved a long way
    # the instruction texts stop matching, difflib aligns almost nothing, and
    # every field reads as removed -- which is how CPodFile appeared to drop
    # the file_count and directory_entries a POD reader cannot work without.
    aligned = sum(1 for v in mapped.values() if v is not None)
    trust_removals = aligned >= 0.75 * len(insns_a)
    for index, insn in enumerate(insns_a):
        counterpart = mapped.get(index)
        if any(text and text.split()[0] in ("call", "jmp") for text in (insn, counterpart)):
            continue                       # vtable dispatch, not a field
        offsets = [off for off in (int(m.group(2), 0) for m in _FIELD_OP.finditer(insn)) if 0 < off < size]
        bm = _FIELD_OP.search(counterpart or "")
        if bm or (counterpart is None and trust_removals):
            yield from ((off, int(bm.group(2), 0) if bm else None) for off in offsets)


def collect(mapping, a_img, b_img, cls, size, show_pairs=False):
    """nocedit offset -> Counter of nocturne offset (or None for removed).

    A None target means the instruction touching that field has no counterpart
    in the sibling, i.e. the field is gone. It is only recorded from pairs whose
    streams align well enough for that to mean anything.
    """
    seen = defaultdict(Counter)
    used_pairs = []
    for pair in mapping["pairs"]:
        token = _CLASS_TOKEN.search(pair["name"])
        if not token or token.group(1) != cls:
            continue
        insns_a = disassemble(a_img, pair["a"])
        insns_b = disassemble(b_img, pair["b"])
        if not insns_a or not insns_b:
            continue
        moves = list(_field_moves(insns_a, insns_b, size))
        for off, moved_to in moves:
            seen[off][moved_to] += 1
        if moves:
            used_pairs.append((pair["name"], len(insns_a), len(insns_b)))
    if show_pairs:
        for name, la, lb in used_pairs:
            print("      %-64s %d/%d insns" % (name[:64], la, lb))
    return seen


def _print_moves(rows, programs, label):
    print("\n  %-10s %-12s %-9s %-8s %s" % (*programs, "shift", "votes", "field"))
    for off, target, n, total in rows:
        shift, tgt = ("REMOVED", "-") if target is None else ("%+d" % (target - off), "0x%x" % target)
        print("  0x%-8x %-12s %-9s %d/%-6d %s" % (off, tgt, shift, n, total, label(off)))


def moved_window(rows):
    """Where the layouts part, from (offset, target or None for removed, ...) rows.

    The first offset that moved, and the last one below it that did not. Taking
    the global max of unshifted offsets instead would straddle the boundary and
    report a window running backwards.
    """
    moved = [row[0] for row in rows if row[1] is not None and row[1] != row[0]]
    first_moved = min(moved, default=None)
    stable = [row[0] for row in rows if row[1] == row[0] and (first_moved is None or row[0] < first_moved)]
    return {"last_stable": max(stable, default=None), "first_moved": first_moved,
            "max_shifted": max(moved, default=None)}


def report(cls, size, delta, seen, layouts, programs=("nocedit", "nocturne")):
    def label(off):
        return field_path(layouts, cls, off) or "?"

    print("=" * 80)
    print("%s  %s 0x%x (%d)  ->  %s %d   must %s %d bytes"
          % (cls, programs[0], size, size, programs[1], size - delta, "gain" if delta < 0 else "lose", abs(delta)))
    print("=" * 80)
    if not seen:
        print("  no matched method touches this class's fields -- not measurable this way\n")
        return None

    rows = [(off, *votes.most_common(1)[0], sum(votes.values())) for off, votes in sorted(seen.items())]
    _print_moves(rows, programs, label)
    window = moved_window(rows)
    last_stable, first_moved = window["last_stable"], window["first_moved"]
    print()
    removed = [row for row in rows if row[1] is None]
    if removed:
        print("  fields with NO counterpart in %s (initialised in %s only):" % (programs[1], programs[0]))
        for off, _, n, _ in removed:
            print("      0x%-6x  %s   (%d sighting(s))" % (off, label(off), n))
    if last_stable is not None and first_moved is not None:
        print("  removal window: after 0x%x (last unshifted) and at/before 0x%x (first shifted)"
              % (last_stable, first_moved))
    elif first_moved is not None:
        print("  first shifted offset: 0x%x" % first_moved)
    print()
    return window


_ARRAY = re.compile(r"^(.*?)\s*\[(\d+)\]$")


def _arrays(fields):
    """(field, element type, count) of each array of one element or more."""
    for field in fields:
        m = _ARRAY.match(field.get("type", ""))
        if m and int(m.group(2)):
            yield field, m.group(1).strip(), int(m.group(2))


def _truncations(fields, size, delta, max_shifted):
    """A trailing block the target build simply does not have.

    A truncated tail cannot also have been observed shifting, so any sighting
    of a field moving past the cut rules this out.
    """
    cut = next((i for i, field in enumerate(fields) if size - field["offset"] == delta), None)
    if cut is None or (max_shifted is not None and fields[cut]["offset"] <= max_shifted):
        return []
    names = ", ".join(f["name"] for f in fields[cut:cut + 4])
    return ["truncate from 0x%x: drop %s%s  (new size 0x%x)"
            % (fields[cut]["offset"], names, " ..." if len(fields) - cut > 4 else "", fields[cut]["offset"])]


def _resized(count, unit, delta):
    """The new length of `count` elements of `unit` bytes that lose `delta` bytes, None if they cannot."""
    if not unit or delta % unit or delta // unit >= count:
        return None
    return count - delta // unit


def _resized_arrays(fields, layouts, delta, last_stable, first_moved):
    """A capacity array sized differently, possibly nested one level."""
    verb = "grow" if delta < 0 else "shrink"
    for field, base, count in _arrays(fields):
        # The array has to straddle the boundary to be the thing that changed:
        # everything after it moves, so a field that did not is before its end.
        if (last_stable is not None and field["offset"] + field["len"] <= last_stable) or (
                first_moved is not None and field["offset"] >= first_moved):
            continue
        elem = field["len"] // count
        new = _resized(count, elem, delta)
        if new is not None:
            yield "%s %s : %s[%d] -> [%d]  (%d x %d bytes)" % (
                verb, field["name"], base, count, new, abs(count - new), elem)
        # The array's element may itself hold the capacity array.
        for sub, sub_base, sub_count in _arrays(layouts.get(base, {}).get("fields", [])):
            sub_elem = sub["len"] // sub_count
            new = _resized(sub_count, count * sub_elem, delta)
            if new is not None:
                yield "%s %s.%s : %s[%d] -> [%d]  (%d x %d bytes x %d %s)" % (
                    verb, field["name"], sub["name"], sub_base, sub_count, new,
                    abs(sub_count - new), sub_elem, count, base)


def _removed_runs(fields, delta, last_stable, first_moved):
    """One field, or a contiguous run of them, exactly the right size."""
    for i, field in enumerate(fields):
        # A field seen where it was is still there
        if last_stable is not None and field["offset"] <= last_stable:
            continue
        totals = accumulate(f["len"] for f in fields[i:])
        count = next((n for n, total in enumerate(totals, 1) if total == delta), None)
        if count is None:
            continue
        run = fields[i:i + count]
        if first_moved is None or run[-1]["offset"] + run[-1]["len"] <= first_moved:
            yield "remove field%s at 0x%x: %s" % (
                "s" if count > 1 else "", field["offset"], ", ".join(f["name"] for f in run))


def propose(cls, layouts, delta, window):
    """Candidate edits whose arithmetic accounts for the delta exactly.

    The editor build differs from the game build in two recurring ways: it keeps
    a trailing block the game has no use for, and it sizes capacity arrays far
    larger. Both leave an exact signature in the numbers, so rather than guess
    from field names, enumerate the edits that produce precisely `delta` bytes.
    A negative delta is a class the target build made larger.
    """
    entry = layouts.get(cls)
    if not entry or not delta:
        return []
    fields = entry.get("fields", [])
    window = window or {}
    last_stable, first_moved = window.get("last_stable"), window.get("first_moved")
    resized = list(_resized_arrays(fields, layouts, delta, last_stable, first_moved))
    if delta < 0:
        return resized
    return [*_truncations(fields, entry["len"], delta, window.get("max_shifted")), *resized,
            *_removed_runs(fields, delta, last_stable, first_moved)]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("mapping")
    parser.add_argument("--class", dest="only", help="class to analyse")
    parser.add_argument("--roots", action="store_true",
                        help="every class whose own fields changed")
    parser.add_argument("--from-program", help="default: the mapping's")
    parser.add_argument("--to-program", help="default: the mapping's")
    parser.add_argument("--show-pairs", action="store_true",
                        help="list the method pairs that contributed")
    args = parser.parse_args(argv)

    with open(args.mapping, encoding="utf-8") as handle:
        mapping = json.load(handle)

    programs = (args.from_program or mapping["from"], args.to_program or mapping["to"])
    model = measured_model(*programs)
    layouts, truth = model.layouts, model.truth

    if not args.roots and not args.only:
        parser.error("give --class NAME or --roots")
    if args.roots:
        targets = sorted((n for n in truth if model.residual.get(n)),
                         key=lambda n: -abs(model.residual[n]))
    else:
        targets = [args.only]

    a_img, b_img = sm.Image(mapping["from"]), sm.Image(mapping["to"])

    names = tuple(program.rsplit(".", 1)[0] for program in programs)
    for cls in targets:
        entry = layouts.get(cls)
        if not entry:
            print("=" * 80)
            print("%s: no layout in %s\n" % (cls, programs[0]))
            continue
        size = entry["len"]
        seen = collect(mapping, a_img, b_img, cls, size, args.show_pairs)
        window = report(cls, size, truth.get(cls, 0), seen, layouts, names)
        ideas = propose(cls, layouts, truth.get(cls, 0), window)
        if ideas:
            print("  candidate edits that account for exactly %d bytes:" % abs(truth.get(cls, 0)))
            for idea in ideas:
                print("      %s" % idea)
            print()
    return 0


if __name__ == "__main__":
    sys.exit(main())
