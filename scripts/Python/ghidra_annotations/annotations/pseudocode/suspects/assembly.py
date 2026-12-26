# Auto-split from the former monolithic suspects.py — see suspects/__init__.py.
"""Assembly-text suspect detectors: displaced/wrong global access at the asm
level, unrolled rep-movs/stos block reconstruction, and cave-copy detection."""

import bisect
import re
from ghidra_annotations.annotations.pseudocode.pass_by_value import byvalue_callee
from ._common import (
    SUSPECT_SEVERITY, _find_global_at, _find_global_in_range, _normalize_addr
)
from ._structtypes import (
    _SFO_SIG_RE, _sfo_resolve_var_types, resolve_access_path_type
)


# These detectors read two forms of the same listing. The export hands them
# `generate_assembly_code_rich` text, where an instruction is `// ADDR: INSTR`
# and its notes follow it as `//   XREF to: ...` and `//   Label: ...` lines.
# The on-disk `.asm` writes the instruction as `INSTR ; ADDR` and the notes as
# `;   XREF to: ...` lines. A note is never an instruction in either form.
_RICH_INSTR_RE = re.compile(r'//\s*[0-9a-fA-F]{6,8}:')


def _is_asm_note(line):
    """True for a note line of either listing form (see _RICH_INSTR_RE)."""
    s = line.strip()
    return s.startswith(';') or (s.startswith('//') and not _RICH_INSTR_RE.match(s))



def identify_assembly_suspects(assembly_code, func_calls=None):
    """Identify suspect patterns in assembly code.

    Currently detects:
    - MMX instructions (MOVQ, EMMS, etc.) which indicate SIMD code that
      may not decompile cleanly
    - CPU detection instructions (CPUID, PUSHFD, POPFD) which indicate
      CPU feature detection code that may have unusual decompilation
    - By-value struct passing: detected by checking if the function calls
      any known by-value callee (clipAndDrawLine2D, clipAndDrawLine3D,
      calculateMainDataSize, CSfxSlot_mix)

    Args:
        assembly_code: The assembly code as a string
        func_calls: Optional list of called function dicts with 'name' keys

    Returns:
        A list of suspect dictionaries with line, type, match, text, and description
    """
    suspects = []

    if not assembly_code:
        return suspects

    # MMX instruction patterns
    mmx_pattern = re.compile(
        r'\b(MOVQ|MOVD|PACKSSWB|PACKSSDW|PACKUSWB|PUNPCKHBW|PUNPCKHWD|PUNPCKHDQ|'
        r'PUNPCKLBW|PUNPCKLWD|PUNPCKLDQ|PADDB|PADDW|PADDD|PADDSB|PADDSW|PADDUSB|'
        r'PADDUSW|PSUBB|PSUBW|PSUBD|PSUBSB|PSUBSW|PSUBUSB|PSUBUSW|PMULLW|PMULHW|'
        r'PMADDWD|PCMPEQB|PCMPEQW|PCMPEQD|PCMPGTB|PCMPGTW|PCMPGTD|PAND|PANDN|'
        r'POR|PXOR|PSLLW|PSLLD|PSLLQ|PSRLW|PSRLD|PSRLQ|PSRAW|PSRAD|EMMS)\b',
        re.IGNORECASE
    )

    # MM register pattern (MM0-MM7)
    mm_reg_pattern = re.compile(r'\bMM[0-7]\b', re.IGNORECASE)

    # CPU detection instruction patterns (CPUID, EFLAGS manipulation)
    cpuid_pattern = re.compile(r'\bCPUID\b', re.IGNORECASE)
    eflags_pattern = re.compile(r'\b(PUSHFD?|POPFD?|LAHF|SAHF)\b', re.IGNORECASE)

    lines = assembly_code.split('\n')
    mmx_found = False
    first_mmx_line = None
    mmx_instructions = set()

    for line_num, line in enumerate(lines, 1):
        if not line.strip() or _is_asm_note(line):
            continue

        # Check for MMX instructions
        mmx_match = mmx_pattern.search(line)
        if mmx_match:
            mmx_found = True
            mmx_instructions.add(mmx_match.group(1).upper())
            if first_mmx_line is None:
                first_mmx_line = line_num

        # Also check for MM register usage
        if not mmx_found and mm_reg_pattern.search(line):
            mmx_found = True
            first_mmx_line = line_num

    # Add a single suspect for MMX usage (not one per instruction)
    if mmx_found:
        suspects.append({
            'line': first_mmx_line,
            'type': 'mmx_assembly',
            'match': ', '.join(sorted(mmx_instructions)[:5]) if mmx_instructions else 'MMX',
            'text': 'Function uses MMX instructions',
            'description': 'MMX/SIMD assembly - may not decompile to clean C code'
        })

    # Check for CPUID instructions (CPU feature detection)
    cpuid_found = False
    eflags_manip = False
    first_cpuid_line = None

    for line_num, line in enumerate(lines, 1):
        if not line.strip() or _is_asm_note(line):
            continue

        if cpuid_pattern.search(line):
            cpuid_found = True
            if first_cpuid_line is None:
                first_cpuid_line = line_num

        if eflags_pattern.search(line):
            eflags_manip = True

    # Add suspect for CPUID usage
    if cpuid_found:
        desc = 'CPU detection code using CPUID'
        if eflags_manip:
            desc += ' with EFLAGS manipulation'
        suspects.append({
            'line': first_cpuid_line,
            'type': 'cpuid_assembly',
            'match': 'CPUID',
            'text': 'Function uses CPUID instruction',
            'description': desc + ' - expected unusual decompilation patterns'
        })

    # Check for by-value struct passing by matching called function names
    # against BYVALUE_CALLEES (pass_by_value.py).
    if func_calls:
        matched_callees = [name for name in map(byvalue_callee, func_calls) if name]
        if matched_callees:
            suspects.append({
                'line': 1,
                'type': 'byvalue_struct_passing',
                'match': ', '.join(sorted(set(matched_callees))),
                'text': 'Function calls by-value struct passing functions',
                'description': 'Calls %s - decompiler cannot recognize by-value pattern' % ', '.join(sorted(set(matched_callees)))
            })

    return suspects




# SIB addressing pattern: [REG*SCALE + 0xADDRESS] in assembly
# Captures: (1) scale factor and (2) hex displacement address
# Matches patterns like: [EAX*0x8 + 0x3342b48], [EBX*0x4 + 0x2d01924]
_SIB_PATTERN = re.compile(
    r'\[\w+\*(?:0x)?([0-9a-fA-F]+)\s*\+\s*(?:0x)?([0-9a-fA-F]{6,8})\]'
)




def identify_displaced_global_access(assembly_code, global_interval_map=None):
    """Detect compiler-displaced scaled index addressing in assembly.

    When the compiler optimizes scaled index addressing (e.g. [EAX*8 + base]),
    it may fold a register increment into the displacement, shifting the base
    address by one scale factor. If this shifted address lands inside an
    adjacent global's memory range, Ghidra misresolves the access through
    the wrong global.

    Detection: scan assembly for [REG*SCALE + DISP] patterns where:
    1. DISP falls inside global A's range (but NOT at A's start address,
       since that would be a normal array access into A)
    2. A different global B starts within (DISP, DISP+SCALE] — meaning the
       scaled access crosses from A into B's territory

    Args:
        assembly_code: The assembly code as a string
        global_interval_map: Sorted interval map from build_global_interval_map().
                             If None, detection is skipped.

    Returns:
        A list of suspect dictionaries
    """
    suspects = []

    if not assembly_code or not global_interval_map:
        return suspects

    lines = assembly_code.split('\n')
    seen = set()  # Deduplicate by (address, displacement)

    for line_num, line in enumerate(lines, 1):
        line_stripped = line.strip()
        if not line_stripped or _is_asm_note(line):
            continue

        # The instruction's address, in either listing form
        addr_m = _ASM_LINE_ADDR_RE.search(line)
        instr_addr = addr_m.group(1) if addr_m else ''

        for m in _SIB_PATTERN.finditer(line):
            # Both groups are hex digits only, so neither int() can fail
            scale = int(m.group(1), 16)
            disp = int(m.group(2), 16)

            # Skip tiny scales (not array indexing) or unreasonable ones
            if scale < 2 or scale > 64:
                continue

            dedup_key = (instr_addr, disp)
            if dedup_key in seen:
                continue

            # Check: does disp fall inside global A (but NOT at its start)?
            containing = _find_global_at(disp, global_interval_map)
            if containing is None:
                continue

            container_name, _container_type, container_start = containing

            # Look up the interval to get the size of the containing global
            starts = [iv[0] for iv in global_interval_map]
            c_idx = bisect.bisect_right(starts, disp) - 1
            container_end = global_interval_map[c_idx][1]
            container_size = container_end - container_start

            # If disp is at the start of a global that is large enough for the
            # scale factor, this is a normal array access (e.g. [EAX*4 + g_Array])
            if disp == container_start and container_size >= scale * 2:
                continue

            # Check: is there a different global B starting within (disp, disp+scale]?
            # This means the access crosses from A into B's territory
            target = _find_global_in_range(disp, disp + scale, global_interval_map, container_name)

            if target is None:
                continue

            target_name, _target_type, target_start = target

            # Skip if the target is a sub-element of the container
            # (e.g. g_Array[1] inside g_Array, or DAT_ inside a named global)
            if (target_name.startswith(container_name + '[') or
                    target_name.startswith(container_name + '.')):
                continue
            # Skip DAT_ targets that are inside the container's range
            # (these are unnamed sub-references, not real separate globals)
            if target_name.startswith('DAT_') and target_start < container_start + container_size:
                continue
            # Skip switch table data (not real globals)
            if (container_name.startswith('switchdata') or
                    container_name.startswith('PTR_case') or
                    target_name.startswith('switchdata') or
                    target_name.startswith('PTR_case')):
                continue

            seen.add(dedup_key)

            suspects.append({
                'line': line_num,
                'type': 'displaced_global_access',
                'match': '0x%x' % disp,
                'text': line_stripped,
                'description': (
                    'Compiler displaced index base: [reg*%d + 0x%x] lands in %s '
                    'but intended target is %s at 0x%x (displaced by %d bytes)'
                    % (scale, disp, container_name,
                       target_name, target_start, target_start - disp)),
                'severity': SUSPECT_SEVERITY.get('displaced_global_access', 'moderate'),
                'displaced_from': container_name,
                'intended_global': target_name,
                'displacement': '0x%x' % disp,
                'scale': scale,
                'instruction_address': instr_addr,
            })

    return suspects


# =============================================================================
# Phantom float->int conversion (§32)
# =============================================================================
#
# A float->int NUMERIC conversion on x87 requires a store-integer instruction —
# `FIST` / `FISTP`. (Watcom 11 emits these inline; the corpus contains no
# `_ftol`-style conversion helper calls, so the instruction is the whole story.)
# When a function's `.asm` has NO `FIST`/`FISTP` at all, every `(int)<float>` in
# its decompile is fabricated: Ghidra assigned a float type to a stack slot the
# binary reads as an integer, or lost an integer local entirely and reached for
# a float field that happens to occupy the slot it wanted.
#
# Canonical (CScat::blendAimBones — a bone index served from a quaternion):
#     blendBoneRotations(&model, &local_6c, t, (int)local_6c.z, cb);
# The real argument was `g_ScatIndices[5]`, an int local Ghidra dropped; `.z` of
# the quaternion being passed alongside it is what landed in the slot. The
# blended rotation went to whatever bone that float's bit pattern indexed.
#
# Scope: the FIELD-path shape (`(int)local.field`, `(int)local.a.b`) only. The
# bare-local shape (`(int)fVar4` on a mistyped float local) is the same root
# cause but resolves to a Ghidra-side retype rather than a `.keep` edit, and is
# deliberately not reported here.
#
# Not flagged (other detectors own them):
#   - bit-pattern compares  `(int)x.f < 0x40c00001`  -> bit_int_float_compare
#   - fast-(inv-)sqrt magic  `(int)x >> 1 + g_FastSqrtMagic` -> fast_sqrt_inline
#   - pointer / array roots  `(int)pdVar9`, `(int)afStack_4e0` -> pointer_truncation
_PHANTOM_F2I_FIST_RE = re.compile(r'\bFISTP?\b')


_PHANTOM_F2I_CAST_RE = re.compile(
    r'\((?:int|uint)\)\s*([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)+)')


_PHANTOM_F2I_PTR_DECL_RE = re.compile(
    r'^\s*[A-Za-z_]\w*\s*\*+\s*([A-Za-z_]\w*)\s*[;=]', re.M)


_PHANTOM_F2I_ARR_DECL_RE = re.compile(
    r'^\s*[A-Za-z_]\w*\s+([A-Za-z_]\w*)\s*\[', re.M)


_PHANTOM_F2I_MAGIC_RE = re.compile(r'g_Fast(?:Inv)?SqrtMagic')


_PHANTOM_F2I_FLOAT_TYPES = frozenset(('float', 'double', 'float10'))


def _phantom_f2i_skip_roots(decompiled_code):
    """The pointers and arrays among the variables and parameters, whose casts convert no float field."""
    roots = set(_PHANTOM_F2I_PTR_DECL_RE.findall(decompiled_code))
    roots |= set(_PHANTOM_F2I_ARR_DECL_RE.findall(decompiled_code))
    sig_m = _SFO_SIG_RE.search(decompiled_code)
    params = sig_m.group(1).split(',') if sig_m else []
    pointers = (re.match(r'^\s*[A-Za-z_]\w*\s*\*+\s*([A-Za-z_]\w*)\s*$', part) for part in params)
    return roots | {pm.group(1) for pm in pointers if pm}


def _is_bit_compare(cast, line):
    """Whether a cast is compared with a hex literal as a bit pattern — bit_int_float_compare."""
    cast = re.escape(cast)
    return re.search(cast + r'\s*[<>=!]=?\s*0x[0-9a-fA-F]{6,}', line) or \
        re.search(r'0x[0-9a-fA-F]{6,}\s*[<>=!]=?\s*' + cast, line)


def _phantom_f2i_suspect(line_number, line, cast, path):
    return {
        'line': line_number,
        'type': 'phantom_float_to_int',
        'match': cast,
        'text': line.strip()[:120],
        'description': (
            "`{expr}` numerically converts float field `{path}` to an "
            "integer, but this function's `.asm` contains no "
            "`FIST`/`FISTP` — the binary never performs a float-to-int "
            "conversion here, so the cast is fabricated. Ghidra lost "
            "the real integer (usually a local or global it dropped) "
            "and reached for a float field sharing the stack slot. See "
            "§32 — recover the true value from the asm; do not keep "
            "the cast.").format(expr=cast, path=path),
        'severity': 'moderate',
    }


def identify_phantom_float_to_int(decompiled_code, assembly_code,
                                  struct_layout_map=None):
    """Detect `(int)<float struct field>` casts the assembly cannot perform.

    Gated on the function's `.asm` containing no `FIST`/`FISTP`, which makes a
    numeric float-to-int conversion impossible in the original binary — so the
    cast is a decompiler fabrication over a stack slot Ghidra mistyped, and the
    integer the code needs has to be recovered from the asm. See §32.

    Type-aware: needs a struct layout map to resolve the field's declared type,
    and is inert without one.

    Args:
        decompiled_code: The decompiled C pseudocode string.
        assembly_code: The function's assembly listing (from `.asm`).
        struct_layout_map: struct name -> field layout, from
            `get_struct_layout_map()` / `build_struct_layout_map()`.

    Returns:
        List of suspect dicts, one per cast site.
    """
    if not decompiled_code or not assembly_code or not struct_layout_map:
        return []
    if _PHANTOM_F2I_FIST_RE.search(assembly_code):
        return []
    var_types = _sfo_resolve_var_types(decompiled_code)
    skip_roots = _phantom_f2i_skip_roots(decompiled_code)

    suspects = []
    for line_number, line in enumerate(decompiled_code.split('\n'), 1):
        if line.strip().startswith('//') or _PHANTOM_F2I_MAGIC_RE.search(line):
            continue
        for m in _PHANTOM_F2I_CAST_RE.finditer(line):
            path = m.group(1)
            if (path.split('.')[0] not in skip_roots
                    and resolve_access_path_type(path, var_types, struct_layout_map) in _PHANTOM_F2I_FLOAT_TYPES
                    and not _is_bit_compare(m.group(0), line)):
                suspects.append(_phantom_f2i_suspect(line_number, line, m.group(0), path))
    return suspects




# Watcom emits inline `memset` as a `REP STOS{B,W,D}` instruction. Ghidra
# unrolls the REP prefix into a countdown for-loop in the decompile:
#     for (; iVar != 0; iVar = iVar + -1) { *p = const; p = p + 1; }
# The source-side pattern is too generic to safely match (any element-wise
# clear loop looks the same), so we anchor on the asm: `STOS{B,W,D}.REP`
# with the `.REP` suffix (Ghidra's notation for a REP-prefixed string op) is
# unambiguous evidence of an inline memset. A bare `STOSD ES:EDI` without
# `.REP` is a single store and not flagged.
_REP_STOS_RE = re.compile(r'\bSTOS([BWD])\.REP\b', re.IGNORECASE)


# Ghidra asm format: `    INSTRUCTION    ; ADDRESS [| optional comment]`
# Matches the instruction address in either assembly representation:
#   * raw `generate_assembly_code_rich` form `// 0047a929: MOVSD.REP ...`
#     (address prefix) — this is what the asm-side detectors actually run
#     on at export time (`result.assembly_code`).
#   * reformatted on-disk `.asm` form `MOVSD.REP ... ; 0047a929`
#     (address suffix) — used by ad-hoc tooling reading the file.
# `search` returns the leftmost match, so the `// ADDR:` prefix is preferred
# over any hex that appears inside a trailing `; comment` (e.g. a CALL line
# whose signature comment contains a `0x...` target address).
_ASM_LINE_ADDR_RE = re.compile(r'(?:^\s*//\s*|;\s*)([0-9a-fA-F]{6,8})\b')




def _collect_rep_sites(assembly_code, rep_re):
    """Return a list of (line_index, size_letter, raw_line) for each
    `.REP`-suffixed string instruction matched by `rep_re`. Skips comments
    and blanks. line_index is 0-based into the .split('\\n') list. The
    callers return early on an empty listing.
    """
    sites = []
    for i, line in enumerate(assembly_code.split('\n')):
        if _is_asm_note(line):
            continue
        m = rep_re.search(line)
        if not m:
            continue
        sites.append((i, m.group(1).upper(), line))
    return sites




def _suppress_byte_tails(sites, lines, max_intervening=5):
    """Return the set of indices in `sites` whose suspect is suppressed
    because the site is the byte-tail of a preceding dword/word REP.

    Watcom emits a variable-count REP as a `{D,W}` chunk loop followed by
    a `B` tail loop:
        MOV ECX, n
        SHR ECX, 2
        MOVSD.REP
        MOV CL, n_low
        AND CL, 3
        MOVSB.REP
    The MOVSB.REP is not an independent memcpy — it's the tail of the
    preceding MOVSD.REP. Same for STOSD/STOSW + STOSB. Pair them so the
    detector reports one suspect per logical memcpy/memset site.
    """
    paired = set()
    for i in range(len(sites) - 1):
        cur_line_idx, cur_size, _ = sites[i]
        nxt_line_idx, nxt_size, _ = sites[i + 1]
        if cur_size not in ('D', 'W') or nxt_size != 'B':
            continue
        intervening = 0
        for j in range(cur_line_idx + 1, nxt_line_idx):
            if lines[j].strip() and not _is_asm_note(lines[j]):
                intervening += 1
        if intervening <= max_intervening:
            paired.add(i + 1)
    return paired




# Ghidra emits `/* WARNING: Removing unreachable block (ram,0xADDR) */` for
# each basic block it proved dead (e.g. a swap guarded by `CMP EAX,EAX; JLE`
# that always skips it — the faithful no-op sort in sortPolygonsByTexture).
# A `REP MOVS/STOS` is a hardware loop, so Ghidra always models it as its own
# basic block — meaning an unreachable REP's instruction address is itself the
# block-start address listed here. Suppressing asm-side memcpy/memset suspects
# at these addresses keeps the dead-code copies from being flagged on a keep
# that correctly omits them.
_UNREACHABLE_BLOCK_RE = re.compile(
    r'WARNING:\s*Removing unreachable block\s*\(ram,0x([0-9a-fA-F]+)\)',
    re.IGNORECASE)




def extract_unreachable_block_addrs(decompiled_code):
    """Return the set of normalized addresses Ghidra removed as unreachable.

    Parsed from the `WARNING: Removing unreachable block (ram,0xADDR)`
    comments at the top of the decompile. Used to suppress asm-side
    memcpy/memset suspects that live in provably-dead blocks.
    """
    if not decompiled_code:
        return set()
    return {_normalize_addr(m.group(1))
            for m in _UNREACHABLE_BLOCK_RE.finditer(decompiled_code)}




def identify_unrolled_memset_blocks(assembly_code, unreachable_addrs=None):
    """Detect Watcom `REP STOS{B,W,D}` (inline memset) instructions.

    Each `.REP`-suffixed STOS in the asm corresponds to a countdown
    for-loop in the decompile that should collapse to a `memset()` call in
    a `.keep`. The B/W/D variant tells you the element stride (1/2/4).

    Pairing: a `STOSD/STOSW.REP` followed within a few instructions by
    `STOSB.REP` is the canonical Watcom variable-count emit (chunk loop
    plus byte tail) — counted as one site, not two.

    Args:
        assembly_code: The function's assembly listing (from `.asm`).

    Returns:
        List of suspect dicts, one per `STOS.REP` site after pairing. The
        reported `line` is the .asm line number (the .cpp doesn't have a
        unique anchor — the user finds the matching countdown for-loop in
        the function body and replaces it with
        `memset(dst, value, count * stride)`).
    """
    suspects = []
    if not assembly_code:
        return suspects
    unreachable_addrs = unreachable_addrs or set()
    lines = assembly_code.split('\n')
    sites = _collect_rep_sites(assembly_code, _REP_STOS_RE)
    paired = _suppress_byte_tails(sites, lines)
    for idx, (line_idx, size_letter, line) in enumerate(sites):
        if idx in paired:
            continue
        stride = {'B': 1, 'W': 2, 'D': 4}[size_letter]
        addr_m = _ASM_LINE_ADDR_RE.search(line)
        addr = addr_m.group(1) if addr_m else '????????'
        if addr_m and _normalize_addr(addr_m.group(1)) in unreachable_addrs:
            continue
        suspects.append({
            'line': line_idx + 1,
            'type': 'unrolled_memset',
            'match': 'STOS%s.REP' % size_letter,
            'text': line.strip()[:120],
            'description': (
                'Watcom inline memset (REP STOS%s at %s, %d-byte stride). '
                'Ghidra reconstructs this as a countdown for-loop with '
                'element-by-element writes; replace the loop with '
                'memset(dst, value, count * %d) in a .keep.' % (
                    size_letter, addr, stride, stride)),
            'severity': 'moderate',
        })
    return suspects




# Same idea as `STOS.REP`, applied to `MOVS{B,W,D}.REP`. Each is an inline
# `memcpy`/`memmove`. Ghidra reconstructs them as countdown for-loops with
# either typed pointer dereferences (`*(uint *)dst = *(uint *)src;`) or
# element-by-element field/index assignments (`dst->m[0].w = src->m[0].w;`).
# The source-side `unrolled_memcpy` detector catches the first
# shape but misses the second when the LHS/RHS has an
# arrow or index — in that case the suspect lands as `pointer_cast` only.
# The asm-based detector here catches *all* REP MOVS sites unambiguously.
_REP_MOVS_RE = re.compile(r'\bMOVS([BWD])\.REP\b', re.IGNORECASE)



# Watcom call-ABI struct-by-value pass fingerprint. The compiler lowers
# pass-by-value of a struct argument to:
#     SUB ESP, byte_size       ; allocate outgoing-args slot
#     MOV EDI, ESP             ; EDI -> outgoing-args region
#     MOV ECX, dword_count     ; size in dwords
#     LEA/MOV ESI, src
#     MOVS{B,W,D}.REP
#     [optionally chain more args, sharing EDI advance through the chain]
#     CALL target
# The unique signature is `MOV EDI, ESP` (or `LEA EDI, [ESP+const]`) — a
# real user-level memcpy never aims at the freshly-allocated outgoing-args
# slot, so EDI=ESP is exclusive to the call-ABI lowering. Suppressing on
# this signal eliminates pass-by-value false positives from the asm-side
# `unrolled_memcpy` detector without risking real memcpys.
_RE_MOV_EDI_FROM_ESP = re.compile(
    r'\b(?:MOV\s+EDI\s*,\s*ESP\b|LEA\s+EDI\s*,\s*\[\s*ESP\b)',
    re.IGNORECASE)


# Any instruction that re-points EDI at something other than ESP — these
# break the EDI=ESP-relative chain when scanning backward. MOVSD/MOVSW/MOVSB
# (with or without REP) advance EDI but preserve the chain, so they're not
# in this list.
_RE_EDI_REPOINTED = re.compile(
    r'\b(?:MOV\s+EDI\s*,(?!\s*ESP\b)|LEA\s+EDI\s*,(?!\s*\[\s*ESP\b)|'
    r'POP\s+EDI\b|XOR\s+EDI\b|ADD\s+EDI\s*,|SUB\s+EDI\s*,|'
    r'INC\s+EDI\b|DEC\s+EDI\b)',
    re.IGNORECASE)




def _walkback_finds_edi_esp(lines, start_idx, max_instrs):
    """Walk backward from start_idx-1 through real asm instructions, looking
    for `MOV EDI, ESP` (or `LEA EDI, [ESP+const]`) before any EDI-repointing
    instruction. Returns True on hit, False on chain-break or window-exhausted.
    """
    count = 0
    j = start_idx - 1
    while j >= 0 and count < max_instrs:
        s = lines[j].strip()
        if s and not _is_asm_note(s):
            count += 1
            if _RE_MOV_EDI_FROM_ESP.search(s):
                return True
            if _RE_EDI_REPOINTED.search(s):
                return False
        j -= 1
    return False




def _is_call_abi_pass_by_value(rep_line_idx, lines, max_instrs=24,
                                cave_max_instrs=40):
    """Check if a `MOVS.REP` at lines[rep_line_idx] is a Watcom call-ABI
    struct-by-value push (suppress) rather than a user-level memcpy (flag).

    Two probes, both looking for `MOV EDI, ESP` without an intervening
    EDI-repoint:

    1. Linear walkback through the preceding `max_instrs` real instructions.
       Catches the simple case where the SUB ESP / MOV EDI ESP / MOVSD.REP
       block is contiguous with the call site.

    2. Cave-fixup walkback. Some MOVSD.REP sites are reached only via JMP
       from a far cave block (post-`fix_movsd_caves.py`); the EDI=ESP setup
       lives in the cave, not in linear order. If the MOVSD.REP's address
       is the target of any `JMP 0xADDR` in the asm, walk back from each
       such JMP source up to `cave_max_instrs` (caves typically run 25-30
       instructions before the JMP-back).

    Real user memcpys aim EDI at a stack local (`LEA EDI, [EBP-N]`) or a
    heap pointer (`MOV EDI, [some_mem]`) — both hit `_RE_EDI_REPOINTED`
    first and break the chain, so this rule is FP-safe.
    """
    if _walkback_finds_edi_esp(lines, rep_line_idx, max_instrs):
        return True

    # Cave-fixup probe: find JMPs targeting this MOVSD.REP's address and
    # walk back from each source.
    addr_m = _ASM_LINE_ADDR_RE.search(lines[rep_line_idx])
    if not addr_m:
        return False
    addr = addr_m.group(1).lower()
    addr_norm = addr.lstrip('0') or '0'
    jmp_re = re.compile(
        r'\bJMP\s+0x0*' + addr_norm + r'\b', re.IGNORECASE)
    for i, line in enumerate(lines):
        if i == rep_line_idx:
            continue
        if jmp_re.search(line):
            if _walkback_finds_edi_esp(lines, i, cave_max_instrs):
                return True
    return False




def identify_unrolled_memcpy_blocks(assembly_code, unreachable_addrs=None):
    """Detect Watcom `REP MOVS{B,W,D}` (inline memcpy/memmove) instructions.

    Complements the source-side `identify_unrolled_memcpy_loops` — that
    detector requires `*ptr = *src` style stores, so it misses cases where
    the unrolled loop walks via `dst->field` or `dst[i]` accesses. The asm
    fingerprint `MOVS{B,W,D}.REP` is unambiguous regardless of how Ghidra
    rendered the body.

    Pairing: a `MOVSD/MOVSW.REP` followed within a few instructions by
    `MOVSB.REP` is the canonical Watcom variable-count emit (chunk loop
    plus byte tail) — counted as one site, not two.

    Suppression: sites whose backward scan finds `MOV EDI, ESP` (without
    an intervening EDI re-point) are Watcom call-ABI struct-by-value
    pushes, not user-level memcpys. The keep already expresses these
    correctly via direct by-value passes, so flagging them is a false
    positive. See `_is_call_abi_pass_by_value`.

    Args:
        assembly_code: The function's assembly listing (from `.asm`).

    Returns:
        List of suspect dicts, one per `MOVS.REP` site after pairing and
        call-ABI suppression. The reported `line` is the .asm line
        number; the user finds the matching countdown for-loop (or
        unrolled field-by-field copy) in the function body and replaces
        it with `memcpy(dst, src, count * stride)` or a struct assignment.
    """
    suspects = []
    if not assembly_code:
        return suspects
    unreachable_addrs = unreachable_addrs or set()
    lines = assembly_code.split('\n')
    sites = _collect_rep_sites(assembly_code, _REP_MOVS_RE)
    paired = _suppress_byte_tails(sites, lines)
    for idx, (line_idx, size_letter, line) in enumerate(sites):
        if idx in paired:
            continue
        if _is_call_abi_pass_by_value(line_idx, lines):
            continue
        stride = {'B': 1, 'W': 2, 'D': 4}[size_letter]
        addr_m = _ASM_LINE_ADDR_RE.search(line)
        addr = addr_m.group(1) if addr_m else '????????'
        if addr_m and _normalize_addr(addr_m.group(1)) in unreachable_addrs:
            continue
        suspects.append({
            'line': line_idx + 1,
            'type': 'unrolled_memcpy',
            'match': 'MOVS%s.REP' % size_letter,
            'text': line.strip()[:120],
            'description': (
                'Watcom inline memcpy (REP MOVS%s at %s, %d-byte stride). '
                'Ghidra reconstructs this as a countdown for-loop with '
                'element-by-element copies; replace the loop with '
                'memcpy(dst, src, count * %d) or a struct assignment in a '
                '.keep.' % (size_letter, addr, stride, stride)),
            'severity': 'moderate',
        })
    return suspects


# =============================================================================
# dropped_fyl2x — a logarithm Ghidra lost
# =============================================================================
# x87 computes logarithms with FYL2X: `st(1) * log2(st(0))`. Watcom emits the
# idiom
#       FLD v ; FLDLN2 ; FXCH ; FYL2X        -> ln(2) * log2(v) == ln(v)
# and for pow()/exp() pairs it with FLDL2E and F2XM1/FSCALE on the way back.
#
# Ghidra sometimes drops the FYL2X itself and emits only the constants that
# were loaded around it, so `ln(v)` decompiles as a plain multiply
# `0.6931471805599453 * v`. The result still compiles and still looks like
# ordinary float arithmetic — there is no cast, no intrinsic, and no warning —
# but the value is the operand where its logarithm belonged.
#
# Confirmed instances (all fixed in keeps):
#   CDirectSoundDevice::setSfxPos  2000*log10(v) became 602*v, so the "> 0 -> 0"
#                                  clamp turned every volume into 0 dB and the
#                                  sound sliders did nothing except mute.
#   CWeather::update               v * e^(0.1f) became exponential in v.
#   CLarva::process                pow(scale, -0.2) became 2^(-0.2*scale).
#   exportModelToBIN               log(v)/log(2) became v/2 (two dropped logs).
#
# The giveaway is one of the x87 log constants appearing as a *multiplicand* of
# a variable. Note log2(e) * ln(2) == 1 exactly, so in a pow()-shaped site the
# two constants cancel and leave arithmetic with no visible residue at all —
# which is why this has to be anchored on the asm rather than the source alone.
_FYL2X_ASM_RE = re.compile(r'\bFYL2X\b', re.IGNORECASE)

# The two constants Watcom loads around FYL2X: FLDLN2 (ln 2) and FLDL2E
# (log2 e). Matched loosely on the leading digits so a differently-rounded
# literal still hits.
_FYL2X_CONST_RE = re.compile(
    r'0\.69314718[0-9]*|1\.44269504[0-9]*')

# A dropped log leaves the constant multiplied by something that is not another
# literal — a variable, a field, a cast, or a parenthesised expression. If both
# sides are literals it is ordinary constant folding, not a lost logarithm.
_FYL2X_MUL_RE = re.compile(
    r'(?:'
    r'(0\.69314718[0-9]*|1\.44269504[0-9]*)\s*\*\s*'
    r'(\(\s*float10\s*\)|\(\s*double\s*\)|\(\s*float\s*\)|)\s*'
    r'([A-Za-z_(][A-Za-z0-9_\->\.\[\]]*)'
    r'|'
    r'([A-Za-z_][A-Za-z0-9_\->\.\[\]]*)\s*\*\s*'
    r'(?:\(\s*float10\s*\)|\(\s*double\s*\)|\(\s*float\s*\)|)\s*'
    r'(0\.69314718[0-9]*|1\.44269504[0-9]*)'
    r')')


def identify_dropped_fyl2x(decompiled_code, assembly_code):
    """Detect logarithms Ghidra dropped from an x87 FYL2X.

    Gated on the function's `.asm` actually containing FYL2X, so a legitimate
    use of ln(2)/log2(e) as a plain coefficient in a function that computes no
    logarithm is not flagged.

    Args:
        decompiled_code: The decompiled C pseudocode string.
        assembly_code: The function's assembly listing (from `.asm`).

    Returns:
        List of suspect dicts, one per suspicious multiply.
    """
    suspects = []
    if not decompiled_code or not assembly_code:
        return suspects
    if not _FYL2X_ASM_RE.search(assembly_code):
        return suspects

    n_fyl2x = len(_FYL2X_ASM_RE.findall(assembly_code))

    for idx, line in enumerate(decompiled_code.split('\n'), start=1):
        stripped = line.strip()
        if stripped.startswith('//') or stripped.startswith('*'):
            continue
        # Already repaired: the line calls a real log function.
        if re.search(r'\b(?:log|log2|log10|logf|log2f|log10f)\s*\(', line):
            continue
        if not _FYL2X_CONST_RE.search(line):
            continue
        m = _FYL2X_MUL_RE.search(line)
        if not m:
            continue
        # Whichever side matched names a non-empty operand
        operand = m.group(3) or m.group(4)
        suspects.append({
            'line': idx,
            'type': 'dropped_fyl2x',
            'match': stripped[:120],
            'text': stripped[:200],
            'description': (
                'x87 log constant multiplied by `%s` in a function whose asm '
                'has %d FYL2X. FYL2X computes st(1)*log2(st(0)); Ghidra drops '
                'it and leaves only the loaded constant, so ln(x) decompiles '
                'as 0.693*x. Read the asm and restore the logarithm in a '
                '.keep (e.g. `log(x) * 868.589` for a dB conversion). Note '
                'log2(e)*ln(2) == 1, so in a pow()-shaped site the constants '
                'cancel and the arithmetic looks innocent.' % (operand, n_fyl2x)),
            'severity': 'major',
        })
    return suspects
