#!/usr/bin/env python3
"""
Verify that generated headers are compilable.

This script attempts to compile each header file to check for:
- Missing type definitions
- Wrong declaration order
- Missing includes
- Syntax errors

Usage:
    python verify_headers.py <include_dir> [--verbose] [--stop-on-error]

Example:
    python verify_headers.py annotations/nocedit.exe/pseudocode/include
"""

import argparse
import os
import sys
import tempfile

from compile_check import DEFAULT_COMPILER, check_files, compile_file, under


def find_header_files(include_dir, skip_dirs=None, skip_files=None, only_dirs=None):
    """All .h files under include_dir, sorted.

    Args:
        include_dir: Base include directory
        skip_dirs: Directories to leave out (e.g., ['constants', 'globals'])
        skip_files: File names to leave out (e.g., ['nocturne.h'])
        only_dirs: If given, only headers inside these directories, which leaves
            out the aggregate headers at the top level
    """
    skip_dirs = skip_dirs or []
    skip_files = skip_files or []
    headers = []
    for root, _dirs, files in os.walk(include_dir):
        rel_root = os.path.relpath(root, include_dir)
        if (only_dirs and not under(rel_root, only_dirs)) or under(rel_root, skip_dirs):
            continue
        headers += [os.path.join(root, f) for f in files if f.endswith('.h') and f not in skip_files]
    return sorted(headers)


def compile_header(header_path, include_dir, compiler=DEFAULT_COMPILER):
    """Try to compile a single header file, through a C++ file that includes it.

    Returns:
        Tuple of (success, error_message)
    """
    with tempfile.NamedTemporaryFile(mode='w', suffix='.cpp', delete=False) as f:
        f.write('#include "%s"\n' % os.path.relpath(header_path, include_dir))
        f.write('int main(void) { return 0; }\n')
        temp_file = f.name

    try:
        return compile_file(temp_file, include_dir, compiler, timeout=30)
    finally:
        os.unlink(temp_file)


def verify_headers(include_dir, verbose=False, stop_on_error=False, compiler=DEFAULT_COMPILER, max_workers=4,
                   skip_dirs=None, skip_files=None, only_dirs=None):
    """Verify all headers in the include directory.

    Headers compile in parallel unless stop_on_error asks for one at a time;
    either way they are reported in path order.

    Returns:
        Tuple of (passed_count, failed_count, failed_headers)
    """
    headers = find_header_files(include_dir, skip_dirs, skip_files, only_dirs)

    if not headers:
        print("No header files found in %s" % include_dir)
        return (0, 0, [])

    print("Found %d header files to verify" % len(headers))
    print("Using compiler: %s" % compiler)
    print("-" * 60)

    return check_files(headers, include_dir, lambda path: compile_header(path, include_dir, compiler),
                       verbose, stop_on_error, max_workers)


def main(argv=None):
    parser = argparse.ArgumentParser(
        description='Verify that generated headers are compilable'
    )
    parser.add_argument(
        'include_dir',
        help='Path to the include directory'
    )
    parser.add_argument(
        '-v', '--verbose',
        action='store_true',
        help='Print verbose output (show OK headers and error details)'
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
        help='Show full error output for failed headers at the end'
    )
    parser.add_argument(
        '--skip-dir',
        action='append',
        default=[],
        metavar='DIR',
        help='Skip headers in this directory (can be used multiple times)'
    )
    parser.add_argument(
        '--skip-file',
        action='append',
        default=[],
        metavar='FILE',
        help='Skip this file (can be used multiple times)'
    )
    parser.add_argument(
        '--skip-aggregates',
        action='store_true',
        help='Skip aggregate headers (constants.h, globals.h, nocturne.h) that may timeout'
    )
    parser.add_argument(
        '--only-dir',
        action='append',
        default=[],
        metavar='DIR',
        help='Only test headers in this directory (can be used multiple times)'
    )

    args = parser.parse_args(argv)

    if not os.path.isdir(args.include_dir):
        print("Error: %s is not a directory" % args.include_dir)
        return 1

    skip_files = args.skip_file
    if args.skip_aggregates:
        skip_files += ['constants.h', 'globals.h', 'nocturne.h']

    passed, failed, failed_headers = verify_headers(
        args.include_dir,
        verbose=args.verbose,
        stop_on_error=args.stop_on_error,
        compiler=args.compiler,
        max_workers=args.jobs,
        skip_dirs=args.skip_dir,
        skip_files=skip_files,
        only_dirs=args.only_dir
    )

    print("-" * 60)
    print("Results: %d passed, %d failed" % (passed, failed))

    if not failed:
        print("\nAll headers compiled successfully!")
        return 0

    print("\nFailed headers:")
    for rel_path, _ in failed_headers:
        print("  - %s" % rel_path)

    if args.show_errors:
        print("\n" + "=" * 60)
        print("DETAILED ERRORS")
        print("=" * 60)
        for rel_path, error in failed_headers:
            print("\n--- %s ---" % rel_path)
            print(error or "(no error message)")
    return 1


if __name__ == '__main__':
    sys.exit(main())
