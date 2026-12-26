# Third-party imports
import pytest

# Local imports
from data_items import INT, UINT, Pointer, floats, le, program
from ghidra_annotations.annotations.pseudocode import value_formats as vf
import ghidra_fake


# --- integers ------------------------------------------------------------------------

@pytest.mark.parametrize("name, signed", [
    (None, False), ("unsigned int", False), ("uint", False), ("ushort", False), ("dword", False),
    ("undefined4", False), ("int", True), ("char", True), ("int32_t", True), ("float", False), ("BOOL", False),
])
def test_a_type_is_signed_when_its_name_says_int_without_a_u(name, signed):
    assert vf.is_signed_int_type(name) is signed


@pytest.mark.parametrize("val, size, type_name, text", [
    (0xFFFFFFFF, 4, "int", "-1"), (0x7F, 1, "char", "0x7F"), (0xFFFF, 2, "ushort", "0xFFFF"), (5, 4, None, "0x00000005"),
])
def test_a_signed_value_with_its_high_bit_set_is_negative(val, size, type_name, text):
    assert vf.format_signed_int(val, size, type_name) == text


def test_a_typedef_of_a_pointer_is_a_pointer_whatever_its_name():
    handle = ghidra_fake.TypedefDataType("MYHANDLE", Pointer(INT))
    assert vf.is_pointer_typedef(handle, "MYHANDLE")
    assert vf.is_pointer_typedef(None, "hwnd")
    assert not vf.is_pointer_typedef(ghidra_fake.TypedefDataType("DWORD", UINT), "DWORD")
    assert not vf.is_pointer_typedef(INT, "int")


# --- pointers to symbols -------------------------------------------------------------

@pytest.mark.parametrize("value, labels, initializer, comment", [
    (0, [], "nullptr", None),
    (0x630000, [(0x630000, "g_x")], "(int *)&g_x", None),
    (0x630000, [(0x630000, "LAB_00630000")], "(int *)0x00630000", "LAB_00630000"),
])
def test_a_pointer_initializer_names_its_target_or_casts_its_address(value, labels, initializer, comment):
    assert vf.format_pointer_initializer(program(*labels), value, "int * ") == (initializer, comment)


# --- pointers to strings -------------------------------------------------------------

def test_a_string_pointer_is_looked_up_by_its_address_in_either_spelling():
    assert vf.resolve_pointer_to_string(None, 0x630000, {"00630000": "long"}) == "long"
    assert vf.resolve_pointer_to_string(None, 0x630000, {"630000": "short"}) == "short"
    assert vf.resolve_pointer_to_string(None, 0) is None


def test_a_string_pointer_reads_the_string_data_defined_there():
    prog = program()
    prog.listing.add_data(0x630000, ghidra_fake.TerminatedStringDataType(), 'say "hi"\n')
    assert vf.resolve_pointer_to_string(prog, 0x630000, {"00999999": "other"}) == 'say \\"hi\\"\\n'


@pytest.mark.parametrize("data, text", [
    (b"abc\0", "abc"), (b"x" * 300 + b"\0", "x" * 300), (b"a\tb\0", "a\\tb"), (b"a\x01\0", None), (b"   \0", None),
    (b"\0", None),
    # Part of a string is none: memory that ends, or no NUL in reach
    (b"ok", None), (b"x" * 2000, None),
])
def test_without_string_data_a_string_pointer_reads_memory_up_to_its_nul(data, text):
    prog = program(blocks = [(0x630000, data)])
    # Data that is not a string, and a string with no value, leave memory to go on
    prog.listing.add_data(0x630000, INT, 5)
    assert vf.resolve_pointer_to_string(prog, 0x630000) == text
    prog.listing.add_data(0x630000, ghidra_fake.TerminatedStringDataType(), "")
    assert vf.resolve_pointer_to_string(prog, 0x630000) == text


def test_a_char_pointer_array_is_strings_when_enough_of_them_resolve():
    strings = {"00630000": "a", "00630010": "b"}
    raw = le(0x630000, 0, 0x630010, 0x640000)
    assert vf.format_char_pointer_array(program(), raw, strings) == \
        '{"a", nullptr, "b", (char*)0x00640000}'
    # Under 30% of the pointers resolve, or none is set, or there is not one pointer
    assert vf.format_char_pointer_array(program(), le(0x630000, 1, 2, 3, 4), strings) is None
    assert vf.format_char_pointer_array(program(), le(0, 0), strings) is None
    assert vf.format_char_pointer_array(program(), [1, 2], strings) is None


# --- arrays ---------------------------------------------------------------------------

def test_an_array_type_names_its_dimensions():
    assert vf.parse_array_dimensions("int[2][3][15]") == ("int", [2, 3, 15])
    assert vf.parse_array_dimensions("CFoo") == ("CFoo", [])


def test_a_type_without_dimensions_is_no_nested_array():
    assert vf.format_multidim_array([0] * 4, "int", 4) is None


def test_a_nested_array_puts_each_outer_row_on_its_own_line():
    raw = le(-1, 2, 3, 4, 5)
    # The last row runs past the bytes: zeros, then rows with no bytes at all
    assert vf.format_multidim_array(raw, "int[3][2]", 4, "int") == "{\n    {-1, 0x00000002},\n    {0x00000003, 0x00000004},\n    {0x00000005, 0}\n}"
    assert vf.format_multidim_array(le(1, 2), "int[1][2]", 4, "int") == "{{0x00000001, 0x00000002}}"
    assert vf.format_multidim_array([], "short[2][1][1]", 2, "short") == "{\n    {{0}},\n    {{0}}\n}"


def test_a_nested_float_array_spells_each_float_as_c_does():
    raw = floats(1.0, float("inf"), float("-inf"), float("nan"), 1e-20)
    assert vf.format_multidim_array(raw, "float[2][3]", 4, "float") == \
        "{\n    {1.0f, INFINITY, (-INFINITY)},\n    {NAN, 9.99999968e-21f, 0.0f}\n}"


def test_a_nested_double_array_spells_each_double_as_c_does():
    raw = floats(2.0, 0.5, float("inf"), fmt = "<d")
    assert vf.format_multidim_array(raw, "double[2][2]", 8, "double") == "{\n    {2.0, 0.5},\n    {INFINITY, 0.0}\n}"
    # float10 too, by its name, and the type's own name when no element name is given
    assert vf.format_multidim_array(floats(1e300, fmt = "<d"), "double[1][1]", 8) == "{{1.0000000000000001e+300}}"
    assert vf.format_multidim_array(floats(3.0, fmt = "<d"), "float10[1][1]", 8, "float10") == "{{3.0}}"


def test_a_nested_pointer_array_resolves_char_pointers_to_their_strings():
    raw = le(0x630000, 0, 0x640000, 0x650000)
    prog = program()
    assert vf.format_multidim_array(raw, "char*[2][2]", 4, "pointer", current_program = prog,
                                    string_map = {"00630000": "hi"}) == \
        '{\n    {"hi", nullptr},\n    {(char*)0x00640000, (char*)0x00650000}\n}'
    # A pointer that is not to char is its address, a program or not
    assert vf.format_multidim_array(le(0x630000, 0), "void*[1][2]", 4, "pointer", current_program = prog) == \
        "{{(void*)0x00630000, nullptr}}"
    assert vf.format_multidim_array(le(0x630000), "char*[1][1]", 4, "pointer") == "{{(char*)0x00630000}}"


@pytest.mark.parametrize("byte, literal", [
    (ord("'"), "'\\''"), (ord("\\"), "'\\\\'"), (9, "'\\t'"), (10, "'\\n'"), (13, "'\\r'"), (ord("a"), "'a'"), (1, "'\\x01'"),
])
def test_a_byte_is_the_char_literal_c_reads_back(byte, literal):
    assert vf.format_char_literal(byte) == literal


@pytest.mark.parametrize("raw, text", [
    (list(b"ab\0\0"), '"ab"'), (list(b"ab"), '"ab"'), (list(b"\t\0"), '"\\t"'), ([0, 0], '""'),
    ([0, 7], None), ([200, 0], None),
])
def test_char_field_bytes_are_a_literal_only_when_one_keeps_them(raw, text):
    assert vf.format_char_bytes_as_string(raw) == text


def test_a_guid_is_its_four_parts():
    assert vf.format_guid_initializer(list(range(16))) == \
        "{0x03020100, 0x0504, 0x0706, {0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F}}"
    assert vf.format_guid_initializer([0] * 15) is None
