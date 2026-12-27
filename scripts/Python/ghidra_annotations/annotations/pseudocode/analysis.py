# Analysis report generation for pseudocode export
# Provides statistics, complexity analysis, and comprehensive report generation
#
# Generates the following reports:
# - analysis_report.txt - Overall summary and statistics
# - virtual_file_completion.txt - Virtual file completion status
# - function_suspect_breakdown.txt - Function-by-function suspect breakdown
# - suspect_type_analysis.txt - Analysis by suspect type
# - suspect_by_function.txt - All suspects grouped per function (knock-out list)
# - easy_wins.txt - Prioritized action list
# - stack_pattern_analysis.txt - Stack pattern correlation
# - param_mismatch_analysis.txt - Parameter count mismatch analysis
# - pass_by_value_report.txt - Pass-by-value struct argument detection
# - annotation_quality.txt - Annotation quality issues (unnamed funcs/params, type issues)
# - wrong_global_resolution.txt - Watcom 1-based indexing wrong global detection
# - vtable_union_mismatches.txt - Wrong vtable union member accesses in pseudocode
# - static_analysis_summary.txt - Static analysis tool summary (clang-sa, cppcheck, clang-tidy)
# - static_analysis_detailed.txt - All static analysis diagnostics by tool and check type
# - static_analysis_by_function.txt - Static analysis diagnostics organized by function
# - virtual_files.csv - CSV for graphing
# - functions.csv - CSV for analysis
# - completion_pie.svg - Overall completion pie chart
# - suspect_breakdown.svg - Suspect types pie chart

import csv
import io
import json
import os
from collections import Counter, defaultdict
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.annotation_quality import generate_annotation_quality_report
from ghidra_annotations.annotations.pseudocode.code_cave_report import generate_code_cave_report
from ghidra_annotations.annotations.pseudocode.compilation_reports import (
    generate_compilation_by_function_report, generate_compilation_detailed_report, generate_compilation_summary_report
)
from ghidra_annotations.annotations.pseudocode.double_usage_report import generate_double_usage_report
from ghidra_annotations.annotations.pseudocode.movsd_report import generate_movsd_report
from ghidra_annotations.annotations.pseudocode.param_mismatch_report import generate_param_mismatch_report
from ghidra_annotations.annotations.pseudocode.pass_by_value import analyze_single_file, format_report
from ghidra_annotations.annotations.pseudocode.progress_svg import generate_graphs
from ghidra_annotations.annotations.pseudocode.report_common import (
    average, banner, files_in_scope, function_name, in_scope, is_effectively_clean, percent, pseudocode_base,
    pseudocode_lines, suspect_count, write_report
)
from ghidra_annotations.annotations.pseudocode.stack_pattern_report import generate_stack_pattern_report
from ghidra_annotations.annotations.pseudocode.static_analysis_reports import (
    generate_static_analysis_by_function_report, generate_static_analysis_detailed_report,
    generate_static_analysis_summary_report
)
from ghidra_annotations.annotations.pseudocode.struct_report import generate_struct_report
from ghidra_annotations.annotations.pseudocode.suspect_reports import (
    generate_easy_wins_list, generate_function_breakdown, generate_suspect_by_function_report,
    generate_suspect_type_analysis, generate_virtual_file_report
)
from ghidra_annotations.annotations.pseudocode.vtable_union_report import generate_vtable_union_mismatch_report
from ghidra_annotations.annotations.pseudocode.wrong_global_report import generate_wrong_global_report


# A function's code, the file the build uses first; .mmx/.byval variants are
# generated but not compiled
SOURCE_EXTENSIONS = ('.keep.cpp', '.keep.c', '.cpp', '.c')


def _load_function(json_path, virtual_file):
    """One function's JSON, with where it, its code and its listing are."""
    with open(json_path, 'r', encoding='utf-8') as f:
        data = json.load(f)
    base_path = json_path[:-len('.json')]
    data['_json_path'] = json_path
    data['_virtual_file'] = virtual_file
    data['_func_dir'] = os.path.dirname(json_path)
    data['_cpp_path'] = next((base_path + ext for ext in SOURCE_EXTENSIONS if os.path.exists(base_path + ext)),
                             base_path + '.cpp')
    data['_asm_path'] = base_path + '.asm'
    return data


def load_function_data(pseudocode_src_dir):
    """Load all function JSON data from pseudocode directory."""
    functions = []
    for root, _dirs, files in os.walk(pseudocode_src_dir):
        virtual_file = os.path.relpath(root, pseudocode_src_dir).removeprefix('src' + os.sep)
        functions += [_load_function(os.path.join(root, filename), virtual_file)
                      for filename in files if filename.endswith('.json')]

    # Return in a deterministic order. os.walk yields entries in arbitrary OS
    # order, and the downstream reports sort by non-unique keys (line count,
    # complexity score, suspect count) relying on Python's stable sort, so any
    # ties — and the insertion order of the count dicts built from this list —
    # would otherwise vary run-to-run and produce spurious report diffs. Sort
    # by the unique function address (json_path as final tiebreak).
    return sorted(functions, key=lambda d: (d.get('function', {}).get('address', ''), d['_json_path']))


def analyze_by_virtual_file(functions):
    """Group and analyze functions by virtual file."""
    grouped = defaultdict(list)
    for func in functions:
        grouped[func.get('_virtual_file', 'unknown')].append(func)

    files = {}
    for vfile, members in grouped.items():
        unclean = [f for f in members if not is_effectively_clean(f)]
        clean_count = len(members) - len(unclean)
        files[vfile] = {
            'functions': members,
            'total_count': len(members),
            'clean_count': clean_count,
            'suspect_count': sum(map(suspect_count, unclean)),
            'suspect_types': Counter(s.get('type', 'unknown') for f in unclean for s in f.get('suspects', [])),
            'total_lines': sum(map(pseudocode_lines, members)),
            'clean_percent': percent(clean_count, len(members)),
            'remaining': len(unclean),
        }
    return files


def _write_csv(rows, path, what):
    out = io.StringIO()
    csv.writer(out).writerows(rows)
    write_report(path, out.getvalue(), what, newline='')


def generate_csv_data(functions, files, output_path):
    """Generate CSV files for further analysis or graphing."""
    file_rows = [['virtual_file', 'total_functions', 'clean_functions', 'remaining',
                  'clean_percent', 'total_lines', 'total_suspects']]
    for vfile, data in sorted(files.items()):
        file_rows.append([vfile, data['total_count'], data['clean_count'], data['remaining'],
                          "%.1f" % data['clean_percent'], data['total_lines'], data['suspect_count']])
    _write_csv(file_rows, os.path.join(output_path, "virtual_files.csv"), "virtual files CSV")

    function_rows = [['name', 'address', 'virtual_file', 'lines', 'suspect_count',
                      'suspect_types', 'complexity_score']]
    for func in functions:
        func_info = func.get('function', {})
        function_rows.append([
            func_info.get('name', ''), func_info.get('address', ''), func.get('_virtual_file', ''),
            pseudocode_lines(func), suspect_count(func),
            '|'.join(func.get('complexity', {}).get('suspect_types', [])), _complexity_score(func)])
    _write_csv(function_rows, os.path.join(output_path, "functions.csv"), "functions CSV")


def _complexity_score(func):
    return func.get('complexity', {}).get('complexity_score', 0)


def _address(func):
    return func.get('function', {}).get('address', '?')


def _totals_lines(functions, files, total_suspects):
    """The summary's counts of functions, suspects, files and lines."""
    total, clean = len(functions), sum(map(is_effectively_clean, functions))
    line_counts = [pseudocode_lines(f) for f in functions]
    percents = [f['clean_percent'] for f in files.values()]
    return ["SUMMARY", "-" * 40,
            "Total functions: %d" % total,
            "Clean functions: %d (%.1f%%)" % (clean, percent(clean, total)),
            "Functions with suspects: %d (%.1f%%)" % (total - clean, percent(total - clean, total)),
            "",
            "Total suspect patterns: %d" % total_suspects,
            "Average suspects per function: %.2f" % (total_suspects / total),
            "",
            "Virtual files: %d total, %d at 100%%, %d at 90%%+" % (
                len(files), percents.count(100), sum(p >= 90 for p in percents)),
            "",
            "Pseudocode lines:",
            "  Min: %d, Max: %d, Average: %.1f" % (min(line_counts), max(line_counts), average(line_counts)),
            "",
            "Average complexity score: %.1f" % average([_complexity_score(f) for f in functions]),
            ""]


def _compilation_lines(functions):
    """How many functions compile, if compilation was run."""
    statuses = [f['compilation_status'] for f in functions if f.get('compilation_status')]
    if not statuses:
        return []
    successful = sum(bool(status.get('success')) for status in statuses)
    return ["COMPILATION STATUS", "-" * 40,
            "Functions compiled: %d" % len(statuses),
            "Successful: %d (%.1f%%)" % (successful, percent(successful, len(statuses))),
            "Failed: %d" % (len(statuses) - successful),
            ""]


def _easiest_lines(functions):
    """The 50 shortest clean functions."""
    clean = sorted(filter(is_effectively_clean, functions), key=pseudocode_lines)
    lines = ["EASIEST FUNCTIONS (Clean, Sorted by Size)", "-" * 40]
    lines += ["  %s: %s (%d lines)" % (_address(f), function_name(f), pseudocode_lines(f)) for f in clean[:50]]
    if len(clean) > 50:
        lines.append("  ... and %d more" % (len(clean) - 50))
    return [*lines, ""]


def _most_complex_lines(functions):
    """The 30 functions with the highest complexity score."""
    lines = ["MOST COMPLEX FUNCTIONS (Highest Complexity Score)", "-" * 40]
    for func in sorted(functions, key=_complexity_score, reverse=True)[:30]:
        lines.append("  %s: %s (score: %d, suspects: %d, lines: %d)" % (
            _address(func), function_name(func), _complexity_score(func), suspect_count(func), pseudocode_lines(func)))
    return [*lines, ""]


def _by_suspect_type_lines(functions, suspect_types):
    """Up to ten functions with each type of suspect."""
    lines = ["FUNCTIONS BY SUSPECT TYPE", "-" * 40]
    for stype in suspect_types:
        with_type = [f for f in functions if stype in f.get('complexity', {}).get('suspect_types', [])]
        lines += ["", "  %s (%d functions):" % (stype, len(with_type))]
        lines += ["    %s: %s" % (_address(f), function_name(f)) for f in with_type[:10]]
        if len(with_type) > 10:
            lines.append("    ... and %d more" % (len(with_type) - 10))
    return lines


def _repo_root(path):
    """The nearest directory at or above `path` with a .git, or `path` itself."""
    root = path
    while root and root != '/':
        if os.path.exists(os.path.join(root, '.git')):
            return root
        root = os.path.dirname(root)
    return path


def _write_path_list(functions, output_path, filename, what):
    """Write the path of each function's code, relative to the repo if it is in it."""
    repo_root = _repo_root(output_path)
    paths = [func.get('_cpp_path', '') for func in functions]
    write_report(os.path.join(output_path, filename),
                  ''.join((os.path.relpath(path, repo_root) if path.startswith(repo_root) else path) + '\n'
                          for path in paths), what)


def generate_summary_report(functions, files, output_path):
    """Generate the main analysis summary report."""
    functions, files = in_scope(functions), files_in_scope(files)
    if not functions:
        log_info("No function data found for report")
        return

    suspect_types = Counter(s.get('type', 'unknown') for f in functions for s in f.get('suspects', [])).most_common()
    lines = [*banner("NOCTURNE DECOMPILATION ANALYSIS REPORT", width=80), "", "(CRT and entry functions excluded)", ""]
    lines += _totals_lines(functions, files, sum(count for _, count in suspect_types))
    lines += _compilation_lines(functions)
    lines += ["SUSPECT PATTERN BREAKDOWN", "-" * 40, *("  %-25s %d" % row for row in suspect_types), ""]
    lines += _easiest_lines(functions)
    lines += _most_complex_lines(functions)
    lines += _by_suspect_type_lines(functions, [stype for stype, _ in suspect_types])
    write_report(os.path.join(output_path, "analysis_report.txt"), "\n".join(lines), "analysis report")

    # Sorted by name for consistency, the shortest first among equals
    clean = sorted(filter(is_effectively_clean, functions), key=pseudocode_lines)
    _write_path_list(sorted(clean, key=lambda f: f.get('function', {}).get('name', '')), output_path,
                     "zero_suspect_functions.txt", "zero-suspect function list")
    _write_path_list(sorted(functions, key=_complexity_score), output_path,
                     "functions_by_complexity.txt", "functions-by-complexity list")


def generate_pass_by_value_report(functions, output_path):
    """Generate report on pass-by-value struct arguments detected from assembly.

    Detects the pattern where structs are bulk-copied onto the stack
    (via REP MOVSD with MOV EDI,ESP) before a CALL, indicating pass-by-value.
    Report is grouped by callee function.

    Args:
        functions: List of function data dicts (with _asm_path)
        output_path: Directory to write report
    """
    all_call_sites = []
    total_movsd = 0
    pbv_count = 0

    for func in functions:
        asm_path = func.get('_asm_path', '')
        if not asm_path or not os.path.exists(asm_path):
            continue
        sites, file_movsd, file_pbv = analyze_single_file(asm_path)
        all_call_sites.extend(sites)
        total_movsd += file_movsd
        pbv_count += file_pbv

    report_text = format_report(all_call_sites, total_movsd, pbv_count)

    write_report(os.path.join(output_path, "pass_by_value_report.txt"), report_text,
                  "pass-by-value report")

    return report_text


def _generate_function_reports(functions, files, output_path):
    """The reports made from the function records."""
    generate_summary_report(functions, files, output_path)
    generate_virtual_file_report(files, output_path)
    generate_easy_wins_list(functions, files, output_path)
    for generate in (generate_function_breakdown, generate_suspect_type_analysis, generate_stack_pattern_report,
                     generate_param_mismatch_report, generate_compilation_summary_report,
                     generate_compilation_detailed_report, generate_compilation_by_function_report,
                     generate_suspect_by_function_report, generate_pass_by_value_report,
                     generate_annotation_quality_report, generate_double_usage_report,
                     generate_static_analysis_summary_report, generate_static_analysis_detailed_report,
                     generate_static_analysis_by_function_report):
        generate(functions, output_path)
    generate_csv_data(functions, files, output_path)


def _generate_program_reports(pseudocode_src_dir, output_path):
    """The reports made from the rest of the program's export, beside its pseudocode directory."""
    annotations_base = pseudocode_base(pseudocode_src_dir)
    exe_dir = os.path.dirname(annotations_base) if annotations_base else None
    if exe_dir is None:
        log_info("Skipping struct report: could not locate pseudocode base dir")
    else:
        data_types_path = os.path.join(exe_dir, 'data_types', 'data_types.json')
        if os.path.isfile(data_types_path):
            generate_struct_report(data_types_path, pseudocode_src_dir, output_path)
        else:
            log_info("Skipping struct report: %s not found" % data_types_path)
    generate_code_cave_report(exe_dir, output_path)


def _log_summary(functions, files):
    """Log how much of the program is clean, its CRT and entry functions excluded."""
    functions = in_scope(functions)
    clean = sum(map(is_effectively_clean, functions))
    percents = [f['clean_percent'] for f in files_in_scope(files).values()]
    log_info("")
    log_info("Analysis Summary (excluding CRT/entry):")
    log_info("  Total functions: %d" % len(functions))
    log_info("  Clean functions: %d (%.1f%%)" % (clean, percent(clean, len(functions))))
    log_info("  Files at 100%%: %d" % percents.count(100))
    log_info("  Files at 90%%+: %d" % sum(p >= 90 for p in percents))


def generate_analysis_report(pseudocode_src_dir, output_path):
    """Generate all analysis reports from exported function JSON files.

    Args:
        pseudocode_src_dir: Directory containing the .json files
        output_path: Base directory for output files
    """
    log_info("Loading function data from %s" % pseudocode_src_dir)
    functions = load_function_data(pseudocode_src_dir)
    log_info("Loaded %d functions for analysis" % len(functions))
    if not functions:
        log_info("No function data found for report generation")
        return

    files = analyze_by_virtual_file(functions)
    log_info("Found %d virtual files" % len(files))

    log_info("Generating analysis reports...")
    _generate_function_reports(functions, files, output_path)
    generate_wrong_global_report(pseudocode_src_dir, output_path)
    generate_vtable_union_mismatch_report(pseudocode_src_dir, output_path)
    _generate_program_reports(pseudocode_src_dir, output_path)
    generate_movsd_report(pseudocode_src_dir, output_path)
    log_info("Generating SVG graphs...")
    generate_graphs(functions, files, output_path)
    _log_summary(functions, files)
