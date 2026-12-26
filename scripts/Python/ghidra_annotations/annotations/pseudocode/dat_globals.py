# The DAT_ globals: labels Ghidra put on data nobody has named, what they really are and what their use says of their type

import bisect
import glob as glob_mod
import math
import os
import re
from dataclasses import dataclass
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.json_cache import read_json
from ghidra_annotations.annotations.pseudocode.report_common import banner
from ghidra_annotations.annotations.pseudocode.suspects import get_struct_size_map


def source_files(pseudocode_src_dir, *patterns):
    """(path, lines) of each file under the tree matching a pattern, in path order.

    The tree has directories named like files (drender.cpp/), which a glob for
    *.cpp also returns.
    """
    for pattern in patterns:
        for path in sorted(glob_mod.glob(os.path.join(pseudocode_src_dir, '**', pattern), recursive=True)):
            if os.path.isfile(path):
                with open(path, encoding="utf-8") as f:
                    lines = f.readlines()
                yield path, lines


# =============================================================================
# Type inference from the instructions and the pseudocode that use a DAT_
# =============================================================================

# How the listing writes the size of a memory operand
_OPERAND_SIZE_RE = re.compile(r'(?<![a-z])(extended double|double|float|qword|dword|word|byte)\b')

FLOAT_MNEMONICS = {'FLD', 'FSTP', 'FST', 'FADD', 'FSUB', 'FSUBR', 'FMUL', 'FDIV', 'FDIVR',
                   'FCOM', 'FCOMP', 'FCOMPP', 'FLDZ', 'FLD1'}
_FLOAT_TYPES = {'float': 'float', 'dword': 'float', 'double': 'double', 'qword': 'double', 'extended double': 'float10'}

# FILD, FISTP, FIADD and the like convert: their operand is an integer
_FPU_INTEGER_TYPES = {'word': 'short', 'dword': 'int', 'qword': 'longlong'}

_EXTENSION_HINTS = {
    ('MOVSX', 'byte'): 'char', ('MOVZX', 'byte'): 'byte',
    ('MOVSX', 'word'): 'short', ('MOVZX', 'word'): 'ushort',
}
_BYTE_MNEMONICS = {'MOV', 'CMP', 'TEST', 'OR', 'AND', 'XOR'}


def _address_hint(mnemonic, operands, dat_name):
    """The hint of an instruction that takes a DAT_'s address, not its contents. Any use of the contents tells more."""
    if mnemonic == 'LEA' or (
            mnemonic == 'PUSH' and not is_memory_reference(operands, dat_name.removeprefix('DAT_'))):
        return 'void *', 'low'
    return None, None


def infer_type_from_asm(mnemonic, operands, dat_name):
    """Infer a type hint from an assembly instruction referencing a DAT_ global.

    Returns (type_hint, confidence) or (None, None).
    """
    mnemonic = mnemonic.upper().split('.')[0]  # Strip suffixes like .REP
    size_m = _OPERAND_SIZE_RE.search(operands.lower())
    size = size_m.group(1) if size_m else None

    if mnemonic in FLOAT_MNEMONICS:
        return (_FLOAT_TYPES[size], 'high') if size in _FLOAT_TYPES else ('float', 'medium')
    if mnemonic.startswith('FI') and size in _FPU_INTEGER_TYPES:
        return _FPU_INTEGER_TYPES[size], 'high'
    extended = _EXTENSION_HINTS.get((mnemonic, size or ''))
    if extended:
        return extended, 'high'
    if size == 'byte' and mnemonic in _BYTE_MNEMONICS:
        return 'byte', 'medium'
    if size == 'word':
        return 'short', 'medium'
    return _address_hint(mnemonic, operands, dat_name)


# What a line of pseudocode says of the DAT_ it uses (%s)
_USE_HINTS = [
    # Float literal assignment, and comparison with 0.0
    (r'%s\s*=\s*[\d]+\.[\d]', ('float', 'medium')),
    (r'%s\s*[<>=!]+\s*0\.0', ('float', 'medium')),
    # Array indexing: (&DAT_xxx)[idx] or DAT_xxx[idx]
    (r'%s\s*\[|\(&%s\)\s*\[', ('array', 'medium')),
    # Used as function pointer: (*DAT_xxx)( or (code *)DAT_xxx
    (r'\(\*%s\)\s*\(', ('function_ptr', 'high')),
    (r'\(code\s*\*\)\s*%s', ('function_ptr', 'high')),
    (r'(?:strcmp|strcpy|strcat|sprintf|strlen|printf)\s*\([^)]*%s', ('char *', 'high')),
]


def _cast_hint(line, dat_name):
    """The type a cast gives a DAT_, or None: T of (T)DAT_xxx and of (T *)&DAT_xxx.

    (int)&DAT_xxx and (void *)&DAT_xxx use its address, and say nothing of what is there."""
    m = re.search(r'\((\w[\w\s\*]*?)\)\s*(&?)' + re.escape(dat_name), line)
    if not m:
        return None
    cast_type = m.group(1).strip()
    if m.group(2):
        cast_type = cast_type[:-1].strip() if cast_type.endswith('*') else ''
    return cast_type if cast_type not in ('', 'void') else None


def infer_type_from_pseudocode(lines, dat_name):
    """Infer type hints from pseudocode usage of a DAT_ global.

    Returns list of (type_hint, confidence) tuples.
    """
    hints = []
    uses = [(re.compile(pattern.replace('%s', re.escape(dat_name))), hint) for pattern, hint in _USE_HINTS]
    for line in lines:
        cast_type = _cast_hint(line, dat_name)
        if cast_type:
            hints.append((cast_type, 'high'))
        hints += [hint for use, hint in uses if use.search(line)]
    return hints


def best_hint(hints):
    """The hint to report from (type, confidence, ...) tuples: the first high,
    else the first medium, else the first."""
    for level in ('high', 'medium'):
        for hint in hints:
            if hint[1] == level:
                return hint
    return hints[0]


# =============================================================================
# Nearby symbol analysis
# =============================================================================

def find_nearby_named_globals(dat_addr_int, all_globals, range_bytes=256):
    """Find named (non-DAT_) globals near this address.

    This helps identify what struct/array a DAT_ might belong to.
    """
    nearby = []
    for name, info in all_globals.items():
        other_addr = _address(info)
        if name.startswith('DAT_') or other_addr is None:
            continue
        distance = dat_addr_int - other_addr
        if 0 < abs(distance) <= range_bytes:
            nearby.append((name, info.get('type', '?'), distance))
    return sorted(nearby, key=lambda x: abs(x[2]))[:5]


BASE_TYPE_SIZES = {
    'TerminatedCString': 256,
    'char': 1, 'uchar': 1, 'byte': 1, 'sbyte': 1, 'bool': 1, 'undefined1': 1, 'BYTE': 1,
    'short': 2, 'ushort': 2, 'word': 2, 'undefined2': 2, 'WORD': 2, 'wchar_t': 2,
    'int': 4, 'uint': 4, 'long': 4, 'ulong': 4, 'undefined4': 4, 'float': 4, 'dword': 4, 'DWORD': 4, 'BOOL': 4,
    'pointer': 4, 'HANDLE': 4, 'HWND': 4, 'HMODULE': 4,
    'longlong': 8, 'ulonglong': 8, 'double': 8, 'undefined8': 8, 'qword': 8,
    'float10': 10,
    'GUID': 16,
}


def _known_size(gtype, struct_sizes):
    """The bytes of a pointer, a struct with a known size or a primitive, or None of any other type."""
    if gtype.endswith('*'):
        return 4
    return struct_sizes.get(gtype) or BASE_TYPE_SIZES.get(gtype)


def _is_string_type(gtype):
    """Whether a type is a string, whose length the JSONs do not give."""
    return gtype == 'string' or 'String' in gtype or gtype.startswith(('s_', 'char['))


def estimate_global_size(gtype, struct_sizes=None):
    """Estimate the byte size of a global from its type string.

    Returns (size, is_exact) where is_exact indicates if the size is
    known precisely (primitive/array/known struct) vs estimated (unknown).

    Args:
        struct_sizes: Optional dict mapping struct/class names to byte sizes
                      (from get_struct_size_map).
    """
    if not gtype:
        return 4, False
    struct_sizes = struct_sizes or {}

    # Array types: e.g. "int[100]", "SFogImagePlane[16]", "char[241][320]"
    # Handle multi-dimensional arrays by multiplying all dimensions
    dims = re.findall(r'\[(\d+)\]', gtype)
    if dims:
        element = _known_size(re.sub(r'\[\d+\]', '', gtype).strip(), struct_sizes)
        return (element or 4) * math.prod(map(int, dims)), element is not None

    if _is_string_type(gtype) and gtype not in struct_sizes and not gtype.endswith('*'):
        return 256, False

    # An unknown struct/class type has size 0 (will use gap-based estimation)
    size = _known_size(gtype, struct_sizes)
    return size or 0, size is not None


def _find_base_global_name(name, all_globals):
    """Find the base global for a sub-reference like g_Foo[0].bar or g_Foo[3].

    Returns the base global name if found, None otherwise. An offset label
    (`s_x_00613578+1`) is kept: with no string lengths in the JSONs, it is
    what bounds a string's 256-byte guess in is_inside_named_global.
    """
    # Strip trailing field accessors and array indices: g_Foo[0].bar.baz -> g_Foo[0].bar -> g_Foo[0] -> g_Foo
    while True:
        accessor = re.match(r'(.+)(?:\.\w+|\[\d+\])$', name)
        if not accessor:
            return None
        name = accessor.group(1)
        if name in all_globals:
            return name


def _address(info):
    """A collected global's address, or None if it does not parse."""
    try:
        return int(info['addr'], 16)
    except (ValueError, KeyError):
        return None


def build_global_address_map(all_globals, struct_sizes=None):
    """Build a sorted list of (addr, name, type, estimated_size) for all named globals.

    Skips sub-references (array elements, struct fields) when the base global
    exists, so the map contains only top-level declarations. This ensures
    gap-based size estimation works against the parent array/struct rather
    than individual fields.
    """
    entries = []
    for name, info in all_globals.items():
        addr = _address(info)
        if name.startswith('DAT_') or addr is None or _find_base_global_name(name, all_globals) is not None:
            continue
        gtype = info.get('type', '')
        entries.append((addr, name, gtype, *estimate_global_size(gtype, struct_sizes)))

    # An offset label (g_Path+4) inside a base of known size is part of it,
    # like g_Foo[3]. Inside a string, whose size is a guess, it stays: it is
    # what bounds the guess.
    exact_ends = {name: addr + size for addr, name, _, size, is_exact in entries if is_exact}
    return sorted(e for e in entries if not _inside_exact_base(e, exact_ends))


_OFFSET_LABEL_RE = re.compile(r'(.+)\+(?:0x[0-9a-fA-F]+|\d+)$')


def _inside_exact_base(entry, exact_ends):
    """True if entry is an offset label `base+N` lying within base's known extent."""
    m = _OFFSET_LABEL_RE.match(entry[1])
    if not m:
        return False
    # g_Foo+4 lies in g_Foo, and so does g_Foo[0].bar+4
    base = m.group(1) if m.group(1) in exact_ends else re.split(r'[.\[]', m.group(1))[0]
    return base in exact_ends and entry[0] < exact_ends[base]


def _is_within_gap(offset, gap):
    """Whether an offset into a global of unknown size is likely its own, given the gap to the next
    named global, its size's upper bound. Only reasonable gaps (< 16KB) tell, and
    offsets well within them (< 75%, to avoid boundary ambiguity)."""
    return gap < 16384 and offset < gap * 3 // 4


def _is_within(offset, entry, next_addr):
    """Whether an offset into an address map entry is its own data, next_addr being the next entry's start, or None."""
    addr, _, gtype, size, is_exact = entry
    if offset <= 0:
        return False
    if is_exact:
        return offset < size
    # String types with generous bounds
    if _is_string_type(gtype) and offset < 256:
        return True
    # Types with inexact/unknown size: unknown struct types (size==0), and arrays of
    # unknown struct types where the element size defaulted to 4 (e.g. SFreaky[6]
    # estimated as 24 bytes but actually much larger)
    unsized = bool(gtype) and gtype not in BASE_TYPE_SIZES
    return unsized and next_addr is not None and _is_within_gap(offset, next_addr - addr)


def is_inside_named_global(dat_addr_int, all_globals, global_addr_map=None):
    """Check if a DAT_ address falls within a named (non-DAT_) global's data range.

    Returns the containing global's name if found, None otherwise.
    For example, DAT_006169b0 at address 006169b0 is inside the string
    "???" at 006169af (s_anon_006169af), so it's not a real global.

    Uses gap-based size estimation for struct/class types: if a struct global
    has no known size, the gap to the next named global is used as an upper bound.
    """
    if global_addr_map is None:
        global_addr_map = build_global_address_map(all_globals)

    # Binary search for the global just before this address
    addrs = [e[0] for e in global_addr_map]
    idx = bisect.bisect_right(addrs, dat_addr_int) - 1
    if idx < 0:
        return None
    entry = global_addr_map[idx]
    next_addr = addrs[idx + 1] if idx + 1 < len(addrs) else None
    return entry[1] if _is_within(dat_addr_int - entry[0], entry, next_addr) else None


# =============================================================================
# Immediate constant detection
# =============================================================================

# `    MNEMONIC operands    ; ADDRESS | ...`
_ASM_LINE_RE = re.compile(r'\s+(\S+)\s+(.*?)\s*;\s*[0-9a-f]+')


def is_memory_reference(operands, addr_hex):
    """True unless an instruction Ghidra tied to the address addr_hex only uses it as a value.

    The literal inside brackets is a deref (`[0x00665f3a]`); bare, it is an
    immediate (`MOV EDX,0xf80000`). With no literal at all, Ghidra tracked the
    address in a register: a computed address (`[EAX + 0x14d144]` ->
    0x032613bc) or a pointer the code holds (`PUSH EAX` after
    `ADD EAX,0x5fd8f4`), both uses of a real global.

    The literal must be the whole number: 0x18 is not in `[EAX + 0x180]`.
    """
    operands_lower = operands.lower()
    literal = re.compile(r'(?<![0-9a-fx])(?:0x)?0*%s(?![0-9a-f])' % re.escape(addr_hex.lstrip('0') or '0'))
    if not literal.search(operands_lower):
        return True
    return any(literal.search(content) for content in re.findall(r'\[([^\]]*)\]', operands_lower))


def _dat_references(pseudocode_src_dir):
    """(function display name, line, its operands, DAT_ names) of each instruction whose comment names any.

    Ghidra lists every one an instruction uses (`PUSH EAX | DAT_005f1004 | DAT_005f101c`)."""
    for asm_path, lines in source_files(pseudocode_src_dir, '*.asm'):
        # Strip the FUN_xxx suffix for cleaner display
        func_display = re.sub(r'_FUN_[0-9a-f]+$', '', os.path.splitext(os.path.basename(asm_path))[0])
        for line in lines:
            instruction = _ASM_LINE_RE.match(line)
            if 'DAT_' in line and '|' in line and instruction:
                names = re.findall(r'(DAT_[0-9a-fA-F]+)', line.split('|', 1)[1])
                yield func_display, line.strip(), instruction.group(2).strip(), names


def detect_immediate_references(pseudocode_src_dir, dat_globals):
    """Detect DAT_ globals that are used only as immediate values, not memory addresses.

    When Ghidra sees `MOV EDX, 0xf80000`, it may create a DAT_ label at address
    0x00f80000 even though the value is just an inline constant. This function
    detects such cases by checking if the address always appears outside of
    square brackets (i.e., never dereferenced as memory).

    Returns dict: dat_name -> {
        'all_immediate': bool,
        'references': [(func_display_name, instruction_line), ...],
        'immediate_count': int,
        'memory_count': int,
    }
    """
    results = {name: {'all_immediate': True, 'references': [], 'immediate_count': 0, 'memory_count': 0}
               for name in dat_globals}
    for func_display, line, operands, names in _dat_references(pseudocode_src_dir):
        for name in names:
            # DAT_00f80000 -> "00f80000", which matches variants like "0xf80000"
            addr_hex = dat_globals[name]['addr'].lower() if name in dat_globals else ''
            if not addr_hex:
                continue
            result = results[name]
            if is_memory_reference(operands, addr_hex):
                result['memory_count'] += 1
                result['all_immediate'] = False
            else:
                result['immediate_count'] += 1
            result['references'].append((func_display, line))
    return results


# =============================================================================
# Collecting and sorting the DAT_ globals
# =============================================================================

def collect_globals(pseudocode_src_dir):
    """name -> {'addr', 'type', 'funcs'} for every global the function JSONs reference.

    The first JSON (in path order) to mention a global gives its address and
    type; 'funcs' is the set of function names that reference it.
    """
    all_globals = {}
    json_pattern = os.path.join(pseudocode_src_dir, '**', '*.json')
    for json_path in sorted(glob_mod.glob(json_pattern, recursive=True)):
        data = read_json(json_path, "globals", dict)
        func_name = data.get('function', {}).get('name', '?')
        for g in data.get('globals', []):
            info = all_globals.setdefault(g.get('name', ''), {
                'addr': g.get('addr', ''), 'type': g.get('type', 'unknown'), 'funcs': set()})
            info['funcs'].add(func_name)
    return all_globals


def named_extent(global_addr_map):
    """(start, end) of the address range the named globals cover; the map must hold some.

    Every program names its IMAGE_DOS_HEADER at the image base and its
    resources last, so this is the program image. A DAT_ outside it is a
    constant or an address Ghidra computed from a register value; no global
    lives there.
    """
    return global_addr_map[0][0], max(addr + max(size, 1) for addr, _, _, size, _ in global_addr_map)


@dataclass(frozen=True)
class SortedDats:
    """The DAT_ globals by what they really are; one whose address does not parse is in none but the total."""
    total: int
    # name -> a copy of its collect_globals entry, standalone globals
    real: dict
    # name -> the named global whose data it falls in
    inside: dict
    # Sorted names whose address is outside the program image
    outside: list
    # name -> its detect_immediate_references result, for the ones the code only ever uses as a constant value
    immediates: dict

    def count_lines(self):
        """How many there are of each kind, for the top of a report."""
        return ["Total DAT_ globals found: %d" % self.total,
                "Filtered out (inside named data): %d" % len(self.inside),
                "Outside the program image: %d" % len(self.outside),
                "Immediate constants (not real globals): %d" % len(self.immediates),
                "Real globals remaining: %d" % len(self.real)]

    def immediates_most_used_first(self):
        return sorted(self.immediates.items(), key=lambda item: -item[1]['immediate_count'])

    def outside_lines(self):
        """The section on the ones outside the program image."""
        if not self.outside:
            return []
        return [*banner("OUTSIDE THE PROGRAM IMAGE (%d)" % len(self.outside), "-", 80),
                "No global lives at these addresses: they are constants, or addresses Ghidra",
                "computed from a register value.",
                "", *("  %s" % name for name in self.outside), ""]

    def inside_lines(self, *introduction):
        """The section on the ones inside named data."""
        if not self.inside:
            return []
        return [*banner("FILTERED OUT - INSIDE NAMED DATA (%d)" % len(self.inside), "-", 80), *introduction,
                *("  %-30s  inside %s" % item for item in sorted(self.inside.items())), ""]


def sort_dat_globals(pseudocode_src_dir, all_globals):
    """Split the DAT_ globals of all_globals by what they really are."""
    global_addr_map = build_global_address_map(all_globals, get_struct_size_map(pseudocode_src_dir))
    start, end = named_extent(global_addr_map) if global_addr_map else (0, math.inf)
    dats = {name: info for name, info in all_globals.items() if name.startswith('DAT_')}
    real, inside, outside = {}, {}, []
    for name, info in dats.items():
        addr = _address(info)
        if addr is None:
            continue
        containing = is_inside_named_global(addr, all_globals, global_addr_map)
        if not start <= addr < end:
            outside.append(name)
        elif containing:
            inside[name] = containing
        else:
            real[name] = dict(info)
    immediates = {name: imm for name, imm in detect_immediate_references(pseudocode_src_dir, real).items()
                  if imm['all_immediate'] and imm['immediate_count'] > 0}
    for name in immediates:
        del real[name]
    log_info("DAT_ globals: %d real, %d inside named data, %d outside the image, %d immediates" % (
        len(real), len(inside), len(outside), len(immediates)))
    return SortedDats(len(dats), real, inside, sorted(outside), immediates)


def dat_entries_within(all_globals, struct_sizes, extent):
    """The address map entries of the DAT_ globals in an address range."""
    entries = []
    for name, info in all_globals.items():
        addr = _address(info)
        if name.startswith('DAT_') and addr is not None and extent[0] <= addr < extent[1]:
            entries.append((addr, name, info['type'], *estimate_global_size(info['type'], struct_sizes)))
    return entries


def dat_instructions(pseudocode_src_dir):
    """(DAT_ name, mnemonic, operands) for each .asm instruction whose comment names a DAT_ first.

    Lines look like `    MOV EAX,[0x00665f3a]   ; 00607b21 | DAT_00665f3a`.
    """
    for _, lines in source_files(pseudocode_src_dir, '*.asm'):
        for line in lines:
            if 'DAT_' not in line or '|' not in line:
                continue
            words = line.split('|')[1].split()
            m = _ASM_LINE_RE.match(line)
            if words and words[0].startswith('DAT_') and m:
                yield words[0], m.group(1), m.group(2).strip()
