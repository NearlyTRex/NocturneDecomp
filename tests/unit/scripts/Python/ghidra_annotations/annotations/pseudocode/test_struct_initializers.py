# Third-party imports
import pytest

# Local imports
from data_items import CHAR, INT, UINT, Array, BuiltIn, Pointer, Struct, Union, floats, le, program
from ghidra_annotations.annotations.pseudocode import struct_initializers as si
import ghidra_fake


# --- WatcomTypeInfo ------------------------------------------------------------------

def typeinfo(name = "WatcomTypeInfo"):
    return Struct(name, [(INT, "instance_size"), (Pointer(INT), "ctor"), (Pointer(INT), "dtor"), (Pointer(CHAR), "class_name"),
                         (INT, "flags")])


def test_a_type_name_comes_from_a_ctor_dtor_or_class_name_symbol():
    assert si._watcom_type_candidates("core_x.cpp_CFoo_ctor_FUN_00401000") == ["CFoo"]
    assert si._watcom_type_candidates("core_x.cpp_CFoo_dtor_FUN_00401000") == ["CFoo"]
    assert si._watcom_type_candidates("core_x.cpp_9_ctor_FUN_00401000") == []
    assert si._watcom_type_candidates("s_SfxSlot_0063a4f0") == ["SfxSlot", "CSfxSlot"]
    assert si._watcom_type_candidates("s_CObj") == ["CObj"]
    assert si._watcom_type_candidates("s_Obj_zz") == ["Obj_zz", "CObj_zz"]
    assert si._watcom_type_candidates("s_1x") == []
    assert si._watcom_type_candidates(None) == []


def test_the_instance_size_type_is_the_candidate_whose_size_matches():
    big_foo, big_bar = Struct("CFoo", length = 0x40), Struct("CBar", length = 0x40)
    prog = program((0x630000, "s_Bar_00630000"), functions = [(0x401000, "core_x.cpp_CFoo_ctor_FUN_00401000"),
                                                             (0x402000, "core_x.cpp_CFoo_dtor_FUN_00402000")],
                   types = [Struct("CFoo", length = 0x20), big_bar, BuiltIn("void", 0)])
    raw = le(0x40, 0x401000, 0x402000, 0x630000, 1)
    assert si.watcom_typeinfo_sizeof_type(typeinfo(), raw, prog) == "CBar"
    # The sizes are the program's: another program has its own
    other = program((0x630000, "s_Bar_00630000"), functions = [(0x401000, "core_x.cpp_CFoo_ctor_FUN_00401000")],
                    types = [big_foo])
    assert si.watcom_typeinfo_sizeof_type(typeinfo(), raw, other) == "CFoo"
    assert si.watcom_typeinfo_sizeof_type(typeinfo(), le(0x41, 0x401000, 0, 0), other) is None


def test_a_typeinfo_without_a_size_or_a_program_names_no_type():
    raw = le(0, 0x401000, 0, 0)
    assert si.watcom_typeinfo_sizeof_type(typeinfo(), raw, program()) is None
    assert si.watcom_typeinfo_sizeof_type(typeinfo(), raw, None) is None
    assert si.watcom_typeinfo_sizeof_type(typeinfo("CTypeInfo"), raw, program()) is None
    # Fields past the bytes are not read
    assert si.watcom_typeinfo_sizeof_type(typeinfo(), [0x40, 0, 0], program()) is None


# --- struct initializers -------------------------------------------------------------

def components_at(name, *placed, length = None):
    """A struct of (data type, field name, offset) components, laid where they say."""
    struct_type = Struct(name, length = length or max(offset + dt.getLength() for dt, _, offset in placed))
    struct_type.components = [ghidra_fake.DataTypeComponent(dt, field, offset) for dt, field, offset in placed]
    return struct_type


def test_only_a_struct_or_union_has_an_initializer():
    assert si.format_struct_initializer(INT, [1, 0, 0, 0]) is None
    assert si.format_struct_initializer(Struct("SEmpty", length = 4), [0] * 4) is None
    assert si.format_struct_initializer(Union("UEmpty"), [0] * 4) is None


def test_a_union_is_initialized_through_its_first_member():
    assert si.format_struct_initializer(Union("U", [INT, CHAR]), [1, 2]) == "{0x00000201}"
    assert si.format_struct_initializer(Union("U", [BuiltIn("longlong", 8)]), le(1, 2)) == "{0x0000000200000001ULL}"


def test_overlapping_fields_have_no_struct_initializer():
    assert si.format_struct_initializer(components_at("S", (INT, "a", 0), (CHAR, "b", 0)), [0] * 4) is None


def test_a_struct_names_each_field_and_notes_bytes_past_its_end():
    s = components_at("S", (INT, "a", 0), (CHAR, None, 4), (CHAR, "bad-name", 5), (UINT, "far", 8), length = 12)
    assert si.format_struct_initializer(s, le(-2) + [7, 8, 0, 0] + [0] * 4 + [9]) == \
        "{\n    .a = -2,\n    .field_0x4 = 0x07,\n    .field_0x5 = 0x08,\n    .far = 0x00000000\n} /* +1 trailing bytes */"
    # Fields the bytes don't reach are zero
    assert si.format_struct_initializer(s, le(5) + [6]) == \
        "{\n    .a = 0x00000005,\n    .field_0x4 = 0x06,\n    .field_0x5 = 0x00,\n    .far = 0x00000000\n}"
    small = Struct("P", [(INT, "x"), (INT, "y")])
    assert si.format_struct_initializer(small, le(1, 2)) == "{.x = 0x00000001, .y = 0x00000002}"


def test_a_pointer_field_names_its_target_when_it_can():
    s = Struct("S", [(Pointer(INT), "p"), (Pointer(INT), "q"), (Pointer(None), "r"), (Pointer(INT), "n")])
    raw = le(0x630000, 0x640000, 0x650000, 0)
    assert si.format_struct_initializer(s, raw, program((0x630000, "g_x"))) == \
        "{\n    .p = (int *)&g_x,\n    .q = (int *)0x00640000,\n    .r = (void*)0x00650000,\n    .n = nullptr\n}"
    assert ".p = (int *)0x00630000" in si.format_struct_initializer(s, raw)


def wchar_array_named(display_name):
    """A 2-byte array known as wide text only by its display name."""
    array = Array(BuiltIn("x", 2), 2)
    array.display_name = display_name
    return array


@pytest.mark.parametrize("field_type", [
    BuiltIn("unicode", 4), Array(BuiltIn("wchar_t", 2), 2), Array(BuiltIn("ushort", 2), 2),
    Array(BuiltIn("WORD16", 2, display_name = "unicode16"), 2), wchar_array_named("WCHAR[2]"),
])
def test_wide_characters_are_words(field_type):
    # A braced field always takes the multi-line form
    assert si.format_struct_initializer(Struct("S", [(field_type, "w")]), [0x41, 0, 0x42, 1]) == \
        "{\n    .w = {0x0041, 0x0142}\n}"


def test_char_arrays_are_strings_unless_unsigned_or_unprintable():
    s = Struct("S", [(Array(CHAR, 4), "name"), (Array(BuiltIn("uchar", 1), 2), "raw"), (Array(CHAR, 2), "bin")])
    assert si.format_struct_initializer(s, list(b"ab\0\0") + [0x41, 0xFF] + [0x41, 0xFF]) == \
        '{\n    .name = "ab",\n    .raw = {0x41, 0xFF},\n    .bin = {0x41, -1}\n}'


def test_nested_structs_and_struct_arrays_nest_their_initializers():
    point = Struct("SPoint", [(INT, "x"), (INT, "y")])
    empty = Struct("SEmpty", length = 2)
    s = Struct("S", [(point, "at"), (empty, "pad"), (Array(point, 2), "pts"), (Array(empty, 2), "pads")])
    raw = le(1, 2) + [7, 8] + le(3, 4, 5, 6) + [1, 2, 3, 4]
    assert si.format_struct_initializer(s, raw) == (
        "{\n    .at = {.x = 0x00000001, .y = 0x00000002},\n    .pad = {0x07, 0x08},\n"
        "    .pts = {{.x = 0x00000003, .y = 0x00000004}, {.x = 0x00000005, .y = 0x00000006}},\n"
        "    .pads = {{0x01, 0x02}, {0x03, 0x04}}\n}")


def test_integer_arrays_keep_their_signedness():
    # (2-byte short and word arrays are taken for WCHAR text, so they are words)
    s = Struct("S", [(Array(INT, 2), "i"), (Array(UINT, 1), "u"), (Array(BuiltIn("dword", 4), 1), "w"),
                     (Array(Array(BuiltIn("short", 2), 1), 2), "grid"), (Array(BuiltIn("long", 4), 1), "l")])
    raw = le(-1, 2, 3, -1) + [0xFE, 0xFF, 1, 0] + le(-3)
    assert si.format_struct_initializer(s, raw) == \
        "{\n    .i = {-1, 0x00000002},\n    .u = {0x00000003},\n    .w = {0xFFFFFFFF},\n    .grid = {0xFFFE, 0x0001},\n" \
        "    .l = {-3}\n}"


def test_every_array_field_is_a_list_of_its_elements():
    box = Union("UBox", [INT])
    s = Struct("S", [(Array(BuiltIn("float", 4), 2), "f"), (Array(BuiltIn("byte", 1), 4), "b"), (Array(BuiltIn("bool", 1), 1), "on"),
                     (Array(box, 2), "u"), (Array(BuiltIn("undefined4", 4), 2), "raw")])
    data = floats(1.0, 0.5) + [1, 2, 3, 4] + [1] + le(5, 6) + le(7, 8)
    assert si.format_struct_initializer(s, data) == (
        "{\n    .f = {1.0f, 0.5f},\n    .b = {0x01, 0x02, 0x03, 0x04},\n    .on = {0x01},\n"
        "    .u = {0x00000005, 0x00000006},\n    .raw = {0x00000007, 0x00000008}\n}")


def test_an_array_of_char_arrays_is_one_text_per_row():
    s = Struct("S", [(Array(Array(CHAR, 3), 2), "names"), (Array(Struct("CCharacter", [(INT, "hp")]), 1), "who")])
    assert si.format_struct_initializer(s, list(b"ab\0cd\0") + le(7)) == \
        '{\n    .names = {"ab", "cd"},\n    .who = {{.hp = 0x00000007}}\n}'


def test_a_pointer_array_field_is_one_pointer_per_element():
    target = Struct("CFoo", [(INT, "a"), (INT, "b"), (INT, "c")])
    s = Struct("S", [(Array(Pointer(target), 3), "objs"), (Array(Pointer(CHAR), 1), "names")])
    raw = le(0x630000, 0, 0x640000, 0x650000)
    assert si.format_struct_initializer(s, raw, program((0x630000, "g_foo"))) == \
        "{\n    .objs = {(CFoo *)&g_foo, nullptr, (CFoo *)0x00640000},\n    .names = {(char *)0x00650000}\n}"


def test_floats_and_doubles_keep_their_exact_values():
    s = Struct("S", [(BuiltIn("float", 4), "f"), (BuiltIn("d3dvalue", 4), "g"), (BuiltIn("double", 8), "d")])
    cases = [
        (1.0, 2.5, "1.0f", "2.5"), (1e-20, 0.0, "9.9999997e-21f", "0"),
        (float("inf"), float("-inf"), "INFINITY", "(-INFINITY)"), (float("-inf"), float("inf"), "(-INFINITY)", "INFINITY"),
        (float("nan"), float("nan"), "NAN", "NAN"),
    ]
    for f, d, f_text, d_text in cases:
        raw = floats(f, f) + floats(d, fmt = "<d")
        assert si.format_struct_initializer(s, raw) == "{\n    .f = %s,\n    .g = %s,\n    .d = %s\n}" % (f_text, f_text, d_text)
    # A NaN that is not the canonical one keeps its bits
    raw = le(0xFFFFFFFF, 0x7FC00001, size = 4) + le(0xFFFFFFFFFFFFFFFF, size = 8)
    assert si.format_struct_initializer(s, [b & 0xFF for b in raw]) == \
        "{\n    .f = __BITCAST_FLOAT(0xFFFFFFFFu),\n    .g = __BITCAST_FLOAT(0x7FC00001u),\n" \
        "    .d = __BITCAST_DOUBLE(0xFFFFFFFFFFFFFFFFULL)\n}"


def test_a_union_field_and_a_wide_field_are_their_value_and_bytes():
    s = Struct("S", [(Union("U", [INT]), "u"), (BuiltIn("undefined", 10), "blob")])
    assert si.format_struct_initializer(s, le(5) + list(range(10))) == \
        "{\n    .u = 0x00000005,\n    .blob = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09}\n}"


def test_a_typeinfo_size_is_sizeof_its_type_when_known():
    prog = program(functions = [(0x401000, "core_x.cpp_CFoo_ctor_FUN_00401000")], types = [Struct("CFoo", length = 0x40)])
    known = si.format_struct_initializer(typeinfo(), le(0x40, 0x401000, 0, 0), prog)
    assert ".instance_size = (int)sizeof(CFoo)" in known and ".ctor = (int *)core_x_cpp_CFoo_ctor_FUN_00401000" in known
    unknown = si.format_struct_initializer(typeinfo(), le(0x41, 0x401000, 0, 0), prog)
    assert ".instance_size = 0x00000041 /* FIXME(64bit): unresolved WatcomTypeInfo type, 32-bit-only size */" in unknown
