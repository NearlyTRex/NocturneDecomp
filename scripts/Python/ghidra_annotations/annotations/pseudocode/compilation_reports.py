# Reports of the functions that do not compile, by error category and by function

import os
from collections import defaultdict
from ghidra_annotations.annotations.pseudocode.report_common import (
    average, banner, function_name, heading, percent, suspect_count, write_report
)


def _compiles(func):
    return bool(func['compilation_status'].get('success'))


def _errors(func):
    """The errors of a function that failed to compile, none of one that did not."""
    return [] if _compiles(func) else func['compilation_status'].get('errors', [])


def _compilation_totals(funcs_with_status):
    """The summary heading a compilation report."""
    total = len(funcs_with_status)
    successful = sum(map(_compiles, funcs_with_status))
    return ["SUMMARY", "-" * 50,
            "Total functions compiled: %d" % total,
            "Successful: %d (%.1f%%)" % (successful, percent(successful, total)),
            "Failed: %d" % (total - successful), ""]


def _errors_by_category(funcs_with_status):
    """{category: [{func, message, line}]} over the functions that failed."""
    error_categories = defaultdict(list)
    for func in funcs_with_status:
        for error in _errors(func):
            error_categories[error.get('category', 'other')].append({
                'func': function_name(func),
                'message': error.get('message', ''),
                'line': error.get('line', 0),
            })
    return error_categories


def _category_table(error_categories):
    """How many errors each category has, the most first."""
    counts = [(category, len(errors)) for category, errors in error_categories.items()]
    return ["ERROR CATEGORIES", "-" * 50,
            *("  %-30s %5d" % row for row in sorted(counts, key=lambda row: -row[1])), ""]


def _first_error_per_function(errors):
    """Each function's first error, those with the same message together."""
    first = {}
    for error in errors:
        first.setdefault(error['func'], error)
    return sorted(first.values(), key=lambda e: (e['message'], e['func']))


def _category_sections(funcs_with_status, limit=None):
    """The table of error categories, then each one's functions with their first error.

    With a limit, so many functions of each, their messages cut short."""
    error_categories = _errors_by_category(funcs_with_status)
    if not error_categories:
        return []
    lines = _category_table(error_categories)
    for category, errors in sorted(error_categories.items(), key=lambda item: -len(item[1])):
        lines += heading("CATEGORY: %s (%d errors)" % (category, len(errors)))
        unique_errors = _first_error_per_function(errors)
        for error in unique_errors[:limit]:
            lines.append("  %s" % error['func'])
            if error['message']:
                message = error['message'] if limit is None else error['message'][:80] + "..."
                lines.append("    Line %d: %s" % (error['line'], message))
        if limit is not None and len(unique_errors) > limit:
            lines += ["", "  ... and %d more errors" % (len(unique_errors) - limit)]
        lines.append("")
    return lines


def _compilation_heading(title, functions):
    """(first lines of a compilation report, the functions that have a compilation status)."""
    lines = heading(title)
    funcs_with_status = [f for f in functions if f.get('compilation_status')]
    if funcs_with_status:
        return lines + _compilation_totals(funcs_with_status), funcs_with_status
    return lines + ["No compilation status data available.",
                    "Run export with compilation verification enabled to generate this data."], []


def _compilation_against_suspects(funcs_with_status):
    """Whether functions that fail to compile are the ones with suspect patterns."""
    lines = heading("COMPILATION VS SUSPECT PATTERNS")
    successful = [suspect_count(f) for f in funcs_with_status if _compiles(f)]
    failed = [suspect_count(f) for f in funcs_with_status if not _compiles(f)]
    if successful:
        lines.append("Average suspects in successfully compiled functions: %.2f" % average(successful))
    if failed:
        lines.append("Average suspects in failed compilations: %.2f" % average(failed))
    return [*lines, "",
            "Functions that compile but have suspect patterns: %d" % sum(count > 0 for count in successful),
            "(These may have runtime issues even though syntax is valid)"]


def generate_compilation_summary_report(functions, output_path):
    """Generate report on function compilation status.

    Args:
        functions: List of function data dicts (with compilation_status)
        output_path: Directory to write report
    """
    lines, funcs_with_status = _compilation_heading("FUNCTION COMPILATION SUMMARY", functions)

    lines += _category_sections(funcs_with_status, 30)

    # Correlation with suspect patterns
    if funcs_with_status:
        lines += _compilation_against_suspects(funcs_with_status)

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "compilation_summary.txt"), report_text,
                  "compilation summary report")

    return report_text


def generate_compilation_detailed_report(functions, output_path):
    """Generate detailed report with all compilation errors, untruncated.

    Args:
        functions: List of function data dicts (with compilation_status)
        output_path: Directory to write report
    """
    lines, funcs_with_status = _compilation_heading("FUNCTION COMPILATION DETAILED ERRORS", functions)

    lines += _category_sections(funcs_with_status)

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "compilation_detailed.txt"), report_text,
                  "compilation detailed report")

    return report_text


def generate_compilation_by_function_report(functions, output_path):
    """Generate compilation report grouped by function, showing all errors per function.

    Args:
        functions: List of function data dicts (with compilation_status)
        output_path: Directory to write report
    """
    lines, funcs_with_status = _compilation_heading("FUNCTION COMPILATION ERRORS (GROUPED BY FUNCTION)", functions)
    for func in sorted(filter(_errors, funcs_with_status), key=function_name):
        errors = _errors(func)
        lines += banner("%s (%d error%s)" % (function_name(func), len(errors), 's' if len(errors) != 1 else ''))
        lines += ["  Line %d [%s]: %s" % (error.get('line', 0), error.get('category', 'other'), error.get('message', ''))
                  for error in sorted(errors, key=lambda e: e.get('line', 0))]
        lines.append("")

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "compilation_by_function.txt"), report_text,
                  "compilation by-function report")
    return report_text
