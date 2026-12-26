#!/usr/bin/env python3
"""Partition nocturne.exe into game code and statically-linked CRT, and find
the small set of CRT functions that actually need to be named.

Most of the CRT is not interesting. It is Watcom's runtime, it is the same
runtime this project already catalogued for tridx7.dll, and its internals
(`__int_realloc`, locale table walkers, the FPU emulator) are never referenced
from game source. Annotating them individually is wasted effort -- what matters
is the *boundary*: the CRT entry points that game code calls directly. Name
those, wall off everything behind them, and the runtime stops competing for
attention with the engine. This mirrors how tridx7 is handled, where the CRT is
signature-only and never compiled (memory: tridx7-crt-signature-only).

Classification, strongest evidence first:

  crt_named    matched to a `crt_*` function in the annotated sibling, so it
               arrives with a real CRT name -- including the ones Watcom places
               away from the runtime region (memcpy/memset sit near user code)
  crt_region   unmatched, but surrounded by matched CRT in the link-order
               layout, so it is runtime code the sibling could not name
  import       a PE import thunk (already named by Ghidra)
  game         everything else

The boundary is then the crt_* functions with at least one caller classified
`game`. Everything else is interior and can stay anonymous.

Usage:
    wall_off_crt.py mapping.json
    wall_off_crt.py mapping.json --out crt_wall.json --list-boundary
"""

import argparse
import bisect
import json
from collections import Counter


import sibling_match as sm


def neighbourhood_is_crt(mapped, addr, k=12, threshold=0.75):
    """Is `addr` sitting inside the runtime region, judged by its neighbours?

    Watcom emits the user's objects first and the runtime after them, so the
    CRT is broadly a tail region -- but not cleanly. `engine_dosio.cpp` links
    late and lands above the first CRT function, `memcpy`/`memset` are placed
    down among user code, and the debug-allocator wrappers interleave. A single
    cut-point is therefore wrong in both directions: one stray game function
    high up drags the boundary past hundreds of real CRT functions.

    Judging each unmapped function by the `k` nearest *matched* functions is
    robust to those islands, because a misplaced individual cannot outvote its
    surroundings.

    `mapped` is a sorted list of (addr, is_crt).
    """
    if not mapped:
        return False
    i = bisect.bisect_left(mapped, (addr, False))
    lo, hi = i, i
    picked = []
    while len(picked) < k and (lo > 0 or hi < len(mapped)):
        left = mapped[lo - 1] if lo > 0 else None
        right = mapped[hi] if hi < len(mapped) else None
        # The loop condition leaves at least one side to take.
        if left is not None and (right is None or
                                 addr - left[0] <= right[0] - addr):
            picked.append(left)
            lo -= 1
        else:
            picked.append(right)
            hi += 1
    return sum(1 for _, c in picked if c) / len(picked) >= threshold


def own_kind(name):
    """What an unpaired function's own name says, or None when it says nothing.

    An import thunk is `crt_<dll>.c_<Api>`, the one name with no `_FUN_<addr>`
    suffix. Any other name carries its unit: a `crt_*` unit is runtime code, a
    game unit is game code. A bare FUN_, a stray label, or a placeholder unit
    (crt_unknown.c, unkafter_*) is only a position and leaves it to pass 2.
    """
    unit = sm.tu_of(name)
    if not unit or sm.is_placeholder_unit(unit):
        return None
    if not sm.ADDR_SUFFIX_RE.search(name):
        return ("import", name) if unit.startswith("crt_") else None
    return ("crt_named", name) if unit.startswith("crt_") else ("game", None)


def classify(b_img, mapping):
    """func_addr -> ('crt_named'|'crt_region'|'import'|'game', crt_name|None)"""
    by_b = {p["b"]: p for p in mapping["pairs"]}

    # Pass 1: everything the mapping or the function's own name decides.
    out = {}
    unmapped = []
    for f in b_img.functions:
        addr = f["addr"].lower()
        pair = by_b.get(addr)
        kind = own_kind(f.get("name", ""))
        if pair and pair["name"].startswith("crt_"):
            out[addr] = ("crt_named", pair["name"])
        elif pair:
            out[addr] = ("game", None)
        elif kind:
            out[addr] = kind
        else:
            unmapped.append(addr)

    # Pass 2: place the unmatched by the company they keep.
    mapped = sorted((int(a, 16), k == "crt_named")
                    for a, (k, _) in out.items() if k in ("crt_named", "game"))
    for addr in unmapped:
        is_crt = neighbourhood_is_crt(mapped, int(addr, 16))
        out[addr] = ("crt_region" if is_crt else "game", None)
    return out


CRT_KINDS = ("crt_named", "crt_region")


def crt_boundary(kinds, callers):
    """{CRT function: its callers in game code}, for those that have one."""
    boundary = {}
    for addr, (kind, _) in kinds.items():
        game_callers = sorted(c for c in callers.get(addr, ())
                              if kinds.get(c, ("game",))[0] == "game") if kind in CRT_KINDS else ()
        if game_callers:
            boundary[addr] = game_callers
    return boundary


def print_kinds(program, tally):
    total = sum(tally.values())
    print(f"{program}: {total} functions")
    for k in ("game", "crt_named", "crt_region", "import"):
        if tally[k]:
            print(f"  {k:<11}: {tally[k]:5d}  ({100.0 * tally[k] / total:.1f}%)")
    n_crt = sum(tally[k] for k in CRT_KINDS)
    print(f"\nCRT total: {n_crt} functions "
          f"({100.0 * n_crt / total:.1f}% of the binary)")


def print_boundary(kinds, boundary, n_crt, source):
    """The boundary's size, its most-called functions, and those still to name."""
    print(f"  called directly from game code : {len(boundary)}   <- need names")
    print(f"  reachable only from other CRT  : {n_crt - len(boundary)}   <- wall off, leave anonymous")

    by_callers = sorted(boundary, key=lambda a: (-len(boundary[a]), a))
    unnamed = [a for a in by_callers if kinds[a][0] != "crt_named"]
    n_named = len(boundary) - len(unnamed)
    print(f"\nof the {len(boundary)} boundary functions:")
    print(f"  {n_named:4d} already carry a CRT name, from {source} or their own")
    print(f"  {len(unnamed):4d} are unidentified   <- the actual manual worklist")

    if n_named:
        print("\nmost-called CRT entry points:")
        for addr in by_callers[:15]:
            print(f"  {addr}  {len(boundary[addr]):4d} game callers  {label_of(kinds, addr)}")
    if unnamed:
        print(f"\nunidentified CRT functions called from game code "
              f"({len(unnamed)}) -- name these:")
        for addr in unnamed[:25]:
            print(f"  {addr}  {len(boundary[addr]):4d} game callers")


def label_of(kinds, addr):
    name = kinds[addr][1]
    return sm.strip_addr_suffix(name) if name else "(unidentified)"


def write_wall(path, program, kinds, boundary):
    crt = sorted(a for a, (k, _) in kinds.items() if k in CRT_KINDS)
    payload = {
        "program": program,
        "region_start": crt[0] if crt else None,
        "counts": dict(Counter(k for k, _ in kinds.values())),
        "crt_boundary": [
            {"addr": a,
             "name": kinds[a][1],
             "game_callers": boundary[a]}
            for a in sorted(boundary)],
        "crt_interior": [a for a in crt if a not in boundary],
    }
    with open(path, "w", encoding="utf-8") as fh:
        json.dump(payload, fh, indent=1)
    print(f"\nwrote {path}")


def main(argv=None):
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("mapping", help="output of map_sibling_functions.py")
    ap.add_argument("--out", help="write the wall/worklist as JSON")
    ap.add_argument("--list-boundary", action="store_true",
                    help="print every boundary CRT function")
    ap.add_argument("--min-confidence", type=float, default=0.0,
                    help="ignore mapping pairs below this confidence")
    args = ap.parse_args(argv)

    with open(args.mapping, encoding="utf-8") as fh:
        mapping = json.load(fh)
    mapping["pairs"] = [p for p in mapping["pairs"]
                        if p["confidence"] >= args.min_confidence]

    b_img = sm.Image(mapping["to"])
    kinds = classify(b_img, mapping)
    tally = Counter(k for k, _ in kinds.values())
    boundary = crt_boundary(kinds, b_img.callers_of())
    print_kinds(mapping["to"], tally)
    print_boundary(kinds, boundary, sum(tally[k] for k in CRT_KINDS), mapping["from"])

    if args.list_boundary:
        print(f"\nall {len(boundary)} boundary functions:")
        for addr in sorted(boundary):
            print(f"  {addr}  {len(boundary[addr]):4d}  {label_of(kinds, addr)}")
    if args.out:
        write_wall(args.out, mapping["to"], kinds, boundary)


if __name__ == "__main__":
    main()
