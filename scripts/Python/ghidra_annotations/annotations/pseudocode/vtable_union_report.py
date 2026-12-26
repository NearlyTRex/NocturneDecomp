# Report of the vtable calls whose union member does not fit the object's class

import glob
import os
import re
from collections import defaultdict
from ghidra_annotations.annotations.pseudocode.actor_cast_report import ancestor_chain, build_class_hierarchy
from ghidra_annotations.annotations.pseudocode.report_common import heading, write_report
from ghidra_annotations.util.log import log_info


def _parse_vtable_header_methods(vtable_header_path):
    """Parse a _vtable.h file to extract method names and their offsets."""
    methods = {}
    with open(vtable_header_path, encoding="utf-8") as f:
        for line in f:
            m = re.match(r'\s+\w+\*?\s+(\w+);\s*//\s*(0x[0-9a-fA-F]+)', line)
            if m:
                methods[int(m.group(2), 16)] = m.group(1)
    return methods


_UNION_MEMBER_NAMES = {
    '_ub': 'CDemonActor_vtable (base)',
    '_uc': 'CCharacter_vtable',
    '_ue': 'CEnemy_vtable',
    '_uh': 'CHero_vtable',
    '_uw': 'CWeapon_vtable',
}

# Where each union member's sub-vtable starts in the full vtable: CCharacter and
# CWeapon extend CDemonActor's 0xec bytes, CEnemy and CHero extend CCharacter's.
_UNION_MEMBER_BASES = {'_ub': 0, '_uc': 0xec, '_uw': 0xec, '_ue': 0x154, '_uh': 0x154}
_UNION_MEMBER_DEPTH_ORDER = ['_ue', '_uh', '_uc', '_uw', '_ub']
# The class whose vtable each union member is
_UNION_MEMBER_CLASSES = {'_ub': 'CDemonActor', '_uc': 'CCharacter', '_ue': 'CEnemy', '_uh': 'CHero', '_uw': 'CWeapon'}

_VTABLE_ACCESS_RE = re.compile(
    r'(\w+)'
    r'((?:->base|\.base|\)\.base|\))*)'
    r'\.vtable\._u([bcehw])'
)
# The method name after a union member, or after the base's
_SUB_METHOD_RE = re.compile(r'\)->_u(?:[bcehw])\)\.(\w+)\)')
_BASE_METHOD_RE = re.compile(r'\)->(\w+)\)')
# Constructors and assignments, which set a vtable and call nothing through it
_VTABLE_ASSIGN_RE = re.compile(r'vtable\._u\w\s*=\s*&|=\s*.*vtable\._u\w\s*;')


def _variable_types(content):
    """{variable: class} of the class pointers a function declares, this_ptr among them."""
    types = {m.group(2): m.group(1) for m in re.finditer(r'^\s+(C\w+)\s+\*\s*(\w+)\s*[;=]', content, re.MULTILINE)}
    this = re.search(r'\((\w+)\s+\*\s*this_ptr\b', content)
    return {'this_ptr': this.group(1), **types} if this else types


def _correct_member(method_maps, valid, used, method):
    """(the member to use, the method it has in the slot or None): the deepest
    member the class has, unless the slot's absolute offset says which one holds it."""
    members = [m for m in _UNION_MEMBER_DEPTH_ORDER if m in valid]
    slot = next((off for off, name in method_maps.get(used, {}).items() if name == method), None)
    if slot is not None:
        offset = _UNION_MEMBER_BASES[used] + slot
        for member in members:
            found = method_maps.get(member, {}).get(offset - _UNION_MEMBER_BASES[member])
            if found:
                return member, found
    return members[0], None


def _access_issue(line, access, var_types, hierarchy, method_maps):
    """The issue of a vtable access, None when its member fits the object's class or that is unknown."""
    var_name, used = access.group(1), '_u' + access.group(3)
    var_type = var_types.get(var_name)
    if var_name in ('base', 'ADJ', 'struct') or used == '_ub' or not var_type:
        return None
    chain = ancestor_chain(var_type, hierarchy)
    valid = {member for member, cls in _UNION_MEMBER_CLASSES.items() if cls in chain}
    if 'CDemonActor' not in chain or used in valid:
        return None

    rest = line[access.end():]
    found = _SUB_METHOD_RE.match(rest) or _BASE_METHOD_RE.match(rest)
    method = found.group(1) if found else None
    correct, correct_method = _correct_member(method_maps, valid, used, method)
    return {
        'var_name': var_name,
        'var_type': var_type,
        'union_used': used,
        'correct_member': correct,
        'method_shown': method,
        'method_correct': correct_method,
        'hierarchy_chain': ' -> '.join(chain),
    }


def _file_issues(path, hierarchy, method_maps):
    """The issues of a pseudocode file."""
    with open(path, encoding="utf-8") as f:
        content = f.read()
    if '.vtable._u' not in content:
        return []
    var_types = _variable_types(content)
    issues = [_access_issue(line, access, var_types, hierarchy, method_maps)
              for line in content.split('\n') if not _VTABLE_ASSIGN_RE.search(line)
              for access in _VTABLE_ACCESS_RE.finditer(line)]
    return [dict(issue, file=path) for issue in issues if issue]


def _grouped(issues, key):
    """[(key, its issues)], the keys with the most issues first."""
    groups = defaultdict(list)
    for issue in issues:
        groups[key(issue)].append(issue)
    return sorted(groups.items(), key=lambda item: -len(item[1]))


def _issue_line(issue):
    method = ""
    if issue['method_shown']:
        method = "  %s -> %s" % (issue['method_shown'], issue['method_correct'] or '?')
    return "    %-50s  %s on %-15s  used %s, need %s%s" % (
        os.path.basename(issue['file']).replace('.cpp', ''), issue['var_name'], issue['var_type'],
        issue['union_used'], issue['correct_member'], method)


def _collision_lines(method_maps, left, right):
    """The methods two members that start at the same offset have in each slot."""
    lines = ["  %-8s  %-30s  %-30s" % ("Offset", *("%s (%s)" % (_UNION_MEMBER_CLASSES[m], m) for m in (left, right))),
             "  " + "-" * 72]
    ours, theirs = method_maps.get(left, {}), method_maps.get(right, {})
    lines += ["  0x%-6x  %-30s  %-30s" % (_UNION_MEMBER_BASES[left] + rel, ours.get(rel, '-'), theirs.get(rel, '-'))
              for rel in sorted(ours.keys() | theirs.keys())]
    return [*lines, ""]


def _issue_lines(issues, pseudocode_src_dir, method_maps):
    """The issues counted by member, source file and type, then listed."""
    by_vfile = _grouped(issues, lambda issue: os.path.dirname(os.path.relpath(issue['file'], pseudocode_src_dir)))
    return [
        "  By union member used:",
        *("    %s (%s): %d" % (member, _UNION_MEMBER_NAMES[member], len(own))
          for member, own in sorted(_grouped(issues, lambda issue: issue['union_used']))),
        "",
        "  By source file:",
        *("    %-40s %d" % (vfile, len(own)) for vfile, own in by_vfile),
        "",
        "  By object type:",
        *("    %-25s %d  (%s)" % (vtype, len(own), own[0]['hierarchy_chain'])
          for vtype, own in _grouped(issues, lambda issue: issue['var_type'])),
        "",
        *heading("DETAILED FINDINGS"),
        *(line for vfile, own in by_vfile for line in (
            "  %s (%d)" % (vfile, len(own)),
            *map(_issue_line, sorted(own, key=lambda issue: os.path.basename(issue['file']))), "")),
        *heading("OFFSET COLLISION REFERENCE"),
        *_collision_lines(method_maps, '_uc', '_uw'),
        *_collision_lines(method_maps, '_ue', '_uh'),
    ]


def generate_vtable_union_mismatch_report(pseudocode_src_dir, output_path):
    """Detect wrong vtable union member accesses in pseudocode .cpp files.

    Scans all .cpp pseudocode files for vtable method calls that use a union member
    incompatible with the declared type of the object whose vtable is accessed.

    Args:
        pseudocode_src_dir: Directory containing pseudocode src/ tree
        output_path: Directory to write the report
    """
    # pseudocode_src_dir is like .../pseudocode/src
    headers_dir = os.path.join(os.path.dirname(pseudocode_src_dir), 'include', 'types', 'classes')
    if not os.path.isdir(headers_dir):
        log_info("Skipping vtable union mismatch report: headers dir not found")
        return

    hierarchy = build_class_hierarchy(headers_dir)
    log_info("Vtable union report: %d classes in hierarchy" % len(hierarchy))

    method_maps = {}
    for member, cls in _UNION_MEMBER_CLASSES.items():
        path = os.path.join(headers_dir, cls + '_vtable.h')
        if os.path.exists(path):
            method_maps[member] = _parse_vtable_header_methods(path)

    issues = []
    for path in sorted(glob.glob(os.path.join(pseudocode_src_dir, '**', '*.cpp'), recursive=True)):
        # A unit's folder is named after its source file
        if os.path.isfile(path):
            issues += _file_issues(path, hierarchy, method_maps)

    lines = [
        *heading("VTABLE UNION MEMBER MISMATCH REPORT"),
        "Pseudocode locations where a UActorVTable union member is incompatible",
        "with the declared type of the object whose vtable is accessed. When Ghidra",
        "picks the wrong union member, method names at overlapping offsets are resolved",
        "from the wrong vtable struct, producing misleading pseudocode.",
        "",
        *heading("SUMMARY", "-"),
        "  Total mismatches found: %d" % len(issues),
        "",
        *(_issue_lines(issues, pseudocode_src_dir, method_maps) if issues else ["  No mismatches detected."]),
    ]
    write_report(os.path.join(output_path, "vtable_union_mismatches.txt"), '\n'.join(lines),
                 "vtable union mismatch report", " (%d issues)" % len(issues))
