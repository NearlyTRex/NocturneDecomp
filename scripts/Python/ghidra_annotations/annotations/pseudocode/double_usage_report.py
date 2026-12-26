# Report of the functions that return or take doubles, whose halves the decompiler tends to split

import os
import re
from ghidra_annotations.annotations.pseudocode.report_common import (
    function_name, heading, in_scope, write_report
)


# A double * is a pointer, passed in one register or stack slot like any other
RETURNS_DOUBLE = re.compile(r'\s*double\b(?!\s*\*)')
TAKES_DOUBLE = re.compile(r'\(.*\bdouble\b(?!\s*\*)')

# What the decompiler writes for one half of a double
SPLIT_MARKS = ('SUB84', 'CONCAT44', 'CONCAT48', '._0_4_', '._4_4_')


def _signature(func):
    return func.get('function', {}).get('signature', '')


def _double_params(func):
    """The names of the double parameters on a function's stack frame."""
    return [var.get('name', '?') for var in func.get('stack_frame', {}).get('variables', [])
            if var.get('is_param') and var.get('type') in ('double', 'long double')]


def _double_suspects(func):
    """How many of a function's suspects are a split double."""
    return sum(suspect.get('type') in ('sub84_truncation', 'decompiler_intrinsic')
               and any(mark in suspect.get('match', '') for mark in SPLIT_MARKS)
               for suspect in func.get('suspects', []))


def _section(title, functions, details=lambda func: []):
    """Functions, those with the most split doubles first, with their address, file and details."""
    lines = heading("%s (%d)" % (title, len(functions)))
    for func in sorted(functions, key=lambda f: (-_double_suspects(f), function_name(f))):
        suspects = _double_suspects(func)
        lines.append("  %s" % function_name(func))
        lines.append("    Address: %s  File: %s%s" % (
            func.get('function', {}).get('address', '?'), func.get('_virtual_file', ''),
            " [%d double-related suspects]" % suspects if suspects else ""))
        lines += details(func)
    if not functions:
        lines.append("  (none)")
    return [*lines, ""]


def generate_double_usage_report(functions, output_path):
    """Generate report on functions that return double or take double parameters.

    These functions use the Watcom EAX:EDX convention for 64-bit values,
    which can cause decompiler artifacts (SUB84/CONCAT44/._0_4_/._4_4_ splits).
    This report helps identify functions that may need _SPLIT_DOUBLE typing
    or custom storage fixes.

    Args:
        functions: List of function data dicts from load_function_data()
        output_path: Base directory for output files
    """
    functions = in_scope(functions)
    returns_double = [f for f in functions if RETURNS_DOUBLE.match(_signature(f))]
    # The signature also shows the ones the stack frame does not list
    takes_double = [f for f in functions if _double_params(f) or TAKES_DOUBLE.search(_signature(f))]

    lines = heading("DOUBLE USAGE ANALYSIS")
    lines += ["Functions that return double or take double parameters (excluding CRT/entry).",
              "These use the Watcom EAX:EDX convention for 64-bit values, which can cause",
              "decompiler artifacts (SUB84/CONCAT44/._0_4_/._4_4_ splits).",
              "",
              "SUMMARY", "-" * 50,
              "Functions returning double:         %d" % len(returns_double),
              "Functions with double parameter(s): %d" % len(takes_double),
              ""]
    lines += _section("FUNCTIONS RETURNING DOUBLE", returns_double)
    lines += _section("FUNCTIONS WITH DOUBLE PARAMETER(S)", takes_double,
                      lambda f: ["    Double params: %s" % (", ".join(_double_params(f)) or "(from signature)")])

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "double_usage_analysis.txt"), report_text, "double usage analysis",
                 " (%d return, %d param)" % (len(returns_double), len(takes_double)))
    return report_text
