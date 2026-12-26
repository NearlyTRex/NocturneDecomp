# Standard library imports
import json

# Third-party imports
import pytest

# Local imports
from call_program import Data, Program, Ref, Symbol
from ghidra_annotations.annotations.pseudocode import functions as fn


@pytest.fixture(name = "prog")
def fixture_prog(monkeypatch):
    monkeypatch.setattr(fn, "resolve_data_type_name", lambda program, dt: dt.getName())
    return Program()


# --- cross-references, globals and calls --------------------------------------------

def test_xrefs_name_each_calling_function_once(prog):
    target = prog.func("target", 0x100, 0x110)
    prog.func("zeta", 0x200, 0x210)
    prog.func("alpha", 0x300, 0x310)
    prog.refs += [Ref(0x201, 0x100), Ref(0x205, 0x100, "JUMP"), Ref(0x301, 0x100),
                  Ref(0x101, 0x100),        # recursion is not a caller
                  Ref(0x999, 0x100)]        # outside any function
    assert fn.get_function_xrefs(prog, target) == [
        {"name": "alpha", "addr": "00000300", "from_addr": "00000301", "type": "CALL"},
        {"name": "zeta", "addr": "00000200", "from_addr": "00000201", "type": "CALL"}]


def test_globals_are_the_data_and_labels_a_function_reads(prog):
    f = prog.func("f", 0x100, 0x110)
    prog.func("callee", 0x500, 0x510)
    prog.asm(0x100, "MOV EAX,1", "MOV EBX,2")
    prog.data.update({
        0x900: Data("int", value = 7), 0x904: Data("char[4]", string = True),
        0x908: Data("undefined4", value = 1), 0x90c: Data("float"), 0x910: Data("int"),
        0x914: Data("x", typed = False), 0x918: Data("short", value = 3)})
    prog.symbols.update({0x900: Symbol("g_Count"), 0x904: Symbol("s_name"), 0x908: Symbol("g_Raw"),
                         0x90c: Symbol("g_F"), 0x910: Symbol("g_Unset"), 0x914: Symbol("g_Untyped"),
                         0x980: Symbol("g_Label"), 0x984: Symbol("LAB_00000984"), 0x988: Symbol("FUN_x"),
                         0x98c: Symbol("LOOP_1"), 0x990: Symbol("SWITCH_1"), 0x994: Symbol("ext", external = True)})
    prog.refs += [Ref(0x100, t, "DATA") for t in (0x918, 0x900, 0x900, 0x904, 0x908, 0x90c, 0x910, 0x914)]
    prog.refs += [Ref(0x101, t, "DATA") for t in (0x105, 0x500, 0x980, 0x984, 0x988, 0x98c, 0x990, 0x994, 0x998)]
    assert fn.get_function_globals(prog, f) == [
        {"type": "int", "name": "g_Count", "addr": "00000900", "value": "7"},
        {"type": "char[4]", "name": "s_name", "addr": "00000904", "value": None},
        {"type": "undefined4", "name": "g_Raw", "addr": "00000908", "value": None},
        {"type": "float", "name": "g_F", "addr": "0000090c", "value": None},
        {"type": "int", "name": "g_Unset", "addr": "00000910", "value": None},
        # data without a symbol is named by its address
        {"type": "short", "name": "DAT_00000918", "addr": "00000918", "value": "3"},
        {"type": "undefined4", "name": "g_Label", "addr": "00000980", "value": None}]


def test_calls_name_each_callee_once_including_imports(prog):
    f = prog.func("f", 0x100, 0x110)
    prog.func("Beta", 0x500, 0x510, varargs = True)
    prog.asm(0x100, "CALL 0x500", "CALL 0x700", "CALL 0x500")
    prog.symbols.update({0x700: Symbol("alpha", external = True), 0x800: Symbol("local")})
    prog.refs += [Ref(0x100, 0x500), Ref(0x101, 0x700), Ref(0x102, 0x500), Ref(0x102, 0x700),
                  Ref(0x101, 0x900, "DATA"), Ref(0x100, 0x100),      # data ref, recursion
                  Ref(0x101, 0x800), Ref(0x101, 0x804)]              # non-external label, nothing
    assert fn.get_function_calls(prog, f) == [
        {"name": "alpha", "addr": "00000700", "is_variadic": False},
        {"name": "Beta", "addr": "00000500", "is_variadic": True}]


# --- names ---------------------------------------------------------------------------

@pytest.mark.parametrize("name, header", [
    ("engine_2d.c_plotPixel_FUN_00401140", "engine/2d.h"),
    ("core_fire.cpp_CSpark_render_FUN_004c0420", "core/fire.h"),
    ("engine_drender_cpp_CDemonRenderer_x_FUN_0048c450", "engine/drender.h"),
    ("engine_3d_c_setRenderAlpha_FUN_00406d80", "engine/3d.h"),
    ("engine_special.cpp_FUN_005b5710", "engine/special.h"),
    ("engine_2d.c_FUN_00401000", "engine/2d.h"),
    ("a.b_FUN_00401000", None),
    ("plain_FUN_00401000", None),
    ("FUN_00401000", None),
    ("entry", None),
])
def test_a_function_name_names_its_unit_header(name, header):
    assert fn.extract_virtual_filename(name) == header


@pytest.mark.parametrize("name, cpp", [
    ("core_fire.cpp_CSpark_render_FUN_004c0420", "CSpark::render"),
    ("core_fire.cpp_CSpark_render_alpha_FUN_004c0420", "CSpark::render_alpha"),
    ("crt_iostream.cpp_ostream_flush_FUN_005b0000", "ostream::flush"),
    ("engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0048c640", "CDemonRenderer::matrixPop"),
    ("core_actor.cpp_isOfClass_FUN_0040c6d0", "isOfClass"),
    # C has no classes
    ("crt_memory.c_operator_new_FUN_005b8be2", "operator_new"),
    ("crt_stdlib.c__qsort_FUN_005b78b8", "_qsort"),
    ("engine_3d_c_set_alpha_FUN_00406d80", "set_alpha"),
    ("crt_x.cpp__y_FUN_00401000", "_y"),
    ("core_x.cpp__FUN_00401000", "FUN_00401000"),
    ("engine_special.cpp_FUN_005b5710", "FUN_005b5710"),
    ("plain_FUN_00401000", "plain_FUN_00401000"),
    ("FUN_00401000", "FUN_00401000"),
    ("entry", "entry"),
])
def test_a_function_name_becomes_its_cpp_name(name, cpp):
    assert fn.extract_cpp_function_name(name) == cpp


def test_a_comma_in_parentheses_separates_no_parameters():
    assert fn.split_parameters("int a, void (*f)(int, int), ...") == ["int a", "void (*f)(int, int)", "..."]
    assert fn.split_parameters("") == [""]


@pytest.mark.parametrize("params, name, attribute", [
    ("char *format,...", "display", " __attribute__((format(printf, 1, 2)))"),
    ("int level,const char *fmt,...", "x", " __attribute__((format(printf, 2, 3)))"),
    ("FILE *f,char *spec,...", "_fscanf", " __attribute__((format(scanf, 2, 3)))"),
    ("char *s,...", "logLine", " __attribute__((format(printf, 1, 2)))"),
    ("char*s,...", "showMessage", " __attribute__((format(printf, 1, 2)))"),
    ("char *s,...", "doThing", ""),             # neither the name nor the param says format
    ("char **fmt,...", "printList", ""),        # a char ** is no format string
    ("int n,...", "print", ""),
    ("...", "printf", ""),
    ("void (*cb)(char *fmt,...)", "print", ""),  # the ... is the callback's
    ("char *fmt", "print", ""),
])
def test_a_printf_like_variadic_gets_a_format_attribute(params, name, attribute):
    assert fn.detect_format_attribute(params, name) == attribute


@pytest.mark.parametrize("sig, prototype", [
    ("void __cdecl f(char *format,...)", "void __cdecl Log::f(char *format,...) __attribute__((format(printf, 1, 2)));"),
    ("int g(int a)", "int Log::f(int a);"),
    ("", "// Unable to generate prototype for orig"),
    ("void f", "// Invalid signature for orig"),
    ("f(int a)", "// Invalid signature format for orig"),
    ("void f(int a", "// Invalid signature format for orig"),
])
def test_a_signature_becomes_a_prototype(sig, prototype):
    assert fn.generate_function_prototype(sig, "orig", "Log::f") == prototype


# --- vtables --------------------------------------------------------------------------

def test_vtable_buckets_are_read_in_order_and_a_broken_one_is_an_error(tmp_path):
    (tmp_path / "vtables_bucket_01.json").write_text(json.dumps([{"addr": "b"}]))
    (tmp_path / "vtables_bucket_00.json").write_text(json.dumps([{"addr": "a"}]))
    (tmp_path / "vtables_bucket_03.json").write_text(json.dumps({"addr": "c"}))
    assert fn.load_vtable_bucket_files(str(tmp_path)) == [{"addr": "a"}, {"addr": "b"}]
    (tmp_path / "vtables_bucket_02.json").write_text("{not json")
    with pytest.raises(json.JSONDecodeError):
        fn.load_vtable_bucket_files(str(tmp_path))


def test_vtable_data_maps_each_function_to_its_slots(tmp_path):
    tables = [
        {"addr": "0065AAAA", "functions": [
            {"func_addr": "00408F10", "offset": 0, "func_name": "core_actor.cpp_CDemonActor_setup_FUN_00408f10"},
            {"func_addr": "", "offset": 4},
            {"func_addr": "00409000", "offset": 8, "func_name": "x"}]},
        {"addr": "0065BBBB", "functions": [{"func_addr": "00408f10", "offset": 4, "func_name": "nounderscore"}]},
        {"addr": "0065CCCC", "functions": [{"func_addr": "1", "func_name": "core_actor.cpp_lower_C"}]},
        {"addr": "0065DDDD"},
        {"functions": []}]
    (tmp_path / "vtables_bucket_00.json").write_text(json.dumps(tables))
    data = fn.load_vtable_data(str(tmp_path))
    assert data["vtable_addrs"] == {"0065aaaa", "0065bbbb", "0065cccc", "0065dddd"}
    assert data["func_to_vtables"]["00408f10"] == [
        {"vtable_addr": "0065aaaa", "offset": 0, "class_name": "CDemonActor",
         "func_name": "core_actor.cpp_CDemonActor_setup_FUN_00408f10"},
        {"vtable_addr": "0065bbbb", "offset": 4, "class_name": "Unknown", "func_name": "nounderscore"}]
    assert data["func_to_vtables"]["1"][0]["class_name"] == "Unknown"
    assert data["vtable_info"]["0065aaaa"] == {0: {"func_addr": "00408f10", "func_name": "core_actor.cpp_CDemonActor_setup_FUN_00408f10"},
                                               8: {"func_addr": "00409000", "func_name": "x"}}
    assert data["vtable_info"]["0065dddd"] == {}


# --- source file names ---------------------------------------------------------------

@pytest.mark.parametrize("name, code, path", [
    ("entry", "", "entry/entry.c"),
    ("crt_wsock32.c_inet_addr", "", "crt/wsock32.c/inet_addr.c"),
    ("core_box.cpp_DAT_00423310", "", "core/box.cpp/DAT_00423310.cpp"),
    ("core_box.cpp", "", "core/box.cpp"),
    ("engine_2d.c_plotPixel_FUN_00401140", "", "engine/2d.c/plotPixel_FUN_00401140.c"),
    ("core_fire.cpp_CSpark_render_FUN_004c0420", "", "core/fire.cpp/CSpark_render_FUN_004c0420.cpp"),
    ("engine_2d.c_FUN_00401000", "", "engine/2d.c/FUN_00401000.c"),
    ("core_x.cpp_f_thunk_FUN_00401000", "", "core/x.cpp/f_thunk_FUN_00401000.cpp"),
    ("core_foo_FUN_00401000", "", "core/foo_FUN_00401000.c"),
    ("foo_FUN_00401000", "", "foo_FUN_00401000.c"),
    ("FUN_00401000", "", "FUN_00401000.c"),
    # no unit in the name: the __FILE__ literal in the body places it
    ("helper", 'x("..\\\\..\\\\shape\\\\edittool.cpp", 12);', "shape/edittool.cpp/helper.cpp"),
    ("helper", 'x("../engine/2d.c");', "engine/2d.c/helper.c"),
    ("helper", 'x("..\\\\shape\\\\cramlog.txt"); y("..\\\\core\\\\a.c");', "core/a.c/helper.c"),
    ("helper", 'x("..\\\\shape\\\\cramlog.txt");', "helper.c"),
    # a single backslash is an escape, not a path
    ("helper", 'x("..\\t\\t(DIR)");', "helper.c"),
    ("helper", "", "helper.c"),
])
def test_a_function_is_filed_under_its_source_unit(name, code, path):
    assert fn.generate_source_filename(name, code) == path
