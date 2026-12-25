"""What the scripts that pair functions through a program's registries share."""

import json


def load_pairs(mapping_path):
    """(a -> b, b -> a) of a map_sibling_functions.py mapping, both empty without one."""
    if not mapping_path:
        return {}, {}
    with open(mapping_path, encoding="utf-8") as fh:
        pairs = json.load(fh)["pairs"]
    a2b = {p["a"].lower(): p["b"].lower() for p in pairs}
    return a2b, {b: a for a, b in a2b.items()}


def write_pairs(path, a_prog, b_prog, pairs):
    """Write the new pairs as a mapping that can seed map_sibling_functions.py."""
    with open(path, "w", encoding="utf-8") as fh:
        json.dump({"from": a_prog, "to": b_prog, "pairs": pairs}, fh, indent=1)
    print(f"\nwrote {path} ({len(pairs)} pairs)")


def exit_code(conflicts, fail_on_conflict):
    """2 for conflicts with the mapping when they are to fail the run, else 0."""
    if conflicts and fail_on_conflict:
        print("\nFAILING: registry/mapping conflict (--fail-on-conflict)")
        return 2
    return 0
