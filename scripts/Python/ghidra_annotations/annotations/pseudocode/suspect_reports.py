# Reports of the suspect patterns left in the decompiled functions, by file, by type and by function

import os
from collections import Counter, defaultdict
from ghidra_annotations.annotations.pseudocode.report_common import (
    banner, files_in_scope, function_name, heading, in_scope, is_effectively_clean, percent, pseudocode_lines,
    suspect_count, write_report
)


def _most_first(groups):
    """The items of {key: list}, the longest lists first."""
    return sorted(groups.items(), key=lambda item: -len(item[1]))


def _suspect_types(func):
    return func.get('complexity', {}).get('suspect_types', [])


def _unclean_functions(data):
    """The functions of one virtual file that still need work."""
    return [f for f in data['functions'] if not is_effectively_clean(f)]


def _remaining_function_lines(vfile, data):
    """A source file's share of clean functions, and each function that is not."""
    lines = ["  %5.1f%% | %s" % (data['clean_percent'], vfile),
             "         %d/%d clean, %d remaining" % (data['clean_count'], data['total_count'], data['remaining'])]
    for func in _unclean_functions(data):
        lines.append("           - %s (%d lines) [%s]" % (
            function_name(func), pseudocode_lines(func), ', '.join(_suspect_types(func))))
    return lines


def _completion_band(title, files, low, high):
    """The section on the files at least low and under high percent clean."""
    band = [(vfile, data) for vfile, data in files if low <= data['clean_percent'] < high]
    lines = banner(title)
    for vfile, data in band:
        lines += _remaining_function_lines(vfile, data)
        if low == 90:
            lines.append("")
    if low != 90:
        lines.append("")
    return [*lines, "Total: %d files" % len(band)]


def generate_virtual_file_report(files, output_path):
    """Generate report showing virtual file completion status."""
    files = files_in_scope(files)
    percents = [f['clean_percent'] for f in files.values()]
    total_funcs = sum(f['total_count'] for f in files.values())
    total_clean = sum(f['clean_count'] for f in files.values())

    lines = heading("VIRTUAL FILE COMPLETION REPORT")
    lines += ["SUMMARY", "-" * 50,
              "Total virtual files: %d" % len(files),
              "Total functions: %d" % total_funcs,
              "Clean functions: %d (%.1f%%)" % (total_clean, percent(total_clean, total_funcs)),
              "Files at 100%%: %d" % percents.count(100),
              "Files at 90%%+: %d" % sum(p >= 90 for p in percents),
              "Files at 50%%+: %d" % sum(p >= 50 for p in percents),
              ""]

    # Highest completion percentage first
    ordered = sorted(files.items(), key=lambda x: (-x[1]['clean_percent'], x[0]))
    complete = [(vfile, data) for vfile, data in ordered if data['clean_percent'] == 100]
    lines += banner("FILES AT 100% (COMPLETE)")
    lines += ["  %s: %d functions, %d lines" % (vfile, data['total_count'], data['total_lines'])
              for vfile, data in complete]
    lines += ["", "Total: %d files" % len(complete), ""]
    lines += [*_completion_band("FILES AT 90-99% (ALMOST COMPLETE)", ordered, 90, 100), ""]
    lines += [*_completion_band("FILES AT 50-89%", ordered, 50, 90), ""]
    lines += _completion_band("FILES BELOW 50%", ordered, 0, 50)

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "virtual_file_completion.txt"), report_text,
                  "virtual file completion report")
    return report_text


def _by_first_suspect(functions):
    """{type of the first suspect: functions}, a function that lists none left out."""
    by_type = defaultdict(list)
    for func in functions:
        if func.get('suspects'):
            by_type[func['suspects'][0].get('type', 'unknown')].append(func)
    return by_type


def _one_suspect_lines(functions):
    """The functions with one suspect by its type, the shortest first, with the start of its text."""
    lines = banner("EASY WINS: FUNCTIONS WITH 1 SUSPECT", width=120)
    for stype, funcs in _most_first(_by_first_suspect(sorted(functions, key=pseudocode_lines))):
        lines += ["", "  [%s] (%d functions)" % (stype, len(funcs)), "  " + "-" * 60]
        for func in funcs:
            lines.append("    %-50s (%3d lines)" % (function_name(func)[:50], pseudocode_lines(func)))
            lines.append("      %s..." % func['suspects'][0].get('text', '')[:60])
    return [*lines, ""]


def generate_function_breakdown(functions, output_path):
    """Generate detailed function-by-function breakdown."""
    by_suspect_count = defaultdict(list)
    for func in in_scope(functions):
        by_suspect_count[suspect_count(func)].append(func)

    lines = [*banner("FUNCTION SUSPECT BREAKDOWN", width=120), "", "SUSPECT COUNT DISTRIBUTION", "-" * 50]
    lines += ["  %d suspects: %d functions" % (count, len(funcs)) for count, funcs in sorted(by_suspect_count.items())]
    lines.append("")
    lines += _one_suspect_lines(by_suspect_count[1])

    lines += banner("FUNCTIONS WITH 2-3 SUSPECTS", width=120)
    for func in [*sorted(by_suspect_count[2], key=pseudocode_lines), *sorted(by_suspect_count[3], key=pseudocode_lines)]:
        lines.append("  %s" % function_name(func)[:60])
        lines.append("    File: %s, Lines: %d, Types: %s" % (
            func.get('_virtual_file', ''), pseudocode_lines(func), _suspect_types(func)))

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "function_suspect_breakdown.txt"), report_text,
                  "function breakdown report")
    return report_text


def generate_suspect_type_analysis(functions, output_path):
    """Analyze suspects by type across all functions."""
    # {type: [(match, function name)]}
    by_type = defaultdict(list)
    for func in in_scope(functions):
        for suspect in func.get('suspects', []):
            by_type[suspect.get('type', 'unknown')].append((suspect.get('match', ''), function_name(func)))
    total = sum(map(len, by_type.values()))

    lines = [*heading("SUSPECT TYPE ANALYSIS"), "SUSPECT TYPE COUNTS", "-" * 50]
    lines += ["  %-30s %5d (%5.1f%%)" % (stype, len(found), percent(len(found), total))
              for stype, found in _most_first(by_type)]
    lines.append("")
    for stype, found in _most_first(by_type):
        lines += heading("TYPE: %s (%d occurrences)" % (stype, len(found)))
        lines.append("Unique patterns:")
        lines += ["  %4dx  %s" % (count, match) for match, count in Counter(match for match, _ in found).most_common(20)]
        lines += ["", "Functions:", *("  %s" % name for name in sorted({name for _, name in found})), ""]

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "suspect_type_analysis.txt"), report_text, "suspect type analysis")
    return report_text


def _almost_done_lines(files):
    lines = banner("PRIORITY 1: Files with 1-2 functions remaining")
    for vfile, data in sorted(files.items(), key=lambda x: x[1]['remaining']):
        lines += ["", "  %s (%d remaining of %d)" % (vfile, data['remaining'], data['total_count'])]
        for func in _unclean_functions(data):
            lines.append("    - %s" % function_name(func))
            lines.append("      Suspects: %s" % ', '.join(s.get('type', '?') for s in func.get('suspects', [])))
    return [*lines, ""]


def _small_one_suspect_lines(functions):
    small = [f for f in functions if not is_effectively_clean(f) and suspect_count(f) == 1 and pseudocode_lines(f) < 50]
    lines = banner("PRIORITY 2: Small functions with 1 suspect (<50 lines)")
    for stype, funcs in _most_first(_by_first_suspect(sorted(small, key=pseudocode_lines))):
        lines += ["", "  [%s] - %d functions" % (stype, len(funcs))]
        lines += ["    %-70s (%3d lines)" % (function_name(func), pseudocode_lines(func)) for func in funcs]
    return [*lines, ""]


def _nearly_complete_lines(files):
    lines = banner("PRIORITY 3: Files at 90%+ (finish them off!)")
    for vfile, data in sorted(files.items(), key=lambda x: -x[1]['clean_percent']):
        lines += ["", "  %s (%.1f%% complete)" % (vfile, data['clean_percent']),
                  "    %d functions remaining:" % data['remaining']]
        for func in _unclean_functions(data):
            lines.append("      %s (%d lines)" % (function_name(func), pseudocode_lines(func)))
            lines.append("        Types: %s" % _suspect_types(func))
    return [*lines, ""]


def generate_easy_wins_list(functions, files, output_path):
    """Generate prioritized list of easy wins."""
    files = {vfile: data for vfile, data in files_in_scope(files).items() if data['remaining'] > 0}
    almost_done = {vfile: data for vfile, data in files.items() if data['remaining'] <= 2}
    nearly_complete = {vfile: data for vfile, data in files.items() if data['clean_percent'] >= 90}

    lines = heading("EASY WINS - PRIORITIZED ACTION LIST")
    lines += ["This list shows the easiest paths to improving decompilation quality,",
              "sorted by effort required (lowest effort first).",
              "(CRT functions are excluded)",
              ""]
    lines += _almost_done_lines(almost_done)
    lines += _small_one_suspect_lines(in_scope(functions))
    lines += _nearly_complete_lines(nearly_complete)

    lines += banner("ALL REMAINING FILES")
    others = [item for item in files.items() if item[0] not in almost_done and item[0] not in nearly_complete]
    for vfile, data in sorted(others, key=lambda x: -x[1]['clean_percent']):
        lines.append("  %-60s %5.1f%%  (%d/%d clean, %d remaining)" % (
            vfile, data['clean_percent'], data['clean_count'], data['total_count'], data['remaining']))

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "easy_wins.txt"), report_text, "easy wins list")
    return report_text


def generate_suspect_by_function_report(functions, output_path):
    """Generate suspect report grouped by function, showing all suspects per function.

    Modeled after generate_compilation_by_function_report so we can knock out
    whole functions from the suspect chain at once.

    Args:
        functions: List of function data dicts (with suspects)
        output_path: Directory to write report
    """
    functions = in_scope(functions)
    with_suspects = sorted((f for f in functions if f.get('suspects')), key=function_name)
    clean = len(functions) - len(with_suspects)

    lines = heading("FUNCTION SUSPECTS (GROUPED BY FUNCTION)")
    lines += ["SUMMARY", "-" * 50,
              "Total functions analyzed: %d" % len(functions),
              "Clean: %d (%.1f%%)" % (clean, percent(clean, len(functions))),
              "With suspects: %d" % len(with_suspects),
              "Total suspects: %d" % sum(len(f['suspects']) for f in with_suspects),
              ""]
    for func in with_suspects:
        suspects = func['suspects']
        lines += ["=" * 100, "%s (%d suspect%s)" % (function_name(func), len(suspects), 's' if len(suspects) != 1 else '')]
        if func.get('_virtual_file'):
            lines.append("  File: %s" % func['_virtual_file'])
        lines.append("=" * 100)
        lines += ["  Line %d [%s]: %s" % (s.get('line', 0), s.get('type', 'unknown'), s.get('text', '').strip())
                  for s in sorted(suspects, key=lambda s: s.get('line', 0))]
        lines.append("")

    report_text = "\n".join(lines)
    write_report(os.path.join(output_path, "suspect_by_function.txt"), report_text, "suspect by-function report")
    return report_text
