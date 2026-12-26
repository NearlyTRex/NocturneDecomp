"""Cave-copy detection: struct copies in the assembly that the decompile lost."""

import re
from dataclasses import dataclass
from ._common import _extract_balanced_parens
from .assembly import _is_asm_note


# Struct-type locals that the missing-cave-copy bug pattern typically affects,
# mapped to their declared sizes in bytes. Only struct types whose size
# matches a detected cave block are eligible candidates — a 48-byte cave
# block can't be the missing copy of a 12-byte `CVector3f` local. Without
# this filter the detector false-positives on output-param locals (e.g.
# `getBoundingBox(&local_c4)` where `local_c4` is correctly populated).
_UNREF_STRUCT_SIZES = {
    'CMatrix3x4f': 48,
    'CMatrix3x3f': 36,
    'CQuaternion4f': 16,
    'CVector3f': 12,
    'CVector3i': 12,
    'CVector2f': 8,
    'CBoundingBox3D': 24,
    'SDamageInfo': 60,
    # Sizes for these are unknown / context-dependent; left out until a
    # concrete case forces us to fill them in.
    # 'CLocation', 'UOrientationVector', 'CBox',
}


_UNREF_DECL_RE = re.compile(
    r"^\s*([A-Z][A-Za-z0-9_]*)\s+([a-zA-Z_]\w*)\s*(\[\s*\d+\s*\])?\s*;\s*$")


_CAVE_SRC_RE = re.compile(r"MOV\s+ECX,\s*dword ptr\s*\[ESI")


_CAVE_DST_RE = re.compile(r"MOV\s+dword ptr\s*\[EDI(?:\s*\+\s*0x[0-9a-f]+)?\]\s*,\s*ECX")


# Orphaned cave-copy source: Ghidra emits the source of a dropped struct copy
# as a raw `(TYPE *)&stack0xXXXXXXXX` (a lost stack slot, §14) rather than a
# declared local. Captures the struct TYPE so it can be matched against the
# eligible (cave-block-sized) types.
_CAVE_STACK0X_SRC_RE = re.compile(
    r"\(([A-Z][A-Za-z0-9_]*)\s*\*\)\s*&\s*stack0x[0-9a-fA-F]+")


# Matrix/struct CONSUMER functions whose struct-pointer FIRST argument is a
# read-only input (they read the matrix and write a *separate* output arg).
# Used by the secondary missing-cave-copy pass: a local passed only as
# `CONSUMER(&local, ...)` is read, never produced. Extend as more read-only
# matrix consumers surface — only add functions whose first pointer arg is
# input-only (a producer/output-first function here would be the sole FP risk).
_CAVE_DEST_CONSUMERS = ('getTranslation', 'matrixToEulerAngles')



# Tertiary missing-cave-copy pass ("stale matrix" read). Unlike passes 1/2 the
# victim local here is fully *initialised* — it just holds an older value than
# it should because the dropped cave copy would have refreshed it. The shape:
#   multiplyMatrix3x4(&a, &b, &OUT);   // OUT = fresh world matrix
#   pos->x = OUT.m[0].z; ...           // OUT decomposed for position
#   matrixToQuaternion(&STALE, &q);    // orientation taken from a DIFFERENT,
#                                      //   earlier-built matrix (STALE != OUT)
# The dropped copy was `STALE = OUT`, so orientation is read pre-transform.
# Since OUT supplies the position and STALE the orientation of the *same*
# object, taking them from different matrices is geometrically inconsistent —
# the tell of an overwrite-dropped cave copy. (CPlatform::processInEditor C/D.)
_MULT_OUT_RE = re.compile(
    r"multiplyMatrix3x4\w*\s*\(\s*&\s*\w+\s*,\s*&\s*\w+\s*,\s*&\s*(\w+)\s*\)")


_ORIENT_CONSUMER_RE = re.compile(
    r"matrixTo(?:Quaternion|Euler)\w*\s*\(\s*(?:\([^)]*\)\s*)?&\s*(\w+)")




def _matrix_is_produced(code, name):
    """True when `name` is written as a matrix-producer output: the first arg
    of a buildMatrix* call or the third (output) arg of multiplyMatrix3x4.
    Distinguishes a *stale* read (produced earlier — flagged by the tertiary
    pass) from an *uninitialised* read (never produced — already covered by the
    primary/secondary passes). Both patterns span newlines, so wrapped calls
    match."""
    n = re.escape(name)
    return bool(
        re.search(r"buildMatrix\w*\s*\(\s*&\s*" + n + r"\b", code)
        or re.search(r"multiplyMatrix3x4\w*\([^;]*,\s*&\s*" + n + r"\s*\)",
                     code))




def _find_cave_copy_blocks(asm_code):
    """Scan assembly for runs of `MOV ECX, [ESI+N] / MOV [EDI+N], ECX` pairs
    that copy a struct out of an output buffer into another stack slot.

    Returns a list of byte-sizes of detected blocks. A run of N consecutive
    matching MOV lines (where N is even — pairs) corresponds to N/2 dword
    moves = N*2 bytes copied. We return runs with 3+ pairs (≥ 12 bytes):
    12-byte CVector3i/CVector3f copies are a common dropped-cave shape (a
    2-pair / 8-byte run is left out as too scalar-move-prone). False positives
    are guarded downstream by identify_missing_cave_copy's ≥2 dead-local +
    size-match cross-check, so a stray short run alone can't flag a function.

    Args:
        asm_code: The function's assembly listing.

    Returns:
        List of integers (byte sizes of cave blocks found, ordered by
        appearance in the asm).
    """
    if not asm_code:
        return []
    consec = 0
    sizes = []
    for line in asm_code.split("\n"):
        # Note lines (the `Label: LAB_...` after a jump target's first
        # instruction, XREF notes) do not break a run. A cave is always a jump
        # target, so without this every 12-byte cave copy splits at 1 + 5 lines.
        if _is_asm_note(line):
            continue
        if _CAVE_SRC_RE.search(line) or _CAVE_DST_RE.search(line):
            consec += 1
        else:
            if consec >= 6:  # 3 MOV-pairs = 12 bytes minimum (CVector3i/CVector3f)
                sizes.append((consec // 2) * 4)
            consec = 0
    if consec >= 6:
        sizes.append((consec // 2) * 4)
    return sizes




_OUT_PARAM_NAME_RE = re.compile(r"(?:^|_)(out|dst|dest|result)",
                                re.IGNORECASE)


_CALLEE_SIG_RE = re.compile(
    r";\s*([A-Za-z_][\w:]*(?:\s*\*)?)\s+[\w.]*_FUN_([0-9a-fA-F]+)\s*\((.*)\)\s*$")




def _split_top_level(s):
    """Split `s` on top-level commas (ignoring commas inside parens)."""
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    if cur:
        out.append("".join(cur))
    return out




def _parse_callee_signatures(assembly_code):
    """Build {fun_addr: returned_output_arg_index} from asm XREF comments.

    Each XREF line carries the callee signature, e.g.
    `; CVector3f * ..._FUN_005f7ac0(CVector3f * out_euler, CQuaternion4f * quat_in)`.
    A callee that returns `T *` hands back one of its `T *` parameters — the
    OUTPUT buffer. We record which argument position that is so the caller can
    tell an output buffer (written + returned) from a read-only input. If the
    output param can't be uniquely identified the callee is omitted.
    """
    sigs = {}
    for line in assembly_code.split("\n"):
        if "XREF" not in line or "_FUN_" not in line or "(" not in line:
            continue
        m = _CALLEE_SIG_RE.search(line)
        if not m:
            continue
        rettype, fun_addr, params = m.group(1), m.group(2), m.group(3)
        ret_base = rettype.replace(" ", "")
        if "*" not in ret_base:
            continue
        parsed = []  # (base_type, name)
        for p in _split_top_level(params):
            toks = p.split()
            if len(toks) < 2:
                parsed.append(("", ""))
                continue
            parsed.append(("".join(toks[:-1]), toks[-1]))
        ptr_idx = [i for i, (t, _n) in enumerate(parsed) if t == ret_base]
        if len(ptr_idx) == 1:
            sigs[fun_addr] = ptr_idx[0]
        elif len(ptr_idx) > 1:
            named = [i for i in ptr_idx if _OUT_PARAM_NAME_RE.search(parsed[i][1])]
            if len(named) == 1:
                sigs[fun_addr] = named[0]
    return sigs




def _statement_at(lines, idx):
    """(first line, last line, joined text) of the statement lines[idx] is in.

    Walks back to the line after the previous statement's end (`;`, a brace, a
    label's `:` or a blank line) and forward to the terminating `;`, so a call
    whose arguments wrap across lines is whole.
    """
    start, end = idx, idx
    while start > 0:
        prev = lines[start - 1].rstrip()
        if not prev or prev.endswith((';', '{', '}', ':')):
            break
        start -= 1
    while end < len(lines) - 1 and ';' not in lines[end]:
        end += 1
    return start, end, " ".join(lines[k].strip() for k in range(start, end + 1))


def _returned_output_capture(lines, idx, arg_re, callee_out_arg):
    """True when the statement at lines[idx] is `LHS = callee(...)` with the
    argument arg_re matches at the callee's returned-output position, and LHS
    is read outside that statement."""
    start, end, stmt = _statement_at(lines, idx)
    m = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*[\w:]*_FUN_([0-9a-fA-F]+)\s*\(",
                 stmt)
    if not m:
        return False
    lhs = m.group(1)
    out_arg = callee_out_arg.get(m.group(2))
    if out_arg is None:
        return False
    # Locate the argument's position in the call; the match ends on its
    # opening parenthesis.
    open_paren = m.end() - 1
    close_paren = stmt.rfind(")")
    if close_paren < open_paren:
        return False
    args = _split_top_level(stmt[open_paren + 1:close_paren])
    arg_idx = next((i for i, a in enumerate(args) if arg_re.search(a)), None)
    if arg_idx != out_arg:
        return False
    lhs_re = re.compile(r"\b" + re.escape(lhs) + r"\b")
    return any(lhs_re.search(line) for j, line in enumerate(lines)
               if not start <= j <= end)


def _passed_as_argument(stmt, arg_re):
    """True when some call in stmt has a top-level argument matching arg_re."""
    for m in _CALL_RE.finditer(stmt):
        depth, start = 0, m.end()
        for k in range(m.end() - 1, len(stmt)):
            depth += {'(': 1, ')': -1}.get(stmt[k], 0)
            if depth == 0:
                if any(arg_re.match(a) for a in _split_top_level(stmt[start:k])):
                    return True
                break
    return False


def _is_returned_output_buffer(lines, use_idx, var_name, callee_out_arg, arg_re=None):
    """True when `var_name`'s single use is `LHS = callee(... &var_name ...)`,
    `&var_name` sits at the callee's returned-output argument position, and the
    captured return `LHS` is read elsewhere. A use `p = &var_name;` counts when
    some `LHS = callee(... p ...)` passes `p` there instead.

    Such a local is an output buffer the callee fills and returns; the result
    is read via the `LHS` alias, so the local only LOOKS unreferenced — it is
    not a dropped cave copy. A genuine §20 victim is either a read-only INPUT
    arg (a different, non-output position → not excluded here) or a dead OUTPUT
    whose return is never captured/used (no live `LHS` → not excluded here), so
    this exclusion leaves both halves of a real bug flagged.

    arg_re, when given, is how the argument is written (an array's bare name);
    by default `&var_name`.
    """
    if arg_re is not None:
        return _returned_output_capture(lines, use_idx, arg_re, callee_out_arg)
    alias = _ADDR_ALIAS_RE.match(_statement_at(lines, use_idx)[2])
    if not alias:
        return _returned_output_capture(
            lines, use_idx, re.compile(r"&\s*" + re.escape(var_name) + r"\b"), callee_out_arg)
    alias_re = re.compile(r"^\s*" + re.escape(alias.group(1)) + r"\s*$")
    word_re = re.compile(r"\b" + re.escape(alias.group(1)) + r"\b")
    return any(_returned_output_capture(lines, j, alias_re, callee_out_arg)
               for j, line in enumerate(lines) if j != use_idx and word_re.search(line))




# Partial cave copy: `A.F = B.F;` — a Watcom struct copy that Ghidra truncated
# to a single field (same field on both sides, both simple struct-local names).
# Unlike a fully-dropped copy (which leaves an UNreferenced dead local the
# primary/secondary passes catch), the surviving field makes the destination
# look initialized+used, so those passes are blind to it. Canonical:
# precomputeNormals `local_60.z = local_84.z;` (should be `local_60 = local_84;`)
# → local_60.x/.y left garbage → every world position wrong → env lighting dead.
_PARTIAL_FIELD_COPY_RE = re.compile(
    r"^\s*(\w+)\.(\w+)\s*=\s*(\w+)\.(\w+)\s*;\s*$")


# A call: a name then its argument list. A cast's `(` follows no name, and a
# control keyword's or sizeof's is not a call.
_CALL_RE = re.compile(r"\b(?!(?:if|while|for|switch|return|sizeof)\b)\w+\s*\(")


# `p = &local;` or `p = (T *)&local;`: the address kept in a pointer.
_ADDR_ALIAS_RE = re.compile(r"\s*([A-Za-z_]\w*)\s*=\s*(?:\([^()]*\)\s*)?&\s*\w+\s*;\s*$")


@dataclass(frozen=True)
class _StructLocal:
    """A declared local of a type the size of one of the function's cave copies."""
    line: int
    type: str
    name: str
    is_array: bool


@dataclass(frozen=True)
class _Function:
    """What the passes read of a function."""
    code: str
    lines: list
    # The size of each cave copy in the .asm
    cave_sizes: list
    callee_out_arg: dict
    locals: list

    @property
    def scalars(self):
        """The locals every pass uses; the arrays are only candidates for the dropped pair."""
        return [local for local in self.locals if not local.is_array]

    def suspect(self, line, match, description):
        return {
            'line': line + 1,
            'type': 'missing_cave_copy',
            'match': match,
            'text': self.lines[line].strip()[:120],
            'description': description,
            'severity': 'moderate',
        }


def _eligible_types(cave_sizes):
    """The struct types a cave copy of one of the sizes can be of: a 48-byte
    copy can't be the missing copy of a 12-byte struct."""
    types = {t for t, size in _UNREF_STRUCT_SIZES.items() if size in cave_sizes}
    # A 48-byte CMatrix3x4f cave block also satisfies a CMatrix3x3f-typed
    # destination: matrixToQuaternion/matrixToEulerAngles take a CMatrix3x3f*
    # but are routinely passed the rotation part of a 3x4 multiply output, so
    # Ghidra types the dropped-copy destination as the smaller 3x3 and its
    # 36-byte size never matches the 48-byte cave. (skeledit::importSkeletonFile
    # local_2e4 = local_314, fed to matrixToQuaternion.)
    return types | {'CMatrix3x3f'} if 48 in cave_sizes else types


def _struct_locals(lines, types):
    """The _StructLocals declared with one of the types."""
    decls = [(i, _UNREF_DECL_RE.match(line)) for i, line in enumerate(lines)]
    return [_StructLocal(i, m.group(1), m.group(2), bool(m.group(3))) for i, m in decls if m and m.group(1) in types]


def _is_passed_once(func, local):
    """True when a struct local's only mention is its address passed to a call,
    and it is not the output buffer the call returns."""
    pattern = re.compile(r"\b" + re.escape(local.name) + r"\b")
    # Every mention counts: `f(&a), a.z` on one line is two uses
    uses = [j for j, line in enumerate(func.lines) if j != local.line for _ in pattern.findall(line)]
    if len(uses) != 1:
        return False
    stmt = _statement_at(func.lines, uses[0])[2]
    if local.is_array:
        # An array decays to its address: `f(..., local_5c)` hands the
        # callee the whole array, and the cave copies an element out of it
        # (msnedit screenToWorldPosition: `local_38 = local_5c[0];`).
        arg_re = re.compile(r"^\s*(?:&\s*)?" + re.escape(local.name) + r"(?:\s*\[\s*0\s*\])?\s*$")
        passed = _passed_as_argument(stmt, arg_re)
    else:
        arg_re = None
        # Passed to a call, wrapped or not, or kept in a pointer that is (the
        # `pCVar3 = &local_10c;` Ghidra writes before passing pCVar3).
        passed = (re.search(r"&\s*" + re.escape(local.name) + r"\b", func.lines[uses[0]])
                  and (_CALL_RE.search(stmt) or _ADDR_ALIAS_RE.match(stmt)))
    # An output buffer the callee fills and returns is read via the
    # captured-return alias, not a dropped cave copy. See helper docstring.
    return bool(passed) and not _is_returned_output_buffer(
        func.lines, uses[0], local.name, func.callee_out_arg, arg_re)


def _dropped_pair(func, candidates):
    """Two or more struct locals, each passed once by address with no other
    reference: the classic dead-output / uninit-input pair. One alone is an
    ordinary output parameter."""
    if len(candidates) < 2:
        return []
    suspects = []
    for local in candidates:
        size = 48 if local.type == 'CMatrix3x3f' else _UNREF_STRUCT_SIZES[local.type]
        match = "{type} {var}[]; ... f({var}, ...);" if local.is_array else "{type} {var}; ... f(&{var}, ...);"
        suspects.append(func.suspect(
            local.line, match.format(type=local.type, var=local.name),
            "Struct-type local `{var}` ({type}) is declared and passed "
            "once by address with no other reference; the `.asm` has "
            "{blocks} cave-block struct copies of its size that the decompile "
            "doesn't reflect. Ghidra dropped a post-call memcpy "
            "(`local_dst = local_src;`) leaving one local uninitialized "
            "at runtime. See §20 — typical fix is to pass the real "
            "source local directly instead of the uninitialized "
            "scratch.".format(var=local.name, type=local.type, blocks=func.cave_sizes.count(size))))
    return suspects


def _is_only_consumed(func, local):
    """True when every use of a local is `CONSUMER(&local, ...)`: the read-only
    FIRST argument of a known matrix consumer."""
    var_re = re.compile(r"\b" + re.escape(local.name) + r"\b")
    consumer_re = re.compile(
        r"(?:" + "|".join(_CAVE_DEST_CONSUMERS) + r")\w*\s*\(\s*&\s*" + re.escape(local.name) + r"\b")
    # Fewer consumer matches than mentions on a line: the local is used some
    # other way there (producer output, field access, bare use)
    uses = [(len(var_re.findall(line)), len(consumer_re.findall(line)))
            for j, line in enumerate(func.lines) if j != local.line]
    return any(count for count, _ in uses) and all(count == consumed for count, consumed in uses)


def _orphan_destinations(func, flagged):
    """Destinations of a copy whose source is a lost stack slot.

    Ghidra sometimes emits the cave-copy SOURCE as a raw
    `(TYPE *)&stack0xXXXXXXXX` (§14) instead of a declared local, so the pair
    can't be seen. The dropped copy then leaves a *declared* destination local
    of the same eligible type that is read but never produced. We can't tell a
    producer output-param write (`build(&local, ..)`, `multiply(.., &local)`)
    from a read just by seeing `&local`, so to stay FP-free only a local that
    matrix consumers alone use is flagged.
    Canonical: CStranger::renderOpaque hat transform —
      multiply(.., (CMatrix3x4f *)&stack0x..); getTranslation(&local_13c, ..);
      matrixToEulerAngles(&local_13c, ..)  — local_13c read, never produced.
    """
    orphan_types = set(_CAVE_STACK0X_SRC_RE.findall(func.code))
    return [
        func.suspect(
            local.line,
            "{type} {var}; (read-only by consumer, never"
            " produced; orphan stack0x cave source)".format(type=local.type, var=local.name),
            "Struct-type local `{var}` ({type}) is only ever read "
            "(passed as the first arg of a matrix consumer) and is "
            "never produced, while a matching {type} cave-block copy "
            "exists in the `.asm` and the decompile has an orphaned "
            "`(... *)&stack0xXXXX` cave-copy source. Ghidra dropped "
            "the post-call memcpy and emitted its source as a lost "
            "stack slot, leaving `{var}` uninitialised at runtime. "
            "See §20 — fix by directing the producing call's output "
            "into `{var}` (or restoring the `{var} = <src>;` "
            "copy).".format(var=local.name, type=local.type))
        for local in func.scalars
        if local.type in orphan_types and local.line + 1 not in flagged and _is_only_consumed(func, local)]


def _stale_consumer(func, consumers, line, out):
    """(line, matrix) of the orientation consumer that reads an older matrix
    than `out`, which the multiply on `line` made; None when there is none."""
    # OUT must be decomposed element-wise (its translation extracted), and must
    # never itself feed an orientation consumer — otherwise the fresh matrix's
    # orientation IS taken and there is no stale read.
    if not re.search(r"\b" + re.escape(out) + r"\.m\[", func.code) or any(name == out for _, name in consumers):
        return None
    # The first orientation consumer shortly after the multiply
    first = next(((j, name) for j, name in consumers if line < j <= line + 25), None)
    # STALE must be a real, earlier-produced matrix (stale, not uninit;
    # the uninit case is the job of the passes on the declarations).
    return first if first and _matrix_is_produced(func.code, first[1]) else None


def _stale_matrices(func):
    """Orientation consumers that read a matrix a dropped copy would have
    refreshed (see the comment on `_MULT_OUT_RE` above). Needs a 48-byte
    (CMatrix3x4f) cave block, so it only fires where Watcom copied a matrix."""
    if 48 not in func.cave_sizes:
        return []
    consumers = [(j, m.group(1)) for j, m in enumerate(map(_ORIENT_CONSUMER_RE.search, func.lines)) if m]
    suspects = []
    outputs = [(i, m.group(1)) for i, m in enumerate(map(_MULT_OUT_RE.search, func.lines)) if m]
    for i, out in outputs:
        found = _stale_consumer(func, consumers, i, out)
        if found is None:
            continue
        names = {'stale': found[1], 'out': out}
        suspects.append(func.suspect(
            found[0],
            "matrixTo...(&{stale}) reads stale matrix; cave copy "
            "`{stale} = {out}` (multiply output) was dropped".format(**names),
            "Orientation consumer reads matrix `{stale}` but the "
            "adjacent multiply output `{out}` — already decomposed for "
            "position (`{out}.m[..]`) just above — is the matrix that "
            "should feed it. Watcom copied `{out}` into `{stale}` after "
            "the multiply (a 48-byte cave block in the `.asm`); Ghidra "
            "dropped that copy, so `{stale}` holds a stale pre-transform "
            "value. Taking position from `{out}` and orientation from a "
            "different matrix is geometrically inconsistent. See §20 — "
            "fix by passing `&{out}` to the consumer (or restoring the "
            "`{stale} = {out};` copy).".format(**names)))
    return suspects


def _is_partial_copy(func, line, local, src):
    """True when the field assigned on `line` is the only one of the local that
    is, the local is passed by address, and so is the struct it comes from
    (which a call then filled): a struct copy, not a scalar extraction."""
    others = [text for j, text in enumerate(func.lines) if j != local.line]
    field_write = re.compile(r"\b" + re.escape(local.name) + r"\.\w+\s*=(?!=)")
    return (all(any(re.search(r"&\s*" + re.escape(name) + r"\b", text) for text in others) for name in (local.name, src))
            and not any(field_write.search(text) for j, text in enumerate(func.lines) if j not in (line, local.line)))


def _partial_copies(func):
    """Copies one field survives of (`A.F = B.F;`): the destination is both
    assigned and used, so the passes on unreferenced locals can't see it."""
    scalars = {local.name: local for local in func.scalars}
    suspects = []
    for i, m in enumerate(map(_PARTIAL_FIELD_COPY_RE.match, func.lines)):
        if not m:
            continue
        dst, dst_field, src, src_field = m.groups()
        local = scalars.get(dst)
        if local is None or dst == src or dst_field != src_field or not _is_partial_copy(func, i, local, src):
            continue
        suspects.append(func.suspect(
            i,
            "{d}.{f} = {s}.{f}; (partial struct copy — expected {d} = {s};)".format(d=dst, s=src, f=dst_field),
            "Partial cave copy: `{d}` ({t}) receives ONLY field `.{f}` from "
            "`{s}` and is then passed by address to a call, but the `.asm` "
            "has a full {t}-sized cave-block struct copy. Ghidra truncated a "
            "`{d} = {s};` struct copy to one field, leaving `{d}`'s other "
            "fields uninitialised at runtime. See §20 — restore the full "
            "copy `{d} = {s};`.".format(d=dst, s=src, t=local.type, f=dst_field)))
    return suspects


def _single_copies(func, candidates, flagged):
    """ONE dropped copy. The pair needs two dead locals so a lone output param
    cannot flag a function; a single dropped copy leaves only one - its source,
    written by a call and never read - while the destination is read (possibly
    several times) and so is not "passed once". Flagged when the dead source
    has a same-typed partner that is never assigned and whose every use is a
    read-only argument (a position other than the callee's returned output).
    Canonical: CZombie::renderTransparent - getBoneModelMatrix(.., &local_c4);
    cave 03fc3940 copies it to local_f4; three
    transformVector3x4(.., .., &local_f4) read a never-written matrix."""
    if len(candidates) != 1:
        return []
    source = candidates[0]
    src = source.name + '[0]' if source.is_array else source.name
    return [
        func.suspect(
            local.line,
            "{t} {d}; read-only, never written; {s} written, "
            "never read (expected {d} = {s};)".format(t=local.type, d=local.name, s=src),
            "Struct-type local `{d}` ({t}) is only ever read - every use "
            "is a read-only argument - and is never written, while "
            "`{s}` ({t}) is written by a call and never read, and the "
            "`.asm` has a {t}-sized cave-block struct copy. Ghidra "
            "dropped the `{d} = {s};` copy, so `{d}` is uninitialised at "
            "runtime. See §20 - restore the copy, or read `{s}` "
            "directly.".format(d=local.name, s=src, t=local.type))
        for local in func.scalars
        if local.type == source.type and local != source and local.line + 1 not in flagged
        and _is_read_only_struct_local(func.lines, local.line, local.name, func.callee_out_arg)]


def _is_read_only_struct_local(lines, decl_line, var_name, callee_out_arg):
    """True when every use of `var_name` is `&var_name` passed as a top-level
    argument of a known `_FUN_` call at a position other than that callee's
    returned-output argument, and it is never assigned. A use the scanner can
    not classify (unknown callee, bare use, field access) makes it False."""
    var_re = re.compile(r"\b" + re.escape(var_name) + r"\b")
    addr_re = re.compile(r"^\s*&\s*" + re.escape(var_name) + r"\s*$")
    call_re = re.compile(r"([\w:]*_FUN_([0-9a-fA-F]+))\s*\(")
    uses = 0
    for idx, line in enumerate(lines):
        if idx == decl_line or not var_re.search(line):
            continue
        stmt = _statement_at(lines, idx)[2]
        occurrences = len(var_re.findall(stmt))
        read_only = 0
        for cm in call_re.finditer(stmt):
            out_arg = callee_out_arg.get(cm.group(2))
            call = _extract_balanced_parens(stmt[cm.end() - 1:])
            if call is None:
                continue
            for pos, arg in enumerate(_split_top_level(call[1:-1])):
                if addr_re.match(arg):
                    if out_arg is None or out_arg == pos:
                        return False
                    read_only += 1
        if read_only != occurrences:
            return False
        uses += occurrences
    return uses > 0


def identify_missing_cave_copy(decompiled_code, assembly_code):
    """Detect Watcom post-call struct-memcpy blocks ("cave copies") that
    Ghidra failed to translate, leaving struct-type locals uninitialized.

    The signal requires both sources:
    - `.asm` contains ≥ 2 runs of 12+ consecutive MOV-pairs (48-byte struct
      copies — Ghidra's signature for Watcom's inline struct memcpy).
    - `.cpp` decompile has ≥ 2 struct-type locals that are declared and
      passed once by address with no other reference in the function body.

    When both match, the function likely suffers the cave-copy-omission bug:
    some local passed as an input to a later call is actually uninitialized
    at runtime because the pre-call `local_dst = local_src` struct copy was
    dropped by the decompiler. See §20 for the fix pattern.

    Args:
        decompiled_code: The decompiled C pseudocode string.
        assembly_code: The function's assembly listing (from `.asm`).

    Returns:
        List of suspect dicts, one per affected local.
    """
    cave_sizes = _find_cave_copy_blocks(assembly_code)
    if not decompiled_code or not cave_sizes:
        return []
    lines = decompiled_code.split('\n')
    func = _Function(decompiled_code, lines, cave_sizes, _parse_callee_signatures(assembly_code),
                     _struct_locals(lines, _eligible_types(cave_sizes)))
    candidates = [local for local in func.locals if _is_passed_once(func, local)]
    suspects = _dropped_pair(func, candidates)
    # A declaration is reported once, by the first pass that finds it
    suspects += _orphan_destinations(func, {s['line'] for s in suspects})
    suspects += _stale_matrices(func) + _partial_copies(func)
    return suspects + _single_copies(func, candidates, {s['line'] for s in suspects})
