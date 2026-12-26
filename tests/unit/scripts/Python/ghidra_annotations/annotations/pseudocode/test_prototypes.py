# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import prototypes as pt


class FakeFunction:
    def __init__(self, name):
        self.name = name

    def getName(self):
        return self.name


# --- prototypes ---------------------------------------------------------------------

@pytest.mark.parametrize("signature, convention, result", [
    ("void f(int x)", "__cdecl", "void __cdecl f(int x)"),
    ("CFoo * make(void)", "__stdcall", "CFoo * __stdcall make(void)"),
    ("void __cdecl f(void)", "__cdecl", "void __cdecl f(void)"),
    ("f(void)", "__cdecl", "__cdecl f(void)"),
    ("void f", "__cdecl", "void f"), ("void f(void)", None, "void f(void)"), ("", "__cdecl", ""),
])
def test_a_convention_goes_between_the_return_type_and_the_name(signature, convention, result):
    assert pt.insert_calling_convention(signature, convention) == result


def test_a_signature_names_its_custom_types():
    assert pt.extract_types_from_signature(
        "CFoo * __cdecl core_x_cpp_f_FUN_00401000(unsigned int count, SBar *param_2, char *local, bool ok, NULL)") == \
        {"CFoo", "count", "SBar", "ok"}


@pytest.mark.parametrize("signature, indices", [
    ("void f(CFoo_Func *fn, int x, QSORT_COMPARATOR cmp)", [0, 2]), ("void f(void)", []), ("void f()", []),
    ("void f", []), ("void f(CFoo_Func)", []),
])
def test_a_parameter_of_a_function_type_is_found_by_its_type_words(signature, indices):
    assert pt._find_funcdef_params(signature, {"CFoo_Func", "QSORT_COMPARATOR"}) == indices


def test_a_funcdef_parameter_becomes_a_template_that_forwards_with_a_cast():
    assert pt._generate_template_prototype("CDemonActor * __cdecl reg(CFoo_Func *fn, int n)", [0]) == (
        "template<typename T_func0>\ninline CDemonActor * reg(T_func0 fn,int n) {\n"
        "    return reg((CFoo_Func *)fn, n);\n}")
    assert pt._generate_template_prototype("__stdcall run(CFoo_Func *fn)", [0]) == (
        "template<typename T_func0>\ninline void run(T_func0 fn) {\n    run((CFoo_Func *)fn);\n}")


def test_a_prototypes_header_declares_each_function_by_address():
    functions = [
        {"name": "b", "c_name": "b", "address": "00402000", "signature": "void __cdecl b(CFoo_Func *fn);"},
        {"name": "a", "c_name": "a", "address": "00401000",
         "signature": "void __cdecl core_main_c_displayErrorAndQuit_FUN_00401000(char *format,...)"},
        {"name": "c", "c_name": "c", "address": "00403000", "signature": "int c(DWORD x, SFoo *s)"},
        {"name": "d", "c_name": "d", "address": "00404000", "signature": "odd"},
        {"name": "e", "c_name": "e", "address": "00405000", "signature": "(int x"},
    ]
    paths = {"CFoo_Func": "types/funcdefs/CFoo_Func.h", "SFoo": "types/structs/SFoo.h"}
    text = pt.generate_prototypes_header_file(functions, "0x400000", paths)
    assert text.splitlines()[:5] == ["#pragma once", "", "// Dependencies", '#include "system/basetypes.h"',
                                     '#include "types/funcdefs/CFoo_Func.h"']
    body = text.split("// =============================================================================\n\n")[1]
    assert body.splitlines() == [
        "void __cdecl core_main_c_displayErrorAndQuit_FUN_00401000(char *format,...) __attribute__((format(printf, 1, 2)));",
        "void __cdecl b(CFoo_Func *fn);", "template<typename T_func0>", "inline void b(T_func0 fn) {",
        "    b((CFoo_Func *)fn);", "}", "int c(DWORD x, SFoo *s);", "odd;", "(int x;"]
    # Without a type map nothing is included and nothing is a template
    assert "#include" not in pt.generate_prototypes_header_file(functions[:1])
    # A mapped type that is not a base type includes only its own header
    only_sfoo = [{"name": "q", "c_name": "q", "address": "00406000", "signature": "void q(SFoo *s)"}]
    assert pt.generate_prototypes_header_file(only_sfoo, type_to_path_map = {"SFoo": "types/structs/SFoo.h"}) \
        .splitlines()[2:4] == ["// Dependencies", '#include "types/structs/SFoo.h"']
    assert pt.generate_prototypes_header_file([], "0x400000").endswith("// No functions in this range\n")


def test_the_crt_header_includes_the_c_headers_every_program_uses():
    text = pt.generate_crt_header([FakeFunction("crt_stdio_c_fread_FUN_005fd990"), FakeFunction("crt_io"),
                                   FakeFunction("crt_odd_c_x_FUN_1"), FakeFunction("main")])
    includes = [line for line in text.splitlines() if line.startswith("#include <")]
    assert includes == ["#include <cctype>", "#include <cerrno>", "#include <cmath>", "#include <cstdarg>",
                        "#include <cstdio>", "#include <cstdlib>", "#include <cstring>", "#include <ctime>"]
    assert "inline void _qsort(void* base, size_t num, size_t size, CompFunc compar) {" in text
