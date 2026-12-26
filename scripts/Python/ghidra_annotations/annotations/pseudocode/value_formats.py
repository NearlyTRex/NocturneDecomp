# How a value in the program's memory is spelled in C: numbers, characters, pointers and nested arrays

import math
import re
import struct
from ghidra_annotations.util.string import is_string_data_type_obj, extract_string_value
from ghidra_annotations.annotations.pseudocode.basetypes import bytes_to_int_le, format_int_by_size
from ghidra_annotations.annotations.pseudocode.strings import (
    get_safe_str, escape_c_string, format_array_initializer, _memory_c_string, resolve_pointer_to_symbol
)


def is_signed_int_type(type_name):
    """Check if a type name represents a signed integer type.

    Args:
        type_name: The type name string

    Returns:
        True if the type is a signed integer (not unsigned)
    """
    if not type_name:
        return False
    name_lower = type_name.lower()
    # Unsigned types
    if 'unsigned' in name_lower or name_lower.startswith('u') and name_lower[1:] in ('int', 'short', 'long', 'char'):
        return False
    if name_lower in ('uint', 'uint8', 'uint16', 'uint32', 'uint64', 'uchar', 'ushort', 'ulong', 'ulonglong',
                      'dword', 'word', 'byte', 'qword', 'size_t'):
        return False
    if 'undefined' in name_lower:
        return False
    # Signed types
    if name_lower in ('int', 'short', 'long', 'longlong', 'int8', 'int16', 'int32', 'int64', 'char'):
        return True
    if 'int' in name_lower and 'unsigned' not in name_lower and 'uint' not in name_lower:
        return True
    return False


def format_signed_int(val, num_bytes, type_name=None):
    """Format an integer value, handling signed types properly.

    Args:
        val: Integer value (unsigned representation)
        num_bytes: Number of bytes
        type_name: Optional type name to check for signed-ness

    Returns:
        Formatted string (negative decimal for signed negatives, hex otherwise)
    """
    is_signed = is_signed_int_type(type_name) if type_name else False

    if is_signed:
        # Check if high bit is set (negative value)
        max_val = 1 << (num_bytes * 8)
        sign_bit = max_val >> 1
        if val >= sign_bit:
            # Convert to negative
            signed_val = val - max_val
            return str(signed_val)

    # Use standard hex formatting
    return format_int_by_size(val, num_bytes)

# char, uchar, unsigned char and CHAR, but not wchar_t or a name that merely holds "char"
CHAR_TYPE = re.compile(r'\b[us]?char\b', re.IGNORECASE)


def is_array(data_type):
    return "Array" in data_type.__class__.__name__


def is_pointer(data_type):
    return "Pointer" in data_type.__class__.__name__


def byte_values(raw_bytes):
    return ["0x%02X" % b for b in raw_bytes]


# Known pointer typedef names (Windows API types that are pointers internally)
POINTER_TYPEDEF_NAMES = frozenset([
    'HANDLE', 'HWND', 'HINSTANCE', 'HMODULE', 'HDC', 'HBITMAP',
    'HBRUSH', 'HFONT', 'HICON', 'HCURSOR', 'HMENU', 'HRGN',
    'LPVOID', 'PVOID', 'LPCVOID', 'HRESULT', 'HGLOBAL', 'HLOCAL',
    'HKEY', 'HMETAFILE', 'HENHMETAFILE', 'HCOLORSPACE', 'HPALETTE',
    'HPEN', 'HGDIOBJ', 'HACCEL', 'HDWP', 'HDESK', 'HWINSTA',
    'HKL', 'HMONITOR', 'HWINEVENTHOOK', 'HUMPD'
])


def is_pointer_typedef(data_type, type_name):
    """Check if a type is a typedef to a pointer (like HANDLE -> void*).

    Args:
        data_type: The Ghidra data type object
        type_name: The type name string

    Returns:
        True if the type is a pointer typedef, False otherwise
    """
    # Check by introspecting the typedef chain
    if data_type and hasattr(data_type, 'getBaseDataType'):
        base_dt = data_type
        while base_dt and hasattr(base_dt, 'getBaseDataType'):
            base_dt = base_dt.getBaseDataType()
        if base_dt and "Pointer" in base_dt.__class__.__name__:
            return True

    # Also check for known pointer typedef names
    if type_name and type_name.upper() in POINTER_TYPEDEF_NAMES:
        return True

    return False


def special_float(value):
    """INFINITY, (-INFINITY) or NAN for a value printf would spell inf or nan, else None.

    "%g" gives "inf" and "nan", which are not C literals; the macros come from
    math.h, which a header holding them includes.
    """
    if math.isinf(value):
        return "INFINITY" if value > 0 else "(-INFINITY)"
    if math.isnan(value):
        return "NAN"
    return None


def float_literal(value, digits=8):
    """A float as C spells it: a decimal point or exponent always, and the f suffix."""
    return special_float(value) or _with_point("%.*g" % (digits, value)) + "f"


def double_literal(value):
    return special_float(value) or "%.17g" % value


def _with_point(text):
    return text if '.' in text or 'e' in text else text + ".0"


def parse_array_dimensions(type_name):
    """Parse array dimensions from a type name like 'int[2][3][15]'.

    Args:
        type_name: The type name string

    Returns:
        Tuple of (base_type, dimensions_list) e.g., ('int', [2, 3, 15])
    """
    # Find all [N] patterns
    dims = re.findall(r'\[(\d+)\]', type_name)
    if not dims:
        return type_name, []
    # Get base type (everything before first [)
    base_type = type_name[:type_name.index('[')].strip()
    return base_type, [int(d) for d in dims]


def format_multidim_array(raw_bytes, type_name, elem_size, elem_type_name=None,
                          current_program=None, string_map=None):
    """Format a multi-dimensional array with proper nested braces.

    Args:
        raw_bytes: List of byte values
        type_name: The full type name like 'int[2][3][15]'
        elem_size: Size of each element in bytes
        elem_type_name: Name of element type for signed-ness detection
        current_program: Optional Ghidra program for resolving char* pointers to strings
        string_map: Optional map of address hex strings to escaped string values

    Returns:
        Formatted C initializer string with nested braces
    """
    base_type, dims = parse_array_dimensions(type_name)
    if not dims:
        return None

    # Check if element type is float, double, or pointer
    elem_name_lower = (elem_type_name or "").lower()
    is_float = elem_name_lower == "float" or (elem_size == 4 and "float" in base_type.lower())
    is_double = elem_name_lower == "double" or elem_name_lower == "float10" or \
                (elem_size == 8 and "double" in base_type.lower())
    holds_pointers = '*' in base_type or 'pointer' in elem_name_lower

    def format_element(elem_bytes):
        """Format a single element value."""
        if is_double and len(elem_bytes) == 8:
            double_val = struct.unpack('<d', bytes(elem_bytes))[0]
            return special_float(double_val) or _with_point("%.17g" % double_val)
        if is_float and len(elem_bytes) == 4:
            return float_literal(struct.unpack('<f', bytes(elem_bytes))[0], digits=9)
        if holds_pointers:
            # Pointer type - format as hex address with cast
            int_val = bytes_to_int_le(elem_bytes)
            if int_val == 0:
                return "nullptr"
            # For char* pointers, try to resolve to string literals
            if "char" in base_type.lower() and current_program:
                string_val = resolve_pointer_to_string(current_program, int_val, string_map)
                if string_val:
                    return '"%s"' % string_val
            return "(%s)0x%08X" % (base_type.rstrip('[]0123456789 '), int_val)
        # Integer type
        int_val = bytes_to_int_le(elem_bytes)
        return format_signed_int(int_val, elem_size, elem_type_name)

    def format_recursive(data, dimensions, depth=0):
        """Recursively format nested array dimensions."""
        if len(dimensions) == 1:
            # Base case: innermost dimension - format as list of values
            count = dimensions[0]
            values = []
            for i in range(count):
                offset = i * elem_size
                if offset + elem_size <= len(data):
                    elem_bytes = data[offset:offset + elem_size]
                    values.append(format_element(elem_bytes))
                else:
                    if is_double:
                        values.append("0.0")
                    elif is_float:
                        values.append("0.0f")
                    else:
                        values.append("0")
            return "{" + ", ".join(values) + "}"
        # Recursive case: format sub-arrays
        outer_count = dimensions[0]
        inner_dims = dimensions[1:]
        # Calculate size of each sub-array
        inner_total = 1
        for d in inner_dims:
            inner_total *= d
        sub_array_size = inner_total * elem_size

        sub_arrays = []
        for i in range(outer_count):
            offset = i * sub_array_size
            sub_data = data[offset:offset + sub_array_size] if offset < len(data) else []
            sub_arrays.append(format_recursive(sub_data, inner_dims, depth + 1))

        # Format with line breaks for readability at outer levels
        if depth == 0 and len(sub_arrays) > 1:
            indent = "    "
            inner = (",\n" + indent).join(sub_arrays)
            return "{\n" + indent + inner + "\n}"
        return "{" + ", ".join(sub_arrays) + "}"

    return format_recursive(list(raw_bytes), dims)


def resolve_pointer_to_string(current_program, address_int, string_map=None):
    """Try to resolve a pointer address to a string value.

    Uses multiple strategies:
    1. Fast O(1) lookup in string_map if provided
    2. Ghidra API lookup for defined string data
    3. Memory scan for null-terminated string

    Args:
        current_program: The Ghidra program
        address_int: Integer address value to resolve
        string_map: Optional map of address hex strings to escaped string values

    Returns:
        Escaped string value or None if not resolvable
    """
    if address_int == 0:
        return None

    # Strategy 1: Fast O(1) lookup in string_map
    if string_map:
        addr_hex = "%08x" % address_int
        if addr_hex in string_map:
            return string_map[addr_hex]
        # Try without leading zeros
        addr_hex_short = "%x" % address_int
        if addr_hex_short in string_map:
            return string_map[addr_hex_short]

    addr_factory = current_program.getAddressFactory()
    addr = addr_factory.getDefaultAddressSpace().getAddress(address_int)

    # Strategy 2: Ghidra API lookup for defined string data
    program_listing = current_program.getListing()
    pointed_data = program_listing.getDefinedDataAt(addr)
    if pointed_data:
        if is_string_data_type_obj(pointed_data.getDataType()):
            pointed_value = extract_string_value(pointed_data)
            if pointed_value:
                safe_str = get_safe_str(pointed_value)
                return escape_c_string(safe_str)

    # Strategy 3: a whole NUL-terminated string in memory; part of one
    # (memory ends, or no NUL in reach) is no string at all
    string_val = _memory_c_string(current_program, address_int)
    if string_val:
        return escape_c_string(string_val)


    return None


def format_char_pointer_array(current_program, raw_bytes, string_map=None):
    """Format a char*[] array as C string literals.

    Args:
        current_program: The Ghidra program
        raw_bytes: List of raw byte values
        string_map: Optional map of address hex strings to escaped string values

    Returns:
        Formatted initializer string or None if resolution failed
    """
    if not raw_bytes or len(raw_bytes) < 4:
        return None

    ptr_size = 4  # 32-bit pointers
    num_ptrs = len(raw_bytes) // ptr_size
    string_array = []
    successful_strings = 0

    for i in range(num_ptrs):
        ptr_val = bytes_to_int_le(raw_bytes[i * ptr_size:(i + 1) * ptr_size])
        if ptr_val == 0:
            string_array.append("nullptr")
        else:
            # Try to resolve pointer to string
            string_val = resolve_pointer_to_string(current_program, ptr_val, string_map)
            if string_val:
                string_array.append('"%s"' % string_val)
                successful_strings += 1
            else:
                # Fallback to hex address
                string_array.append("(char*)0x%08X" % ptr_val)

    # Only return if we resolved at least 30% of non-null pointers
    non_null_count = sum(1 for s in string_array if s != "nullptr")
    if non_null_count > 0 and successful_strings >= max(1, non_null_count * 0.3):
        return format_array_initializer(string_array, vals_per_line=4)

    return None


def format_char_literal(b):
    """Format a single byte as a C char literal."""
    if b == ord("'"):
        return "'\\''"
    if b == ord('\\'):
        return "'\\\\'"
    if b == 9:
        return "'\\t'"
    if b == 10:
        return "'\\n'"
    if b == 13:
        return "'\\r'"
    if 32 <= b <= 126:
        return "'%s'" % chr(b)
    return "'\\x%02x'" % b


def format_guid_initializer(raw_bytes):
    """Format a GUID struct initializer from raw bytes.

    GUID structure:
        DWORD Data1 (bytes 0-3, little-endian)
        WORD  Data2 (bytes 4-5, little-endian)
        WORD  Data3 (bytes 6-7, little-endian)
        BYTE  Data4[8] (bytes 8-15)

    Args:
        raw_bytes: List of 16 byte values

    Returns:
        Formatted GUID initializer like "{0x12345678, 0x1234, 0x5678, {0x12, ...}}"
        or None if not exactly 16 bytes
    """
    if len(raw_bytes) != 16:
        return None

    # Data1, a little-endian DWORD
    data1 = raw_bytes[0] | (raw_bytes[1] << 8) | (raw_bytes[2] << 16) | (raw_bytes[3] << 24)
    # Data2, a little-endian WORD
    data2 = raw_bytes[4] | (raw_bytes[5] << 8)
    # Data3, a little-endian WORD
    data3 = raw_bytes[6] | (raw_bytes[7] << 8)
    # Data4, eight bytes
    data4 = raw_bytes[8:16]

    data4_str = ", ".join("0x%02X" % b for b in data4)
    return "{0x%08X, 0x%04X, 0x%04X, {%s}}" % (data1, data2, data3, data4_str)


def format_pointer_initializer(current_program, int_val, type_name):
    """Format a pointer initializer, resolving to symbol if possible.

    Args:
        current_program: The Ghidra program
        int_val: Integer pointer value
        type_name: The pointer type name (e.g., "void*", "int (*)()")

    Returns:
        Tuple of (initializer_string, comment_or_none)
        - initializer_string: The formatted initializer value
        - comment_or_none: Symbol name for comment if different from usable, else None
    """
    if int_val == 0:
        return ("nullptr", None)

    # Try to resolve to a symbol
    usable_symbol, comment_symbol = resolve_pointer_to_symbol(current_program, int_val)

    if usable_symbol:
        # Use the symbol directly; no comment needed, the symbol is in the code
        return ("(%s)%s" % (type_name.rstrip(), usable_symbol), None)
    # No usable symbol - the address with a cast, and any symbol there as a comment
    return ("(%s)0x%08X" % (type_name.rstrip(), int_val), comment_symbol)


def pointer_value_initializer(current_program, str_val, type_name):
    """(initializer, comment) for a pointer whose value Ghidra shows as str_val.

    Ghidra shows a pointer's value as its address in hex, with or without 0x.
    No text is nullptr; text that is not hex is kept as it is.
    """
    if not str_val:
        return ("nullptr", None)
    try:
        int_val = int(str_val, 16)
    except ValueError:
        return (str_val, None)
    return format_pointer_initializer(current_program, int_val, type_name)


def pointer_values(current_program, raw_bytes, element_type):
    """Each 4-byte pointer in raw_bytes as a C value: nullptr, its symbol, or its address.

    A symbol is looked up only with a program; without one every pointer is its address.
    """
    values = []
    for i in range(0, len(raw_bytes) - 3, 4):
        ptr_val = bytes_to_int_le(raw_bytes[i:i + 4])
        usable_sym = None
        if ptr_val and current_program is not None:
            usable_sym, _ = resolve_pointer_to_symbol(current_program, ptr_val)
        if not ptr_val:
            values.append("nullptr")
        elif usable_sym:
            values.append("(%s)%s" % (element_type, usable_sym))
        else:
            values.append("(%s)0x%08X" % (element_type, ptr_val))
    return values


def array_element_type(array_type):
    """What an array's dimensions hold: int[2][3] -> int, CFoo*[4] -> CFoo* (not CFoo).

    A type that is no array is its own element."""
    elem_type = array_type
    while is_array(elem_type):
        elem_type = elem_type.getDataType()
    return elem_type


def format_char_bytes_as_string(field_bytes):
    """Format a char array's bytes as a C string literal.

    Args:
        field_bytes: List of byte values

    Returns:
        A quoted string like '"hello"' or None if not a valid string

    Returns None (so the caller falls back to a byte-array initializer)
    when the bytes aren't a natural C string — specifically when there's
    a null at position 0 followed by non-zero data. `char x[3] = "";`
    zero-pads to the array size, which would silently discard the
    trailing bytes.
    """
    # Find null terminator
    null_pos = -1
    for i, b in enumerate(field_bytes):
        if b == 0:
            null_pos = i
            break

    # Reject inputs where a leading null is followed by non-zero bytes.
    # Otherwise we'd emit "" and C's zero-padding would drop the data.
    # (A leading null with *all* subsequent bytes zero is fine — the
    # byte-array and "" representations are equivalent.)
    if null_pos == 0 and any(b != 0 for b in field_bytes):
        return None

    # Extract string bytes (up to null or all if no null)
    if null_pos == -1:
        string_bytes = field_bytes
    else:
        string_bytes = field_bytes[:null_pos]

    # Check if printable
    string_chars = []
    for b in string_bytes:
        if 32 <= b <= 126:
            string_chars.append(chr(b))
        elif b in (9, 10, 13):  # Tab, newline, carriage return
            string_chars.append(chr(b))
        else:
            # Non-printable - not a valid string
            return None

    string_val = ''.join(string_chars)
    escaped = escape_c_string(string_val)
    return '"%s"' % escaped
