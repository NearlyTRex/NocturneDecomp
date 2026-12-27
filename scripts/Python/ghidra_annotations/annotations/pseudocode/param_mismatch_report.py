# Report of the functions whose callers pass another number of parameters than they declare

import os
from collections import Counter
from dataclasses import dataclass
from ghidra_annotations.annotations.pseudocode.report_common import (
    function_name, heading, percent, write_report
)


# How many mismatches of medium and of low confidence are listed
MEDIUM_LISTED = 50
LOW_LISTED = 10


@dataclass(frozen=True)
class Mismatch:
    """A function whose call sites do not pass what it declares."""
    func: dict
    declared: int
    estimated: int
    # 'high', 'medium', 'low' or whatever else the estimate says
    confidence: str
    call_site_count: int
    declared_bytes: int
    estimated_bytes: int

    @property
    def name(self):
        return function_name(self.func)

    @property
    def diff(self):
        return self.estimated - self.declared


def _signed(diff):
    return "+%d" % diff if diff > 0 else str(diff)


def _estimated_bytes(estimates):
    """The stack bytes most call sites pass, or a slot per parameter if none records any."""
    recorded = [site['stack_bytes'] for site in estimates.get('call_sites', []) if site.get('stack_bytes')]
    if recorded:
        return Counter(recorded).most_common(1)[0][0]
    return estimates.get('estimated_params', 0) * 4


def _mismatch(func):
    """The Mismatch of a function that has callers, or None if they agree with it.

    The same bytes agree whatever the counts: a double or a struct takes several slots."""
    estimates = func['param_estimates']
    declared, estimated = estimates.get('declared_params', 0), estimates.get('estimated_params', 0)
    if declared == estimated:
        return None
    declared_bytes = estimates.get('declared_stack_bytes', declared * 4)
    estimated_bytes = _estimated_bytes(estimates)
    if estimated_bytes == declared_bytes and estimated_bytes > 0:
        return None
    return Mismatch(func, declared, estimated, estimates.get('confidence', 'unknown'),
                    estimates.get('call_site_count', 0), declared_bytes, estimated_bytes)


def _call_site_line(site):
    registers = site.get('reg_params', [])
    return "      %s at %s: %d reg [%s], %d stack (%d bytes, via %s)" % (
        site.get('caller', '?')[:30], site.get('call_addr', '?'), len(registers), ', '.join(registers),
        site.get('stack_params', 0), site.get('stack_bytes', 0), site.get('method', 'push_count'))


def _high_confidence_lines(mismatches):
    """Each mismatch in full, with up to three of its call sites."""
    lines = heading("HIGH CONFIDENCE MISMATCHES - Likely signature issues") if mismatches else []
    for m in mismatches:
        lines += ["  %s" % m.name,
                  "    Declared: %d params (%d bytes), Estimated: %d stack slots (%d bytes) [%s]" % (
                      m.declared, m.declared_bytes, m.estimated, m.estimated_bytes, _signed(m.diff)),
                  "    Call sites: %d, Confidence: %s" % (m.call_site_count, m.confidence),
                  "    File: %s" % m.func.get('_virtual_file', 'unknown'),
                  "    Signature: %s" % m.func.get('function', {}).get('signature', 'unknown')]
        sites = m.func['param_estimates'].get('call_sites', [])
        if sites:
            lines += ["    Sample call sites:", *map(_call_site_line, sites[:3])]
        lines.append("")
    return lines


def _medium_confidence_lines(mismatches):
    if not mismatches:
        return []
    lines = heading("MEDIUM CONFIDENCE MISMATCHES")
    lines += ["  %-50s declared:%d est:%d (%s) [%d calls]" % (
        m.name[:50], m.declared, m.estimated, _signed(m.diff), m.call_site_count) for m in mismatches[:MEDIUM_LISTED]]
    if len(mismatches) > MEDIUM_LISTED:
        lines += ["", "  ... and %d more" % (len(mismatches) - MEDIUM_LISTED)]
    return [*lines, ""]


def _low_confidence_lines(mismatches):
    if not mismatches:
        return []
    return [*heading("LOW CONFIDENCE MISMATCHES (limited data)"),
            "  %d functions with low-confidence mismatches" % len(mismatches),
            "  Sample:",
            *("    %-45s declared:%d est:%d (%s)" % (m.name[:45], m.declared, m.estimated, _signed(m.diff))
              for m in mismatches[:LOW_LISTED]),
            ""]


def _direction_lines(mismatches):
    """Which way the declarations are off, and by how much."""
    lines = heading("MISMATCH DIRECTION ANALYSIS")
    lines += ["Functions where declaration has MORE params than estimated: %d" % sum(m.diff < 0 for m in mismatches),
              "  (May indicate: extra params not being passed, or params in globals)",
              "",
              "Functions where declaration has FEWER params than estimated: %d" % sum(m.diff > 0 for m in mismatches),
              "  (May indicate: missing params in signature, or calling convention issue)",
              "",
              "Distribution of differences (estimated - declared):"]
    lines += ["  %s params: %d functions" % (_signed(diff), count)
              for diff, count in sorted(Counter(m.diff for m in mismatches).items())]
    return lines


def generate_param_mismatch_report(functions, output_path):
    """Generate report on functions with mismatched parameter counts.

    Compares declared parameter count with estimated count from call site analysis.
    """
    estimated = [f for f in functions if f.get('param_estimates')]
    called = [f for f in estimated if f['param_estimates'].get('call_site_count', 0)]
    mismatches = [m for m in map(_mismatch, called) if m]
    high = [m for m in mismatches if m.confidence == 'high']
    medium = [m for m in mismatches if m.confidence == 'medium']
    low = [m for m in mismatches if m.confidence not in ('high', 'medium')]
    for group in (high, medium):
        group.sort(key=lambda m: (-abs(m.diff), m.name))

    lines = heading("PARAMETER COUNT MISMATCH ANALYSIS")
    lines += ["This report identifies functions where the declared parameter count differs",
              "from the estimated count based on call site analysis.",
              "",
              "Mismatches may indicate:",
              "  - Incorrect function signature in Ghidra",
              "  - Calling convention misidentification",
              "  - Variadic functions",
              "  - Functions called with wrong number of arguments (bugs)",
              "",
              "SUMMARY", "-" * 50,
              "Functions with parameter estimates: %d" % len(estimated),
              "Functions with no callers: %d" % (len(estimated) - len(called)),
              "Parameter mismatches detected: %d" % len(mismatches)]
    if estimated:
        lines.append("Signature accuracy rate: %.1f%%" % percent(len(called) - len(mismatches), len(called)))
    lines += ["",
              "Mismatches by confidence:",
              "  High confidence:   %d (multiple call sites agree)" % len(high),
              "  Medium confidence: %d (some agreement)" % len(medium),
              "  Low confidence:    %d (limited data)" % len(low),
              ""]
    lines += _high_confidence_lines(high) + _medium_confidence_lines(medium) + _low_confidence_lines(low)
    lines += _direction_lines(mismatches)

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "param_mismatch_analysis.txt"), report_text, "parameter mismatch analysis")
    return report_text
