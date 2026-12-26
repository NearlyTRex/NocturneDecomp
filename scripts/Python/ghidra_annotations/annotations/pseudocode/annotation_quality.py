# Report of the names, parameters and types that still need annotation work

import os
import re
from collections import defaultdict
from ghidra_annotations.annotations.pseudocode.report_common import (
    fmt_num, heading, is_crt_or_entry, write_report
)

_UNNAMED_PARAM_RE = re.compile(r'^param_\d+$')

# The issues whose functions are listed apart when an override explains them, with
# their title there; and the overrides in the order they are listed
_OVERRIDABLE = (
    ('convention', "Wrong calling convention"),
    ('stack', "Unresolved stack params"),
    ('undefined', "Undefined types"),
)
_OVERRIDES = (
    ('keep', ".keep overrides"),
    ('mmx', "MMX functions"),
    ('byvalue', "by-value struct passing"),
)


def function_display_name(func):
    """Extract the meaningful part of a function name (without file prefix and address suffix).

    Names follow the pattern: {file_prefix}_{name}_FUN_{hex_addr}
    Returns the {name} part, or 'FUN_{hex_addr}' if there is no meaningful name.
    """
    name = func.get('function', {}).get('name', '')
    # Strip trailing _FUN_XXXXXXXX
    m = re.match(r'^(.+?)(_FUN_[0-9a-fA-F]+)$', name)
    if not m:
        return name
    prefix_and_name = m.group(1)
    fun_suffix = m.group(2)

    # Try to strip the virtual file prefix
    vfile = func.get('_virtual_file', '')
    if vfile:
        file_prefix = vfile.replace(os.sep, '_')
        if prefix_and_name == file_prefix:
            # Unnamed function: name is just file_prefix + _FUN_XXXX
            return fun_suffix[1:]  # Strip leading underscore -> 'FUN_XXXX'
        expected = file_prefix + '_'
        if prefix_and_name.startswith(expected):
            remainder = prefix_and_name[len(expected):]
            return remainder if remainder else fun_suffix[1:]
    return prefix_and_name


def is_unnamed_function(func):
    """Check if a function still has a Ghidra auto-generated name (FUN_XXXXXXXX).

    Detects both bare unnamed functions (file_prefix_FUN_XXXX) and class methods
    where only the class name is known but the method name is still auto-generated
    (file_prefix_ClassName_FUN_XXXX).
    """
    name = func.get('function', {}).get('name', '')
    vfile = func.get('_virtual_file', '')
    if not vfile:
        return bool(re.match(r'^FUN_[0-9a-fA-F]+$', name))

    file_prefix = vfile.replace(os.sep, '_')
    expected_unnamed = file_prefix + '_FUN_'
    if name.startswith(expected_unnamed):
        rest = name[len(expected_unnamed):]
        return bool(re.match(r'^[0-9a-fA-F]+$', rest))

    # Also detect class methods with no real method name:
    # e.g. core_gabriela_cpp_CGabriella_FUN_004d4890
    # The part after file_prefix must be a single class name (C/S + PascalCase,
    # no underscores) followed by _FUN_XXXX. This avoids matching real names like
    # CGabriella_process_FUN_XXXX, and named functions that merely start with a
    # capital, like tridx7's APIDLLkill_FUN_10002460.
    stripped = name[len(file_prefix) + 1:] if name.startswith(file_prefix + '_') else None
    return bool(stripped and re.match(r'^[CS][A-Z][A-Za-z0-9]*_FUN_[0-9a-fA-F]+$', stripped))


def _build_caller_counts(functions):
    """Build a map of function address -> number of callers by inverting function_calls."""
    caller_counts = defaultdict(int)
    for func in functions:
        seen_addrs = set()
        for call in func.get('function_calls', []):
            addr = call.get('addr', '')
            if addr and addr not in seen_addrs:
                caller_counts[addr] += 1
                seen_addrs.add(addr)
    return caller_counts


def _identity(func):
    """What names a function in the report."""
    info = func.get('function', {})
    return {'name': info.get('name', ''), 'display_name': function_display_name(func),
            'addr': info.get('address', ''), 'vfile': func.get('_virtual_file', ''),
            'signature': info.get('signature', '')}


def _typed_names(variables):
    return ', '.join('%s (%s)' % (v.get('name', ''), v.get('type', '')) for v in variables)


def _override_of(func):
    """The override that explains a function's issues: 'keep', 'mmx', 'byvalue', or None."""
    cpp_path = func.get('_cpp_path', '')
    if '.keep.' in cpp_path:
        return 'keep'
    if '.mmx.' in cpp_path:
        return 'mmx'
    kinds = {'mmx_assembly': 'mmx', 'byvalue_struct_passing': 'byvalue'}
    return next((kinds[s['type']] for s in func.get('suspects', []) if s.get('type', '') in kinds), None)


# --- the issues ---------------------------------------------------------------------------

def _extra_output_issue(is_void, matches):
    """(issue, evidence, suggestion) of registers a function leaves output in, None when that is no issue."""
    eax = [m for m in matches if 'EAX' in m]
    edx = [m for m in matches if m.startswith('extraout_EDX')]
    if is_void and eax:
        suggested = 'int' if any('EAX_EAX' not in m for m in eax) else 'longlong'
        return 'void', eax, 'Likely returns %s or void*' % suggested
    # EDX:EAX is a 64-bit return
    if not is_void and edx:
        return 'wide', edx, 'Likely returns 64-bit value (longlong) via EDX:EAX'
    return None


def _register_convention(matches):
    """The convention the registers read as parameters suggest."""
    has_ecx = any('ECX' in m for m in matches)
    has_edx = any('EDX' in m for m in matches)
    if not has_ecx:
        return 'register-based calling convention'
    return '__fastcall (ECX, EDX params)' if has_edx else '__thiscall (ECX = this pointer)'


def _type_issues(func):
    """(issue, evidence, suggestion) of each type issue a function's suspects show."""
    matches = defaultdict(list)
    for s in func.get('suspects', []):
        matches[s.get('type', '')].append(s.get('match', ''))

    is_void = func.get('function', {}).get('signature', '').startswith('void ')
    extra = _extra_output_issue(is_void, matches['extra_output'])
    issues: list[tuple[str, list[str], str]] = [extra] if extra else []
    if matches['register_param']:
        issues.append(('register', matches['register_param'], 'Likely %s' % _register_convention(matches['register_param'])))
    if matches['unaffected_reg']:
        issues.append(('convention', matches['unaffected_reg'],
                       'Calling convention may be wrong (preserved registers being used)'))
    if matches['stack_param']:
        issues.append(('stack', matches['stack_param'], 'Signature is missing stack parameters entirely'))
    return issues


def _collect_type_issues(functions):
    """{(issue, the override that explains it or None): its entries}."""
    issues = defaultdict(list)
    overridable = {kind for kind, _ in _OVERRIDABLE}
    for func in functions:
        override = _override_of(func)
        for kind, evidence, suggested in _type_issues(func):
            issues[kind, override if kind in overridable else None].append(
                dict(_identity(func), matches=evidence, suggested=suggested))
        undefined = [v for v in func.get('stack_frame', {}).get('variables', [])
                     if re.search(r'\bundefined\d*\b', v.get('type', ''))]
        if undefined:
            issues['undefined', override].append(dict(_identity(func), undefined=undefined))
    return issues


# --- the report ---------------------------------------------------------------------------

def _summary_lines(functions, unnamed, unnamed_params, issues):
    """The report's counts."""
    def percent(count):
        return "%s (%4.1f%%)" % (fmt_num(count), count * 100.0 / len(functions) if functions else 0)

    def addresses(overridden):
        return {e['addr'] for (_, override), entries in issues.items() if bool(override) == overridden for e in entries}

    def overridden_count(kind):
        return sum(len(issues[kind, override]) for override, _ in _OVERRIDES)

    return [
        *heading("SUMMARY STATISTICS"),
        "  Total functions analyzed:          %s" % fmt_num(len(functions)),
        "  Unnamed functions (FUN_):          %s" % percent(len(unnamed)),
        "  Functions with unnamed params:     %s" % percent(len(unnamed_params)),
        "  Functions with type issues:        %s" % percent(len(addresses(False))),
        "  (Name/address mismatches and duplicate names are reported at the end)",
        "",
        "  Type issue breakdown:",
        "    Wrong return type (void):          %d" % len(issues['void', None]),
        "    Wrong return type (wide/64-bit):   %d" % len(issues['wide', None]),
        "    Missing register params:           %d" % len(issues['register', None]),
        "    Wrong calling convention:          %d" % len(issues['convention', None]),
        "    Undefined types in variables:      %d" % len(issues['undefined', None]),
        "    Unresolved stack params:           %d" % len(issues['stack', None]),
        "",
        "  Excluded (.keep / MMX / by-value):   %d functions" % len(addresses(True)),
        "    Wrong calling convention:          %d" % overridden_count('convention'),
        "    Undefined types in variables:      %d" % overridden_count('undefined'),
        "    Unresolved stack params:           %d" % overridden_count('stack'),
        "",
    ]


def _unnamed_function_lines(unnamed, caller_counts):
    """The unnamed functions by virtual file, the files with the most-called one first."""
    lines = [
        *heading("UNNAMED FUNCTIONS (still using FUN_XXXXXXXX or ClassName_FUN_XXXXXXXX)"),
        "Sorted by caller count (most-referenced first = highest priority to name).",
        "",
    ]
    by_vfile = defaultdict(list)
    for func in unnamed:
        info = func.get('function', {})
        addr = info.get('address', '')
        by_vfile[func.get('_virtual_file', '')].append(
            (caller_counts.get(addr, 0), "    0x%-8s  %-12s" % (addr, info.get('convention', '?'))))
    for entries in by_vfile.values():
        entries.sort(key=lambda entry: -entry[0])
    for vfile, entries in sorted(by_vfile.items(), key=lambda item: item[1][0][0], reverse=True):
        lines.append("  %s (%d unnamed)" % (vfile, len(entries)))
        lines += ["%s  %d callers" % (text, callers) for callers, text in entries]
        lines.append("")
    return lines if unnamed else [*lines, "  (none)", ""]


def _is_unnamed_param(variable):
    return _UNNAMED_PARAM_RE.match(variable.get('name', ''))


def _with_unnamed_params(functions):
    """(function, its parameters) of each function that has an unnamed one, those with the most first."""
    params = [(func, [v for v in func.get('stack_frame', {}).get('variables', []) if v.get('is_param')])
              for func in functions]
    found = [(func, own) for func, own in params if any(map(_is_unnamed_param, own))]
    return sorted(found, key=lambda item: (-sum(map(bool, map(_is_unnamed_param, item[1]))), _identity(item[0])['name']))


def _unnamed_param_lines(unnamed_params):
    lines = [
        *heading("UNNAMED PARAMETERS (still using param_N)"),
        "Sorted by number of unnamed parameters (most unnamed first).",
        "",
    ]
    for func, params in unnamed_params:
        entry = _identity(func)
        named = [p for p in params if not _is_unnamed_param(p)]
        lines.append("  %s" % entry['display_name'])
        lines.append("    Address: 0x%s  File: %s" % (entry['addr'], entry['vfile']))
        lines.append("    Unnamed: %s" % _typed_names(filter(_is_unnamed_param, params)))
        if named:
            lines.append("    Named:   %s" % _typed_names(named))
        lines.append("")
    return lines if unnamed_params else [*lines, "  (none)", ""]


def _evidence_lines(entry):
    """What shows an entry's issue."""
    if 'undefined' not in entry:
        return ["    Evidence: %s" % ', '.join(entry['matches']),
                "    Signature: %s" % entry['signature'],
                "    Suggested: %s" % entry['suggested']]
    lines = []
    for label, is_param in (("Params", True), ("Locals", False)):
        own = [v for v in entry['undefined'] if bool(v.get('is_param', False)) == is_param]
        if own:
            lines.append("    %s:  %s" % (label, _typed_names(own)))
    return [*lines, "    Suggested: Resolve undefined types to concrete types"]


def _issue_section(title, entries):
    lines = ["-" * 80, "%s (%d)" % (title, len(entries)), "-" * 80, ""]
    if not entries:
        return [*lines, "  (none)", ""]
    if 'undefined' in entries[0]:
        entries = sorted(entries, key=lambda e: (-len(e['undefined']), e['name']))
    for entry in entries:
        lines += ["  %s" % entry['display_name'],
                  "    Address: 0x%s  File: %s" % (entry['addr'], entry['vfile']), *_evidence_lines(entry), ""]
    return lines


def _type_issue_lines(issues):
    """The type issues, and apart from them those an override explains."""
    lines = heading("TYPE CORRECTNESS ISSUES (heuristic-based)")
    for kind, title in (
            ('void', "Wrong return type (void function with extra output)"),
            ('wide', "Wrong return type (64-bit return via EDX:EAX)"),
            ('register', "Missing register parameters (likely wrong calling convention)"),
            ('convention', "Wrong calling convention (unaffected register usage)"),
            ('stack', "Unresolved stack parameters (missing from signature)"),
            ('undefined', "Undefined types in variables")):
        lines += _issue_section(title, issues[kind, None])

    explained = [(kind, title) for kind, title in _OVERRIDABLE if any(issues[kind, override] for override, _ in _OVERRIDES)]
    if explained:
        lines += [
            *heading("EXCLUDED: FUNCTIONS WITH .keep / MMX / BY-VALUE STRUCT OVERRIDES"),
            "These functions have known decompiler limitations that are handled by",
            "manual .keep.cpp files, MMX inline assembly transforms, or by-value struct",
            "passing patterns. Issues here are expected and not actionable.",
            "",
        ]
    for kind, title in explained:
        for override, override_title in _OVERRIDES:
            lines += _issue_section("%s - %s" % (title, override_title), issues[kind, override])
    return lines


def _address_mismatch_lines(functions):
    """The functions whose FUN_XXXXXXXX suffix is not their address."""
    mismatches = []
    for entry in map(_identity, functions):
        m = re.search(r'FUN_([0-9a-fA-F]+)$', entry['name'])
        actual = entry['addr'].lower()
        if m and actual and m.group(1).lower() != actual:
            mismatches.append((actual, m.group(1).lower(), entry))
    lines = heading("FUNCTION NAME / ADDRESS MISMATCHES (%d)" % len(mismatches))
    if not mismatches:
        return [*lines, "  No mismatches found.", ""]
    lines += [
        "Functions where the FUN_XXXXXXXX suffix does not match the actual entry point.",
        "These were likely renamed or moved and the name suffix was not updated.",
        "",
    ]
    for actual, suffix, entry in sorted(mismatches, key=lambda item: item[0]):
        lines += ["  %-70s" % entry['name'],
                  "    FUN_ says: 0x%s   actual: 0x%s   file: %s" % (suffix, actual, entry['vfile']), ""]
    return lines


def _short_params(signature):
    """The parameters of a signature, cut to 60 characters."""
    m = re.search(r'\(([^)]*)\)', signature)
    params = m.group(1) if m else '?'
    return params if len(params) <= 60 else params[:57] + '...'


def _duplicate_name_lines(functions):
    """The functions that share a base name (without the FUN_ suffix).

    Unnamed functions are listed above; without a name, every unit's would
    share the unit's prefix as their "name".
    """
    groups = defaultdict(list)
    for func in functions:
        if not is_unnamed_function(func):
            entry = _identity(func)
            groups[re.sub(r'_FUN_[0-9a-fA-F]+$', '', entry['name'])].append(entry)
    duplicates = sorted((base, entries) for base, entries in groups.items() if len(entries) > 1)
    lines = heading("DUPLICATE FUNCTION NAMES (%d groups)" % len(duplicates))
    if not duplicates:
        return [*lines, "  No duplicate names found.", ""]
    lines += [
        "Functions that share the same base name (ignoring FUN_XXXXXXXX suffix).",
        "Some are legitimate overloads, others may need disambiguating names.",
        "",
    ]
    for base, entries in duplicates:
        lines.append("  %s  (%d functions)" % (base, len(entries)))
        lines += ["    0x%s  (%s)" % (entry['addr'], _short_params(entry['signature']))
                  for entry in sorted(entries, key=lambda e: e['addr'])]
        lines.append("")
    return lines


def generate_annotation_quality_report(functions, output_path):
    """Generate report on annotation quality issues to prioritize manual annotation work.

    Lists the functions and parameters that keep Ghidra's names, signs of wrong
    return types, conventions and signatures, undefined types, name suffixes that
    are not the function's address, and names several functions share.

    Returns:
        The report's text
    """
    own = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]
    unnamed = [f for f in own if is_unnamed_function(f)]
    unnamed_params = _with_unnamed_params(own)
    issues = _collect_type_issues(own)
    report_text = "\n".join([
        *heading("ANNOTATION QUALITY REPORT"),
        "This report identifies functions, parameters, and types that still use Ghidra",
        "default names or show signs of incorrect type assignments. Use it to prioritize",
        "manual annotation work.",
        "(CRT/entry functions are excluded)",
        "",
        *_summary_lines(own, unnamed, unnamed_params, issues),
        *_unnamed_function_lines(unnamed, _build_caller_counts(functions)),
        *_unnamed_param_lines(unnamed_params),
        *_type_issue_lines(issues),
        *_address_mismatch_lines(own),
        *_duplicate_name_lines(own),
    ])
    write_report(os.path.join(output_path, "annotation_quality.txt"), report_text, "annotation quality report")
    return report_text
