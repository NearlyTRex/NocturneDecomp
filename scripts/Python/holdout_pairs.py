"""Hiding part of a function mapping's known pairs, to see how well a pass finds them again."""

import argparse
import json
import random

import sibling_match as sm
import map_sibling_functions as msf

FRACTIONS = (0.10, 0.20, 0.40)


def is_exact(pair):
    """Whether the pair's bodies match strictly, so it can stand as ground truth."""
    return any(e.startswith("shape_strict") for e in pair["evidence"])


def hide(doc, truth, frac, seed):
    """(held, mapping): `frac` of the pairs in `truth`, and the mapping without them."""
    held = set(random.Random(seed).sample(sorted(truth), int(len(truth) * frac)))
    mapping = msf.Mapping()
    for p in doc["pairs"]:
        if p["a"] not in held:
            mapping.add(p["a"], p["b"], p["confidence"], p["evidence"])
    return held, mapping


def load(description, argv=None):
    """(mapping document, source image, target image) from the command line."""
    ap = argparse.ArgumentParser(description=description, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("mapping", help="map_sibling_functions.py output")
    ap.add_argument("--from", dest="a_prog", default="nocedit.exe")
    ap.add_argument("--to", dest="b_prog", default="nocturne.exe")
    args = ap.parse_args(argv)
    with open(args.mapping, encoding="utf-8") as fh:
        doc = json.load(fh)
    print(f"exact (shape_strict) pairs available as ground truth: {sum(map(is_exact, doc['pairs']))}")
    return doc, sm.Image(args.a_prog), sm.Image(args.b_prog)
