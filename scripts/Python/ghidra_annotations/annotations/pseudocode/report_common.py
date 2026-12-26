# What the reports on the exported pseudocode share

import os
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.suspects import has_only_safe_suspects


def write_report(path, text, what, detail='', newline=None):
    """Write a report and log it; a failed write is logged, not raised."""
    with open(path, 'w', newline=newline, encoding='utf-8') as f:
        f.write(text)
    log_info("Wrote %s: %s%s" % (what, path, detail))


def pseudocode_base(path):
    """The nearest directory named 'pseudocode' at or above `path`, or None."""
    while path and os.path.basename(path) != 'pseudocode':
        parent = os.path.dirname(path)
        if parent == path:
            return None
        path = parent
    return path or None


def fmt_num(n):
    """Format a number with comma separators (e.g., 1234 -> '1,234')."""
    return '{:,}'.format(n)


def is_crt_or_entry(vfile):
    """Check if a virtual file is a CRT or entry function (excluded from reports)."""
    return vfile.startswith('crt/') or vfile == 'entry'


def in_scope(functions):
    """The function records that are not CRT or entry functions, which nobody reverses."""
    return [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]


def files_in_scope(files):
    """analyze_by_virtual_file's result without the CRT and entry files."""
    return {k: v for k, v in files.items() if not is_crt_or_entry(k)}


def function_name(func):
    """The name in a function record."""
    return func.get('function', {}).get('name', 'unknown')


def suspect_count(func):
    """How many suspects a function record counts."""
    return func.get('complexity', {}).get('suspect_count', 0)


def pseudocode_lines(func):
    """How many lines of pseudocode a function record counts."""
    return func.get('complexity', {}).get('pseudocode_lines', 0)


def is_effectively_clean(func):
    """Check if a function is clean for reporting purposes.

    A function is effectively clean if it has zero suspects, or if all its
    suspects are safe decompiler intrinsics (e.g. ADJ, ROUND) or benign Ghidra
    warnings (an inlined callee, a removed unreachable block).
    """
    return suspect_count(func) == 0 or has_only_safe_suspects(func.get('suspects', []))


def percent(part, whole):
    """part as a percentage of whole, 0 of nothing."""
    return part * 100.0 / whole if whole else 0


def average(values):
    """The mean of a list, 0 of an empty one."""
    return sum(values) / len(values) if values else 0


def banner(title, rule="=", width=100):
    """A title between two rules."""
    return [rule * width, title, rule * width]


def heading(title, rule="="):
    """A title between two rules, and a blank line."""
    return [*banner(title, rule), ""]
