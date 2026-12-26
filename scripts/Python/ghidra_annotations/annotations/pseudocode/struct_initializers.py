# The initializer of a struct or union, field by field, from its bytes

import math
import struct
from ghidra_annotations.annotations.pseudocode.basetypes import bytes_to_int_le, format_int_by_size
from ghidra_annotations.annotations.pseudocode.strings import resolve_pointer_to_symbol
from ghidra_annotations.annotations.pseudocode.value_formats import (
    CHAR_TYPE, array_element_type, byte_values, double_literal, float_literal, format_char_bytes_as_string,
    format_signed_int, is_array, is_pointer, pointer_values
)

# {type_name -> Ghidra byte length} for the program being exported, so the
# WatcomTypeInfo sizeof() resolution doesn't rescan getAllDataTypes() per global.
# One slot holding the program itself: keyed by id(), a closed program's id
# can be reused by the next one, which would then get the wrong sizes.
_STRUCT_SIZE_CACHE = {}


def _struct_size_map(current_program):
    m = None
    cached = _STRUCT_SIZE_CACHE.get("program")
    if cached is not None and cached == current_program:
        m = _STRUCT_SIZE_CACHE["sizes"]
    if m is None:
        m = {}
        dtm = current_program.getDataTypeManager()
        for dt in dtm.getAllDataTypes():
            n = dt.getName()
            ln = dt.getLength()
            if n and ln > 0:
                m[n] = ln
        _STRUCT_SIZE_CACHE["program"] = current_program
        _STRUCT_SIZE_CACHE["sizes"] = m
    return m


def _string_label_text(symbol_name):
    """The text part of a string's label, s_<text> or s_<text>_<address>."""
    text, _, address = symbol_name.removeprefix('s_').rpartition('_')
    if text and address and all(c in '0123456789abcdefABCDEF' for c in address):
        return text
    return symbol_name.removeprefix('s_')


def _watcom_type_candidates(symbol_name):
    """Extract candidate C type names from a WatcomTypeInfo-related symbol.

    Handles ctor/dtor function symbols (``..._<Class>_ctor_FUN_...``) and the
    class_name string symbol (``s_<Class>_<hexaddr>``). The string form's prefix
    is inconsistent (``s_SfxSlot`` for CSfxSlot vs ``s_CObj`` for CObj), so we
    yield both the bare token and a ``C``-prefixed variant; the size check picks
    the real one.
    """
    cands = []
    if not symbol_name:
        return cands
    for marker in ('_ctor', '_dtor'):
        if marker in symbol_name:
            tok = symbol_name.split(marker)[0].rsplit('_', 1)[-1]
            if tok and tok[0].isalpha():
                cands.append(tok)
    if symbol_name.startswith('s_'):
        base = _string_label_text(symbol_name)
        if base and base[0].isalpha():
            cands.append(base)
            if not base.startswith('C'):
                cands.append('C' + base)
    return cands


def _initializer_fields(data_type, raw_bytes):
    """{field name: its little-endian value} for the fields of a struct the bytes reach."""
    fields = {}
    for comp in data_type.getComponents():
        off, ln = comp.getOffset(), comp.getLength()
        if off + ln <= len(raw_bytes):
            fields[comp.getFieldName()] = bytes_to_int_le(raw_bytes[off:off + ln])
    return fields


def watcom_typeinfo_sizeof_type(data_type, raw_bytes, current_program):
    """For a WatcomTypeInfo initializer, return the C type name to use in
    ``(int)sizeof(T)`` for its .instance_size field, or None if unresolvable.

    .instance_size is the *32-bit* object size baked into the matched binary.
    Watcom's array runtime (__arrinit/__vec_new/__arrcopy/__arrdtor) uses it as
    the element stride, so on a 64-bit build a baked literal strides short of the
    compiler's real layout and ctors scribble across neighbouring elements. We
    derive the type from the ctor/dtor symbols and the class_name string, and
    only return a candidate whose Ghidra size matches the baked value exactly --
    that both validates the guess and guarantees byte-identical output at 32-bit.
    Types with a pure-virtual-stub ctor resolve via class_name instead.
    """
    if current_program is None or data_type.getName() != "WatcomTypeInfo":
        return None

    fields = _initializer_fields(data_type, raw_bytes)
    inst_size = fields.get("instance_size")
    if not inst_size:
        return None

    # Gather candidate type names from ctor, dtor, and the class_name string.
    candidates = []
    for fname in ("ctor", "dtor", "class_name"):
        addr = fields.get(fname)
        if not addr:
            continue
        usable, comment = resolve_pointer_to_symbol(current_program, addr)
        for cand in _watcom_type_candidates(comment or usable):
            if cand not in candidates:
                candidates.append(cand)

    # Accept the first candidate whose 32-bit size matches the baked value.
    size_map = _struct_size_map(current_program)
    for cand in candidates:
        if size_map.get(cand) == inst_size:
            return cand
    return None


def _is_union(data_type):
    return "Union" in data_type.__class__.__name__


def _union_initializer(union, raw_bytes):
    """A union is initialized through its first member only (C's rule), padded or cut to its size."""
    components = union.getComponents()
    if not components:
        return None
    size = components[0].getLength()
    text = format_int_by_size(bytes_to_int_le(raw_bytes[:size]), size)
    return "{%sULL}" % text if size == 8 else "{%s}" % text


def format_struct_initializer(data_type, raw_bytes, current_program=None, indent_level=1):
    """Build a proper struct initializer by introspecting the struct's field layout.

    Args:
        data_type: The Ghidra Structure data type
        raw_bytes: List of raw byte values
        current_program: Optional Ghidra program for symbol resolution
        indent_level: Indentation level for multi-line formatting (1 = 4 spaces, 2 = 8 spaces, etc.)

    Returns:
        A C++20 designated initializer like "{.field1 = 0x03, .field2 = 0x30}", or None for
        a type without fields or with overlapping ones (union-like, no initializer fits)
    """
    if not hasattr(data_type, 'getComponents'):
        return None
    if _is_union(data_type):
        return _union_initializer(data_type, raw_bytes)
    components = data_type.getComponents()
    if not components or len({comp.getOffset() for comp in components}) < len(components):
        return None

    sizeof_type = watcom_typeinfo_sizeof_type(data_type, raw_bytes, current_program)
    fields = []
    for comp in components:
        name, field_bytes = _field_name(comp), _field_bytes(comp, raw_bytes)
        if data_type.getName() == "WatcomTypeInfo" and name == "instance_size":
            value = _instance_size(comp, field_bytes, sizeof_type)
        else:
            value = _field_value(comp.getDataType(), field_bytes, current_program, indent_level + 1)
        fields.append(".%s = %s" % (name, value))

    # The bytes past the struct's end, of a variable-length one, are only noted
    trailing_bytes = len(raw_bytes) - data_type.getLength() if data_type.getLength() > 0 else 0
    note = " /* +%d trailing bytes */" % trailing_bytes if trailing_bytes > 0 else ""
    return _braced_fields(fields, indent_level) + note


def _braced_fields(fields, indent_level):
    """Fields in braces: one to a line when there are three or more, or one has braces of its own."""
    if len(fields) < 3 and not any('{' in field for field in fields):
        return "{%s}" % ", ".join(fields)
    indent = "    " * indent_level
    return "{\n" + indent + (",\n" + indent).join(fields) + "\n" + "    " * (indent_level - 1) + "}"


def _field_name(comp):
    """Ghidra's name of a field, or a placeholder by offset for an unnamed one or one no C name fits."""
    name = comp.getFieldName()
    if name and name.replace('_', '').isalnum():
        return name
    return "field_0x%X" % comp.getOffset()


def _field_bytes(comp, raw_bytes):
    """The bytes of a field, zeros when they are not all there."""
    start, length = comp.getOffset(), comp.getLength()
    field_bytes = raw_bytes[start:start + length]
    return field_bytes if len(field_bytes) == length else [0] * length


def _instance_size(comp, field_bytes, sizeof_type):
    """WatcomTypeInfo.instance_size as sizeof(), for it bakes in a 32-bit object size but is an
    array stride at runtime (see watcom_typeinfo_sizeof_type). Unresolved, the literal and a FIXME."""
    if sizeof_type is not None:
        return "(int)sizeof(%s)" % sizeof_type
    literal = format_signed_int(bytes_to_int_le(field_bytes), comp.getLength(), comp.getDataType().getName())
    return "%s /* FIXME(64bit): unresolved WatcomTypeInfo type, 32-bit-only size */" % literal


def _field_value(field_type, field_bytes, current_program, indent_level):
    """The initializer of one field, or of one element of an array field."""
    if _is_wide_text(field_type, len(field_bytes)):
        # Each WCHAR is 2 bytes (little-endian)
        return "{%s}" % ", ".join("0x%04X" % bytes_to_int_le(word) for word in _split(field_bytes, 2))
    if is_array(field_type):
        return _array_field(field_type, field_bytes, current_program, indent_level)
    if hasattr(field_type, 'getComponents') and not _is_union(field_type):
        return (format_struct_initializer(field_type, field_bytes, current_program, indent_level)
                or "{%s}" % ", ".join(byte_values(field_bytes)))
    return _scalar_field(field_type, field_bytes, current_program)


def _split(raw_bytes, size):
    return [raw_bytes[i:i + size] for i in range(0, len(raw_bytes), size)]


def _is_wide_text(field_type, length):
    """Whether a field is WCHAR or wchar_t text, or Ghidra's "unicode" type, which may be no array."""
    if 'unicode' in field_type.getName().lower() and length >= 2 and length % 2 == 0:
        return True
    elem_type = array_element_type(field_type)
    if not is_array(field_type) or is_pointer(elem_type):
        return False
    names = [name.lower() for t in (field_type, elem_type) for name in (t.getName(), t.getDisplayName())]
    if any('wchar' in name or 'unicode' in name for name in names):
        return True
    # Also 2-byte types that might be WCHAR
    return elem_type.getLength() == 2 and elem_type.getName().lower() in ('ushort', 'word', 'short', 'undefined2')


def _array_field(array_type, field_bytes, current_program, indent_level):
    elem_type = array_element_type(array_type)
    if is_pointer(elem_type):
        # One pointer per element: nullptr, the symbol it points at, or its address
        values = pointer_values(current_program, field_bytes, elem_type.getDisplayName())
    elif CHAR_TYPE.search(elem_type.getName()):
        return _char_array_field(array_type, field_bytes)
    else:
        values = [_field_value(elem_type, elem_bytes, current_program, indent_level)
                  for elem_bytes in _split(field_bytes, elem_type.getLength())]
    return "{%s}" % ", ".join(values)


def _char_array_field(array_type, field_bytes) -> str:
    """A char array as text when its bytes are text, one initializer per row when it has rows."""
    row_type = array_type.getDataType()
    if is_array(row_type):
        rows = [_char_array_field(row_type, row) for row in _split(field_bytes, row_type.getLength())]
        return "{%s}" % ", ".join(rows)
    # An unsigned char array holds numbers (0x00-0xFF), never text
    if row_type.getName().lower() in ('uchar', 'unsigned char'):
        return "{%s}" % ", ".join(byte_values(field_bytes))
    # Values over 127 are negative chars, to avoid narrowing
    numbers = [str(b - 256) if b > 127 else "0x%02X" % b for b in field_bytes]
    return format_char_bytes_as_string(field_bytes) or "{%s}" % ", ".join(numbers)


# A NaN's bits other than the NAN macro's (e.g. a 0xFFFFFFFF sentinel the code
# compares as an integer) are kept by __BITCAST_FLOAT and __BITCAST_DOUBLE: a
# memcpy call, which is a valid dynamic initializer of a C++ global.
def _float_field(field_bytes):
    value, bits = struct.unpack('<f', bytes(field_bytes))[0], bytes_to_int_le(field_bytes)
    if math.isnan(value) and bits != 0x7fc00000:
        return "__BITCAST_FLOAT(0x%08Xu)" % bits
    return float_literal(value)


def _double_field(field_bytes):
    value, bits = struct.unpack('<d', bytes(field_bytes))[0], bytes_to_int_le(field_bytes)
    if math.isnan(value) and bits != 0x7ff8000000000000:
        return "__BITCAST_DOUBLE(0x%016XULL)" % bits
    return double_literal(value)


def _scalar_field(field_type, field_bytes, current_program):
    name, length = field_type.getName(), len(field_bytes)
    if length == 4 and name.lower() in ('float', 'd3dvalue'):
        return _float_field(field_bytes)
    if length == 8 and name.lower() in ('double', 'float10'):
        return _double_field(field_bytes)
    if length > 8:
        return "{%s}" % ", ".join(byte_values(field_bytes))
    if is_pointer(field_type) or '*' in name or name.lower() == 'pointer':
        return _pointer_field(field_type, field_bytes, current_program)
    # Signed-aware, to avoid narrowing conversion errors
    return format_signed_int(bytes_to_int_le(field_bytes), length, name)


def _pointer_field(field_type, field_bytes, current_program):
    """nullptr, or the symbol a pointer field points at or its address, cast to the field's type."""
    value = bytes_to_int_le(field_bytes)
    if value == 0:
        return "nullptr"
    cast = field_type.getDisplayName() if '*' in field_type.getDisplayName() else "void*"
    symbol = resolve_pointer_to_symbol(current_program, value)[0] if current_program else None
    return "(%s)%s" % (cast, symbol or format_int_by_size(value, len(field_bytes)))
