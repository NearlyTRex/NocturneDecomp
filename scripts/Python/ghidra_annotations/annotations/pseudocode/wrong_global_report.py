# Report of the globals the pseudocode names that Ghidra's own references do not

import glob
import json
import os
import re
from collections import Counter
from dataclasses import dataclass
from ghidra_annotations.annotations.pseudocode.report_common import heading, write_report


# g_Foo, DAT_addr, INT_addr and the like
GLOBAL_NAME_RE = re.compile(r'\b(g_[A-Za-z_][A-Za-z0-9_]*'
                            r'|(?:DAT|INT|UINT|FLOAT|DOUBLE|BYTE|SHORT|LONG)_[0-9a-fA-F]+)\b')
# A function's code, the file the build uses first
SOURCE_EXTENSIONS = ('.keep.cpp', '.keep.c', '.cpp', '.c')


@dataclass(frozen=True)
class Issue:
    """A function whose code names globals it has no reference to."""
    func_name: str
    vfile: str
    is_keep: bool
    # {global: the lines it is used on}
    suspicious: dict


def _json_globals(data):
    """The base names of a function record's globals: g_Foo of g_Foo.bar, g_Foo[3] and g_Foo+4.

    They come from Ghidra's reference analysis, the most complete source: it is
    not truncated like .asm headers, nor limited to 3 comments a line like .asm
    annotations."""
    return {re.split(r'[.\[+]', g['name'])[0] for g in data.get('globals', []) if g.get('name')}


def _cpp_globals(cpp_path):
    """{global: the lines it is used on} in a .cpp, its header comments left out."""
    with open(cpp_path, encoding="utf-8") as f:
        code = [(line_no, line) for line_no, line in enumerate(f, 1) if not line.startswith(('//', '#'))]
    found = {}
    for line_no, line in code:
        for name in GLOBAL_NAME_RE.findall(line):
            found.setdefault(name, []).append(line_no)
    return found


def _function_sources(pseudocode_src_dir):
    """(.json path, code path) of each function that has code, .mmx and .byval variants left out."""
    for json_path in sorted(glob.glob(os.path.join(pseudocode_src_dir, '**', '*.json'), recursive=True)):
        base_path = json_path[:-len('.json')]
        cpp_path = next((base_path + ext for ext in SOURCE_EXTENSIONS if os.path.isfile(base_path + ext)), None)
        if cpp_path and '.mmx.' not in cpp_path and '.byval.' not in cpp_path:
            yield json_path, cpp_path


def _find_issue(json_path, cpp_path, pseudocode_src_dir):
    """The Issue with a function, or None if every global its code names is one it references."""
    with open(json_path, encoding="utf-8") as f:
        data = json.load(f)
    referenced = _json_globals(data)
    # Constants are resolved by value, not address. (String literals, s_*,
    # never match the global pattern at all.)
    suspicious = {name: line_nos for name, line_nos in _cpp_globals(cpp_path).items()
                  if name not in referenced and not name.startswith(('FLOAT_', 'DOUBLE_'))}
    if not suspicious:
        return None
    fallback = os.path.basename(json_path)[:-len('.json')]
    return Issue(data.get('function', {}).get('name', fallback),
                 os.path.dirname(os.path.relpath(cpp_path, pseudocode_src_dir)), '.keep.' in cpp_path, suspicious)


def _overview_lines(issues):
    """The globals most often in question, and how many .keep and raw files have any."""
    if not issues:
        return ["  No suspicious global resolutions detected.", ""]
    counts = Counter(name for issue in issues for name in issue.suspicious)
    lines = ["  Most commonly misresolved globals:",
             *("    %-50s %d functions" % row for row in counts.most_common(20)), ""]
    keep = sum(issue.is_keep for issue in issues)
    if keep:
        lines.append("  .keep files with issues: %d (these need manual review)" % keep)
    if keep < len(issues):
        lines.append("  Raw .cpp files with issues: %d" % (len(issues) - keep))
    return [*lines, ""]


def _issue_lines(issue):
    lines = ["-" * 100,
             "%s  %s  (%d suspicious globals)" % (
                 issue.func_name, "[.keep]" if issue.is_keep else "[.cpp]", len(issue.suspicious)),
             "  File: %s" % issue.vfile,
             ""]
    for name, line_nos in sorted(issue.suspicious.items()):
        shown = [str(line_no) for line_no in line_nos[:5]] + ['...'] * (len(line_nos) > 5)
        lines += ["  %s" % name, "    Used at lines: %s" % ', '.join(shown),
                  "    NOT found in function reference list", ""]
    return lines


def generate_wrong_global_report(pseudocode_src_dir, output_path):
    """Detect potential wrong global symbol resolution from Watcom 1-based indexing.

    For each function, compares the globals its code names against Ghidra's
    references. Globals that appear in the code but not in the references may
    indicate the decompiler resolved a memory access to the wrong overlapping
    global due to Watcom's 1-based array indexing shifting the base address.

    The references are reliable (Ghidra labels based on exact address), while
    the decompiler may pick a different overlapping global.

    Args:
        pseudocode_src_dir: Directory containing pseudocode src/ tree
        output_path: Directory to write the report
    """
    sources = list(_function_sources(pseudocode_src_dir))
    issues = [issue for issue in (_find_issue(*paths, pseudocode_src_dir) for paths in sources) if issue]

    lines = heading("WRONG GLOBAL SYMBOL RESOLUTION REPORT")
    lines += ["Detects potential Watcom 1-based indexing bugs where the decompiler resolves",
              "a memory access to the wrong overlapping global. Globals that appear in the",
              ".cpp pseudocode but NOT in the function's JSON reference list are flagged as",
              "suspicious, since the reference list uses exact address resolution.",
              ""]
    lines += heading("SUMMARY", "-")
    lines += ["  Functions checked: %d" % len(sources),
              "  Functions with suspicious globals: %d" % len(issues),
              "  Total suspicious global references: %d" % sum(len(i.suspicious) for i in issues),
              ""]
    lines += _overview_lines(issues)
    if issues:
        lines += heading("DETAILED FINDINGS")
    # .keep files first (higher priority), then those with the most suspicious globals
    for issue in sorted(issues, key=lambda i: (not i.is_keep, -len(i.suspicious), i.func_name)):
        lines += _issue_lines(issue)

    write_report(os.path.join(output_path, "wrong_global_resolution.txt"), '\n'.join(lines),
                  "wrong global resolution report")
