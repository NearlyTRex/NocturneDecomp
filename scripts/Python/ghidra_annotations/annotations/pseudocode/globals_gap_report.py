# Report of the address space between consecutive globals that no known variable covers

import os
from dataclasses import dataclass
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.dat_globals import (
    build_global_address_map, collect_globals, dat_entries_within, named_extent
)
from ghidra_annotations.annotations.pseudocode.report_common import banner, fmt_num, write_report
from ghidra_annotations.annotations.pseudocode.suspects import get_struct_size_map


SIZE_BUCKETS = [
    (1, 4, "1-4 bytes (likely padding/alignment)"),
    (5, 16, "5-16 bytes (small vars)"),
    (17, 64, "17-64 bytes (structs/small arrays)"),
    (65, 256, "65-256 bytes (medium data)"),
    (257, 1024, "257-1024 bytes (large structs/arrays)"),
    (1025, 4096, "1-4 KB"),
    (4097, 65536, "4-64 KB"),
    (65537, float('inf'), "64+ KB"),
]


@dataclass(frozen=True)
class Gap:
    """The space from the end of one global to the start of the next, both address map entries."""
    before: tuple
    after: tuple

    @property
    def start(self):
        """Where the first global ends; one whose size nobody knows has a byte at least."""
        addr, _, _, size, _ = self.before
        return addr + max(size, 1)

    @property
    def size(self):
        """Zero when they overlap: the next global starts inside this one."""
        return max(self.after[0] - self.start, 0)

    @property
    def overlap(self):
        return max(self.start - self.after[0], 0)

    @property
    def exact(self):
        """Whether the first global's size is known, not an estimate.

        undefinedN is Ghidra's type for a label with no data defined (string
        interiors, unanalysed data): its size is a guess too."""
        _, _, gtype, size, is_exact = self.before
        return is_exact and size > 0 and not gtype.startswith('undefined')

    def before_text(self):
        addr, name, gtype, size, _ = self.before
        return "%-40s %-20s at 0x%08x  size=%s" % (name[:40], gtype[:20], addr, fmt_num(size) if size > 0 else '?')

    def after_text(self):
        addr, name, gtype, _, _ = self.after
        return "%-40s %-20s at 0x%08x" % (name[:40], gtype[:20], addr)


def _distribution_lines(gaps):
    lines = banner("GAP SIZE DISTRIBUTION", "-", 80)
    for low, high, label in SIZE_BUCKETS:
        count = sum(low <= g.size <= high for g in gaps)
        if count:
            lines.append("  %-45s %d" % (label, count))
    return [*lines, ""]


def _largest_lines(gaps):
    lines = banner("LARGEST GAPS (top 50)", "-", 80)
    for g in gaps[:50]:
        lines += ["  %10s bytes%s  at 0x%08x" % (fmt_num(g.size), "" if g.exact else " ~", g.start),
                  "    after: %s" % g.before_text(),
                  "    before: %s" % g.after_text()]
    return [*lines, ""]


def _exact_lines(gaps):
    """The gaps after a global of known size, the most reliable ones."""
    if not gaps:
        return []
    return [*banner("ALL EXACT GAPS (%d) - size bounds are known precisely" % len(gaps), "-", 80),
            *("  %10s bytes  at 0x%08x  between %-30s and %s" % (
                fmt_num(g.size), g.start, g.before[1][:30], g.after[1][:30]) for g in gaps),
            ""]


def _overlap_lines(overlaps):
    if not overlaps:
        return []
    lines = banner("OVERLAPS (%d) - next global starts inside previous" % len(overlaps), "-", 80)
    for g in overlaps:
        lines += ["  %d bytes overlap" % g.overlap, "    %s" % g.before_text(), "    %s" % g.after_text()]
    return [*lines, ""]


def generate_globals_gap_report(pseudocode_src_dir, reports_dir):
    """Generate a report documenting gaps between consecutive global variables.

    Gaps are regions of the address space between the end of one global and the
    start of the next that are not covered by any known variable.  These may
    indicate unnamed data, padding, or Ghidra analysis misses.
    """
    struct_sizes = get_struct_size_map(pseudocode_src_dir)
    all_globals = collect_globals(pseudocode_src_dir)

    # The top-level named globals
    named = build_global_address_map(all_globals, struct_sizes)
    if len(named) < 2:
        log_info("Not enough globals to compute gaps")
        return

    # Also include DAT_ globals so they can fill gaps; one outside the
    # program image is no global at all and would open a gap to it
    dats = dat_entries_within(all_globals, struct_sizes, named_extent(named))

    # One global per address, a named one over a DAT_
    by_addr = {}
    for entry in sorted(named) + sorted(dats):
        by_addr.setdefault(entry[0], entry)
    entries = [entry for _, entry in sorted(by_addr.items())]

    every_pair = [Gap(before, after) for before, after in zip(entries, entries[1:])]
    gaps = sorted((g for g in every_pair if g.size > 0), key=lambda g: -g.size)
    exact = [g for g in gaps if g.exact]
    # Only a known size can overlap the next global: an estimate (a string's
    # 256, an unknown struct's 0) says nothing about where it really ends
    overlaps = [g for g in every_pair if g.exact and g.overlap]
    total_bytes = fmt_num(sum(g.size for g in gaps))

    lines = [*banner("GLOBALS GAP ANALYSIS REPORT", width=80), "",
             "Total globals analyzed:      %d" % len(entries),
             "  Named globals:             %d" % len(named),
             "  DAT_ globals:              %d" % len(dats),
             "Gaps found:                  %d" % len(gaps),
             "  With exact size bounds:    %d" % len(exact),
             "  With estimated bounds:     %d" % (len(gaps) - len(exact)),
             "Total gap bytes:             %s" % total_bytes,
             "  Exact gap bytes:           %s" % fmt_num(sum(g.size for g in exact)),
             "Overlaps (known sizes):      %d" % len(overlaps),
             ""]
    lines += _distribution_lines(gaps) + _largest_lines(gaps) + _exact_lines(exact) + _overlap_lines(overlaps)

    write_report(os.path.join(reports_dir, "globals_gap_analysis.txt"), '\n'.join(lines) + '\n', "globals gap report",
                 " (%d gaps, %s bytes total)" % (len(gaps), total_bytes))
