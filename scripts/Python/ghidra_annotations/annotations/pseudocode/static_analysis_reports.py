# Reports of what the static analysis tools (Clang Static Analyzer, Cppcheck, Clang-Tidy) found

import os
from collections import Counter, defaultdict
from ghidra_annotations.annotations.pseudocode.report_common import (
    function_name, heading, write_report
)


_TOOL_DISPLAY_NAMES = {
    'clang_analyzer': 'Clang Static Analyzer',
    'cppcheck': 'Cppcheck',
    'clang_tidy': 'Clang-Tidy',
}

# All possible tool keys in static_analysis JSON (base_mode combinations)
_TOOL_BASES = ['clang_analyzer', 'cppcheck', 'clang_tidy']
_TOOL_MODES = ['quick', 'deep']


def _get_all_tool_keys(sa_dict):
    """Get all tool keys present in a static_analysis dict.

    Handles both old-style bare keys (clang_analyzer) and new mode-suffixed
    keys (clang_analyzer_quick, cppcheck_deep).
    """
    return [key for key in sa_dict if key not in ('analyzed_file', 'file_variant')]


def _get_tool_base(tool_key):
    """Get the base tool name from a possibly mode-suffixed key.

    e.g. 'clang_analyzer_quick' -> 'clang_analyzer'
         'cppcheck' -> 'cppcheck'
    """
    for base in _TOOL_BASES:
        if tool_key == base or tool_key.startswith(base + '_'):
            return base
    return tool_key


def _get_tool_display_name(tool_key):
    """Get display name for a tool key, including mode suffix if present."""
    base = _get_tool_base(tool_key)
    display = _TOOL_DISPLAY_NAMES.get(base, base)
    for mode in _TOOL_MODES:
        if tool_key.endswith('_' + mode):
            display += ' (%s)' % mode
            break
    return display


def _get_tool_check_id(tool_name, diag):
    """Extract the check/category identifier from a diagnostic entry."""
    base = _get_tool_base(tool_name)
    if base == 'clang_analyzer':
        return diag.get('checker', 'unknown')
    if base == 'cppcheck':
        return diag.get('check_id', 'unknown')
    if base == 'clang_tidy':
        return diag.get('check_name', 'unknown')
    return 'unknown'


def _virtual_file(func):
    return func.get('_virtual_file', 'unknown')


def _static_analysis_stats(functions):
    """({tool: its counts}, how many functions have analysis data, how many several tools flagged)."""
    tool_stats = {}
    funcs_with_analysis = 0
    multi_tool_flagged = 0
    for func in functions:
        sa = func.get('static_analysis')
        if not sa:
            continue
        funcs_with_analysis += 1
        tools = {name: sa[name] for name in _get_all_tool_keys(sa) if sa.get(name)}
        for tool_name, tool_data in tools.items():
            stats = tool_stats.setdefault(tool_name, Counter())
            stats['files_analyzed'] += 1
            stats['errors'] += bool(tool_data.get('error'))
            stats['files_with_findings'] += bool(tool_data.get('diagnostics'))
            stats['total_diags'] += len(tool_data.get('diagnostics', []))
        if sum(bool(tool_data.get('diagnostics')) for tool_data in tools.values()) > 1:
            multi_tool_flagged += 1
    return tool_stats, funcs_with_analysis, multi_tool_flagged


def _diagnostics(func):
    """(tool key, diagnostic) of every finding in one function."""
    analysis = func.get('static_analysis') or {}
    return [(tool_name, diag) for tool_name in _get_all_tool_keys(analysis)
            for diag in (analysis[tool_name] or {}).get('diagnostics', [])]


def _static_analysis_checks(functions):
    """{tool: {check: how often it was found}}."""
    counts = defaultdict(Counter)
    for func in functions:
        for tool_name, diag in _diagnostics(func):
            counts[tool_name][_get_tool_check_id(tool_name, diag)] += 1
    return counts


def _top_findings_lines(tool_name, checks, files_analyzed):
    lines = heading("TOP FINDINGS - %s" % _get_tool_display_name(tool_name))
    for check_id, count in checks.most_common(15):
        # Flag likely decompiler artifacts. A check is counted only from an
        # analyzed file, so files_analyzed is never 0 here.
        artifact_flag = '  [likely decompiler artifact]' if count * 100.0 / files_analyzed > 50 else ''
        lines.append("  %-55s %5d%s" % (check_id, count, artifact_flag))
    return [*lines, ""]


def generate_static_analysis_summary_report(functions, output_path):
    """Generate summary report of static analysis findings across all tools.

    Shows per-tool statistics, most common findings, and flags likely
    decompiler artifact patterns.
    """
    tool_stats, funcs_with_analysis, multi_tool_flagged = _static_analysis_stats(functions)
    lines = [
        *heading("STATIC ANALYSIS SUMMARY"),
        "Results from running static analysis tools on decompiled pseudocode.",
        "Only .cpp and .keep.cpp files are analyzed (not .mmx.cpp or .byval.cpp).",
        "",
        *heading("SUMMARY", "-"),
        "  Functions with static analysis data: %d" % funcs_with_analysis,
        "  Functions flagged by multiple tools: %d" % multi_tool_flagged,
        "",
    ]
    if not tool_stats:
        lines += [
            "  No static analysis results found.",
            "  Run static analysis tools first (see static_analysis.py).",
            "",
        ]
    for tool_name, stats in sorted(tool_stats.items()):
        lines.append("  %s:" % _get_tool_display_name(tool_name))
        lines.append("    Files analyzed:      %d" % stats['files_analyzed'])
        lines.append("    Files with findings: %d" % stats['files_with_findings'])
        lines.append("    Total diagnostics:   %d" % stats['total_diags'])
        if stats['errors'] > 0:
            lines.append("    Tool errors:         %d" % stats['errors'])
        lines.append("")
    for tool_name, checks in sorted(_static_analysis_checks(functions).items()):
        lines += _top_findings_lines(tool_name, checks, tool_stats[tool_name]['files_analyzed'])

    write_report(os.path.join(output_path, "static_analysis_summary.txt"), '\n'.join(lines),
                  "static analysis summary report")


def _check_lines(check_id, findings):
    """One check's findings, (function, diagnostic) pairs, by file and function."""
    lines = heading("%s (%d)" % (check_id, len(findings)), "-")
    for func, diag in sorted(findings, key=lambda f: (_virtual_file(f[0]), function_name(f[0]))):
        lines += ["  %-50s line %d" % (function_name(func)[:50], diag.get('line', 0)),
                  "    File: %s" % _virtual_file(func),
                  "    %s" % diag.get('message', ''),
                  ""]
    return lines


def generate_static_analysis_detailed_report(functions, output_path):
    """Generate detailed report of all static analysis diagnostics.

    Organized by tool -> check type -> function with full diagnostic messages.
    """
    # {tool: {check: [(function, diagnostic)]}}
    by_tool = defaultdict(lambda: defaultdict(list))
    for func in functions:
        for tool_name, diag in _diagnostics(func):
            by_tool[tool_name][_get_tool_check_id(tool_name, diag)].append((func, diag))

    lines = [*heading("STATIC ANALYSIS DETAILED REPORT"),
             "All static analysis diagnostics grouped by tool and check type.", ""]
    for tool_name, by_check in sorted(by_tool.items()):
        lines += heading("%s (%d diagnostics)" % (_get_tool_display_name(tool_name), sum(map(len, by_check.values()))))
        for check_id, findings in sorted(by_check.items(), key=lambda item: -len(item[1])):
            lines += _check_lines(check_id, findings)
    if not by_tool:
        lines += ["  No static analysis results found.", ""]

    write_report(os.path.join(output_path, "static_analysis_detailed.txt"), '\n'.join(lines),
                  "static analysis detailed report")


def _flagging_tools(func):
    """The tools that found something in a function."""
    return list(dict.fromkeys(tool_name for tool_name, _ in _diagnostics(func)))


def _file_variant(func):
    return func['static_analysis'].get('file_variant', 'raw')


def _function_findings_lines(func):
    """Every finding in one function, by line."""
    diagnostics = _diagnostics(func)
    lines = ["-" * 100,
             "%s  [%s] [%s]" % (function_name(func), '.keep' if _file_variant(func) == 'keep' else '.cpp',
                                ', '.join(map(_get_tool_display_name, _flagging_tools(func)))),
             "  File: %s  (%d diagnostics)" % (_virtual_file(func), len(diagnostics)),
             ""]
    for tool_name, diag in sorted(diagnostics, key=lambda d: d[1].get('line', 0)):
        lines.append("  Line %4d: [%s] %s" % (
            diag.get('line', 0), _get_tool_check_id(tool_name, diag), diag.get('message', '')))
    return [*lines, ""]


def generate_static_analysis_by_function_report(functions, output_path):
    """Generate static analysis report organized by function.

    Shows all diagnostics from all tools for each function, sorted by
    total diagnostic count. Useful for prioritizing which functions to review.
    """
    lines = [*heading("STATIC ANALYSIS BY FUNCTION"),
             "All static analysis findings organized by function, sorted by diagnostic count.",
             "Functions with findings from multiple tools are likely to have real issues.",
             ""]
    found = sorted(filter(_diagnostics, functions), key=lambda f: (-len(_diagnostics(f)), function_name(f)))
    if found:
        variants = Counter(map(_file_variant, found))
        lines += [*heading("SUMMARY", "-"),
                  "  Functions with findings: %d" % len(found),
                  "  Total diagnostics: %d" % sum(len(_diagnostics(f)) for f in found),
                  "  Functions flagged by multiple tools: %d" % sum(len(_flagging_tools(f)) > 1 for f in found),
                  "  .keep.cpp files: %d, raw .cpp files: %d" % (variants['keep'], variants['raw']),
                  "",
                  *heading("DETAILED FINDINGS")]
        for func in found:
            lines += _function_findings_lines(func)
    else:
        lines += ["  No static analysis findings.", ""]

    write_report(os.path.join(output_path, "static_analysis_by_function.txt"), '\n'.join(lines),
                  "static analysis by-function report")
