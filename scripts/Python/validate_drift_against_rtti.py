#!/usr/bin/env python3
"""Check each measured offset drift against the size the binary records for itself.

derive_struct_drift.py infers a shift from matched code; WatcomTypeInfo states the
class's size outright. They are independent, so agreement is real corroboration
and disagreement localises the problem:

  CONFIRMED    the drift's total shift equals the exact size delta. The layout
               correction can be applied with confidence.
  CONTRADICTED they disagree. The size is ground truth, so the drift is
               contaminated -- typically the class's methods spent more
               instructions addressing some other object than `this`.
  UNMEASURED   RTTI says the size changed but no matched method observed it.
  NO-RTTI      drift measured a shift for a class with no type info to check.

Usage:
    validate_drift_against_rtti.py drift.json
    validate_drift_against_rtti.py drift.json --only-roots
"""

import argparse
import json
import sys
from collections import Counter


from compare_sibling_struct_sizes import measured_model
from emit_struct_drift_spec import backbone


def measured_shifts(drift, layouts):
    """{class: its total shift in the drift}.

    Take the shift the same way the spec emitter does: clip to the class's own
    size and keep only the monotonic backbone. A raw min() over segments picks
    up whatever global the method also touched -- that is where CDemonActor's
    "-1000" came from, observed at offsets past 1.3M.
    """
    measured = {}
    for cls, info in drift.get("drift", {}).items():
        size = layouts.get(cls, {}).get("len")     # annotation schema keys it "len"
        kept, _ = backbone(info.get("segments", []), 3, size)
        if kept:
            measured[cls] = kept[-1]["delta"]
    return measured


def verdict_of(expected, got):
    """How a class's measured shift compares with the RTTI's size delta; None for neither.

    The drift's total shift is negative (offsets move down); the size delta is
    positive (nocedit is bigger). Compare magnitudes.
    """
    if expected is None:
        return "NO-RTTI"
    if got is None:
        return "UNMEASURED" if expected else None
    return "CONFIRMED" if -got == expected else "CONTRADICTED"


def _signed(value):
    return "-" if value is None else "%+d" % value


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("drift")
    parser.add_argument("--from-program", default="nocedit.exe")
    parser.add_argument("--to-program", default="nocturne.exe")
    parser.add_argument("--only-roots", action="store_true",
                        help="only classes whose own fields changed")
    args = parser.parse_args(argv)

    with open(args.drift, encoding="utf-8") as handle:
        drift = json.load(handle)

    model = measured_model(args.from_program, args.to_program)
    measured = measured_shifts(drift, model.layouts)

    rows = []
    for cls in sorted({*model.truth, *measured}):
        expected, got, own = model.truth.get(cls), measured.get(cls), model.residual.get(cls)
        verdict = verdict_of(expected, got)
        if verdict and (own or not args.only_roots):
            rows.append((verdict, cls, expected, got, own))

    order = {"CONTRADICTED": 0, "UNMEASURED": 1, "CONFIRMED": 2, "NO-RTTI": 3}
    rows.sort(key=lambda r: (order[r[0]], -abs(r[2] or 0)))

    counts = Counter(row[0] for row in rows)
    print("  ".join("%s=%d" % (k, v) for k, v in sorted(counts.items())))
    print()
    print("  %-13s %-24s %10s %10s %8s" % ("verdict", "class", "rtti", "drift", "own"))
    for verdict, cls, expected, got, own in rows:
        print("  %-13s %-24s %10s %10s %8s"
              % (verdict, cls, _signed(expected), _signed(None if got is None else -got), _signed(own) if own else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
