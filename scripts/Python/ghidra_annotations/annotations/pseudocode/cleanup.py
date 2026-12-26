# Cleanup utilities for pseudocode export
# Provides file deletion and directory cleanup

import os
from ghidra_annotations.util.log import log_info


def _is_exporter_output(file_path):
    """True if the file carries the exporter's "// Name: <func>" header.

    Used to identify extension-less files as ours before deleting them, so an
    unrelated file that happens to have no extension is left alone.
    """
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            return f.readline().startswith('// Name: ')
    except (OSError, UnicodeDecodeError):
        return False


# Paths (relative to pseudocode/) to skip during cleanup — hand-written
# or generated outside the exporter pipeline. May be nested.
PROTECTED_PATHS = ('shims', 'main', 'checks', 'tests')


def _is_protected(rel):
    rel = rel.replace(os.sep, '/')
    return any(rel == p or rel.startswith(p + '/') for p in PROTECTED_PATHS)


def _is_generated(file_path):
    """Whether a file is the exporter's to delete, not a manual override (.keep.cpp, .keep.h, etc.)."""
    name = os.path.basename(file_path).lower()
    if name.endswith(('.c', '.cpp', '.h', '.asm', '.json', '.pcode')):
        return '.keep.' not in name
    # Extension-less leftovers from older exporter runs that dropped
    # the file extension. Without this they can never be swept, so
    # they linger as orphans long after the function was renamed.
    return '.' not in name and _is_exporter_output(file_path)


def delete_pseudocode(path):
    """Delete all pseudocode files in the output directory.

    Args:
        path: Base directory containing the pseudocode folder
    """
    # Get pseudocode dir
    pseudocode_dir = os.path.join(path, "pseudocode")
    if not os.path.exists(pseudocode_dir):
        log_info("No pseudocode directory found - nothing to delete")
        return

    # Delete all pseudocode files
    deleted_count = 0
    log_info("Deleting all pseudocode files")
    for root, dirs, files in os.walk(pseudocode_dir):
        rel_root = os.path.relpath(root, pseudocode_dir)

        # Never descend into a protected directory
        rel_norm = '' if rel_root == '.' else rel_root.replace(os.sep, '/')
        dirs[:] = [
            d for d in dirs
            if not _is_protected(d if not rel_norm else rel_norm + '/' + d)
        ]

        for file in files:
            file_path = os.path.join(root, file)
            if not _is_generated(file_path):
                continue
            os.remove(file_path)
            log_info("Deleted file: %s" % os.path.relpath(file_path, pseudocode_dir))
            deleted_count += 1

    _remove_empty_dirs(pseudocode_dir)
    log_info("Deleted %d files" % deleted_count)


def _remove_empty_dirs(pseudocode_dir):
    """Remove the directories a cleanup emptied, protected paths aside."""
    for root, dirs, _files in os.walk(pseudocode_dir, topdown=False):
        for dir_name in dirs:
            rel_dir = os.path.relpath(os.path.join(root, dir_name), pseudocode_dir)
            if not _is_protected(rel_dir):
                _remove_if_empty(pseudocode_dir, rel_dir)


def _remove_if_empty(pseudocode_dir, rel_dir):
    dir_path = os.path.join(pseudocode_dir, rel_dir)
    try:
        if not os.listdir(dir_path):
            os.rmdir(dir_path)
            log_info("Removed empty directory: %s" % rel_dir)
    except OSError as error:
        log_info("Could not remove directory %s: %s" % (rel_dir, error))
