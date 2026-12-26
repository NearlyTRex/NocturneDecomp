#!/usr/bin/env python3
"""
Verify that generated globals cpp files are compilable.

This script attempts to compile each globals cpp file to check for:
- Missing type definitions
- Missing includes
- Syntax errors

Usage:
    python verify_globals.py <pseudocode_dir> [--verbose] [--stop-on-error]

Example:
    python verify_globals.py annotations/nocedit.exe/pseudocode
"""

import argparse
import os
import sys

from compile_check import DEFAULT_COMPILER, check_files, compile_file, under


def find_cpp_files(src_dir, skip_dirs=None, skip_files=None):
    """All .cpp files under src_dir, sorted, less skipped directories and file names."""
    skip_dirs = skip_dirs or []
    skip_files = skip_files or []
    cpp_files = []
    for root, _dirs, files in os.walk(src_dir):
        rel_root = os.path.relpath(root, src_dir)
        if under(rel_root, skip_dirs):
            continue
        cpp_files += [os.path.join(root, f) for f in files if f.endswith('.cpp') and f not in skip_files]
    return sorted(cpp_files)


def compile_cpp_file(cpp_path, include_dir, compiler=DEFAULT_COMPILER):
    """Try to compile a single cpp file.

    Returns:
        Tuple of (success, error_message)
    """
    return compile_file(cpp_path, include_dir, compiler, timeout=60)


def globals_dir(pseudocode_dir):
    return os.path.join(pseudocode_dir, 'src', 'globals')


def verify_globals(cpp_files, pseudocode_dir, compiler=DEFAULT_COMPILER, verbose=False, stop_on_error=False,
                   max_workers=4):
    """Verify globals cpp files of the pseudocode directory, as find_cpp_files lists them.

    Files compile in parallel unless stop_on_error asks for one at a time; either
    way they are reported in path order.

    Returns:
        Tuple of (passed_count, failed_count, failed_files)
    """
    src_dir, include_dir = globals_dir(pseudocode_dir), os.path.join(pseudocode_dir, 'include')

    if not cpp_files:
        print("No cpp files found in %s" % src_dir)
        return (0, 0, [])

    print("Found %d cpp files to verify" % len(cpp_files))
    print("Using compiler: %s" % compiler)
    print("Include dir: %s" % include_dir)
    print("-" * 60)

    return check_files(cpp_files, src_dir, lambda path: compile_cpp_file(path, include_dir, compiler),
                       verbose, stop_on_error, max_workers)


def main(argv=None):
    parser = argparse.ArgumentParser(
        description='Verify that generated globals cpp files are compilable'
    )
    parser.add_argument(
        'pseudocode_dir',
        help='Path to the pseudocode directory (contains src/globals/ and include/)'
    )
    parser.add_argument(
        '-v', '--verbose',
        action='store_true',
        help='Print verbose output (show OK files and error details)'
    )
    parser.add_argument(
        '-s', '--stop-on-error',
        action='store_true',
        help='Stop on first compilation error'
    )
    parser.add_argument(
        '-c', '--compiler',
        default=DEFAULT_COMPILER,
        help='Compiler to use (default: %s)' % DEFAULT_COMPILER
    )
    parser.add_argument(
        '-j', '--jobs',
        type=int,
        default=4,
        help='Number of parallel jobs (default: 4)'
    )
    parser.add_argument(
        '--show-errors',
        action='store_true',
        help='Show full error output for failed files at the end'
    )
    parser.add_argument(
        '--skip-dir',
        action='append',
        default=[],
        metavar='DIR',
        help='Skip files in this directory (can be used multiple times)'
    )
    parser.add_argument(
        '--skip-file',
        action='append',
        default=[],
        metavar='FILE',
        help='Skip this file (can be used multiple times)'
    )

    args = parser.parse_args(argv)

    include_dir = os.path.join(args.pseudocode_dir, 'include')
    globals_src_dir = globals_dir(args.pseudocode_dir)

    for required in (globals_src_dir, include_dir):
        if not os.path.isdir(required):
            print("Error: %s is not a directory" % required)
            return 1

    passed, failed, failed_files = verify_globals(
        find_cpp_files(globals_src_dir, args.skip_dir, args.skip_file),
        args.pseudocode_dir,
        compiler=args.compiler,
        verbose=args.verbose,
        stop_on_error=args.stop_on_error,
        max_workers=args.jobs
    )

    print("-" * 60)
    print("Results: %d passed, %d failed" % (passed, failed))

    if not failed:
        print("\nAll globals compiled successfully!")
        return 0

    print("\nFailed files:")
    for rel_path, _ in failed_files:
        print("  - %s" % rel_path)

    if args.show_errors:
        print("\n" + "=" * 60)
        print("DETAILED ERRORS")
        print("=" * 60)
        for rel_path, error in failed_files:
            print("\n--- %s ---" % rel_path)
            print(error or "(no error message)")
    return 1


if __name__ == '__main__':
    sys.exit(main())
