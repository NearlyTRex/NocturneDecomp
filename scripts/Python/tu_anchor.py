#!/usr/bin/env python3
"""Recover sibling function pairs that name-based anchoring cannot see.

make_sibling_anchors.py pairs a nocedit function with a nocturne one only when the
base name is unique on BOTH sides.  Anything still unnamed in nocturne.exe is
therefore invisible to it -- roughly 1900 functions -- and those were never compared
by diff_functions.py at all.  CDemonSet::renderScene (d=0.449) and
CBoundingBox3D::isVisibleWithCamera (d=0.738, 447 B vs 1023 B, the mirror
actor-reflection root cause) both hid in that gap for several sessions.

Watcom emits functions in source order within one object file, so per-TU
address-sorted lists correspond.  Existing anchors that keep that order are fixed
points; the functions between consecutive fixed points that no anchor pairs are then
resolved two ways:

  positional  the run has the same length on both sides -> pair by position.
  size        the run lengths disagree, but some function's byte size occurs
              exactly once on each side of that run -> pair those.

Both are conjectures from *layout*.  Every candidate is then corroborated against
raw PE bytes by diff_functions.py, which is independent evidence: a pair whose
reloc-masked bodies come back identical / layout-drift / frame-change /
operand-change / const-change is almost certainly the same function.  Pairs that fail that check are
written to a separate review file rather than into the mapping.

Output is `sibling_manual_pairs.json` schema, so the pairs flow through the normal
gated pipeline (map_sibling_functions -> validate -> verify_sibling_signatures ->
wall_off_crt -> apply_sibling_annotations) instead of bypassing it.

Usage:
    tu_anchor.py --anchors /tmp/anchors.json --out-dir /tmp/tu
    # then corroborate and emit:
    tu_anchor.py --anchors /tmp/anchors.json --out-dir /tmp/tu --diff /tmp/tu/diff.json
"""
import argparse
import glob
import json
import os
import re
from collections import Counter

from order_alignment import longest_increasing

# An unnamed function's stem is the bare FUN_<addr>, with nothing before it.
FUN = re.compile(r"(?:^|_)FUN_([0-9a-fA-F]+)$")
# Body shapes that corroborate a layout conjecture. logic-change is deliberately
# excluded: it is exactly what a WRONG pairing also looks like.
PROVEN = ("identical", "layout-drift", "frame-change", "operand-change", "const-change")


def load_json(path):
    with open(path, encoding="utf-8") as fh:
        return json.load(fh)


def tu_map(root):
    """tu -> [(addr:int, stem)] sorted by address."""
    out = {}
    for d in sorted(glob.glob(os.path.join(root, "src", "*", "*"))):
        if not os.path.isdir(d):
            continue
        tu = "/".join(d.split("/")[-2:])
        rows = set()
        for f in glob.glob(os.path.join(d, "*.json")):
            stem = os.path.basename(f)[:-5]
            m = FUN.search(stem)
            if m:
                rows.add((int(m.group(1), 16), stem))
        if rows:
            out[tu] = sorted(rows)
    return out


def sizes(funcs_dir):
    """lowercase entry addr -> total body size in bytes."""
    out = {}
    for path in sorted(glob.glob(os.path.join(funcs_dir, "*.json"))):
        recs = load_json(path)
        if not isinstance(recs, list):
            continue
        for rec in recs:
            if isinstance(rec, dict) and rec.get("addr"):
                out[rec["addr"].lower()] = sum(int(b.get("size", 0))
                                               for b in rec.get("body") or [])
    return out


def program_of(pseudocode_root):
    """The program an annotations/<program>/pseudocode root belongs to."""
    return os.path.basename(os.path.dirname(os.path.abspath(pseudocode_root)))


def resolve_run(funcs_a, funcs_b, run_a, run_b, sz_a, sz_b):
    """Pair two runs of indices into funcs_a and funcs_b. Yields (idx_a, idx_b, method)."""
    if not run_a or not run_b:
        return
    if len(run_a) == len(run_b):
        for ka, kb in zip(run_a, run_b):
            yield ka, kb, "positional"
        return
    # Lengths disagree -- fall back to sizes that are unique within the run.
    ca = Counter(sz_a.get("%08x" % funcs_a[k][0], -1) for k in run_a)
    cb = Counter(sz_b.get("%08x" % funcs_b[k][0], -2) for k in run_b)
    for ka in run_a:
        s = sz_a.get("%08x" % funcs_a[ka][0], -1)
        if s <= 0 or ca[s] != 1 or cb.get(s) != 1:
            continue
        # The one of that size, which cb counted
        for kb in run_b:
            if sz_b.get("%08x" % funcs_b[kb][0]) == s:
                yield ka, kb, "size"


def fixed_points(funcs_a, funcs_b, known):
    """The anchored pairs of a unit that lie in the same order on both sides, as (idx_a, idx_b).

    A pair out of order was moved, or is paired wrongly, and brackets nothing.
    """
    index_b = {addr: i for i, (addr, _) in enumerate(funcs_b)}
    pairs = [(i, index_b[known[addr]]) for i, (addr, _) in enumerate(funcs_a) if known.get(addr) in index_b]
    return [pairs[k] for k in longest_increasing([ib for _, ib in pairs])]


def unit_candidates(tu, funcs, known, sizes_of):
    """(the candidate pairs of one unit, how many of its source functions stay unresolved).

    funcs and sizes_of are (source, target). A function an anchor already pairs is
    never a candidate, on either side: a moved one lies between two fixed points,
    where it would be paired a second time.
    """
    funcs_a, funcs_b = funcs
    taken = set(known.values())
    bounds = [(-1, -1)] + fixed_points(funcs_a, funcs_b, known) + [(len(funcs_a), len(funcs_b))]
    out, unresolved = [], 0
    for (ia, ib), (ja, jb) in zip(bounds, bounds[1:]):
        run_a = [k for k in range(ia + 1, ja) if funcs_a[k][0] not in known]
        run_b = [k for k in range(ib + 1, jb) if funcs_b[k][0] not in taken]
        got = list(resolve_run(funcs_a, funcs_b, run_a, run_b, *sizes_of))
        unresolved += len(run_a) - len(got)
        out += [{"a": "%08x" % funcs_a[ka][0], "b": "%08x" % funcs_b[kb][0],
                 "name": funcs_a[ka][1], "tu": tu, "method": how} for ka, kb, how in got]
    return out, unresolved


def find_candidates(args):
    """(every unit's candidate pairs, how many source functions stay unresolved)."""
    a, b = tu_map(args.from_root), tu_map(args.to_root)
    sizes_of = sizes(args.from_funcs), sizes(args.to_funcs)
    known = {int(r["nocedit"], 16): int(r["nocturne"], 16) for r in load_json(args.anchors)}
    cands, unresolved = [], 0
    for tu in (args.tu or sorted(set(a) & set(b))):
        if tu in a and tu in b:
            found, left = unit_candidates(tu, (a[tu], b[tu]), known, sizes_of)
            cands += found
            unresolved += left
    return cands, unresolved


def write_json(out_dir, name, doc):
    with open(os.path.join(out_dir, name), "w", encoding="utf-8") as fh:
        json.dump(doc, fh, indent=1)


def tally_text(names):
    return ", ".join("%s %d" % kv for kv in sorted(Counter(names).items()))


def print_next_step(args):
    print("\nnow corroborate against raw PE bytes:")
    print("  python3 scripts/Python/diff_functions.py %s %s \\"
          % (program_of(args.from_root), program_of(args.to_root)))
    print("      %s/candidates_anchors.json \\" % args.out_dir)
    print("      --funcs-a %s --funcs-b %s \\" % (args.from_funcs, args.to_funcs))
    print("      --json %s/diff.json --show all" % args.out_dir)
    print("then re-run this with --diff %s/diff.json" % args.out_dir)


def load_reviewed(path):
    """{source address: its hand adjudication}, empty without the file."""
    if not path or not os.path.exists(path):
        return {}
    reviewed = {e["a"].lower(): e for e in load_json(path).get("entries", [])}
    print("reviewed overrides: %d" % len(reviewed))
    return reviewed


# The verdicts whose pairs are accepted; the others are held for review
ACCEPTED = ("CORROBORATED", "REVIEWED", "DRIFT")


def judge(c, adjudication, drift_ratio):
    """(verdict, why it is held) of a candidate that diff_functions.py compared."""
    if not adjudication or adjudication.get("b", "").lower() not in ("", c["b"]):
        adjudication = {}        # there is none, or it is for a different pairing
    status = adjudication.get("status")
    if status == "reject":
        return "REJECTED", adjudication.get("note", "")
    if status == "accept":
        return "REVIEWED", None
    if c["class"] in PROVEN:
        return "CORROBORATED", None
    if c["tu"].startswith("crt/"):
        # wall_off_crt.py leaves the runtime interior anonymous by design.
        return "REVIEW", "CRT interior: walled off by policy"
    if c["ratio"] <= drift_ratio:
        # Same function, source drifted between builds. A wrong pairing this
        # close in size, in the right TU slot, between two verified anchors,
        # is not a shape the layout conjecture produces.
        return "DRIFT", None
    return "REVIEW", ("%s d=%.3f %d/%d (%.1fx) -- too far apart to tell a rewrite from a mispairing"
                      % (c["class"], c["distance"], c["size_a"], c["size_b"], c["ratio"]))


def judge_all(cands, diff, reviewed, drift_ratio):
    """Add its measurements and verdict to each candidate; (the accepted, those held for review)."""
    compared = {addr.lower().replace("0x", "").zfill(8): d for addr, d in diff.items()}
    for c in cands:
        d = compared.get(c["a"])
        if not d:
            c["verdict"], why = "NO-DIFF", "not compared"
        else:
            c.update({key: d[key] for key in ("class", "distance", "size_a", "size_b")})
            lo, hi = sorted((max(1, d["size_a"]), max(1, d["size_b"])))
            c["ratio"] = hi / lo
            c["verdict"], why = judge(c, reviewed.get(c["a"]), drift_ratio)
        if why is not None:
            c["why"] = why
    return [c for c in cands if c["verdict"] in ACCEPTED], [c for c in cands if c["verdict"] not in ACCEPTED]


def note_for(c):
    """What an accepted pair's record says it rests on."""
    how = {"CORROBORATED": "corroborated by reloc-masked bytes",
           "REVIEWED": "accepted on review of both bodies (see tu_anchor_reviewed.json)",
           "DRIFT": "bodies drifted but sizes agree (%.2fx), so the slot is sound" % c["ratio"]}[c["verdict"]]
    return ("%s. TU-%s anchor in %s between verified neighbours; %s: %s d=%.3f "
            "(%d/%d B)." % (c["name"], c["method"], c["tu"], how,
                            c["class"], c["distance"], c["size_a"], c["size_b"]))


def merge_pairs(existing, new):
    """(the existing records and those of `new` that fit, how many fit, the collisions).

    new is {source address: record}. An address may appear once on either side, and
    an existing record wins; a collision is (source address, existing, proposed).
    """
    new = dict(new)
    collide = []
    for rec in existing:
        a, b = rec["a"].lower(), rec["b"].lower()
        proposed = new.pop(a, None)
        if proposed and proposed["b"] != b:
            collide.append((a, b, proposed["b"]))
    taken_b = {rec["b"].lower() for rec in existing}
    collide += [(a, "<b already used>", rec["b"]) for a, rec in new.items() if rec["b"] in taken_b]
    fits = [rec for rec in new.values() if rec["b"] not in taken_b]
    return sorted([*existing, *fits], key=lambda r: r["a"]), len(fits), collide


def write_verdicts(args, ok, review):
    """Write the accepted pairs merged into the existing file, and those held for review."""
    existing = load_json(args.merge).get("pairs", []) if args.merge and os.path.exists(args.merge) else []
    merged, n_new, collide = merge_pairs(existing, {c["a"]: {"a": c["a"], "b": c["b"], "note": note_for(c)}
                                                    for c in ok})
    write_json(args.out_dir, "sibling_manual_pairs.json",
               {"schema": 1, "from": program_of(args.from_root), "to": program_of(args.to_root), "pairs": merged})
    if collide:
        print("collisions with the existing file (existing entry kept): %d" % len(collide))
        for collision in collide[:10]:
            print("   %s -> existing %s, proposed %s" % collision)
    write_json(args.out_dir, "needs_review.json", sorted(review, key=lambda c: -c.get("distance", 0)))
    print("accepted %d (%s), %d new" % (len(ok), tally_text(c["verdict"].lower() for c in ok), n_new))
    print("merged file (%d pairs) -> %s/sibling_manual_pairs.json" % (len(merged), args.out_dir))
    print("needs review %d  -> %s/needs_review.json" % (len(review), args.out_dir))


def parse_args(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--anchors", required=True,
                    help="make_sibling_anchors.py output (the fixed points)")
    ap.add_argument("--from-root", default="annotations/nocedit.exe/pseudocode")
    ap.add_argument("--to-root", default="annotations/nocturne.exe/pseudocode")
    ap.add_argument("--from-funcs", default="annotations/nocedit.exe/functions")
    ap.add_argument("--to-funcs", default="annotations/nocturne.exe/functions")
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--diff", help="diff_functions.py --json output over the "
                                   "candidates; enables corroboration + emit")
    ap.add_argument("--tu", nargs="*", help="restrict to these TUs")
    ap.add_argument("--drift-ratio", type=float, default=1.5,
                    help="accept a logic-change pair as source drift when the two "
                         "bodies are within this size ratio (default 1.5). Above it, "
                         "a wrong pairing and a rewritten function look the same, so "
                         "the pair is held for review instead.")
    ap.add_argument("--reviewed",
                    default="annotations/nocturne.exe/tu_anchor_reviewed.json",
                    help="hand adjudications for held pairs (accept/reject). The "
                         "size-ratio gate cannot separate a rewrite from a "
                         "mispairing; this is where a body-reading verdict lives.")
    ap.add_argument("--merge",
                    default="annotations/nocturne.exe/sibling_manual_pairs.json",
                    help="existing manual-pairs file to merge into (collisions are "
                         "reported and the existing entry wins)")
    return ap.parse_args(argv)


def main(argv=None):
    args = parse_args(argv)
    cands, unresolved = find_candidates(args)
    os.makedirs(args.out_dir, exist_ok=True)
    # diff_functions.py wants [{"nocedit": "0x..", "nocturne": "0x.."}]
    write_json(args.out_dir, "candidates_anchors.json",
               [{"nocedit": "0x" + c["a"], "nocturne": "0x" + c["b"]} for c in cands])
    write_json(args.out_dir, "candidates.json", cands)
    print("candidates: %d (%s); %d unresolved"
          % (len(cands), tally_text(c["method"] for c in cands), unresolved))
    if not args.diff:
        print_next_step(args)
        return
    reviewed = load_reviewed(args.reviewed)
    write_verdicts(args, *judge_all(cands, load_json(args.diff), reviewed, args.drift_ratio))


if __name__ == "__main__":
    main()
