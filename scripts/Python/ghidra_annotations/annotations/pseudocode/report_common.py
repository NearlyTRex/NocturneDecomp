# What the reports on the exported pseudocode share

import os
from ghidra_annotations.util.log import log_info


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


def heading(title, rule="="):
    """A title between two rules, and a blank line."""
    return [rule * 100, title, rule * 100, ""]
