# Imports
import json

# Third-party imports
import pytest

# Local imports
from data_items import CHAR, INT, Array, BuiltIn, Struct, World, packed
from ghidra_annotations.annotations.pseudocode import globals as gl


def const(name, initializer, type_name = "void*", comment = None, initialized = True):
    return {"name": name, "type": type_name, "initializer": initializer, "is_initialized": initialized,
            "comment": comment}


def var(name, type_name, initializer = None, comment = None, address = "00630000"):
    return {"name": name, "type": type_name, "initializer": initializer, "is_initialized": initializer is not None,
            "comment": comment, "address": address}


# --- write cross-references ---------------------------------------------------------

def test_an_address_written_to_is_a_write_address(tmp_path):
    (tmp_path / "cross_references").mkdir()
    (tmp_path / "cross_references" / "cross_references_00.json").write_text(json.dumps([
        {"type": "WRITE", "to": "0063A000"}, {"type": "READ_WRITE", "to": "0063B000"}, {"type": "READ", "to": "0063C000"},
        {"type": "WRITE", "to": "Stack[-0x8]"}, {"type": "WRITE", "to": ""}]))
    assert gl.build_write_xref_addresses(str(tmp_path)) == {"0063a000", "0063b000"}
    # No cross-references at all are no write addresses
    assert gl.build_write_xref_addresses(str(tmp_path / "none")) == set()


def test_cross_references_that_cannot_be_read_are_an_error(tmp_path):
    (tmp_path / "cross_references").mkdir()
    (tmp_path / "cross_references" / "cross_references_buckets.json").write_text("{broken")
    with pytest.raises(json.JSONDecodeError):
        gl.build_write_xref_addresses(str(tmp_path))


@pytest.mark.parametrize("type_name, declaration", [
    ("char[80]", ("char", "x[80]")), ("int[10][20]", ("int", "x[10][20]")),
    ("void*[GAME_SCREEN_MAX_HEIGHT]", ("void*", "x[GAME_SCREEN_MAX_HEIGHT]")), ("int", ("int", "x")),
])
def test_an_array_declaration_puts_its_dimensions_after_the_name(type_name, declaration):
    assert gl.format_variable_declaration(type_name, "x") == declaration


# --- what is extracted -----------------------------------------------------------------

@pytest.mark.parametrize("name", ["FUN_00630000", "LAB_x", "LOOP_x", "IMAGE_DOS_HEADER", "SWITCH_x", "PTR_x"])
def test_code_labels_and_pointer_labels_are_not_globals(name):
    world = World()
    world.add(INT, packed("i", 1), name = name)
    assert world.extract() == {}


def test_an_unnamed_item_is_named_by_its_address_and_records_where_it_is():
    world = World()
    world.add(INT, packed("i", 5), name = None)
    assert world.extract()["DAT_00630000"][1] == {
        "name": "DAT_00630000", "type": "int", "address": "00630000", "size": 4, "is_initialized": True,
        "initializer": "0x5", "comment": None}


# --- constants and globals ------------------------------------------------------------

def test_what_is_written_is_a_global_and_what_is_read_only_may_be_a_constant():
    world = World()
    written = world.add(INT, packed("i", 5), name = None)
    world.add(INT, packed("i", 5), name = None)
    world.add(Array(CHAR, 8), list(b"x\0"), name = "s_x")
    world.add(Array(CHAR, 4), list(b"ab\0\0"), "x", name = "g_text")
    world.add(Array(CHAR, 32), list(b"ab\0"), "x", name = "g_buffer")
    world.add(BuiltIn("float", 4), packed("f", 1.0), 1.0, name = "g_scale")
    world.add(INT, packed("i", 0), name = "g_zero")
    world.add(Struct("SBig", length = 12), packed("3i", 1, 2, 3), name = None)
    kinds = {name: kind for name, (kind, _) in
             world.extract(write_xref_addrs = {f"{written:08x}"}).items()}
    assert kinds == {"DAT_00630000": "global", "DAT_00631000": "constant", "s_x": "constant", "g_text": "constant",
                     "g_buffer": "global", "g_scale": "constant", "g_zero": "global", "DAT_00637000": "global"}


# --- strings another item cuts short --------------------------------------------------

def test_a_string_the_next_item_cuts_short_is_written_whole():
    world = World()
    world.add(Array(CHAR, 15), list(b"$CMotionController$$\0"), "$CMotionControl", name = "s_CMotionController")
    kind, entry = world.extract()["s_CMotionController"]
    # Its size stays what it covers in the program, where the next item starts
    assert (kind, entry["type"], entry["initializer"], entry["size"]) == (
        "constant", "char[21]", '"$CMotionController$$"', 15)
    assert 'static char s_CMotionController[21] = "$CMotionController$$";' in gl.generate_constants_file([entry])


@pytest.mark.parametrize("name, length, data, initializer", [
    # Letters of a table, which runs on into the next one
    ("g_MonthInitial", 3, b"JFMaea\0", "{ 'J', 'F', 'M' }"),
    # What follows is not text, or the memory ends before the string does
    ("s_key", 3, b"abc\x01\0", "{ 'a', 'b', 'c' }"),
    ("s_end", 3, b"abcde", "{ 'a', 'b', 'c' }"),
    # The string ends inside its array
    ("s_whole", 4, b"abc\0def\0", '"abc"'),
])
def test_other_character_arrays_keep_their_declared_size(name, length, data, initializer):
    world = World()
    world.add(Array(CHAR, length), list(data), data[:length].split(b"\0")[0].decode(), name = name)
    entry = world.extract()[name][1]
    assert (entry["type"], entry["initializer"]) == (f"char[{length}]", initializer)


def test_a_string_longer_than_any_is_not_written_cut():
    world = World()
    world.add(Array(CHAR, 2), list(b"a" * (gl.MAX_STRING_LENGTH + 1) + b"\0"), "aa", name = "s_long")
    assert world.extract()["s_long"][1]["type"] == "char[2]"


# --- constants files -------------------------------------------------------------------

def test_an_empty_constants_file_says_so():
    assert gl.generate_constants_file([]).endswith("// No constants found\n")


def test_a_constants_file_includes_what_its_types_and_initializers_need():
    text = gl.generate_constants_file(
        [const("FLOAT_x", "INFINITY", "float"), const("DAT_y", "0x1", "DWORD"), const("DAT_z", "1", "SFoo[2]"),
         const("DAT_w", "(void*)g_Thing")],
        type_to_path_map = {"SFoo": "types/structs/SFoo.h"}, needed_prototype_ranges = {"0x5B0000", "0x400000"})
    assert text.split("// Dependencies\n")[1].split("\n\n")[0].splitlines() == [
        "#include <math.h>", '#include "system/basetypes.h"', '#include "globals.h"',
        '#include "prototypes/prototypes_400000.h"', '#include "prototypes/prototypes_5B0000.h"',
        '#include "types/structs/SFoo.h"']


def test_a_constant_is_defined_static_grouped_by_its_type():
    text = gl.generate_constants_file([
        const("s_b", '"b"', "char[2]"), const("s_a", '"a"', "char[2]", comment = "label"),
        const("DAT_j", "(void*)&case_3"), const("DAT_p", "(void*)(char*)(&g_x)+4"),
        const("DAT_n", "None", "int"), const("DAT_u", None, "int", initialized = False)])
    body = text.split("// CONSTANTS\n")[1]
    assert body.split("\n\n")[1:] == [
        "// char[2] constants\nstatic char s_b[2] = \"b\";\nstatic char s_a[2] = \"a\"; // label",
        "// int constants\n// extern int DAT_n; // No initializer found\n// extern int DAT_u; // No initializer found",
        "// void* constants\n// void* DAT_j = (void*)&case_3; // jump table entry (not exportable)\n"
        "static void* DAT_p = (void *)((char*)(&g_x)+4);\n"]


# --- globals headers and definitions --------------------------------------------------

def test_a_globals_header_declares_each_global_with_what_its_type_needs():
    text = gl.generate_globals_header_file(
        [var("g_b", "CFoo*"), var("g_a", "int"), var("g_ScreenBufferArray", "void*[1200]")],
        "0x630000", {"CFoo": "types/classes/CFoo.h"})
    assert text.splitlines()[:6] == ["#pragma once", "", "// Type dependencies", '#include "system/basetypes.h"',
                                     '#include "defines.h"', '#include "types/classes/CFoo.h"']
    assert "// GLOBAL VARIABLES - Range 0x630000" in text
    assert text.split("// =============================================================================\n\n")[1] == (
        "// CFoo*\nextern CFoo* g_b;\n\n// int\nextern int g_a;\n\n"
        "// void*[GAME_SCREEN_MAX_HEIGHT]\nextern void* g_ScreenBufferArray[GAME_SCREEN_MAX_HEIGHT];\n")


def test_an_empty_globals_header_says_so():
    text = gl.generate_globals_header_file([])
    assert "// GLOBAL VARIABLES\n" in text and text.endswith("// No global variables in this range\n")


def test_a_globals_header_without_a_type_map_includes_only_basetypes():
    text = gl.generate_globals_header_file([var("g_a", "int"), var("g_b", "int"), var("g_c", "SBase")],
                                           type_to_path_map = {"SBase": "system/basetypes.h"})
    assert text.count("#include") == 1 and "// int\nextern int g_a;\nextern int g_b;\n" in text
    assert gl.generate_globals_header_file([var("g_a", "int")]).count("#include") == 1


def test_a_globals_file_defines_each_global_with_its_initializer():
    text = gl.generate_globals_cpp_file([
        var("g_Sleep", "SLEEP_FUNC*", "(SLEEP_FUNC*)0x00212228", comment = "Sleep"),
        var("g_Open", "OPEN_FUNC*", "(OPEN_FUNC*)0X00212230"),
        var("g_x", "int", "0x5", comment = "five"), var("g_y", "int", "0x6"), var("g_z", "SFoo"),
        var("g_ReciprocalLookupTable", "uint[1600]")], "0x630000")
    assert "// GLOBAL VARIABLE DEFINITIONS - Range 0x630000" in text
    assert text.split("// =============================================================================\n\n")[1] == (
        "// OPEN_FUNC*\nOPEN_FUNC* g_Open = nullptr;\n\n// SFoo\nSFoo g_z = {};\n\n"
        "// SLEEP_FUNC*\nSLEEP_FUNC* g_Sleep = nullptr; // Sleep\n\n"
        "// int\nint g_x = 0x5; // five\nint g_y = 0x6;\n\n"
        "// uint[GAME_RECIPROCAL_TABLE_SIZE]\nuint g_ReciprocalLookupTable[GAME_RECIPROCAL_TABLE_SIZE] = {};\n")


def test_the_message_tables_are_widened_together():
    text = gl.generate_globals_cpp_file([
        var("g_MessageKeys", "char*[500]"), var("g_MessageTexts", "char*[500]"),
        var("g_MessageKeyStorage", "char[500][128]"), var("g_MessageTextStorage", "char[500][256]")],
        "0x2fa0000")
    assert "char* g_MessageKeys[1024] = {};\nchar* g_MessageTexts[1024] = {};\n" in text
    assert "char g_MessageKeyStorage[1024][128] = {};\n" in text
    assert "char g_MessageTextStorage[1024][256] = {};\n" in text


def test_an_empty_globals_file_says_so():
    text = gl.generate_globals_cpp_file([])
    assert "// GLOBAL VARIABLE DEFINITIONS\n" in text and text.endswith("// No global variables in this range\n")


@pytest.mark.parametrize("base_type, initializer, is_import", [
    ("SLEEP_FUNC*", "(SLEEP_FUNC*)0x00212228", True), ("SLEEP_FUNC*", "(SLEEP_FUNC*)shim_Sleep", False),
    ("int", "(int)0x5", False), ("", "(x)0x1", False), ("SLEEP_FUNC*", None, False),
])
def test_an_import_pointer_is_a_func_typedef_set_to_a_raw_address(base_type, initializer, is_import):
    assert gl._is_import_function_pointer(base_type, initializer) is is_import


@pytest.mark.parametrize("type_str, base", [
    ("CDemonActor*", "CDemonActor"), ("struct CDemonActor*", "CDemonActor"), ("char[80]", "char"),
    ("FileSearchHandler*[5]", "FileSearchHandler"), ("int", "int"),
])
def test_a_base_type_name_drops_pointers_arrays_and_tags(type_str, base):
    assert gl.extract_base_type_name(type_str) == base


def test_data_is_split_into_64k_ranges():
    data = [var("a", "int", address = "0063fffc"), var("b", "int", address = "0x00640000"), var("c", "int", address = "0X0064ABCD")]
    assert {key: [d["name"] for d in entries] for key, entries in gl.split_data_by_address_range(data).items()} == \
        {"0x630000": ["a"], "0x640000": ["b", "c"]}


def test_a_constant_names_the_functions_its_initializer_points_at():
    constants = [const("a", "(void*)core_x_cpp_CFoo_f_FUN_00401000"), const("b", "{engine_y_c_FUN_0040AB00, 0x1}"),
                 const("c", None), const("d", "(void*)FUN_00402000")]
    assert gl.extract_function_references_from_constants(constants) == \
        {"core_x_cpp_CFoo_f_FUN_00401000", "engine_y_c_FUN_0040AB00"}


def test_the_ranges_holding_referenced_functions_are_their_64k_blocks():
    functions = [{"c_name": "f", "address": "00401000"}, {"c_name": "g", "address": "0x005B1234"},
                 {"c_name": "h", "address": "EXTERNAL:x"}]
    assert gl.get_function_address_ranges(functions, {"f", "g", "h", "missing"}) == {"0x400000", "0x5B0000"}


def test_a_range_depends_on_the_other_ranges_its_initializers_name():
    ranges = {
        "0x630000": [const("s_anon_00639d28", '"\\\\"', "TerminatedCString"),
                     const("s_hi_00639d30", '"s_anon_00639d28 and PTR_x"', "TerminatedCString")],
        "0x670000": [const("DAT_0067d6f8", "(void*)s_anon_00639d28"), const("DAT_0067d6fc", "(void*)DAT_0067d6f8"),
                     const("DAT_0067d700", None)],
        "0x680000": [const("PTR_x", "(void*)0x1")],
    }
    # A name inside a string literal is text, not a reference
    assert gl.constant_range_dependencies(ranges) == {"0x630000": set(), "0x670000": {"0x630000"}, "0x680000": set()}


def test_a_range_header_includes_the_ranges_it_needs_and_never_the_master_header():
    text = gl.generate_constants_file([const("DAT_0067d6f8", "(void*)s_anon_00639d28")],
                                      needed_constant_ranges = {"0x640000", "0x630000"})
    assert '#include "constants.h"' not in text
    assert text.index('"constants/constants_630000.h"') < text.index('"constants/constants_640000.h"')


def test_a_strings_text_pulls_in_no_header():
    text = gl.generate_constants_file([const("s_x_00630000", '"is_on & g_off"', "TerminatedCString")])
    assert "#include" not in text.replace('#include "system/basetypes.h"', "")


@pytest.mark.parametrize("init", ["(void*)&INT_00685038", "&INT_00685038", "(void*)g_Thing"])
def test_a_globals_address_anywhere_in_the_initializer_includes_globals(init):
    assert '#include "globals.h"' in gl.generate_constants_file([const("DAT_00665fa4", init)])
