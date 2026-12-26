# Report of the stack manipulation patterns that throw the decompiler off

import os
from collections import Counter
from ghidra_annotations.annotations.pseudocode.report_common import (
    average, banner, function_name, heading, suspect_count, write_report
)


# How many of the medium severity functions are listed
MEDIUM_LISTED = 50


def _patterns(func):
    return (func.get('stack_patterns') or {}).get('patterns') or []


def _with_severity(functions, severity):
    return [f for f in functions if f['stack_patterns'].get('severity') == severity]


def _pattern_lines(func):
    return ["    - [%s] at %s: %s" % (p.get('pattern_id'), p.get('address', '?'), p.get('instruction', ''))
            for p in _patterns(func)]


def _high_severity_lines(functions):
    if not functions:
        return []
    lines = banner("HIGH SEVERITY - Severe decompilation impact")
    for func in functions:
        lines += ["", "  %s" % function_name(func),
                  "    Address: %s" % func.get('function', {}).get('address', '?'),
                  "    Suspect count: %d" % suspect_count(func),
                  "    Note: %s" % func['stack_patterns'].get('note', ''),
                  *_pattern_lines(func)]
    return [*lines, ""]


def _medium_severity_lines(functions):
    if not functions:
        return []
    lines = banner("MEDIUM SEVERITY - May cause decompiler artifacts")
    for func in functions[:MEDIUM_LISTED]:
        lines += ["", "  %s" % function_name(func),
                  "    File: %s, Suspects: %d" % (func.get('_virtual_file', ''), suspect_count(func)),
                  *_pattern_lines(func)]
    if len(functions) > MEDIUM_LISTED:
        lines += ["", "  ... and %d more functions" % (len(functions) - MEDIUM_LISTED)]
    return [*lines, ""]


def generate_stack_pattern_report(functions, output_path):
    """Generate report on functions with stack manipulation patterns."""
    lines = heading("STACK PATTERN ANALYSIS")
    lines += ["Functions with stack manipulation patterns that affect decompilation quality.",
              "These patterns cause Ghidra to hallucinate parameters or misidentify locals.",
              ""]

    patterned = [f for f in functions if _patterns(f)]
    if not patterned:
        lines.append("No functions with stack manipulation patterns detected.")
    else:
        counts = Counter(p.get('pattern_id', 'unknown') for f in patterned for p in _patterns(f))
        lines += ["SUMMARY", "-" * 50,
                  "Functions with stack patterns: %d / %d" % (len(patterned), len(functions)),
                  "", "Pattern type counts:",
                  *("  %-30s %5d" % row for row in counts.most_common()), ""]
        lines += _high_severity_lines(_with_severity(patterned, 'high'))
        lines += _medium_severity_lines(_with_severity(patterned, 'medium'))

        lines += heading("CORRELATION: Stack patterns vs suspect counts")
        lines += ["Functions with stack patterns tend to have more suspects:", "",
                  "  With stack patterns:    avg %.1f suspects/function" % average([suspect_count(f) for f in patterned]),
                  "  Without stack patterns: avg %.1f suspects/function" % average(
                      [suspect_count(f) for f in functions if not _patterns(f)])]

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "stack_pattern_analysis.txt"), report_text, "stack pattern analysis")
    return report_text
