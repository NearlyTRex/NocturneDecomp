"""Compiling exported files one by one, and reporting those that fail."""

import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor

from module_loading import load_module

# By file, not through the ghidra_annotations package, whose __init__ imports
# the exporters and with them Ghidra's API.
_config = load_module('_compiler_config', os.path.join(
    os.path.dirname(os.path.abspath(__file__)), 'ghidra_annotations', 'annotations', 'pseudocode', 'compiler_config.py'))
DEFAULT_COMPILER = _config.DEFAULT_COMPILER
DEFAULT_COMPILE_FLAGS = _config.DEFAULT_COMPILE_FLAGS


def under(rel_root, dirs):
    """Whether a relative directory is one of `dirs` or inside one."""
    return any(rel_root == d or rel_root.startswith(d + os.sep) for d in dirs)


def compile_file(path, include_dir, compiler, timeout):
    """(success, error message) of compiling one C++ file."""
    cmd = [compiler] + DEFAULT_COMPILE_FLAGS + ['-I', include_dir, path]
    try:
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, check=False)
    except subprocess.TimeoutExpired:
        return (False, "Compilation timed out")
    except OSError as e:
        return (False, "Compiler '%s' could not run: %s" % (compiler, e))
    if result.returncode == 0:
        return (True, None)
    return (False, result.stderr.strip())


def parse_error_message(error_msg):
    """The error lines of a compiler's output, a missing type shortened to its name."""
    issues = []
    for line in error_msg.split('\n'):
        if 'error:' not in line.lower():
            continue
        match = re.search(r"unknown type name '(\w+)'", line)
        issues.append("Missing type: %s" % match.group(1) if match else line.strip())
    return issues or [error_msg[:200]]


def _print_outcome(rel_path, error, verbose):
    if error is not None:
        print("FAIL: %s" % rel_path)
    elif verbose:
        print("  OK: %s" % rel_path)
    if error is not None and verbose:
        for issue in parse_error_message(error)[:5]:
            print("      %s" % issue)


def check_files(paths, base_dir, check, verbose=False, stop_on_error=False, max_workers=4):
    """Run `check(path)` -> (success, error) on every file, and print each outcome.

    Files are checked in parallel unless stop_on_error asks for one at a time;
    either way they are reported in the order given, by their path in base_dir.

    Returns:
        Tuple of (passed_count, failed_count, failed_files)
    """
    passed = 0
    failed = []
    with ThreadPoolExecutor(max_workers=max(1, max_workers)) as executor:
        results = map(check, paths) if stop_on_error else executor.map(check, paths)
        for path, (success, error) in zip(paths, results):
            rel_path = os.path.relpath(path, base_dir)
            _print_outcome(rel_path, error, verbose)
            if success:
                passed += 1
                continue
            failed.append((rel_path, error))
            if stop_on_error:
                print("\nStopping on first error.")
                break
    return (passed, len(failed), failed)
