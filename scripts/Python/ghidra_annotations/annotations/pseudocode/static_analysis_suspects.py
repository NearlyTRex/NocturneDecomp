# Post-static-analysis: synthesize suspects from static-analysis diagnostics.
#
# After run_static_analysis_after_export() has populated each function JSON's
# `static_analysis.<tool>_<mode>.diagnostics` array, this module walks the
# JSONs and converts whitelisted findings into suspect entries appended to
# `data['suspects']`.
#
# Synthesized suspects use a `static_` type prefix (e.g. `static_uninitvar`)
# so they sort distinctly from the existing pattern-based detectors in
# suspects.py and are easy to filter or strip downstream.
#
# Idempotent: on each run, all suspects whose `type` starts with
# SUSPECT_TYPE_PREFIX are dropped and replaced with the current findings.

import functools
import json
import os
import re

try:
    # When invoked inside the Ghidra/pyghidra runtime, this routes through the
    # project's central logger so output ends up in the exporter's log file.
    from ghidra_annotations.util.log import log_info
except ImportError:
    # When invoked standalone (e.g. backfilling an existing export from the
    # CLI), the parent package eagerly imports Ghidra-only modules, so we
    # fall back to plain stdout.
    def log_info(message):
        print(message)


# Suspects with this type prefix are managed by this module.
SUSPECT_TYPE_PREFIX = 'static_'


# Whitelist of (tool, check_id) -> suspect spec.
#
# Only whitelisted check IDs become suspects. Unmapped findings stay in
# `data['static_analysis']` but are NOT promoted to `data['suspects']`.
#
# To enable a new check ID, add an entry here. The suspect's `type` is what
# downstream consumers (test_suspects.sh, reports) see; pick a stable name.
WHITELIST = {
    # Uninitialized locals — high signal, drove the flashlight investigation.
    ('cppcheck', 'uninitvar'): {
        'type': 'static_uninitvar',
        'match': 'Cppcheck: uninitialized variable',
        'severity': 'major',
    },
    ('cppcheck', 'legacyUninitvar'): {
        'type': 'static_legacy_uninitvar',
        'match': 'Cppcheck: uninitialized variable (legacy detector)',
        'severity': 'major',
    },

    # Null-pointer issues.
    ('cppcheck', 'nullPointer'): {
        'type': 'static_null_pointer',
        'match': 'Cppcheck: null pointer dereference',
        'severity': 'major',
    },
    ('cppcheck', 'nullPointerArithmetic'): {
        'type': 'static_null_pointer_arithmetic',
        'match': 'Cppcheck: null pointer arithmetic',
        'severity': 'major',
    },

    # "Either this null check is redundant or there's a possible null deref" —
    # cppcheck saw the pointer dereferenced unconditionally elsewhere. In Ghidra
    # output this often means a guard the decompiler hoisted/duplicated, but it
    # can also be a genuine missing-null-path bug, so surface it for review.
    ('cppcheck', 'nullPointerRedundantCheck'): {
        'type': 'static_null_pointer_redundant_check',
        'match': 'Cppcheck: redundant null check or possible null dereference',
        'severity': 'moderate',
    },
    ('cppcheck', 'nullPointerArithmeticRedundantCheck'): {
        'type': 'static_null_pointer_arithmetic_redundant_check',
        'match': 'Cppcheck: redundant null check or pointer-subtraction overflow',
        'severity': 'moderate',
    },

    # Memory leak — cppcheck tracked an allocation with no freeing path. Usually a
    # real resource bug (or a decompiler-dropped free); always worth a look.
    ('cppcheck', 'memleak'): {
        'type': 'static_memleak',
        'match': 'Cppcheck: memory leak',
        'severity': 'major',
    },

    # Out-of-bounds indexing.
    ('cppcheck', 'arrayIndexOutOfBounds'): {
        'type': 'static_array_oob',
        'match': 'Cppcheck: array index out of bounds',
        'severity': 'major',
    },
    ('cppcheck', 'arrayIndexOutOfBoundsCond'): {
        'type': 'static_array_oob_cond',
        'match': 'Cppcheck: array index OOB depending on condition',
        'severity': 'moderate',
    },
    ('cppcheck', 'objectIndex'): {
        'type': 'static_object_index',
        'match': 'Cppcheck: pointer-to-object indexed past bounds',
        'severity': 'moderate',
    },

    # Type-system smells worth surfacing.
    ('cppcheck', 'invalidPointerCast'): {
        'type': 'static_invalid_pointer_cast',
        'match': 'Cppcheck: invalid pointer cast',
        'severity': 'moderate',
    },

    # Signed shift-by-(bit-width-1) — Watcom's signed-divide-by-power-of-2
    # (`(x + (x>>0x1f)*-N) ... >> M`) and branchless-abs (`(x ^ x>>0x1f) - x>>0x1f`)
    # idioms. Faithful but UB-flagged; the eligible rewrite is `x / N` and
    # `ABS(x)` respectively (see docs/decompiler-artifacts.md).
    ('cppcheck', 'shiftTooManyBitsSigned'): {
        'type': 'static_shift_too_many_bits',
        'match': 'Cppcheck: signed shift by >= bit width (signed-div / branchless-abs idiom)',
        'severity': 'moderate',
    },

    # Redundant self-assignment (`pX = pX;`, `iVar = iVar;`) — pre-increment /
    # shadow-walk decompiler residue; the fix is to delete the dead store.
    ('cppcheck', 'selfAssignment'): {
        'type': 'static_self_assignment',
        'match': 'Cppcheck: redundant self-assignment',
        'severity': 'mild',
    },

    # Integer assigned to a pointer (non-portable) — raw-address / pointer-as-int
    # writes (e.g. rule-array byte-offset stores); often a mistyped local or a
    # hardcoded address for a known global (docs/decompiler-artifacts.md §11).
    ('cppcheck', 'AssignmentIntegerToAddress'): {
        'type': 'static_int_to_address',
        'match': 'Cppcheck: integer assigned to pointer (non-portable)',
        'severity': 'moderate',
    },

    # Inner `if` whose condition duplicates the enclosing one — decompiler-
    # redundant guard; drop the inner test.
    ('cppcheck', 'identicalInnerCondition'): {
        'type': 'static_identical_inner_condition',
        'match': 'Cppcheck: inner condition identical to outer',
        'severity': 'mild',
    },

    # Potentially-swapped call arguments — clang-tidy flags a call where one arg
    # converts double->int and an adjacent arg converts int->float (or the
    # reverse). In Ghidra output this almost always means a real data-model
    # defect: the callee signature's param types don't match what the asm pushes,
    # or a raw float bit-pattern was emitted as an int into a float param
    # (e.g. `igniteBone(..., 0.0, 0x40000000, 1)` where `0x40000000` is the bits
    # of `2.0f` going into a `float` param). Worth a human look at the signature.
    ('clang_tidy', 'bugprone-swapped-arguments'): {
        'type': 'static_swapped_arguments',
        'match': 'Clang-Tidy: potentially swapped arguments (param-type mismatch)',
        'severity': 'moderate',
    },

    # Integer division whose result feeds a floating-point context — clang-tidy
    # flags `(double)(a / b)`-style expressions. Often a struct field or local
    # that Ghidra typed `int` but the asm uses as `float` (an `FLD`/`FDIV` slot),
    # so the "integer division" is really a mistyped operand. Noisier than the
    # other promotions (some are faithful Watcom integer math), hence `mild`:
    # surface it for review without raising the function's headline severity.
    ('clang_tidy', 'bugprone-integer-division'): {
        'type': 'static_integer_division',
        'match': 'Clang-Tidy: integer division in floating-point context (possible mistyped field)',
        'severity': 'mild',
    },

    # Floating-point loop induction variable (`for (f = 0.0; f < n; f += ...)`).
    # Usually faithful to Watcom, but a float counter can also be a mistyped
    # local that should be an int index; flag it for review at low severity.
    ('clang_tidy', 'cert-flp30-c'): {
        'type': 'static_float_loop_induction',
        'match': 'Clang-Tidy: floating-point loop induction variable',
        'severity': 'mild',
    },

    # `signed char` widened straight to `uint` — the sign bit propagates, so a
    # byte >= 0x80 becomes a huge unsigned value. A data-model signedness smell:
    # the local/field is often really a `uchar` (Ghidra picked `char`), or the
    # use needs a `(uchar)` cast before widening. Note: clang-tidy aliases this
    # as `bugprone-signed-char-misuse,cert-str34-c`; we key on the primary name.
    ('clang_tidy', 'bugprone-signed-char-misuse'): {
        'type': 'static_signed_char_misuse',
        'match': 'Clang-Tidy: signed char widened to unsigned (signedness data-model smell)',
        'severity': 'moderate',
    },
}


# Sanctioned float<->int bit-cast helpers: the fast (inverse-)sqrt magic-number
# approximations (see docs/decompiler-artifacts.md §21). Their `*(int *)&x` / `*(float *)&b`
# reinterpret casts are intentional and bit-exact, so cppcheck's invalidPointerCast
# on them is a false positive and is NOT promoted to a suspect. These globals
# uniquely identify the helper bodies (inline occurrences elsewhere are still
# surfaced by the `fast_sqrt_inline` / `fast_inv_sqrt_inline` detectors).
_SANCTIONED_BITCAST_GLOBALS = ('g_FastSqrtMagic', 'g_FastInvSqrtMagic')


def _resolve_cpp_path(json_path, analyzed_file):
    """Resolve the analyzed source file's full path from the JSON's metadata.

    `analyzed_file` is stored as a basename sibling to the JSON.
    Returns None if the file can't be found.
    """
    if not analyzed_file:
        return None
    candidate = os.path.join(os.path.dirname(json_path), analyzed_file)
    return candidate if os.path.exists(candidate) else None


def _read_source(cpp_path):
    """The analyzed source's lines, or [] when there is none or it can't be read."""
    if not cpp_path:
        return []
    try:
        with open(cpp_path, 'r', errors='replace', encoding='utf-8') as f:
            return f.read().split('\n')
    except OSError:
        return []


def _line_text(source_lines, line_no):
    """The stripped source line at line_no (1-based), or '' when out of range."""
    if 0 < line_no <= len(source_lines):
        return source_lines[line_no - 1].strip()
    return ''


def _is_sanctioned_bitcast_helper(source_lines):
    """True if the analyzed source is a sanctioned fast-(inv-)sqrt bit-cast helper.

    Identified by use of the fast-sqrt magic globals; their float<->int
    reinterpret casts are intentional, so cppcheck's invalidPointerCast on
    those lines should not be promoted to a suspect.
    """
    return any(tok in line for line in source_lines for tok in _SANCTIONED_BITCAST_GLOBALS)


# x87 FPU compare mnemonics. A genuine floating-point loop tests its induction
# variable with one of these (the result is bridged to EFLAGS via FNSTSW/SAHF,
# or set directly by FCOMI*). A loop whose counter is really an integer that
# Ghidra mistyped as `float` tests it with an integer CMP/DEC instead, so no
# FPU compare appears inside the loop's back-edge.
_FPU_COMPARE_MNEMONICS = frozenset((
    'FCOM', 'FCOMP', 'FCOMPP', 'FUCOM', 'FUCOMP', 'FUCOMPP',
    'FICOM', 'FICOMP', 'FCOMI', 'FCOMIP', 'FUCOMI', 'FUCOMIP', 'FTST',
))

# Matches an exported asm line: `    MNEMONIC operands    ; 004e3bed`, which
# may end in the exporter's `| g_name` annotations of what the operands point at.
# group(1)=mnemonic, group(2)=operands, group(3)=this instruction's address.
_ASM_LINE_RE = re.compile(r'^\s*([A-Z][A-Z0-9]*)\b(.*?);\s*([0-9a-fA-F]{4,8})\s*(?:\|.*)?$')
# First hex immediate in a branch operand (the jump target).
_ASM_TARGET_RE = re.compile(r'0x([0-9a-fA-F]+)')


def _asm_path_for(cpp_path):
    """Return the sibling `.asm` path for an analyzed source file, or None.

    The exporter writes `<base>.asm` next to `<base>.cpp` / `<base>.keep.cpp`.
    Returns None if the file can't be located.
    """
    if not cpp_path:
        return None
    base = cpp_path
    for suffix in ('.keep.cpp', '.keep.c', '.cpp', '.c'):
        if base.endswith(suffix):
            base = base[: -len(suffix)]
            break
    asm = base + '.asm'
    return asm if os.path.exists(asm) else None


def _float_loop_is_genuine(asm_path):
    """True if the function's asm contains a float-controlled loop.

    Parses the exported `.asm`, finds every backward jump (a conditional `Jcc`
    or unconditional `JMP`/`LOOP*` whose target precedes it — a loop back-edge),
    and returns True if any back-edge body contains an x87 FPU compare. That
    means the binary really drives the loop with floating-point control flow, so
    a clang-tidy `cert-flp30-c` float-induction finding is faithful to Watcom
    (docs/decompiler-artifacts.md §static_float_loop_induction) and should not be promoted.

    Returns False on any uncertainty (missing/unparseable asm, no back-edge, no
    FPU compare inside a back-edge) so we err toward keeping the flag rather than
    silently hiding a genuinely mistyped integer counter.
    """
    if not asm_path:
        return False
    try:
        with open(asm_path, 'r', errors='replace', encoding='utf-8') as f:
            raw = f.readlines()
    except OSError:
        return False

    fp_addrs = []       # addresses of FPU compare instructions
    back_edges = []     # (target_addr, branch_addr) for backward jumps
    for line in raw:
        m = _ASM_LINE_RE.match(line)
        if not m:
            continue
        mnem, operands, addr_hex = m.group(1), m.group(2), m.group(3)
        addr = int(addr_hex, 16)
        if mnem in _FPU_COMPARE_MNEMONICS:
            fp_addrs.append(addr)
        elif mnem.startswith('J') or mnem.startswith('LOOP'):
            tgt = _ASM_TARGET_RE.search(operands)
            if tgt:
                target = int(tgt.group(1), 16)
                if target < addr:
                    back_edges.append((target, addr))

    return any(
        any(target <= a <= branch for a in fp_addrs)
        for target, branch in back_edges
    )


def _tool_from_key(sa_key):
    """Extract the tool name from a static_analysis subkey.

    Subkey format is `<tool>_<mode>` (e.g. `cppcheck_quick`, `clang_tidy_deep`).
    Returns the tool name without the trailing mode.
    """
    # Strip the trailing _quick / _deep, keeping anything else (clang_tidy stays whole).
    for mode in ('_quick', '_deep'):
        if sa_key.endswith(mode):
            return sa_key[: -len(mode)]
    return sa_key


# Trailing `[check-a,check-b]` tag clang-tidy appends to its message. Used to
# recover check names from exports made before the parser learned to split the
# comma-aliased tag (those left check_name empty and the tag in the message).
_TIDY_TAG_RE = re.compile(r'\[([a-zA-Z][a-zA-Z0-9._,-]*)\]\s*$')


def _candidate_checks(diag):
    """Yield the check identifiers a diagnostic could be whitelisted under.

    cppcheck names its check in `check_id`; clang-tidy in `check_name`, which may
    be a comma-aliased list (`bugprone-signed-char-misuse,cert-str34-c`). Older
    exports stored an empty check_name and left the `[...]` tag in the message,
    so fall back to parsing that tag. Every comma-separated alias is a candidate.
    """
    seen = []

    def add(name):
        name = (name or '').strip()
        if name and name not in seen:
            seen.append(name)

    add(diag.get('check_id'))
    for part in (diag.get('check_name') or '').split(','):
        add(part)
    tag = _TIDY_TAG_RE.search(diag.get('message') or '')
    if tag:
        for part in tag.group(1).split(','):
            add(part)
    return seen


def synthesize_suspect(tool, diag, source_lines):
    """Convert a single static-analysis diagnostic into a suspect entry.

    Returns None if none of the diagnostic's check identifiers are whitelisted.
    """
    spec = next((WHITELIST[(tool, check)] for check in _candidate_checks(diag)
                 if (tool, check) in WHITELIST), None)
    if not spec:
        return None
    line_no = diag.get('line') or 0
    message = diag.get('message') or ''
    # Strip a stranded clang-tidy `[check,...]` tag so the description matches
    # what a parser-fixed re-export would store. A cppcheck message ending in an
    # index such as `[i]` keeps it.
    if tool == 'clang_tidy':
        message = _TIDY_TAG_RE.sub('', message)
    return {
        'type': spec['type'],
        'match': spec['match'],
        'description': message.strip(),
        'line': line_no,
        'severity': spec['severity'],
        'text': _line_text(source_lines, line_no),
    }


def _is_managed(suspect):
    """True for a suspect this module synthesized on an earlier run."""
    return (isinstance(suspect, dict) and isinstance(suspect.get('type'), str)
            and suspect['type'].startswith(SUSPECT_TYPE_PREFIX))


def _diagnostics(static_analysis):
    """(tool, diagnostic) of each finding in a function JSON's static_analysis."""
    for sa_key, sa_val in static_analysis.items():
        diags = sa_val.get('diagnostics') if isinstance(sa_val, dict) else None
        for diag in diags if isinstance(diags, list) else ():
            if isinstance(diag, dict):
                yield _tool_from_key(sa_key), diag


def _is_sanctioned(tool, diag, source_lines, loop_is_genuine):
    """Whether a finding is about code that is right as it is."""
    # invalidPointerCast on the sanctioned fast-(inv-)sqrt bit-cast helpers —
    # their reinterpret casts are intentional (§21).
    if tool == 'cppcheck' and diag.get('check_id') == 'invalidPointerCast':
        return _is_sanctioned_bitcast_helper(source_lines)
    # A cert-flp30-c float-loop finding when the asm shows the loop is genuinely
    # float-controlled (an FPU compare inside a back-edge). Those are faithful to
    # Watcom; only a float-typed counter the binary actually drives with integer
    # ops stays flagged.
    return tool == 'clang_tidy' and 'cert-flp30-c' in _candidate_checks(diag) and loop_is_genuine()


def synthesize_suspects(data, json_path):
    """The suspects a function JSON should hold: its other suspects, then the
    static_* ones its current static_analysis findings promote."""
    sa = data.get('static_analysis') or {}
    cpp_path = _resolve_cpp_path(json_path, sa.get('analyzed_file'))
    source_lines = _read_source(cpp_path)
    existing = data.get('suspects')
    kept = [s for s in existing if not _is_managed(s)] if isinstance(existing, list) else []

    # Read from the asm on the first cert-flp30-c finding only
    loop_is_genuine = functools.cache(lambda: _float_loop_is_genuine(_asm_path_for(cpp_path)))
    synthesized = [synthesize_suspect(tool, diag, source_lines) for tool, diag in _diagnostics(sa)
                   if not _is_sanctioned(tool, diag, source_lines, loop_is_genuine)]
    return kept, [suspect for suspect in synthesized if suspect]


def apply_to_json(json_path):
    """Synthesize static-analysis suspects for one function JSON.

    Drops any existing suspects with the `static_` prefix and replaces them
    with synthesized ones from the current static_analysis findings. The file
    is written only when its suspects change; a JSON that held none keeps no
    `suspects` key, and one that held only static ones keeps an empty list.

    Returns a (synthesized_count, was_rewritten) tuple, or (-1, False) on
    read/parse/write error.
    """
    try:
        with open(json_path, 'r', encoding='utf-8') as f:
            data = json.load(f)
    except (OSError, ValueError):
        return (-1, False)

    kept, synthesized = synthesize_suspects(data, json_path)
    new_suspects = kept + synthesized
    if new_suspects == (data.get('suspects') or []):
        return (len(synthesized), False)
    data['suspects'] = new_suspects
    try:
        with open(json_path, 'w', encoding='utf-8') as f:
            json.dump(data, f, indent=2, sort_keys=True)
    except OSError:
        return (-1, False)
    return (len(synthesized), True)


def apply_to_all_json(src_dir, skip_dirs=None):
    """Walk every function JSON under src_dir and apply static-analysis suspects.

    Returns a dict with counters.
    """
    skip_dirs = set(skip_dirs or ())
    total_files = 0
    files_with_static_suspects = 0
    files_rewritten = 0
    total_static_suspects = 0
    errors = 0

    for root, dirs, files in os.walk(src_dir):
        # Honor skip_dirs by pruning the walk.
        dirs[:] = [d for d in dirs if d not in skip_dirs]
        for fname in files:
            if not fname.endswith('.json'):
                continue
            json_path = os.path.join(root, fname)
            total_files += 1
            count, rewritten = apply_to_json(json_path)
            if count < 0:
                errors += 1
                continue
            if count > 0:
                files_with_static_suspects += 1
                total_static_suspects += count
            if rewritten:
                files_rewritten += 1

    return {
        'total_files': total_files,
        'files_with_static_suspects': files_with_static_suspects,
        'files_rewritten': files_rewritten,
        'total_static_suspects': total_static_suspects,
        'errors': errors,
    }


def run_after_static_analysis(pseudocode_dir, skip_dirs=None):
    """Exporter integration point: run after run_static_analysis_after_export().

    Args:
        pseudocode_dir: Base pseudocode directory (must contain src/).
        skip_dirs: Optional directory names to skip while walking src/.
    """
    src_dir = os.path.join(pseudocode_dir, 'src')
    if not os.path.isdir(src_dir):
        log_info(
            'Static-analysis suspects: src directory not found at %s' % src_dir
        )
        return None

    log_info('Synthesizing suspects from static-analysis findings...')
    stats = apply_to_all_json(src_dir, skip_dirs=skip_dirs)
    log_info(
        'Static-analysis suspects: %d files scanned, %d with static suspects '
        '(%d total), %d JSONs rewritten%s'
        % (
            stats['total_files'],
            stats['files_with_static_suspects'],
            stats['total_static_suspects'],
            stats['files_rewritten'],
            ', %d errors' % stats['errors'] if stats['errors'] else '',
        )
    )
    return stats


# -----------------------------------------------------------------------------
# CLI entry point — useful for re-running this pass without a full re-export.
# -----------------------------------------------------------------------------

if __name__ == '__main__':
    import argparse

    parser = argparse.ArgumentParser(
        description=(
            'Synthesize suspects from static-analysis diagnostics already '
            'stored in function JSONs.'
        )
    )
    parser.add_argument(
        '--pseudocode-dir',
        required=True,
        help=(
            'Path to the pseudocode directory '
            '(e.g. annotations/nocedit.exe/pseudocode)'
        ),
    )
    parser.add_argument(
        '--skip-dirs',
        nargs='*',
        default=['globals', 'crt', 'entry'],
        help='Directory names under src/ to skip.',
    )
    args = parser.parse_args()

    result = run_after_static_analysis(
        args.pseudocode_dir, skip_dirs=args.skip_dirs
    )
    if result is None:
        raise SystemExit(1)
