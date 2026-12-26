# The C initializer of a data item in the program, from its bytes in memory or the value Ghidra gives it

import re
import struct
from dataclasses import dataclass
from typing import Any, NamedTuple
from ghidra_annotations.util.log import log_info
from ghidra_annotations.util.string import is_string_data_type_obj
from ghidra_annotations.annotations.pseudocode.basetypes import bytes_to_int_le, format_int_by_size, is_primitive_type
from ghidra_annotations.annotations.pseudocode.strings import (
    get_safe_str, escape_c_string, format_single_char_pointer, format_2d_char_array, format_array_initializer
)
from ghidra_annotations.annotations.pseudocode.struct_initializers import format_struct_initializer
from ghidra_annotations.annotations.pseudocode.value_formats import (
    CHAR_TYPE, array_element_type, byte_values, double_literal, float_literal, format_char_literal,
    format_char_pointer_array, format_guid_initializer, format_multidim_array, format_signed_int, is_array, is_pointer,
    is_pointer_typedef, is_signed_int_type, pointer_value_initializer, pointer_values
)

# Raw resource types - these are just byte blobs, output as BYTE arrays
RAW_RESOURCE_TYPES = (
    'IconResource', 'MenuResource', 'GroupIconResource',
)
# Variable-length PE types with struct fields (use designated initializers)
VARIABLE_LENGTH_PE_TYPES = (
    'VS_VERSION_INFO', 'StringFileInfo', 'StringInfo', 'StringTable',
    'Var', 'VarFileInfo',
)
GUID_TYPES = ('GUID', 'IID', 'CLSID')
UNDEFINED_TYPES = ('undefined', 'undefined1', 'undefined2', 'undefined4', 'undefined8')
INTEGER_TYPE = re.compile("int|word|byte|short|long")


@dataclass(frozen=True)
class DataItem:
    """A data item defined in the program."""
    name: str
    data_type: Any
    type_name: str
    # Its bytes, None where memory can't be read
    raw_bytes: list | None
    # What Ghidra gives as its value, None when it gives none
    value: Any
    program: Any
    string_map: dict | None = None

    @property
    def lower_type(self):
        return self.type_name.lower()

    @property
    def base_type(self):
        return self.type_name.split('[')[0].strip()

    @property
    def length(self):
        return self.data_type.getLength()

    @property
    def is_array(self):
        return is_array(self.data_type)

    @property
    def is_wide(self):
        return 'unicode' in self.lower_type or 'wchar' in self.lower_type

    @property
    def has_nonzero_bytes(self):
        return any(self.raw_bytes or ())

    @property
    def is_guid(self):
        return self.base_type in GUID_TYPES and len(self.raw_bytes or ()) == 16

    @property
    def is_initialized(self):
        return (self.value is not None or self.has_nonzero_bytes or self.is_guid
                or (self.is_array and self.length > 0))

    @property
    def number(self):
        """The item as an unsigned integer, None when neither its bytes nor its value give one.

        The bytes come first: Ghidra's value is a Scalar for some types, a Java
        Byte, Character or Boolean for others, and its text may be decimal, hex
        or a character ("@" for 0x40).
        """
        if self.raw_bytes:
            return bytes_to_int_le(self.raw_bytes)
        return int_from_text(self.value)


class Initializer(NamedTuple):
    # The type the initializer is for: a raw resource becomes a BYTE array
    type_name: str
    text: str
    # The symbol a pointer points at, when the code can't name it
    comment: str | None


def initializer_of(item):
    """The Initializer of a DataItem, the empty one of its type when nothing is known of it."""
    if item.base_type in RAW_RESOURCE_TYPES:
        values = _resource_bytes(item)
        if values:
            return Initializer("BYTE[%d]" % len(values), format_array_initializer(byte_values(values)), None)
    if item.value is not None and not item.is_array and ("*" in item.type_name or "Ptr" in item.type_name):
        text, comment = _pointer_text(item)
    else:
        text, comment = _initializer_text(item), None
    return Initializer(item.type_name, text or _empty_initializer(item.type_name), comment)


def int_from_text(value):
    """The integer a value's text spells, None when it spells none.

    Ghidra's Scalar.toString() returns hex like "-0x1" or "0x5622", which
    int(s) can't parse without base=0 (0x/0b/0o prefixes with optional sign).
    """
    text = str(value)
    for base in (10, 0):
        try:
            return int(text, base)
        except ValueError:
            continue
    return None


def _float_from_text(value):
    try:
        return float(str(value))
    except ValueError:
        return None


def _initializer_text(item):
    if item.is_guid:
        return format_guid_initializer(item.raw_bytes)
    if item.base_type in VARIABLE_LENGTH_PE_TYPES and item.has_nonzero_bytes:
        return format_struct_initializer(item.data_type, item.raw_bytes, item.program) or "{}"
    # Ghidra gives an array a value only when it is text
    if item.value is not None and not (item.is_array and "char" not in item.lower_type):
        return next((text for applies, text in _VALUE_RULES if applies(item)), _other_text)(item)
    if item.is_array:
        return _array_text(item)
    return _bytes_text(item) if item.has_nonzero_bytes else None


def _empty_initializer(type_name):
    if "[" in type_name:
        return '""' if CHAR_TYPE.search(type_name) and "*" not in type_name else "{}"
    if type_name.endswith('*'):
        return "nullptr"
    # Structs and classes take the empty braces, numbers and characters 0
    return "0" if is_primitive_type(type_name) else "{}"


def _resource_bytes(item):
    """A resource's bytes in memory; only when they can't be read, its value's
    text (a resource's value is not its bytes). None without either."""
    if item.has_nonzero_bytes or (item.raw_bytes and item.value is not None):
        return item.raw_bytes
    text = "" if item.raw_bytes or item.value is None else str(item.value)
    return _padded_text(text, item.length) if text else None


def _padded_text(text, length):
    values = [ord(c) & 0xFF for c in text[:length]]
    return values + [0] * (length - len(values))


# --- by the value Ghidra gives -----------------------------------------------------

def _pointer_text(item):
    """(initializer, comment) of a pointer: the string or the symbol it points at, or its address."""
    if CHAR_TYPE.search(item.type_name):
        text = format_single_char_pointer(item.program, item.value)
        if text:
            return text, None
    return pointer_value_initializer(item.program, get_safe_str(item.value), item.type_name)


def _char_text(item):
    number = item.number
    if number is None:
        number = _char_from_text(get_safe_str(item.value))
    if number == 0:
        return "'\\0'"
    return format_char_literal(number) if 32 <= number <= 126 else "0x%02X" % (number & 0xFF)


def _char_from_text(text):
    """The character Ghidra shows as itself or as an escape (\\x41), 0 for any other text."""
    if re.fullmatch(r"\\x[0-9a-fA-F]{2}", text):
        return int(text[2:], 16)
    return ord(text) if len(text) == 1 else 0


def _bool_text(item):
    number = item.number
    if number is None:
        number = str(item.value).lower() == "true"
    return "true" if number else "false"


def _float_text(item):
    value = _float_from_text(item.value)
    return get_safe_str(item.value) if value is None else float_literal(value)


def _double_text(item):
    value = _float_from_text(item.value)
    return get_safe_str(item.value) if value is None else double_literal(value)


def _is_string(item):
    return (item.name.startswith("s_") or is_string_data_type_obj(item.data_type)
            or (item.is_array and item.is_wide))


def _string_text(item):
    """The value's text as a string literal, without the quotes Ghidra may show around it."""
    text = get_safe_str(item.value)
    if len(text) >= 2 and text.startswith('"') and text.endswith('"'):
        text = text[1:-1]
    raw_bytes = item.raw_bytes
    # Text that fills its array has no room for the NUL a literal ends in,
    # which C++ rejects: a list of characters keeps the declared size
    if raw_bytes and 0 not in raw_bytes and len(text) >= len(raw_bytes) and not item.is_wide:
        return _char_list(raw_bytes)
    # Wide string types (TerminatedUnicode, wchar_t[], etc.) take the L prefix
    return ('L"%s"' if item.is_wide else '"%s"') % escape_c_string(text)


def _char_list(raw_bytes):
    return "{ %s }" % ", ".join(format_char_literal(b) for b in raw_bytes)


def _char_array_text(item):
    """char[rows][cols] as one literal per row and char[n] as its text; bytes when they are not text."""
    raw_bytes = item.raw_bytes
    if not item.has_nonzero_bytes:
        return None
    rows = format_2d_char_array(raw_bytes, item.type_name)
    if rows:
        return rows
    text = bytes(raw_bytes).split(b"\0")[0]
    if item.type_name.count("[") == 1 and len(text) > 1 and all(32 <= b <= 126 for b in text):
        return '"%s"' % escape_c_string(text.decode("ascii")) if 0 in raw_bytes else _char_list(raw_bytes)
    # Not text (e.g., XOR-encoded data)
    if 'uchar' in item.lower_type or 'unsigned' in item.lower_type:
        return format_array_initializer(byte_values(raw_bytes), vals_per_line=16)
    # A signed char takes a cast to avoid narrowing for values > 127
    return format_array_initializer(["(char)" + value for value in byte_values(raw_bytes)], vals_per_line=12)


def _handle_text(item):
    """A pointer typedef (HANDLE, HWND, etc.), or a pointer without a value: its bytes with a cast."""
    return "(%s)0x%X" % (item.type_name, bytes_to_int_le(item.raw_bytes)) if item.has_nonzero_bytes else "nullptr"


def _is_integer(item):
    return item.length <= 8 and INTEGER_TYPE.search(item.lower_type) is not None


def _integer_text(item):
    number = item.number
    if number is None:
        log_info("globals: no value for int initializer %s type=%s; defaulting to 0" % (item.name, item.type_name))
    if not number:
        return "0"
    bits = item.length * 8
    if is_signed_int_type(item.type_name) and number >= 1 << (bits - 1):
        return str(number - (1 << bits))
    return "0x%X" % number


def _undefined_text(item):
    return format_int_by_size(item.number or 0, item.length)


def _is_enum(item):
    return "Enum" in item.data_type.__class__.__name__ and item.number is not None


def _enum_text(item):
    return "(%s)0x%X" % (item.type_name, item.number)


def _other_text(item):
    """Any other value, spelled out in bytes."""
    text = str(item.value)
    number = int_from_text(text)
    if number is not None and item.length <= 8:
        values = [(number >> (i * 8)) & 0xFF for i in range(item.length)]
    else:
        values = _padded_text(text, min(item.length, max(len(text), 16))) if text else []
    if len(values) <= 16:
        return "{%s}" % ", ".join(byte_values(values))
    return "{%s /* ... %d bytes total */}" % (", ".join(byte_values(values[:12])), item.length)


# --- by the bytes in memory ---------------------------------------------------------

def _bytes_text(item):
    """An item without a value, from its bytes, which are not all zero."""
    if item.type_name.endswith('*') or is_pointer_typedef(item.data_type, item.type_name):
        return _handle_text(item)
    if not is_primitive_type(item.type_name):
        return _struct_text(item)
    if item.lower_type in UNDEFINED_TYPES:
        return _undefined_text(item)
    return "0x%X" % item.number


def _struct_text(item):
    """A struct by its fields, or by dwords (common for PE structs) when it shows none."""
    raw_bytes = item.raw_bytes
    text = format_struct_initializer(item.data_type, raw_bytes, item.program)
    if text:
        return text
    if len(raw_bytes) % 4:
        return "{0} /* raw: %s */" % ", ".join(byte_values(raw_bytes))
    return "{%s}" % ", ".join("0x%08X" % value for value in _numbers(raw_bytes, 4))


def _numbers(raw_bytes, size):
    return [bytes_to_int_le(chunk) for chunk in _whole_chunks(raw_bytes, size)]


def _whole_chunks(raw_bytes, size):
    return [raw_bytes[i:i + size] for i in range(0, len(raw_bytes) - size + 1, size)]


def _array_text(item):
    is_char = CHAR_TYPE.search(item.type_name) is not None and "*" not in item.type_name
    if is_char and (item.value is not None or item.has_nonzero_bytes):
        return _char_array_text(item)
    if not item.has_nonzero_bytes:
        return "{}" if item.length > 0 else None
    if item.type_name.count("[") >= 2:
        # Nested braces, by the innermost element (arrays walked, a pointer kept)
        innermost = array_element_type(item.data_type)
        return format_multidim_array(item.raw_bytes, item.type_name, innermost.getLength(), innermost.getName(),
                                     current_program=item.program, string_map=item.string_map)
    return _elements_text(item, item.data_type.getDataType())


def _elements_text(item, elem_type):
    """A one-dimensional array of anything but characters."""
    if is_pointer(elem_type):
        return _pointer_array_text(item)
    return format_array_initializer(*_elements(item, elem_type))


def _elements(item, elem_type):
    """(the text of each element, how many go on a line)."""
    raw_bytes, size, name = item.raw_bytes, elem_type.getLength(), elem_type.getName().lower()
    if "double" in name or "float10" in name:
        return [double_literal(v) for v, in _unpacked(raw_bytes, "<d")], 4
    if "float" in name:
        return [float_literal(v) for v, in _unpacked(raw_bytes, "<f")], 4
    if hasattr(elem_type, 'getComponents'):
        return [_struct_element(elem_type, chunk, item.program) for chunk in _whole_chunks(raw_bytes, size)], 1
    if 1 < size <= 8:
        # Signed by what a typedef element finally names
        base_name = _typedef_base(elem_type).getName()
        return [format_signed_int(number, size, base_name) for number in _numbers(raw_bytes, size)], 8
    return byte_values(raw_bytes), 16


def _unpacked(raw_bytes, fmt):
    size = struct.calcsize(fmt)
    return struct.iter_unpack(fmt, bytes(raw_bytes[:len(raw_bytes) // size * size]))


def _typedef_base(data_type):
    while hasattr(data_type, 'getBaseDataType'):
        data_type = data_type.getBaseDataType()
    return data_type


def _pointer_array_text(item):
    """The strings a char* array points at, or each pointer's symbol or address ("void*[10]" -> "void*" casts)."""
    program = item.program
    if CHAR_TYPE.search(item.type_name):
        text = format_char_pointer_array(program, item.raw_bytes, item.string_map)
        if text:
            return text
        # No symbol is a string
        program = None
    return format_array_initializer(pointer_values(program, item.raw_bytes, item.base_type), vals_per_line=4)


def _struct_element(elem_type, elem_bytes, program):
    # Nested inside the array, so one level further in
    return (format_struct_initializer(elem_type, elem_bytes, program, indent_level=2)
            or "{%s}" % ", ".join(byte_values(elem_bytes)))


# What spells a value, by the first test its item passes
_VALUE_RULES = (
    (lambda item: "char" in item.lower_type and item.length == 1 and not item.is_array, _char_text),
    (lambda item: "bool" in item.lower_type, _bool_text),
    (lambda item: "float" in item.lower_type and not item.is_array, _float_text),
    (lambda item: "double" in item.lower_type and not item.is_array, _double_text),
    (_is_string, _string_text),
    (lambda item: item.is_array, _array_text),
    (lambda item: is_pointer_typedef(item.data_type, item.type_name), _handle_text),
    (_is_enum, _enum_text),
    (_is_integer, _integer_text),
    (lambda item: "undefined" in item.lower_type and item.length <= 8, _undefined_text),
    (lambda item: item.name.startswith("STR_") or get_safe_str(item.value).startswith('"'), _string_text),
)
