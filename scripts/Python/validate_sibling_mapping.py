#!/usr/bin/env python3
"""Score a sibling function mapping against held-out __FILE__/__LINE__ pins.

map_sibling_functions.py never looks at line pins, so the pins are an
independent oracle: if a matched pair really is the same function, the source
file baked into its fatal-error calls must be the same file on both sides.

That gives a directly measurable false-positive rate, broken down by the signal
that produced each match -- which is what calibrates the confidence model.
Without this the mapping's coverage number means nothing.

A pair is scored only when *both* sides carry at least one pin; everything else
is `unpinned` and simply not evidence either way.

    agree_line  same source file, and the pin lines align under one of that
                file's supported deltas -- the strongest available confirmation
    agree_file  same source file, but the lines moved. Not an error: an edit
                inside the function shifts its own lines only.
    conflict    different source files -- the match is wrong. This is the only
                sound error signal, since filenames cannot legitimately move.
    unpinned    no pin on one or both sides; no verdict

A second, fully independent cross-check compares the two sides' instruction
shapes. Pairs matched by call-graph propagation never consulted shape, so it
covers the ~87% of pairs the pins cannot reach.

Usage:
    validate_sibling_mapping.py mapping.json pins_a.json pins_b.json
    validate_sibling_mapping.py mapping.json pins_a.json pins_b.json --list-conflicts
"""

import argparse
import json
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field


import sibling_match as sm
from diff_line_pins import classify
from order_alignment import shape_agreement


def pin_index(image, pins):
    """func_addr -> {file: set(line)} for every pin landing in a function."""
    out = defaultdict(lambda: defaultdict(set))
    for p in pins:
        addr = image.func_containing(p["va"])
        if addr:
            out[addr][p["file"]].add(p["line"])
    return out


def lines_by_file(pins):
    """source file -> set(line) over a build's pins."""
    out = defaultdict(set)
    for p in pins:
        out[p["file"]].add(p["line"])
    return out


def tu_shifts(pins_a, pins_b, min_support=2):
    """source file -> set of plausible line deltas between the builds.

    A file is *not* shifted by a single constant. An edit that inserts lines in
    two places gives two regions with two different deltas -- ../core/actor.cpp
    shifts by +2 below line ~1378 and by +15 above it. Modelling that as one
    delta makes every pin in the second region look like a mismatch.

    So collect every delta supported by at least `min_support` pin pairs and
    accept a pair whose lines align under any of them. Requiring real support
    keeps this from degenerating into "any line matches any line".
    """
    lines_a, lines_b = lines_by_file(pins_a), lines_by_file(pins_b)
    out = {}
    for f in set(lines_a) & set(lines_b):
        hist = Counter(y - x for x in lines_a[f] for y in lines_b[f])
        out[f] = {d for d, n in hist.items() if n >= min_support} | {0}
    return out


def tu_classes(pins_a, pins_b):
    """source file -> divergence verdict, via diff_line_pins.classify."""
    lines_a, lines_b = lines_by_file(pins_a), lines_by_file(pins_b)
    return {f: classify(lines_a.get(f, set()), lines_b.get(f, set()))[0]
            for f in set(lines_a) | set(lines_b)}


def pin_verdict(lines_a, lines_b, shifts):
    """What the pins of a pair's two functions, {file: set(line)} each, say of the pair."""
    if not lines_a or not lines_b:
        return "unpinned"
    shared = set(lines_a) & set(lines_b)
    if not shared:
        # Different source file on the two sides. This is the only sound
        # error signal here: line numbers can legitimately move, filenames
        # cannot.
        return "conflict"
    # Same file. Lines aligning under one of the file's supported
    # deltas is stronger evidence still, but failing to align is not
    # proof of error -- a local edit inside the function moves its
    # lines without moving anything else.
    aligned = any({x + d for x in lines_a[f]} & lines_b[f] for f in shared for d in shifts.get(f, {0}))
    return "agree_line" if aligned else "agree_file"


@dataclass
class Scores:
    """The verdicts on a mapping's pairs, and their tallies."""
    # Verdict -> pairs, over all pairs, per supporting signal and per confidence band
    overall: Counter = field(default_factory=Counter)
    by_signal: defaultdict = field(default_factory=lambda: defaultdict(Counter))
    by_band: defaultdict = field(default_factory=lambda: defaultdict(Counter))
    # Shape agreement -> pairs. This second oracle is independent of the pins: pairs
    # matched purely by call-graph propagation never consulted the shape, so
    # disagreement there is a real error signal covering far more pairs.
    shapes: Counter = field(default_factory=Counter)
    # A record of each pair the pins decide
    verdicts: list = field(default_factory=list)

    def add(self, pair, verdict, shape):
        self.overall[verdict] += 1
        self.shapes[shape] += 1
        self.by_band[sm.confidence_band(pair["confidence"])][verdict] += 1
        for evidence in pair["evidence"]:
            self.by_signal[evidence.split(":", 1)[0]][verdict] += 1


def score(images, pins, pairs):
    """The Scores of the pairs, from (source, target) images and pins."""
    lines_a, lines_b = (pin_index(image, side) for image, side in zip(images, pins))
    shapes_a, shapes_b = (sm.shapes_for(image) for image in images)
    tus, shifts = tu_classes(*pins), tu_shifts(*pins)
    print(f"pins: {len(pins[0])} in {images[0].program} ({len(lines_a)} functions), "
          f"{len(pins[1])} in {images[1].program} ({len(lines_b)} functions)\n")
    scores = Scores()
    for pair in pairs:
        a, b = pair["a"], pair["b"]
        files_a, files_b = lines_a.get(a, {}), lines_b.get(b, {})
        verdict = pin_verdict(files_a, files_b, shifts)
        scores.add(pair, verdict, shape_agreement(shapes_a.get(a), shapes_b.get(b)))
        if verdict != "unpinned":
            scores.verdicts.append({
                "a": a, "b": b, "name": pair["name"], "verdict": verdict,
                "confidence": pair["confidence"], "evidence": pair["evidence"],
                "a_files": sorted(files_a), "b_files": sorted(files_b),
                "tu_class": tus.get(sorted(files_a)[0], "unknown"),
            })
    return scores


def print_overall(scores):
    overall, total = scores.overall, sum(scores.overall.values())
    scored = total - overall["unpinned"]
    print(f"{total} pairs: {scored} scoreable ({overall['unpinned']} unpinned)")
    if scored:
        for label, verdict, meaning in (("agree (line)", "agree_line", "same file, lines align"),
                                        ("agree (file)", "agree_file", "same file, lines moved"),
                                        ("CONFLICT    ", "conflict", "different source file")):
            print(f"  {label}  {overall[verdict]:5d}  ({100.0*overall[verdict]/scored:.1f}%)  {meaning}")
    print("\nindependent shape cross-check (all pairs, pins not involved):")
    for k in ("identical", "same_mnemonics", "similar_size", "size_mismatch", "unshaped"):
        if scores.shapes[k]:
            print(f"  {k:<16}: {scores.shapes[k]:5d}  ({100.0*scores.shapes[k]/total:.1f}%)")


def print_table(title, data, order):
    print(f"\n{title}")
    print(f"  {'':<15} {'line':>6} {'file':>6} {'CONFLICT':>9} {'err%':>7} {'unpinned':>9}")
    for key in order:
        c = data.get(key)
        if not c:
            continue
        n = c["agree_line"] + c["agree_file"] + c["conflict"]
        err = f"{100.0 * c['conflict'] / n:.1f}%" if n else "-"
        print(f"  {key:<15} {c['agree_line']:>6} {c['agree_file']:>6} "
              f"{c['conflict']:>9} {err:>7} {c['unpinned']:>9}")


def print_conflicts(verdicts, listed):
    # A conflict inside a diverged TU is far less alarming than one inside an
    # identical TU, where the two builds' sources agree and a mismatch is
    # unambiguously a matcher error.
    conflicts = [v for v in verdicts if v["verdict"] == "conflict"]
    if not conflicts:
        return
    print("\nconflicts by TU class of the source-side file:")
    for tu, n in Counter(v["tu_class"] for v in conflicts).most_common():
        print(f"  {tu:<15}: {n}")
    if not listed:
        return
    print(f"\nall {len(conflicts)} conflicts:")
    for v in sorted(conflicts, key=lambda v: -v["confidence"]):
        print(f"  {v['confidence']:.2f} {v['a']} -> {v['b']}  "
              f"{sm.strip_addr_suffix(v['name'])[:56]}")
        print(f"        A={','.join(v['a_files'])}  B={','.join(v['b_files'])}")
        print(f"        {', '.join(v['evidence'])[:110]}")


def main(argv=None):
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("mapping")
    ap.add_argument("pins_a")
    ap.add_argument("pins_b")
    ap.add_argument("--list-conflicts", action="store_true",
                    help="print every conflicting pair")
    ap.add_argument("--out", help="write the per-pair verdicts as JSON")
    args = ap.parse_args(argv)

    with open(args.mapping, encoding="utf-8") as fh:
        mapping = json.load(fh)
    scores = score((sm.Image(mapping["from"]), sm.Image(mapping["to"])),
                   (sm.load_pins(args.pins_a), sm.load_pins(args.pins_b)), mapping["pairs"])

    print_overall(scores)
    print_table("by supporting signal (a pair counts under each of its signals):", scores.by_signal,
                sorted(scores.by_signal, key=lambda k: -sum(scores.by_signal[k].values())))
    print_table("by confidence band:", scores.by_band, [band for band, _ in sm.CONFIDENCE_BANDS])
    print_conflicts(scores.verdicts, args.list_conflicts)

    if args.out:
        with open(args.out, "w", encoding="utf-8") as fh:
            json.dump({"mapping": args.mapping, "verdicts": scores.verdicts}, fh, indent=1)
        print(f"\nwrote {args.out}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
