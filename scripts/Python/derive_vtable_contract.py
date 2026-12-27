#!/usr/bin/env python3
# Derive a class hierarchy's vtable contract for the target build.
#
# The target's own tables are mostly unnamed -- reading the contract off
# nocturne directly yields about 8 names in 52 slots. The sibling's equivalents
# are fully named, and the two are related by a single insertion block of
# editor-only methods, so the slot alignment built for function recovery can be
# reused to carry slot MEANING across. Meaning is the part that does not depend
# on function bodies at all, which is why it transfers cleanly even where the
# code drifted.
#
# Single-inheritance vtables are prefix-structured: a derived class keeps the
# base's slot order, replaces overridden entries and appends its own. So the
# contract is "slot index -> method, plus the class that introduced it", and it
# is recovered by walking the chain from the base outwards.
#
# Slots are classified:
#   MAPPED               anchored by the mapping, or inside a gap where the
#                        delta is forced (equal length on both sides)
#   MAPPED-BY-STRUCTURE  forced by its neighbours plus the editor block being
#                        constant across the hierarchy; used only where the
#                        function is too small to shape
#   AMBIGUOUS            not forced -- reported, never guessed
#
# Usage:
#   python3 derive_vtable_contract.py --mapping verified.json \
#       --classes CDemonActor,CCharacter,CNPC,CEnemy,CHero \
#       --out-md contract.md --out-json contract.json
#
#@author NearlyTRex
#@category Annotations

import argparse
import json
import os
import re
from collections import Counter

import actor_class_tree as act
import sibling_match as sm
import watcom_type_info as wti
from map_vtable_slots import lcs_anchors, load_labels

PTR = 4


def tables_by_class(img, lab):
    """g_C<Name>VTable -> the table record, keyed by <Name>."""
    out = {}
    for t in img.vtables:
        n = lab.get((t.get("addr") or "").lower())
        if n and n.startswith("g_C") and n.endswith("VTable"):
            out[n[2:-6]] = t
    return out


def method_of(img, addr):
    _, core = sm.split_qualified_name(img.by_addr.get(addr, {}).get("name", "") or "")
    if not core:
        return (None, None)
    m = re.match(r"^(C[A-Za-z0-9]+)_(.+)$", core)
    return (m.group(1), m.group(2)) if m else (None, core)


def slots_of(t):
    return [(e.get("func_addr") or "").lower() for e in t.get("functions", [])]


def data_types(program):
    """The program's exported data types, or {} when it has none exported."""
    path = os.path.join(sm.ANNOTATIONS, program, "data_types", "data_types.json")
    try:
        with open(path, encoding="utf-8") as fh:
            return json.load(fh)
    except OSError:
        return {}


def struct_slot_names(program):
    """table address -> {slot: method}, from the vtable struct applied to each table.

    The struct's field names are the per-slot method names. A function's own
    name cannot be: a stub the compiler folded into several slots carries one
    name for all of them -- nocedit's CCharacter fills isGrabbable,
    canBeGrabbed, getGrabbed and canBeAttracted with one `return 0`. Embedded
    part structs (`_ub`, `_uc`...) are flattened.
    """
    structs = {s["name"]: s for s in data_types(program).get("structs", []) if s.get("name")}

    def flatten(name, base, seen):
        out = {}
        for f in structs.get(name, {}).get("fields", []):
            kind, at = f.get("type", ""), base + int(f.get("offset", 0))
            if kind in structs and kind not in seen:
                out.update(flatten(kind, at, seen | {kind}))
            elif f.get("name"):
                out[at // PTR] = f["name"]
        return out

    return {(r.get("addr") or "").lower(): flatten(r.get("name"), 0, {r.get("name")})
            for r in sm.load_buckets(program, "applied_structs")
            if isinstance(r, dict) and r.get("name") in structs}


def slot_method(img, funcs, slot, names):
    """(declaring class, method) for a table's slot: the struct's name for it when it has one."""
    declarer, method = method_of(img, funcs[slot])
    return declarer, names.get(slot) or method


def align_class(cls, tables_a, tables_b, image_a, a2b, names=None):
    """Rows for each of the target's slots, and the sibling's slots it lacks.

    `names` is the sibling table's {slot: method} from its applied struct.
    """
    names = names or {}
    sa, sb = slots_of(tables_a[cls]), slots_of(tables_b[cls])
    anch = lcs_anchors([a2b.get(x) for x in sa], sb)
    amap = {j: i for i, j in anch}
    status = {}
    ext = [(-1, -1)] + anch + [(len(sa), len(sb))]
    for (i0, j0), (i1, j1) in zip(ext, ext[1:]):
        ga, gb = i1 - i0 - 1, j1 - j0 - 1
        if gb == 0:
            continue
        if ga == gb:
            for k in range(1, gb + 1):
                amap[j0 + k] = i0 + k
                status[j0 + k] = "MAPPED"
        else:
            for k in range(1, gb + 1):
                status[j0 + k] = "AMBIGUOUS"
    for j in amap:
        status.setdefault(j, "MAPPED")

    rows = []
    for j, target in enumerate(sb):
        i = amap.get(j)
        declarer, meth = slot_method(image_a, sa, i, names) if i is not None else (None, None)
        rows.append({"slot": j, "sibling_slot": i, "status": status.get(j, "AMBIGUOUS"),
                     "declarer": declarer, "method": meth,
                     "target_func": target,
                     "params": tables_b[cls]["functions"][j].get("param_count")})
    used = {r["sibling_slot"] for r in rows if r["sibling_slot"] is not None}
    editor = []
    for i, func in enumerate(sa):
        if i not in used:
            c, m = slot_method(image_a, sa, i, names)
            editor.append({"sibling_slot": i, "declarer": c, "method": m,
                           "func": func})
    return rows, editor


def resolve_by_structure(per_class, chain):
    """Fill AMBIGUOUS slots the rest of the hierarchy already agrees on.

    A slot whose neighbours anchor on both sides, and whose sibling-side gap is
    fully accounted for by the editor block that every other class shows at the
    same sibling slots, has exactly one candidate left. Used only for functions
    too small to carry a shape.
    """
    # editor block = sibling slots excluded in a majority of classes
    blk = Counter()
    for c in chain:
        for e in per_class[c][1]:
            blk[e["sibling_slot"]] += 1
    common = {s for s, n in blk.items() if n >= max(2, len(chain) - 1)}

    fixed = 0
    for c in chain:
        rows, editor = per_class[c]
        for r in rows:
            if r["status"] != "AMBIGUOUS":
                continue
            j = r["slot"]
            prev = next((x for x in reversed(rows[:j]) if x["sibling_slot"] is not None), None)
            nxt = next((x for x in rows[j + 1:] if x["sibling_slot"] is not None), None)
            if not prev or not nxt:
                continue
            cand = [i for i in range(prev["sibling_slot"] + 1, nxt["sibling_slot"])
                    if i not in common]
            # One candidate is only forced onto a gap of one target slot; with
            # more target slots than candidates the gap holds methods the
            # sibling does not have, and which slot gets the candidate is a guess.
            if len(cand) != 1 or nxt["slot"] - prev["slot"] != 2:
                continue
            i = cand[0]
            hit = next((e for e in editor if e["sibling_slot"] == i), None)
            if hit is None:
                continue
            r.update({"sibling_slot": i, "status": "MAPPED-BY-STRUCTURE",
                      "declarer": hit["declarer"], "method": hit["method"]})
            editor.remove(hit)
            fixed += 1
    return fixed


def tabled_parents(tree, chain):
    """Each class's nearest ancestor that is itself in `chain`.

    A registered class with no labelled table on both sides drops out of the
    chain; its children then inherit from whatever tabled class is above it,
    which is the table their inherited slots were copied from.
    """
    inside = set(chain)
    out = {}
    for c in chain:
        for a in act.ancestry(tree, tree.get(c)):
            if a in inside:
                out[c] = a
                break
    return out


def base_first(tree, classes):
    """Classes ordered so every ancestor comes before its descendants."""
    return sorted(classes, key=lambda c: (len(act.ancestry(tree, c)), c))


def stale_layouts(per, parents):
    """Classes whose table is shorter than their parent's.

    A derived table copies its parent's slots before adding its own, so one
    that is shorter was compiled against an older declaration of the parent --
    BW2's chain.cpp still has BW1's CDemonActor, two slots short. Its slot
    numbers mean something else, so it must not vote on the parent's slots.
    """
    return {c for c in per
            if parents.get(c) in per and len(per[c][0]) < len(per[parents[c]][0])}


def introducer(per, parents, c, slot):
    """The topmost ancestor of `c`, itself included, whose table has the slot."""
    return [a for a in act.ancestry(parents, c) if slot < len(per[a][0])][-1]


def hierarchy_votes(per, chain, parents):
    """{(introducing class, slot): {(sibling slot, method)}} the classes that share it settled on."""
    votes = {}
    for c in chain:
        if c in stale_layouts(per, parents):
            continue
        for r in per[c][0]:
            if r["status"] != "AMBIGUOUS" and r["method"]:
                votes.setdefault((introducer(per, parents, c, r["slot"]), r["slot"]), set()).add(
                    (r["sibling_slot"], r["method"]))
    return votes


def resolve_by_hierarchy(per, chain, parents, sibling_slots, image_a, sibling_names=None):
    """Fill AMBIGUOUS slots from the classes that share them.

    A slot means the same method in every class below the one that introduced
    it, so a slot a base cannot place -- its table is all folded stubs there --
    is placed by its descendants, whose overrides anchor. Filled only when every
    class that maps the slot names the same method; one dissent leaves it
    ambiguous.
    """
    votes = hierarchy_votes(per, chain, parents)
    fixed = 0
    for c in chain:
        rows, editor = per[c]
        for r in rows:
            if r["status"] != "AMBIGUOUS":
                continue
            vote = votes.get((introducer(per, parents, c, r["slot"]), r["slot"]), set())
            if len(vote) != 1:
                continue
            i, method = next(iter(vote))
            # A sibling slot the class already placed elsewhere outvotes the
            # others: one table whose label sits a few slots off (or whose class
            # really does differ) must not put a method in two slots.
            if i >= len(sibling_slots[c]) or any(x["sibling_slot"] == i for x in rows):
                continue
            declarer, own = slot_method(image_a, sibling_slots[c], i, (sibling_names or {}).get(c, {}))
            if own != method:
                continue
            r.update({"sibling_slot": i, "status": "MAPPED-BY-HIERARCHY",
                      "declarer": declarer, "method": method})
            editor[:] = [e for e in editor if e["sibling_slot"] != i]
            fixed += 1
    return fixed


def class_tables(program, tree):
    """The program's tables by class, under the names the classes register too.

    Tables are labelled by type name; a class registers under its own
    spelling, which bw3 underscores (CAmmo_Mana is g_CAmmoManaVTable).
    """
    img = sm.Image(program)
    tables = tables_by_class(img, load_labels(program))
    for c in tree:
        if c not in tables and wti.type_name(c) in tables:
            tables[c] = tables[wti.type_name(c)]
    return img, tables


def chain_of(tree, tables_a, tables_b, asked):
    """The classes to align: those asked for, else every one, with a table on both sides."""
    if not asked:
        return base_first(tree, [c for c in tree if c in tables_a and c in tables_b])
    chain = [c.strip() for c in asked.split(",") if c.strip()]
    missing = [c for c in chain if c not in tables_a or c not in tables_b]
    if missing:
        print("no vtable for: %s" % ", ".join(missing))
    return [c for c in chain if c not in missing]


def parse_parents(text):
    """{child: parent} from Child=Parent,..."""
    pairs = (bit.partition("=") for bit in text.split(",") if "=" in bit)
    return {child.strip(): parent.strip() for child, _, parent in pairs}


def print_alignment(per, chain, parents, fixed, placed):
    print("=== alignment ===")
    for c in chain:
        rows, editor = per[c]
        named = sum(1 for r in rows if r["method"])
        amb = sum(1 for r in rows if r["status"] == "AMBIGUOUS")
        own = sum(1 for r in rows if r["declarer"] == c)
        print("  %-14s %3d slots  named=%-3d ambiguous=%-2d own-impl=%-3d unplaced=%d"
              % (c, len(rows), named, amb, own, len(editor)))
    if fixed:
        print("  (%d slot(s) resolved by hierarchy structure)" % fixed)
    if placed:
        print("  (%d slot(s) placed by the classes sharing them)" % placed)
    for c in sorted(stale_layouts(per, parents)):
        print("  STALE LAYOUT %s: %d slots under %s's %d -- built against an older "
              "%s declaration" % (c, len(per[c][0]), parents[c],
                                  len(per[parents[c]][0]), parents[c]))


def print_unplaced(per, chain, from_program, program):
    """The sibling's methods the target has no slot for.

    Editor-only methods land here, and so does anything else the sibling has
    and the target lacks -- methods the sibling's build added later included.
    """
    print("\n=== methods of %s with no slot in %s ===" % (from_program, program))
    for c in chain:
        editor = per[c][1]
        if editor:
            print("  %s: %s" % (c, ", ".join(
                "%s::%s" % (e["declarer"] or "?", e["method"] or "?") for e in editor)))


def overriders(per, chain, parents, c, slot):
    """The descendants of `c` that fill the slot with a method of their own.

    Only a DESCENDANT can override. A sibling branch that happens to use the
    same slot index declares its own method there; calling that an override
    would invent an inheritance link that does not exist -- which is exactly
    how CEnemy and CHero got conflated. A stale layout's slot numbers mean
    something else, so it overrides nothing that can be named here.
    """
    stale = stale_layouts(per, parents)
    return [d for d in chain
            if d != c and d not in stale and c in act.ancestry(parents, d)
            and any(r["slot"] == slot and r["declarer"] == d for r in per[d][0])]


def contract_markdown(per, chain, parents):
    """(markdown lines, slots introduced) of the contract, each slot under the class that added it.

    Without the tree, two sibling branches both claiming slot 78 would be
    merged into one bogus linear contract.
    """
    md, introduced = [], 0
    for c in chain:
        own = [r for r in per[c][0] if introducer(per, parents, c, r["slot"]) == c]
        introduced += len(own)
        if not own:
            md.append("\n### `%s` — adds no slots of its own\n" % c)
            continue
        md.append("\n### `%s` — slots %d..%d%s\n"
                  % (c, own[0]["slot"], own[-1]["slot"],
                     " (on top of `%s`)" % parents[c] if c in parents else ""))
        md.append("| slot | method | overridden by | params |")
        md.append("|---:|---|---|---:|")
        for r in own:
            over = overriders(per, chain, parents, c, r["slot"])
            md.append("| %d | `%s` | %s | %s |"
                      % (r["slot"], r["method"] or "?",
                         ", ".join("`%s`" % o for o in over) or "—",
                         r["params"]))
    return md, introduced


def parse_args(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--mapping", required=True)
    ap.add_argument("--classes",
                    help="base-first, comma separated (default: every "
                         "registered actor class with a table on both sides)")
    ap.add_argument("--parents",
                    help="Child=Parent,... (default: the target's own "
                         "registerActorClass tree). A linear chain silently "
                         "misattributes sibling branches: CEnemy and CHero both "
                         "derive from CCharacter and both add their own slot 78, "
                         "so a chain lets whichever comes first claim it.")
    ap.add_argument("--from-program", default="nocedit.exe")
    ap.add_argument("--program", default="nocturne.exe")
    ap.add_argument("--out-md")
    ap.add_argument("--out-json")
    return ap.parse_args(argv)


def main(argv=None):
    args = parse_args(argv)
    with open(args.mapping, encoding="utf-8") as fh:
        mapping = json.load(fh)
    a2b = {p["a"].lower(): p["b"].lower() for p in mapping["pairs"]}

    tree, _ = act.load(args.program)
    image_a, tables_a = class_tables(args.from_program, tree)
    _, tables_b = class_tables(args.program, tree)
    chain = chain_of(tree, tables_a, tables_b, args.classes)
    parents = tabled_parents(tree if args.parents is None else parse_parents(args.parents), chain)

    struct_names = struct_slot_names(args.from_program)
    names = {c: struct_names.get((tables_a[c].get("addr") or "").lower(), {}) for c in chain}
    per = {c: align_class(c, tables_a, tables_b, image_a, a2b, names[c]) for c in chain}
    fixed = resolve_by_structure(per, chain)
    placed = resolve_by_hierarchy(per, chain, parents,
                                  {c: slots_of(tables_a[c]) for c in chain}, image_a, names)
    print_alignment(per, chain, parents, fixed, placed)
    print_unplaced(per, chain, args.from_program, args.program)

    if args.out_md:
        md, introduced = contract_markdown(per, chain, parents)
        with open(args.out_md, "w", encoding="utf-8") as fh:
            fh.write("\n".join(md) + "\n")
        print("\nwrote %s (%d distinct slots across %d classes)"
              % (args.out_md, introduced, len(chain)))
    if args.out_json:
        stale = stale_layouts(per, parents)
        with open(args.out_json, "w", encoding="utf-8") as fh:
            json.dump({c: {"target_vtable": tables_b[c]["addr"],
                           "sibling_vtable": tables_a[c]["addr"],
                           "slots": per[c][0], "editor_only": per[c][1],
                           "stale_layout": c in stale}
                       for c in chain}, fh, indent=1)
        print("wrote %s" % args.out_json)


if __name__ == "__main__":
    main()
