# Static analysis module for decompiled pseudocode
# Runs clang static analyzer, cppcheck, and clang-tidy on function .cpp files
# and stores results in function JSON files for report generation.
#
# Only analyzes .cpp and .keep.cpp files (skips .mmx.cpp and .byval.cpp
# which are assembly wrappers with no meaningful C++ to analyze).

import argparse
import json
import logging
import os
from concurrent.futures import ThreadPoolExecutor, as_completed
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.static_analysis_tools import (
    ALL_TOOLS, TOOL_CLANG_ANALYZER, TOOL_CLANG_TIDY, TOOL_CPPCHECK,
    analyze_single_function, check_tool_available, get_analyzable_cpp_path, run_cppcheck_batch
)


# =============================================================================
# Parallel Analysis
# =============================================================================

# The directories of src/ that hold no game function to analyze
SKIP_DIRS = ('globals', 'crt', 'entry')


def _usable_tools(tools):
    """The tools of a list that are installed, all of them by default."""
    tools = ALL_TOOLS if tools is None else tools
    available = [t for t in tools if check_tool_available(t)]
    if not available:
        log_info("Static analysis: no tools available, skipping")
        return []
    unavailable = set(tools) - set(available)
    if unavailable:
        log_info("Static analysis: tools not available: %s" % ', '.join(sorted(unavailable)))
    log_info("Static analysis: using tools: %s" % ', '.join(available))
    return available


def _function_file(json_path, keep_only):
    """The file to analyze for a function's .json, or None without a name or a file of the asked kind."""
    cpp_path, variant = get_analyzable_cpp_path(json_path)
    if not cpp_path or (keep_only and variant != 'keep'):
        return None
    with open(json_path, 'r', encoding='utf-8') as jf:
        func_name = json.load(jf).get('function', {}).get('name', '')
    if not func_name:
        return None
    return {'name': func_name, 'json_path': json_path, 'cpp_path': cpp_path, 'variant': variant}


def _find_function_files(src_dir, keep_only):
    """The analyzable file of each function outside SKIP_DIRS."""
    function_files = []
    for root, _dirs, files in os.walk(src_dir):
        if os.path.relpath(root, src_dir).split(os.sep)[0] in SKIP_DIRS:
            continue
        found = (_function_file(os.path.join(root, f), keep_only) for f in files if f.endswith('.json'))
        function_files += [func_info for func_info in found if func_info]
    return function_files


def _cppcheck_every_file(function_files, include_dir, num_threads, repo_dir):
    """cppcheck's result for each file with findings, or for every file when the batch did not finish.

    cppcheck re-parses 136K lines of headers per file (~40s each), so a deep run
    is one process with -j threads: it parallelizes internally instead of
    serializing 40s * N files through the thread pool.
    """
    cpp_paths = [func_info['cpp_path'] for func_info in function_files]
    log_info("  Running cppcheck batch on %d files with -j %d..." % (len(cpp_paths), num_threads))
    results = run_cppcheck_batch(cpp_paths, include_dir, num_threads=num_threads, repo_dir=repo_dir)
    if results is None:
        results = {path: {'diagnostics': [], 'diagnostic_count': 0, 'error': 'Cppcheck batch did not finish'}
                   for path in cpp_paths}
    log_info("  Cppcheck batch complete: %d files with findings" % sum(
        1 for r in results.values() if r.get('diagnostic_count', 0) > 0))
    return results


def _tool_results(function_files, include_dir, tools, num_threads, repo_dir, deep):
    """(function file, {tool: its result}) of each function, as they finish."""
    if not tools:
        # Deep cppcheck alone: the batch already has every result
        yield from ((func_info, {}) for func_info in function_files)
        return
    total = len(function_files)
    with ThreadPoolExecutor(max_workers=num_threads) as executor:
        future_to_func = {
            executor.submit(analyze_single_function, func_info['cpp_path'], include_dir,
                            tools, repo_dir, deep=deep): func_info
            for func_info in function_files
        }
        for completed, future in enumerate(as_completed(future_to_func), 1):
            yield future_to_func[future], future.result()
            if completed % 100 == 0 or completed == total:
                log_info("  Analyzed %d/%d functions..." % (completed, total))


def _analysis_data(func_info, tool_results, mode):
    """What to store in a function's JSON; each tool's key is suffixed with the mode."""
    analysis_data = {
        'analyzed_file': os.path.basename(func_info['cpp_path']),
        'file_variant': func_info['variant'],
    }
    unfinished = []
    for tool in ALL_TOOLS:
        tool_result = tool_results.get(tool)
        # A tool that did not run says as little about the file as one that did not finish
        if tool_result is None or _did_not_finish(tool_result):
            unfinished.append(tool + '_' + mode)
        elif tool_result.get('diagnostic_count', 0) > 0:
            analysis_data[tool + '_' + mode] = tool_result
    analysis_data['unfinished'] = unfinished
    return analysis_data


def _update_jsons(analyzed, mode, num_threads):
    """Store every function's results in its JSON, merged with the other mode's."""
    log_info("  Updating %d JSON files with static analysis results..." % len(analyzed))
    with ThreadPoolExecutor(max_workers=num_threads) as executor:
        futures = [
            executor.submit(update_function_json_with_analysis, result['json_path'],
                            _analysis_data(result, result['tool_results'], mode), mode)
            for result in analyzed
        ]
        for future in as_completed(futures):
            future.result()


def analyze_all_functions(pseudocode_dir, tools=None, num_threads=8, keep_only=True, repo_dir=None, deep=False):
    """Run static analysis on all function .cpp files in parallel.

    Walks JSON files to find functions, selects the appropriate .cpp/.keep.cpp
    file for each, and runs the specified tools in parallel.

    Args:
        pseudocode_dir: Base pseudocode directory: src/ holds the function
            .json/.cpp files, include/ the headers they use
        tools: List of tool names to run (default: all available)
        num_threads: Number of parallel analysis threads
        keep_only: If True (default), only analyze .keep.cpp files.
                   Raw decompiler output is too noisy for meaningful results.
        repo_dir: Optional repo root for normalizing paths
        deep: If True, use deeper analysis (longer timeouts, more thorough checks)

    Returns:
        Dict mapping func_name -> {tool_results, cpp_path, json_path, variant}
    """
    include_dir = os.path.join(pseudocode_dir, "include")
    tools = _usable_tools(tools)
    if not tools:
        return {}
    function_files = _find_function_files(os.path.join(pseudocode_dir, "src"), keep_only)
    if not function_files:
        log_info("Static analysis: no analyzable function files found")
        return {}

    log_info("Analyzing %d function files with %d threads (%s, %s)..." % (
        len(function_files), num_threads, ".keep files only" if keep_only else "all .cpp/.keep files",
        "deep" if deep else "quick"))
    log_info("  (skipping directories: %s)" % ', '.join(SKIP_DIRS))

    batch = None
    if deep and TOOL_CPPCHECK in tools:
        tools = [t for t in tools if t != TOOL_CPPCHECK]
        batch = _cppcheck_every_file(function_files, include_dir, num_threads, repo_dir)

    results = {}
    analyzed = []
    for func_info, tool_results in _tool_results(function_files, include_dir, tools, num_threads, repo_dir, deep):
        if batch is not None:
            tool_results[TOOL_CPPCHECK] = batch.get(
                func_info['cpp_path'], {'diagnostics': [], 'diagnostic_count': 0, 'error': None})
        analyzed.append({
            'tool_results': tool_results,
            'cpp_path': func_info['cpp_path'],
            'json_path': func_info['json_path'],
            'variant': func_info['variant'],
        })
        results[func_info['name']] = analyzed[-1]
    _update_jsons(analyzed, 'deep' if deep else 'quick', num_threads)
    return results


# =============================================================================
# JSON Update
# =============================================================================

def _did_not_finish(tool_result):
    """True if a tool's run says nothing about the file (timeout, crash, failed batch).

    A file that does not compile is a finished run: it has no findings to keep.
    """
    error = tool_result.get('error')
    return bool(error) and not error.startswith('Does not compile')


def update_function_json_with_analysis(json_path, analysis_data, mode):
    """Update a function's JSON file with static analysis results.

    Tool results are stored under mode-suffixed keys (e.g. clang_analyzer_quick,
    cppcheck_deep). Only overwrites keys for the current mode, preserving
    findings from the other mode.

    Args:
        json_path: Path to the function's .json file
        analysis_data: Dict with tool results to store
        mode: 'quick' or 'deep' — the mode that produced these results

    Returns:
        True if successful, False otherwise
    """
    with open(json_path, 'r', encoding='utf-8') as f:
        data = json.load(f)

    existing = data.get('static_analysis', {})

    # Update metadata
    existing['analyzed_file'] = analysis_data.get('analyzed_file',
                                                  existing.get('analyzed_file', ''))
    existing['file_variant'] = analysis_data.get('file_variant',
                                                 existing.get('file_variant', ''))

    # Remove old keys for this mode (in case a tool no longer has findings),
    # except a tool's that did not finish this time: its last findings stand.
    mode_suffix = '_' + mode
    unfinished = analysis_data.get('unfinished', ())
    for key in list(existing.keys()):
        if key.endswith(mode_suffix) and key not in unfinished:
            del existing[key]

    # Add new findings for this mode
    for key, value in analysis_data.items():
        if key not in ('analyzed_file', 'file_variant', 'unfinished'):
            existing[key] = value

    # Check if there are any tool findings at all
    has_findings = any(
        k not in ('analyzed_file', 'file_variant') for k in existing
    )

    if has_findings:
        data['static_analysis'] = existing
    elif 'static_analysis' in data:
        del data['static_analysis']

    with open(json_path, 'w', encoding='utf-8') as f:
        json.dump(data, f, indent=2, sort_keys=True)

    return True



# =============================================================================
# Main Entry Point for Exporter Integration
# =============================================================================

def run_static_analysis_after_export(pseudocode_dir, tools=None, num_threads=8,
                                     keep_only=False, repo_dir=None,
                                     deep=False):
    """Main entry point for static analysis after export.

    Should be called from export_pseudocode() after function compilation
    and before report generation.

    Args:
        pseudocode_dir: Base pseudocode directory (contains src/ and include/)
        tools: List of tool names to run (default: all available)
        num_threads: Number of parallel analysis threads
        keep_only: If True, only analyze .keep.cpp files
        repo_dir: Optional repo root for normalizing paths
        deep: If True, use deeper analysis (longer timeouts, more thorough checks)

    Returns:
        Dict with summary statistics or None if skipped
    """
    src_dir = os.path.join(pseudocode_dir, "src")
    include_dir = os.path.join(pseudocode_dir, "include")

    if not os.path.isdir(src_dir):
        log_info("Static analysis: src directory not found at %s" % src_dir)
        return None

    if not os.path.isdir(include_dir):
        log_info("Static analysis: include directory not found at %s" % include_dir)
        return None

    depth_label = " (deep)" if deep else ""
    log_info("Starting static analysis%s%s..." % (
        " (.keep files only)" if keep_only else "", depth_label))
    results = analyze_all_functions(
        pseudocode_dir,
        tools=tools,
        num_threads=num_threads,
        keep_only=keep_only,
        repo_dir=repo_dir,
        deep=deep
    )

    if not results:
        log_info("No functions analyzed")
        return None

    # Calculate summary
    total_files = len(results)
    total_diagnostics = 0
    files_with_findings = 0

    for func_result in results.values():
        func_diag_count = 0
        for tool_result in func_result.get('tool_results', {}).values():
            func_diag_count += tool_result.get('diagnostic_count', 0)
        total_diagnostics += func_diag_count
        if func_diag_count > 0:
            files_with_findings += 1

    log_info("Static analysis complete:")
    log_info("  Total files analyzed: %d" % total_files)
    log_info("  Files with findings: %d" % files_with_findings)
    log_info("  Total diagnostics: %d" % total_diagnostics)

    return {
        'total_files': total_files,
        'files_with_findings': files_with_findings,
        'total_diagnostics': total_diagnostics,
    }


# =============================================================================
# Standalone CLI
# =============================================================================

def build_parser():
    parser = argparse.ArgumentParser(description='Run static analysis on decompiled pseudocode functions')
    parser.add_argument('pseudocode_dir',
                        help='Path to pseudocode directory (contains src/ and include/)')
    parser.add_argument('--tools', nargs='+',
                        choices=['clang-analyzer', 'cppcheck', 'clang-tidy'],
                        default=None,
                        help='Tools to run (default: all available)')
    parser.add_argument('--threads', type=int, default=(os.cpu_count() or 8),
                        help='Number of parallel analysis threads (default: CPU count)')
    parser.add_argument('--all', action='store_true',
                        help='Analyze all .cpp files, not just .keep.cpp')
    parser.add_argument('--deep', action='store_true',
                        help='Deep analysis mode: longer timeouts (300s vs 30s), '
                             'more thorough checks')
    parser.add_argument('--repo-dir', default=None,
                        help='Repository root for path normalization')
    return parser


def main():
    args = build_parser().parse_args()

    # Set up logging
    logging.basicConfig(
        level=logging.INFO,
        format='%(asctime)s %(message)s',
        datefmt='%H:%M:%S'
    )

    # Convert CLI tool names to internal names
    tool_map = {
        'clang-analyzer': TOOL_CLANG_ANALYZER,
        'cppcheck': TOOL_CPPCHECK,
        'clang-tidy': TOOL_CLANG_TIDY,
    }
    tools = None
    if args.tools:
        tools = [tool_map[t] for t in args.tools]

    result = run_static_analysis_after_export(
        args.pseudocode_dir,
        tools=tools,
        num_threads=args.threads,
        keep_only=not args.all,
        repo_dir=args.repo_dir,
        deep=args.deep
    )

    if result:
        print("\nSummary:")
        print("  Files analyzed: %d" % result['total_files'])
        print("  Files with findings: %d" % result['files_with_findings'])
        print("  Total diagnostics: %d" % result['total_diagnostics'])


if __name__ == '__main__':
    main()
