# The static analysis tools: clang static analyzer, cppcheck and clang-tidy
# Finds them, runs them on function files and reads the diagnostics they print.

import hashlib
import os
import re
import shutil
import signal
import subprocess
import tempfile
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.compiler_config import (
    DEFAULT_COMPILER
)
from ghidra_annotations.annotations.pseudocode.function_compile import (
    strip_ansi_codes, normalize_quotes, normalize_path_in_message
)
from ghidra_annotations.annotations.pseudocode.config_defines import (
    config_define_flags
)


def kill_group(pid):
    """Kill a process group; False when it has gone already."""
    try:
        os.killpg(pid, signal.SIGKILL)
    except OSError:
        return False
    return True


def run_process_group(cmd, timeout):
    """subprocess.run for a tool that starts workers of its own (cppcheck -j).

    On a timeout subprocess.run kills only the tool, not its workers. Here the
    tool's whole process group is killed before TimeoutExpired is raised.
    """
    with subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                          text=True, start_new_session=True) as proc:
        try:
            stdout, stderr = proc.communicate(timeout=timeout)
        except BaseException:
            kill_group(proc.pid)
            raise
    return subprocess.CompletedProcess(cmd, proc.returncode, stdout, stderr)


# =============================================================================
# Constants
# =============================================================================

# File extensions eligible for static analysis (in priority order)
# Excludes .mmx and .byval variants which are assembly wrappers
_ANALYZABLE_EXTENSIONS = (
    '.keep.cpp', '.keep.c',
    '.cpp', '.c',
)

# Base compiler flags shared with static analysis tools
# (subset of DEFAULT_COMPILE_FLAGS relevant to parsing, not warnings)
_BASE_ANALYSIS_FLAGS = [
    '-m32',
    '-mmmx',
    '-fasm-blocks',
    '-std=gnu++11',
]

def _clang_include_flags(include_dir):
    """-I flags the build compiles a function with: the headers and the shims.

    nocturne.h pulls in shim_config.h and the shim headers through
    __has_include, so a keep calling a shim hook does not compile without the
    shims directory, and clang analyzes nothing in a file that fails to compile.
    """
    flags = ['-I', include_dir]
    shims_dir = os.path.join(os.path.dirname(include_dir), 'shims')
    if os.path.isdir(shims_dir):
        flags += ['-I', shims_dir]
    return flags


# Functions that never return. Marking them noreturn in Ghidra breaks its other
# analysis, so only the analyzer is told: without it every `if (!p)
# displayErrorAndQuit(...)` guard leaves a path on which p is null.
_FATAL_PROTOTYPE_RE = re.compile(r'^(\w.*_(?:displayErrorAndQuit|ExitProcess)_FUN_[0-9a-f]{8}\(.*\))[^)]*;\s*$')


def _analyzer_hint_lines(include_dir):
    """The program's fatal prototypes, redeclared analyzer_noreturn."""
    lines = []
    prototypes_dir = os.path.join(include_dir, 'prototypes')
    if os.path.isdir(prototypes_dir):
        for name in sorted(os.listdir(prototypes_dir)):
            with open(os.path.join(prototypes_dir, name), encoding='utf-8', errors='replace') as f:
                for line in f:
                    match = _FATAL_PROTOTYPE_RE.match(line)
                    if match:
                        lines.append(match.group(1) + ' __attribute__((analyzer_noreturn));')
    return lines


def _analyzer_hint_flags(include_dir):
    """-include of a header telling the analyzer which functions never return.

    The header includes nocturne.h first, so the redeclarations follow the
    prototypes they repeat. It is named by its content, so parallel runs
    share one file and a changed program gets a new one.
    """
    lines = _analyzer_hint_lines(include_dir)
    if not lines:
        return []
    text = '#pragma once\n#include "nocturne.h"\n' + '\n'.join(lines) + '\n'
    digest = hashlib.sha1(text.encode('utf-8')).hexdigest()[:16]
    path = os.path.join(tempfile.gettempdir(), 'analyzer_hints_%s.h' % digest)
    if not os.path.exists(path):
        with tempfile.NamedTemporaryFile('w', dir=os.path.dirname(path), delete=False,
                                         suffix='.h', encoding='utf-8') as f:
            f.write(text)
        os.replace(f.name, path)
    return ['-include', path]


_COMPILE_ERROR_RE = re.compile(r'^[^:\n]+:\d+:(?:\d+:)?\s*(?:fatal )?error:\s*(.*)$', re.MULTILINE)


# Tool name constants
TOOL_CLANG_ANALYZER = 'clang_analyzer'
TOOL_CPPCHECK = 'cppcheck'
TOOL_CLANG_TIDY = 'clang_tidy'

ALL_TOOLS = [TOOL_CLANG_ANALYZER, TOOL_CPPCHECK, TOOL_CLANG_TIDY]

# Tool binary names
_TOOL_BINARIES = {
    TOOL_CLANG_ANALYZER: DEFAULT_COMPILER,  # clang++ --analyze
    TOOL_CPPCHECK: 'cppcheck',
    TOOL_CLANG_TIDY: 'clang-tidy',
}


# =============================================================================
# Tool Availability
# =============================================================================

def check_tool_available(tool_name):
    """Check if a static analysis tool binary is available.

    Args:
        tool_name: One of TOOL_CLANG_ANALYZER, TOOL_CPPCHECK, TOOL_CLANG_TIDY

    Returns:
        True if the tool is available, False otherwise
    """
    binary = _TOOL_BINARIES.get(tool_name)
    if not binary:
        return False

    try:
        result = subprocess.run([binary, '--version'], capture_output=True, timeout=5, check=False)
        return result.returncode == 0
    except (FileNotFoundError, subprocess.TimeoutExpired):
        return False


# =============================================================================
# File Selection
# =============================================================================

def get_analyzable_cpp_path(json_path):
    """Get the .cpp/.keep.cpp file path for static analysis from a JSON path.

    Picks the highest-priority analyzable file, skipping .mmx and .byval variants.

    Args:
        json_path: Path to the function's .json file

    Returns:
        Tuple of (cpp_path, variant) where variant is 'keep' or 'raw',
        or (None, None) if no analyzable file exists
    """
    base_path = json_path[:-5]  # Remove '.json'

    for ext in _ANALYZABLE_EXTENSIONS:
        path = base_path + ext
        if os.path.exists(path):
            variant = 'keep' if '.keep.' in ext else 'raw'
            return (path, variant)

    return (None, None)


# =============================================================================
# Output Parsing
# =============================================================================

def parse_clang_analyzer_output(stderr):
    """Parse clang static analyzer output into structured diagnostics.

    The analyzer emits diagnostics in the same file:line:col: level: message
    format as clang errors. We capture warnings and group note lines with
    their parent warning.

    Args:
        stderr: Standard error output from clang --analyze

    Returns:
        List of diagnostic dicts with line, column, message, checker, path_notes
    """
    diagnostics = []
    if not stderr:
        return diagnostics

    pattern = re.compile(
        r'^([^:]+):(\d+):(?:(\d+):)?\s*(warning|error|note):\s*(.*)$',
        re.MULTILINE
    )

    for match in pattern.finditer(stderr):
        line = int(match.group(2))
        column = int(match.group(3)) if match.group(3) else 0
        msg_type = match.group(4).lower()
        message = match.group(5).strip()

        if msg_type in ('warning', 'error'):
            # Extract checker name from [checker.name] suffix
            checker = ''
            checker_match = re.search(r'\[([a-zA-Z][a-zA-Z0-9._-]*)\]$', message)
            if checker_match:
                checker = checker_match.group(1)
                message = message[:checker_match.start()].strip()

            diagnostics.append({
                'line': line,
                'column': column,
                'message': message,
                'checker': checker,
                'path_notes': [],
            })
        elif msg_type == 'note' and diagnostics:
            diagnostics[-1]['path_notes'].append({
                'line': line,
                'message': message,
            })

    return diagnostics


def parse_cppcheck_output(stderr):
    """Parse cppcheck output into structured diagnostics.

    Uses the custom template format:
    file:line:column: severity: message [id]

    Args:
        stderr: Standard error output from cppcheck

    Returns:
        List of diagnostic dicts with line, column, message, severity, check_id
    """
    diagnostics = []
    if not stderr:
        return diagnostics

    pattern = re.compile(
        r'^([^:]+):(\d+):(\d+):\s*(\w+):\s*(.*?)\s*\[(\w+)\]\s*$',
        re.MULTILINE
    )

    for match in pattern.finditer(stderr):
        line = int(match.group(2))
        column = int(match.group(3))
        severity = match.group(4)
        message = match.group(5).strip()
        check_id = match.group(6)

        diagnostics.append({
            'line': line,
            'column': column,
            'message': message,
            'severity': severity,
            'check_id': check_id,
        })

    return diagnostics


def parse_clang_tidy_output(stdout):
    """Parse clang-tidy output into structured diagnostics.

    Output format: file:line:col: warning: message [check-name]

    Args:
        stdout: Standard output from clang-tidy

    Returns:
        List of diagnostic dicts with line, column, message, check_name
    """
    diagnostics = []
    if not stdout:
        return diagnostics

    pattern = re.compile(
        r'^([^:]+):(\d+):(?:(\d+):)?\s*(warning|error):\s*(.*)$',
        re.MULTILINE
    )

    for match in pattern.finditer(stdout):
        line = int(match.group(2))
        column = int(match.group(3)) if match.group(3) else 0
        message = match.group(5).strip()

        # Extract check name from the [check-name] suffix. clang-tidy aliases a
        # single diagnostic under several comma-separated checks (e.g.
        # `[bugprone-signed-char-misuse,cert-str34-c]`); the comma must be in the
        # character class or the whole tag fails to match and check_name comes
        # back empty (leaving the tag stranded in the message). Store the primary
        # (first-listed) check as check_name.
        check_name = ''
        check_match = re.search(r'\[([a-zA-Z][a-zA-Z0-9._,-]*)\]$', message)
        if check_match:
            check_name = check_match.group(1).split(',')[0].strip()
            message = message[:check_match.start()].strip()

        diagnostics.append({
            'line': line,
            'column': column,
            'message': message,
            'check_name': check_name,
        })

    return diagnostics


# =============================================================================
# Per-File Analysis Functions
# =============================================================================

class ToolError(Exception):
    """A tool ran and says nothing about the file."""


def _failure(tool, proc):
    """The ToolError of a run that exited with an error, by the first line it printed."""
    # cppcheck prints its usage errors to stdout
    text = strip_ansi_codes(proc.stderr).strip() or strip_ansi_codes(proc.stdout).strip()
    return ToolError('%s failed: %s' % (tool, text.split('\n')[0] or 'exit %d' % proc.returncode))


def _result(run, timeout, missing):
    """The result dict of a tool's run() -> diagnostics, with the error that kept it from finishing.

    `missing` is the error when the tool is not installed.
    """
    result = {'diagnostics': [], 'diagnostic_count': 0, 'error': None}
    try:
        result['diagnostics'] = run()
        result['diagnostic_count'] = len(result['diagnostics'])
    except ToolError as e:
        result['error'] = str(e)
    except subprocess.TimeoutExpired:
        result['error'] = 'Analysis timed out after %ds' % timeout
    except FileNotFoundError:
        result['error'] = missing
    except (OSError, UnicodeDecodeError) as e:
        result['error'] = 'Analysis error: %s' % str(e)
    return result


def _readable(text, repo_dir):
    """A tool's output without colors, its quotes plain and its paths relative to the repo."""
    text = normalize_quotes(strip_ansi_codes(text))
    return normalize_path_in_message(text, repo_dir) if repo_dir else text


def _clang_analyzer_command(cpp_path, include_dir, compiler, deep):
    max_loop, inline_depth, max_nodes = ('4', '5', '150000') if deep else ('2', '2', '25000')
    # --analyzer-no-default-checks, not -analyzer-disable-all-checks: the
    # latter silences every checker, including the ones enabled after it.
    return [
        compiler, '--analyze', '--analyzer-no-default-checks',
        '-Xanalyzer', '-analyzer-output=text',
        '-Xanalyzer', '-analyzer-checker=core',
        '-Xanalyzer', '-analyzer-checker=deadcode',
        '-Xanalyzer', '-analyzer-checker=security',
        '-Xanalyzer', '-analyzer-max-loop', '-Xanalyzer', max_loop,
        '-Xanalyzer', '-analyzer-inline-max-stack-depth', '-Xanalyzer', inline_depth,
        '-Xanalyzer', '-analyzer-config', '-Xanalyzer', 'max-nodes=' + max_nodes,
        *_BASE_ANALYSIS_FLAGS,
        '-x', 'c++',  # Force C++ mode even for .c files
        '-Wno-everything',
        '-fno-diagnostics-color',
        *_clang_include_flags(include_dir), *_analyzer_hint_flags(include_dir), cpp_path]


def run_clang_analyzer(cpp_path, include_dir, compiler=DEFAULT_COMPILER,
                       timeout=300, repo_dir=None, deep=False):
    """Run clang static analyzer on a single .cpp file.

    Uses core, deadcode, and security checkers. Skips unix, osx, cplusplus
    checkers which produce excessive noise on decompiled code.

    Args:
        cpp_path: Path to the .cpp file
        include_dir: Path to include directory for -I flag
        compiler: Clang compiler binary
        timeout: Analysis timeout in seconds
        repo_dir: Optional repo root for normalizing paths
        deep: If True, use deeper analysis (more nodes, higher inline depth)

    Returns:
        Dict with diagnostics list, diagnostic_count, and error
    """
    def run():
        proc = subprocess.run(_clang_analyzer_command(cpp_path, include_dir, compiler, deep),
                              capture_output=True, text=True, timeout=timeout, check=False)
        stderr = _readable(proc.stderr, repo_dir)
        # clang analyzes nothing in a file that fails to compile, so a compile
        # error is a failed run, not a finding. A driver error (`error:
        # unknown argument`) has no file:line; it fails the run the same way.
        compile_error = _COMPILE_ERROR_RE.search(stderr)
        if compile_error:
            raise ToolError('Does not compile: %s' % compile_error.group(1).strip())
        if proc.returncode != 0:
            raise _failure('Analyzer', proc)
        return parse_clang_analyzer_output(stderr)

    return _result(run, timeout, "Compiler '%s' not found" % compiler)


# Skips style and information checks, which produce enormous noise on decompiled code
_CPPCHECK_FLAGS = [
    '--enable=warning,performance,portability',
    '--std=c++11',
    '--quiet',
    '--template={file}:{line}:{column}: {severity}: {message} [{id}]',
    '--suppress=missingIncludeSystem',
    '--suppress=missingInclude',
    '--suppress=unknownMacro',
    '--suppress=syntaxError',
    '--suppress=preprocessorErrorDirective',
    '--suppress=unmatchedSuppression',
]


def run_cppcheck(cpp_path, include_dir, timeout=120, repo_dir=None, deep=False):
    """Run cppcheck on a single .cpp file.

    Enables warning, performance, and portability checks. Skips style and
    information checks which produce enormous noise on decompiled code.

    Args:
        cpp_path: Path to the .cpp file
        include_dir: Path to include directory for -I flag
        timeout: Analysis timeout in seconds
        repo_dir: Optional repo root for normalizing paths
        deep: If True, use deeper analysis (no valueflow time limit)

    Returns:
        Dict with diagnostics list, diagnostic_count, and error
    """
    def run():
        cmd = ['cppcheck', *_CPPCHECK_FLAGS, *config_define_flags(os.path.dirname(include_dir))]
        if deep:
            # Deep mode: include headers for full type resolution (slow)
            cmd += ['-I', include_dir]
        # Quick mode: skip -I entirely — 136K lines of headers cause
        # cppcheck to take 40s+ per file. Without type info cppcheck
        # is limited but finishes instantly.
        proc = subprocess.run([*cmd, cpp_path], capture_output=True, text=True, timeout=timeout, check=False)
        # Findings leave the exit code 0
        if proc.returncode != 0:
            raise _failure('cppcheck', proc)
        return parse_cppcheck_output(_readable(proc.stderr, repo_dir))

    return _result(run, timeout, "cppcheck not found")


def _cppcheck_results(output, repo_dir):
    """{absolute source path: its diagnostics} from a cppcheck batch's output."""
    results = {}
    pattern = re.compile(
        r'^([^:]+):(\d+):(\d+):\s*(\w+):\s*(.*?)\s*\[(\w+)\]\s*$',
        re.MULTILINE
    )

    for match in pattern.finditer(output):
        filepath, line, column, severity, message, check_id = match.groups()

        # Normalize filepath to match input paths. With repo_dir the
        # message paths were made repo-relative above, so they resolve
        # against the repo, not the process's working directory.
        filepath = os.path.abspath(os.path.join(repo_dir or '', filepath))

        if filepath not in results:
            results[filepath] = {
                'diagnostics': [],
                'diagnostic_count': 0,
                'error': None,
            }

        results[filepath]['diagnostics'].append({
            'line': int(line),
            'column': int(column),
            'message': message.strip(),
            'severity': severity,
            'check_id': check_id,
        })
        results[filepath]['diagnostic_count'] = len(
            results[filepath]['diagnostics'])
    return results


def run_cppcheck_batch(cpp_paths, include_dir, num_threads=8, timeout=None,
                       repo_dir=None):
    """Run cppcheck on all files in a single batch process with -j threads.

    Runs all files in a single cppcheck invocation with -j for parallelism.
    Each file still takes ~40s of CPU for header parsing, but -j lets
    multiple files run concurrently.

    Args:
        cpp_paths: List of .cpp file paths to analyze
        include_dir: Path to include directory for -I flag
        num_threads: Number of cppcheck threads (-j flag)
        timeout: Overall timeout in seconds (default: 60s per file / threads, min 300s)
        repo_dir: Optional repo root for normalizing paths

    Returns:
        Dict mapping cpp_path -> result dict (only files with diagnostics),
        or None if the batch did not finish (timeout or error).
    """
    if not cpp_paths:
        return {}

    if timeout is None:
        # ~60s per file / num_threads, with a generous minimum
        timeout = max(300, (len(cpp_paths) * 60) // max(num_threads, 1))

    filelist_path = build_dir = None
    try:
        # Write file list to temp file (avoids command line length limits)
        with tempfile.NamedTemporaryFile(mode='w', suffix='.txt',
                                         delete=False) as f:
            filelist_path = f.name
            for p in cpp_paths:
                f.write(p + '\n')

        build_dir = tempfile.mkdtemp(prefix='cppcheck_cache_')

        cmd = [
            'cppcheck',
            '-j', str(num_threads),
            '--cppcheck-build-dir=%s' % build_dir,
            *_CPPCHECK_FLAGS,
            '-I', include_dir,
            '--file-list=%s' % filelist_path,
        ]
        cmd += config_define_flags(os.path.dirname(include_dir))

        proc = run_process_group(cmd, timeout)

        if proc.returncode != 0:
            raise _failure('cppcheck', proc)
        results = _cppcheck_results(_readable(proc.stderr, repo_dir), repo_dir)

        # Also try matching with original (non-absolute) paths
        abs_to_orig = {os.path.abspath(p): p for p in cpp_paths}
        normalized = {}
        for filepath, result in results.items():
            orig = abs_to_orig.get(filepath, filepath)
            normalized[orig] = result

        return normalized

    except subprocess.TimeoutExpired:
        log_info("Cppcheck batch timed out after %ds" % timeout)
        return None
    except (OSError, UnicodeDecodeError, ToolError) as e:
        log_info("Cppcheck batch error: %s" % str(e))
        return None
    finally:
        # Cleanup temp files
        if filelist_path and os.path.exists(filelist_path):
            os.unlink(filelist_path)
        if build_dir:
            shutil.rmtree(build_dir, ignore_errors=True)


# Allowlist only the four checks the suspect mapper actually consumes
# (see WHITELIST in static_analysis_suspects.py). Every other bugprone-*/
# cert-* diagnostic is discarded downstream, so enabling the full families
# just runs hundreds of matchers over the header AST for nothing — that
# traversal, not parsing, was ~4s of the ~4.8s per-file clang-tidy cost.
# Restricting to these four is output-identical and ~5x faster. Each CAN
# surface a mis-typed param/var/field; cert-str34-c is clang-tidy's alias
# for bugprone-signed-char-misuse and need not be listed separately.
_TIDY_CHECKS = ','.join([
    '-*',
    'bugprone-swapped-arguments',
    'bugprone-integer-division',
    'bugprone-signed-char-misuse',
    'cert-flp30-c',
])


def run_clang_tidy(cpp_path, include_dir, timeout=180, repo_dir=None):
    """Run clang-tidy on a single .cpp file.

    Enables bugprone-* and cert-* checks with noisy checks disabled.
    Does not enable clang-analyzer-* checks (those are covered by the
    standalone clang static analyzer run).

    Args:
        cpp_path: Path to the .cpp file
        include_dir: Path to include directory for -I flag
        timeout: Analysis timeout in seconds
        repo_dir: Optional repo root for normalizing paths

    Returns:
        Dict with diagnostics list, diagnostic_count, and error
    """
    def run():
        cmd = [
            'clang-tidy', '--checks=%s' % _TIDY_CHECKS, '--quiet', cpp_path, '--',
            *_BASE_ANALYSIS_FLAGS,
            '-x', 'c++',  # Force C++ mode even for .c files
            '-Wno-everything',
            *_clang_include_flags(include_dir)]
        proc = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, check=False)
        diagnostics = parse_clang_tidy_output(_readable(proc.stdout, repo_dir))
        # Compiler diagnostics are not lint findings. A compile error fails the
        # run, though clang-tidy still checks what it could parse.
        findings = [d for d in diagnostics if not d['check_name'].startswith('clang-diagnostic')]
        if proc.returncode != 0 and len(findings) == len(diagnostics):
            raise _failure('clang-tidy', proc)
        return findings

    return _result(run, timeout, "clang-tidy not found")


# =============================================================================
# Per-Function Analysis (bundles all tools)
# =============================================================================

def _make_tool_runners(deep=False):
    """Build tool runner map with the given analysis depth."""
    return {
        TOOL_CLANG_ANALYZER: lambda cpp, inc, repo: run_clang_analyzer(
            cpp, inc, repo_dir=repo, deep=deep,
            timeout=300 if deep else 30),
        TOOL_CPPCHECK: lambda cpp, inc, repo: run_cppcheck(
            cpp, inc, repo_dir=repo, deep=deep,
            timeout=300 if deep else 30),
        TOOL_CLANG_TIDY: lambda cpp, inc, repo: run_clang_tidy(
            cpp, inc, repo_dir=repo, timeout=300 if deep else 30),
    }


def analyze_single_function(cpp_path, include_dir, tools, repo_dir=None,
                            deep=False):
    """Run all specified static analysis tools on a single .cpp file.

    Args:
        cpp_path: Path to the .cpp file
        include_dir: Path to include directory
        tools: List of tool names to run
        repo_dir: Optional repo root for normalizing paths
        deep: If True, use deeper analysis settings

    Returns:
        Dict mapping tool_name -> result dict
    """
    runners = _make_tool_runners(deep=deep)
    results = {}
    for tool in tools:
        runner = runners.get(tool)
        if runner:
            results[tool] = runner(cpp_path, include_dir, repo_dir)
    return results
