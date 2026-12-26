# DAT_ global analysis report
# Identifies unnamed DAT_ globals and infers likely types from assembly/pseudocode usage

import os
import re
from collections import Counter
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.dat_globals import (
    best_hint, collect_globals, dat_instructions, find_nearby_named_globals, infer_type_from_asm,
    infer_type_from_pseudocode, sort_dat_globals, source_files
)
from ghidra_annotations.annotations.pseudocode.dat_struct_report import generate_struct_detection_report
from ghidra_annotations.annotations.pseudocode.globals_gap_report import generate_globals_gap_report
from ghidra_annotations.annotations.pseudocode.report_common import banner, write_report


def _type_hints(pseudocode_src_dir, dat_globals):
    """name -> [(type, confidence)] of each DAT_ global: what the instructions say, then the pseudocode."""
    hints = {name: [] for name in dat_globals}
    for name, mnemonic, operands in dat_instructions(pseudocode_src_dir):
        if name in hints:
            hint = infer_type_from_asm(mnemonic, operands, name)
            if hint[0]:
                hints[name].append(hint)

    uses = {name: [] for name in dat_globals}
    for _, lines in source_files(pseudocode_src_dir, '*.cpp', '*.c'):
        for line in lines:
            for name in re.findall(r'(DAT_[0-9a-fA-F]+)', line):
                if name in uses:
                    uses[name].append(line.strip())
    for name, lines in uses.items():
        hints[name] += infer_type_from_pseudocode(lines, name)
    return hints


def _hinted_lines(title, label, entries, show_nearby):
    """The DAT_ globals whose best hint has one confidence, (name, info, type) of each."""
    lines = banner("%s CONFIDENCE INFERENCES (%d)" % (title, len(entries)), "-", 80)
    for name, info, hint in entries:
        lines.append("  %-30s  addr=%-10s  current=%-14s  %s=%-14s  refs=%d" % (
            name, info['addr'], info['type'], label, hint, len(info['funcs'])))
        if show_nearby and info['nearby']:
            lines.append("    nearby: %s (%s) at offset %+d" % info['nearby'][0])
    return [*lines, ""]


def _unhinted_lines(entries):
    lines = banner("NO TYPE HINTS (%d)" % len(entries), "-", 80)
    for name, info in entries:
        nearby = "  nearby: %s at %+d" % info['nearby'][0][::2] if info['nearby'] else ""
        lines.append("  %-30s  addr=%-10s  type=%-14s  refs=%d%s" % (
            name, info['addr'], info['type'], len(info['funcs']), nearby))
    return [*lines, ""]


def _most_referenced_lines(dat_globals, hints):
    """The 50 that most functions use, the most likely to be worth naming."""
    lines = banner("MOST REFERENCED DAT_ GLOBALS (top 50)", "-", 80)
    for name, info in sorted(dat_globals.items(), key=lambda x: -len(x[1]['funcs']))[:50]:
        likely = "  likely=%s" % best_hint(hints[name])[0] if hints[name] else ""
        nearby = "  nearby: %s(%+d)" % info['nearby'][0][::2] if info['nearby'] else ""
        lines.append("  %-30s  addr=%-10s  refs=%-4d  type=%-14s%s%s" % (
            name, info['addr'], len(info['funcs']), info['type'], likely, nearby))
    return [*lines, ""]


def _immediate_lines(dats, all_globals):
    if not dats.immediates:
        return []
    return [*banner("IMMEDIATE CONSTANTS - NOT REAL GLOBALS (%d)" % len(dats.immediates), "-", 80),
            "These DAT_ globals are never dereferenced as memory addresses.",
            "They appear only as inline constant values.",
            "",
            *("  %-30s  value=%-14s  refs=%d" % (name, "0x%X" % int(all_globals[name]['addr'], 16), result['immediate_count'])
              for name, result in dats.immediates_most_used_first()),
            ""]


def generate_dat_report(pseudocode_src_dir, reports_dir):
    """Generate a report of unnamed DAT_ globals with type inference.

    Scans all function JSON and ASM files to collect DAT_ references,
    then infers likely types from usage patterns.
    """
    all_globals = collect_globals(pseudocode_src_dir)
    dats = sort_dat_globals(pseudocode_src_dir, all_globals)
    hints = _type_hints(pseudocode_src_dir, dats.real)
    for info in dats.real.values():
        info['nearby'] = find_nearby_named_globals(int(info['addr'], 16), all_globals)

    by_confidence = {'high': [], 'medium': [], 'low': []}
    unhinted = []
    for name, info in sorted(dats.real.items(), key=lambda x: x[1]['addr']):
        if hints[name]:
            hint, confidence = best_hint(hints[name])
            by_confidence[confidence].append((name, info, hint))
        else:
            unhinted.append((name, info))

    lines = [*banner("DAT_ GLOBALS ANALYSIS REPORT", width=80), "", *dats.count_lines(), "", "Current type breakdown:"]
    lines += ["  %-30s %d" % row for row in Counter(info['type'] for info in dats.real.values()).most_common()]
    lines += ["", "DAT_ globals with type hints: %d / %d" % (len(dats.real) - len(unhinted), len(dats.real)), ""]
    lines += _hinted_lines('HIGH', 'likely', by_confidence['high'], show_nearby=True)
    lines += _hinted_lines('MEDIUM', 'likely', by_confidence['medium'], show_nearby=True)
    lines += _hinted_lines('LOW', 'maybe', by_confidence['low'], show_nearby=False)
    lines += _unhinted_lines(unhinted)
    lines += _most_referenced_lines(dats.real, hints)
    lines += _immediate_lines(dats, all_globals)
    lines += dats.outside_lines()
    lines += dats.inside_lines("These DAT_ globals fall within the address range of a named",
                               "string, array, or struct and are not standalone globals.", "")

    write_report(os.path.join(reports_dir, "dat_globals_analysis.txt"), '\n'.join(lines) + '\n', "DAT_ globals report")
    return len(dats.real)


def generate_dat_reports(pseudocode_src_dir, reports_dir):
    """Generate the three reports on the data nobody has named: its likely types, its structs and the gaps around it."""
    log_info("Generating DAT_ globals reports...")
    generate_dat_report(pseudocode_src_dir, reports_dir)
    generate_struct_detection_report(pseudocode_src_dir, reports_dir)
    generate_globals_gap_report(pseudocode_src_dir, reports_dir)
