# Globals and constants extraction for pseudocode export
# Provides extraction of global variables and constants from the program

import re
from dataclasses import replace
from ghidra.program.model.mem import MemoryAccessException
from ghidra_annotations.util.annotations import HEX_ADDRESS, load_json_files
from ghidra_annotations.util.data_type import resolve_data_type_name
from ghidra_annotations.util.log import log_info
from ghidra_annotations.util.string import read_ascii_string, sanitize_c_identifier
from ghidra_annotations.annotations.pseudocode.basetypes import strip_type_prefix, type_includes
from ghidra_annotations.annotations.pseudocode.char_buffer import is_char_buffer, is_one_dimensional_char_array
from ghidra_annotations.annotations.pseudocode.data_initializers import DataItem, initializer_of


# Globals where Ghidra's inferred array length is smaller than the actual
# runtime access pattern in the binary. Ghidra caps the inferred element
# count at the next-defined-symbol boundary (e.g. RUNTIME_HEAP), but the
# code may still index past that boundary into uninitialized memory the
# original loader gave the program. ASan flags these writes; widening the
# emitted C++ storage matches the effective binary semantics. Adjacency
# detection in adjacency_sentinel_transform still sees Ghidra's original
# size — this override only affects emission.
GLOBAL_TYPE_OVERRIDES = {
    # Indexed with a flat stride of 320 entries per row in core_dcamera.cpp_
    # CDemonCamera_precomputeNormals; sister buffers g_PrecomputedSurfaceNormals
    # and g_TempWorldPositions are dimensioned [241][320]. Kept 1-D here so
    # existing flat references like &g_PrecomputedWorldPositions[12918].y in
    # constants_560000.h still type-check (a 2-D shape would make the inner
    # element a CVector3i[320] row with no .y member).
    'g_PrecomputedWorldPositions': 'CVector3i[77120]',

    # g_LightBufferPool hands out three 307200-byte scratch slots per light in
    # CDemonCamera_precomputeLight: corona_visibility_buffers (int*),
    # corona_depth_buffer (ushort**), corona_lightmap_indices (int*). The
    # 307200 = 320*240*4 slot sizing assumes 4-byte elements — correct on 32-bit,
    # but at 64-bit the ushort** depth grid stores 8-byte pointers (320*240*8 =
    # 614400), so a full-height light's depth buffer overruns its slot into the
    # adjacent light's lightmap slot at row 120 (silent — one big .bss array, so
    # ASan can't see it). Widen each slot to 614400 (same element count, 8-byte
    # element) so the depth grid fits; 32-bit just leaves the upper half unused.
    'g_LightBufferPool': 'char[24][614400]',

    # The screen ceilings (research/18, "The two ceilings"). The binary sizes
    # one scanline pointer per line at 1200 and the software span rasteriser's
    # reciprocal table at 1600. Sized by the equates the code bounds them with,
    # so they follow those names' EQUATE_VALUE_OVERRIDES in headers.py; a bucket
    # header holding one includes defines.h.
    'g_ScreenBufferArray': 'void*[GAME_SCREEN_MAX_HEIGHT]',
    'g_ZBufferScanlineArray': 'uint*[GAME_SCREEN_MAX_HEIGHT]',
    'g_ZBufferScanlineArrayBackup': 'uint*[GAME_SCREEN_MAX_HEIGHT]',
    'g_SavedScreenBufferArray': 'void*[GAME_SCREEN_MAX_HEIGHT]',
    'g_BackgroundSavedScreenBufferArray': 'void*[GAME_SCREEN_MAX_HEIGHT]',
    'g_ReciprocalLookupTable': 'uint[GAME_RECIPROCAL_TABLE_SIZE]',

    # The message table: 500 slots in the binary, each key 128 bytes and each
    # text 256. A localised release's msglist.txt fills about 310, and the
    # shims' own text merged after it (shims/core/message_lists.h) adds about
    # 240 more. readMessageFile still refuses a shipped file over 500, as the
    # binary does; only the merge, which sizes itself by the storage, uses the
    # rest. The pointer tables and the storage grow together.
    'g_MessageKeys': 'char*[1024]',
    'g_MessageTexts': 'char*[1024]',
    'g_MessageKeyStorage': 'char[1024][128]',
    'g_MessageTextStorage': 'char[1024][256]',
}


def _apply_type_override(global_var):
    """Return the emit-time type for a global, applying GLOBAL_TYPE_OVERRIDES."""
    return GLOBAL_TYPE_OVERRIDES.get(global_var.get('name')) or global_var['type']


def build_write_xref_addresses(annotations_path):
    """Build a set of addresses that have WRITE cross-references to them.

    Args:
        annotations_path: Path to the annotations directory containing cross_references/

    Returns:
        Set of address strings (lowercase hex) that have write xrefs
    """
    write_addrs = set()
    for xref in load_json_files(annotations_path, "cross_references"):
        if xref.get("type") in ("WRITE", "READ_WRITE"):
            to_addr = xref.get("to", "")
            # Normalize address to lowercase for consistent comparison
            if to_addr and not to_addr.startswith("Stack["):
                write_addrs.add(to_addr.lower())
    log_info("Found %d addresses with write xrefs" % len(write_addrs))
    return write_addrs


def format_variable_declaration(type_name, var_name):
    """Format a variable declaration correctly for C, handling array types.

    In C, array dimensions go after the variable name, not the type:
        char[80] name  ->  char name[80]
        int[10][20] x  ->  int x[10][20]

    Args:
        type_name: The type as string (may include array dimensions)
        var_name: The variable name

    Returns:
        Tuple of (base_type, full_var_name) where full_var_name includes array dims
    """
    # Match array dimensions at the end of type
    # Handles char[80], int[10][20], and a dimension named by a define
    # (void*[GAME_SCREEN_MAX_HEIGHT]), which GLOBAL_TYPE_OVERRIDES can emit.
    array_pattern = re.compile(r'^(.+?)(\[[\w\][\[]+)$')
    match = array_pattern.match(type_name)

    if match:
        base_type = match.group(1).strip()
        array_dims = match.group(2)
        return (base_type, var_name + array_dims)
    return (type_name, var_name)


# Labels of code and of pointers, whose data is not a variable
NOT_VARIABLES = ("FUN_", "LAB_", "LOOP_", "IMAGE_", "SWITCH_", "PTR_")
MAX_STRING_LENGTH = 8192


def _read_bytes(memory, addr, length):
    """The bytes at an address, None where memory is uninitialized."""
    try:
        return [memory.getByte(addr.add(i)) & 0xFF for i in range(length)]
    except MemoryAccessException:
        return None


def _whole_string(memory, addr, item):
    """The item, with all of its string when Ghidra's char array holds only the start of it.

    A table indexed from 1 is addressed in the code one entry before its data,
    so Ghidra starts it there, on the end of whatever the compiler put before
    it. A string there is left a char array without its end. The program's
    memory still holds all of it. An array of characters that is no string
    (g_MonthInitial) runs on into the next one too, so only an s_ label counts.
    """
    if (not item.name.startswith("s_") or not is_one_dimensional_char_array(item.type_name)
            or not item.raw_bytes or 0 in item.raw_bytes):
        return item
    text = read_ascii_string(memory, addr, MAX_STRING_LENGTH)
    if text is None or _read_bytes(memory, addr.add(len(text)), 1) != [0]:
        return item
    log_info("globals: %s at %s is cut short by the data after it; writing all %d bytes of its string"
             % (item.name, addr, len(text) + 1))
    return replace(item, type_name="char[%d]" % (len(text) + 1), raw_bytes=[*text.encode("ascii"), 0], value=text)


def _data_items(current_program, string_map):
    """(address, DataItem) for each data item the program defines that may be a variable."""
    symbol_table = current_program.getSymbolTable()
    memory = current_program.getMemory()
    for data in current_program.getListing().getDefinedData(True):
        addr, data_type = data.getAddress(), data.getDataType()
        symbol = symbol_table.getPrimarySymbol(addr)
        name = sanitize_c_identifier(symbol.getName() if symbol else "DAT_%s" % str(addr).replace("0x", "").upper())
        if not name.startswith(NOT_VARIABLES):
            item = DataItem(name, data_type, resolve_data_type_name(current_program, data_type),
                            _read_bytes(memory, addr, data_type.getLength()), data.getValue(),
                            current_program, string_map)
            yield str(addr), _whole_string(memory, addr, item)


def _is_constant(item):
    """Whether an item nothing writes to is a constant.

    By its name (strong indicators for string literals), else by its content:
    zero-initialized data is likely a mutable buffer filled at runtime.
    """
    if item.name.startswith(("STR_", "s_", "CONST_")):
        return True
    if not item.has_nonzero_bytes:
        return False
    return ((item.length <= 8 and item.name.startswith("DAT_"))
            or ("char" in item.lower_type and "[" in item.type_name
                and not is_char_buffer(item.type_name, item.raw_bytes))
            or "float" in item.lower_type or "double" in item.lower_type)


def extract_globals_and_constants(current_program, string_map=None, write_xref_addrs=frozenset()):
    """Extract global variables and constants from the program.

    Args:
        current_program: The Ghidra program
        string_map: Optional map of address hex strings to escaped string values
        write_xref_addrs: The addresses (lowercase hex) that have write xrefs, whose data is a global

    Returns:
        Tuple of (globals_list, constants_list)
    """
    globals_list = []
    constants_list = []
    log_info("Processing defined data entries")
    for address, item in _data_items(current_program, string_map):
        initializer = initializer_of(item)
        entry = {
            'name': item.name,
            'type': initializer.type_name,
            'address': address,
            'size': item.length,
            'is_initialized': item.is_initialized,
            'initializer': initializer.text,
            'comment': initializer.comment
        }
        is_constant = address.lower() not in write_xref_addrs and _is_constant(item)
        (constants_list if is_constant else globals_list).append(entry)

    log_info("Found %d constants and %d globals" % (len(constants_list), len(globals_list)))
    return globals_list, constants_list


_STRING_LITERAL_RE = re.compile(r'"(?:\\.|[^"\\])*"')
_IDENTIFIER_RE = re.compile(r'\b[A-Za-z_]\w*\b')


def _initializer_code(initializer):
    """An initializer with its string literals emptied, so their text is not read as names."""
    return _STRING_LITERAL_RE.sub('""', str(initializer))


def constant_range_dependencies(const_ranges):
    """Which other constants ranges each range's initializers name.

    A range header includes exactly these, never the master constants.h: that
    pulls in every range, and a later one pointing back into this header's own
    strings would then come before their definitions.

    Args:
        const_ranges: {range key: [constant entries]}

    Returns:
        {range key: set of other range keys}
    """
    owner = {const['name']: key for key, consts in const_ranges.items() for const in consts}
    deps = {}
    for key, consts in const_ranges.items():
        deps[key] = set()
        for const in consts:
            if not const.get('initializer'):
                continue
            for name in _IDENTIFIER_RE.findall(_initializer_code(const['initializer'])):
                if owner.get(name, key) != key:
                    deps[key].add(owner[name])
    return deps


def _range_includes(folder, range_keys):
    return ['#include "%s/%s_%s.h"' % (folder, folder, key.replace("0x", "")) for key in sorted(range_keys or ())]


def _constants_includes(constants_list, type_to_path_map, needed_prototype_ranges, needed_constant_ranges):
    """The #include lines of a constants file."""
    initializers = [str(const['initializer']) for const in constants_list if const.get('initializer')]
    codes = [_initializer_code(initializer) for initializer in initializers]
    by_type = type_includes({extract_base_type_name(const['type']) for const in constants_list}, type_to_path_map)
    basetypes = [line for line in by_type if line == '#include "system/basetypes.h"']
    includes = []
    # The INFINITY and NAN macros
    if any('INFINITY' in initializer or 'NAN' in initializer for initializer in initializers):
        includes.append('#include <math.h>')
    includes += basetypes
    # A global's address (&x anywhere, as in (void*)&INT_x) or a g_ name
    if any('&' in code or re.search(r'\bg_', code) for code in codes):
        includes.append('#include "globals.h"')
    includes += _range_includes("constants", needed_constant_ranges)
    includes += _range_includes("prototypes", needed_prototype_ranges)
    return includes + by_type[len(basetypes):]


def _constant_definition(const):
    """The line that defines a constant, or a comment for one that can't be defined."""
    # Format the declaration correctly (handles array types)
    declared = "%s %s" % format_variable_declaration(const['type'], const['name'])
    initializer = const['initializer']
    if not const['is_initialized'] or not initializer or initializer == "None":
        return "// extern %s; // No initializer found" % declared
    # Skip jump table entries with switch case label references
    if re.search(r'&case_\d+', initializer):
        return "// %s = %s; // jump table entry (not exportable)" % (declared, initializer)
    # Fix void* arithmetic: (void*)(char*)(...)+N -> (void*)((char*)(...)+N)
    # Clang treats void* arithmetic as a hard error in C++ mode
    initializer = re.sub(r'\(void\s*\*\)\s*(\(char\s*\*\)\([^)]*\))\s*([+\-]\s*\d+)', r'(void *)(\1\2)', initializer)
    # Keep the declared array dimension verbatim. C's string-literal
    # initialization rules zero-pad when the array is larger than the
    # literal (`char buf[100] = "corrupt!";` → 100 bytes, first 9 from
    # the literal, remaining 91 zero-filled) — which is what we want
    # when Ghidra has typed the symbol as a fixed-size padded array.
    # Omitting the size here silently shrinks the backing store and
    # causes REP MOVSD copies sized from the array type to overread.
    line = "static %s = %s;" % (declared, initializer)
    return line + " // %s" % const['comment'] if const.get('comment') else line


def generate_constants_file(constants_list, type_to_path_map=None, needed_prototype_ranges=None,
                            needed_constant_ranges=None):
    """Generate a header file with constant definitions.

    Args:
        constants_list: List of constant entries
        type_to_path_map: Optional map of type names to header paths for includes
        needed_prototype_ranges: Optional set of prototype range keys to include
        needed_constant_ranges: Optional set of other constants range keys to include

    Returns:
        Header file content as a string
    """
    content = ["#pragma once"]
    includes = _constants_includes(constants_list, type_to_path_map, needed_prototype_ranges, needed_constant_ranges)
    if includes:
        content += ["", "// Dependencies"] + includes
    content += [
        "",
        "// =============================================================================",
        "// CONSTANTS",
        "// =============================================================================",
        "",
    ]
    if not constants_list:
        return "\n".join(content + ["// No constants found", ""])

    type_groups = {}
    for const in constants_list:
        type_groups.setdefault(const['type'], []).append(const)
    for type_name, consts in sorted(type_groups.items()):
        content.append("// %s constants" % type_name)
        content += [_constant_definition(const) for const in consts]
        content.append("")
    return "\n".join(content)


def extract_base_type_name(type_str):
    """Extract the base type name from a type string.

    Handles pointers, arrays, and struct/union prefixes.
    Examples:
        'CDemonActor*' -> 'CDemonActor'
        'struct CDemonActor*' -> 'CDemonActor'
        'char[80]' -> 'char'
        'int' -> 'int'
        'FileSearchHandler*[5]' -> 'FileSearchHandler'

    Args:
        type_str: Type string

    Returns:
        Base type name
    """
    base = type_str

    # Remove array suffixes first (before removing pointer suffixes)
    # This handles cases like 'Type*[5]' where the * comes before []
    if '[' in base:
        base = base[:base.index('[')].strip()

    # Remove pointer suffixes
    base = base.rstrip('*').strip()

    # Remove struct/union prefixes using shared helper
    return strip_type_prefix(base)


def _range_heading(title, range_key):
    """The banner above a range's globals, or above all of them without a range."""
    rule = "// ============================================================================="
    return [rule, "// %s - Range %s" % (title, range_key) if range_key else "// %s" % title, rule, ""]


def _by_type(globals_list, line_for):
    """Each global's `line_for(global, its declaration)`, under a comment for each type."""
    if not globals_list:
        return ["// No global variables in this range", ""]
    type_groups = {}
    for global_var in globals_list:
        type_groups.setdefault(_apply_type_override(global_var), []).append(global_var)
    lines = []
    for type_name, group in sorted(type_groups.items(), key=lambda item: item[0]):
        lines.append("// %s" % type_name)
        for global_var in group:
            # Handles array types
            lines.append(line_for(global_var, "%s %s" % format_variable_declaration(type_name, global_var['name'])))
        lines.append("")  # Blank line after each type group
    return lines


def generate_globals_header_file(globals_list, range_key="", type_to_path_map=None):
    """Generate a bucketed header file with global variable extern declarations.

    Args:
        globals_list: List of global variable entries for this range
        range_key: Optional range key for organization
        type_to_path_map: Optional map of type names to header paths for includes

    Returns:
        Header file content as a string
    """
    content = []
    content.append("#pragma once")

    # Collect type dependencies from globals; basetypes.h always comes first
    needed_includes = set()

    for global_var in globals_list:
        emitted_type = _apply_type_override(global_var)
        # An array dimension named by an equate (GLOBAL_TYPE_OVERRIDES) needs
        # its #define in scope; each bucket header must compile on its own.
        if re.search(r'\[[A-Za-z_]', emitted_type):
            needed_includes.add("defines.h")
        if type_to_path_map:
            type_name = extract_base_type_name(emitted_type)
            if type_name in type_to_path_map:
                needed_includes.add(type_to_path_map[type_name])

    content.append("")
    content.append("// Type dependencies")
    content.append('#include "system/basetypes.h"')
    needed_includes.discard("system/basetypes.h")
    for inc_path in sorted(needed_includes):
        content.append('#include "%s"' % inc_path)

    content.append("")
    content += _range_heading("GLOBAL VARIABLES", range_key)
    content += _by_type(globals_list, lambda _global_var, declared: "extern %s;" % declared)
    return "\n".join(content)


def split_data_by_address_range(data_list):
    """Split data entries by address range for organization.

    Args:
        data_list: List of data entries

    Returns:
        Dictionary mapping range keys to lists of entries
    """
    ranges = {}
    for entry in data_list:
        addr_str = entry['address'].replace("0x", "").replace("0X", "")
        addr_val = int(addr_str, 16)
        range_start = (addr_val // 0x10000) * 0x10000
        range_key = "0x%06X" % range_start
        if range_key not in ranges:
            ranges[range_key] = []
        ranges[range_key].append(entry)
    return ranges


def generate_globals_cpp_file(globals_list, range_key=""):
    """Generate a C++ file with global variable definitions.

    Args:
        globals_list: List of global variable entries
        range_key: Optional range key for organization

    Returns:
        C++ file content as a string
    """
    content = []
    content.append('#include "nocturne.h"')
    content.append("")
    content += _range_heading("GLOBAL VARIABLE DEFINITIONS", range_key)
    content += _by_type(globals_list, _global_definition)
    return "\n".join(content)


def _global_definition(global_var, declared):
    """A global's definition, zero-initialized when it has no value of its own."""
    initializer = global_var.get('initializer')
    # DLL import function pointers: initialize to nullptr instead of
    # raw import table addresses. These are wired up at runtime by
    # shim_init (shims/win32/shim_init.cpp).
    base_type, _ = format_variable_declaration(_apply_type_override(global_var), global_var['name'])
    if _is_import_function_pointer(base_type, global_var.get('initializer', '')):
        initializer = "nullptr"
    elif not global_var['is_initialized'] or not initializer:
        return "%s = {};" % declared
    # Keep the declared array dimension. See generate_constants_file
    # above for the rationale — omitting the size shrinks the backing
    # store and causes fixed-count REP MOVSD copies to overread.
    line = "%s = %s;" % (declared, initializer)
    return line + " // %s" % global_var['comment'] if global_var.get('comment') else line


def _is_import_function_pointer(base_type, initializer):
    """Check if a global variable is a DLL import function pointer.

    These are function pointer globals from the binary's import table,
    initialized to raw addresses like (SLEEP_FUNC*)0x00212228.
    They should be nullptr-initialized and wired up by shim_init at runtime.

    Args:
        base_type: The formatted base type (e.g., "SLEEP_FUNC*")
        initializer: The initializer string (e.g., "(SLEEP_FUNC*)0x00212228")

    Returns:
        True if this is a DLL import function pointer
    """
    if not base_type or not initializer:
        return False
    # Match types ending in _FUNC* (the naming convention for all DLL import
    # function pointer typedefs: SLEEP_FUNC*, CREATE_FILE_A_FUNC*,
    # GET_TEXT_EXTENT_POINT32_A_FUNC*, etc.)
    if not base_type.rstrip().endswith('_FUNC*'):
        return False
    # Verify the initializer is a raw address cast, not a real symbol reference
    # Import table addresses look like (TYPE*)0xADDRESS
    if ')0x' in initializer or ')0X' in initializer:
        return True
    return False


def extract_function_references_from_constants(constants_list):
    """Extract function names referenced in constant initializers.

    Args:
        constants_list: List of constant entries

    Returns:
        Set of function names (C-compatible, with underscores) referenced
    """
    referenced_funcs = set()

    # Pattern to match function references in initializers
    # Functions are referenced directly (not with & prefix) and typically have
    # patterns like: module_file_cpp_FUN_XXXXXXXX or module_file_c_FUN_XXXXXXXX
    # or module_file_cpp_ClassName_method_FUN_XXXXXXXX (class methods)
    func_pattern = re.compile(r'\b([a-zA-Z_][a-zA-Z0-9_]*(?:_cpp_|_c_)[a-zA-Z0-9_]*FUN_[0-9a-fA-F]+)\b')

    for const in constants_list:
        initializer = const.get('initializer', '')
        if initializer:
            matches = func_pattern.findall(str(initializer))
            for match in matches:
                referenced_funcs.add(match)

    return referenced_funcs


def get_function_address_ranges(functions_list, referenced_funcs):
    """Get the address ranges that contain the referenced functions.

    Args:
        functions_list: List of all function entries
        referenced_funcs: Set of function names (C-compatible) that are referenced

    Returns:
        Set of range keys (e.g., "0x5B0000") that need to be included
    """
    needed_ranges = set()

    # Build a map of c_name -> address for quick lookup
    func_addr_map = {}
    for func in functions_list:
        func_addr_map[func['c_name']] = func['address']

    for func_name in referenced_funcs:
        addr_str = func_addr_map.get(func_name)
        # An external function has no address in the program, and no range
        if addr_str and HEX_ADDRESS.fullmatch(addr_str):
            needed_ranges.add("0x%06X" % ((int(addr_str, 16) // 0x10000) * 0x10000))

    return needed_ranges


# =============================================================================
# CRT HEADER GENERATION
# =============================================================================
