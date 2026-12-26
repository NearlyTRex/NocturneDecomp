# Imports
from types import SimpleNamespace

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import data_files as df


@pytest.fixture(name = "logs")
def fixture_logs(monkeypatch):
    lines = []
    monkeypatch.setattr(df, "log_info", lines.append)
    return lines


class Func:
    def __init__(self, name, addr, convention, prototype = None):
        self.name, self.addr, self.convention, self.prototype = name, addr, convention, prototype

    def getName(self):
        return self.name

    def getEntryPoint(self):
        return self.addr

    def getCallingConventionName(self):
        return self.convention

    def getPrototypeString(self, formal, include_convention):
        assert (formal, include_convention) == (True, False)
        return self.prototype


def test_prototypes_take_the_decompiled_signature_and_name_the_convention(logs):
    results = [SimpleNamespace(func_addr = "00401000", func_signature = "int core_a.cpp_f_FUN_00401000(int x)"),
               SimpleNamespace(func_addr = "00402000", func_signature = "")]
    funcs = [Func("core_a.cpp_f_FUN_00401000", "00401000", "cdecl"),
             Func("g", "00402000", "__stdcall", "void g()"),
             Func("h", "00403000", "unknown", "void __unknown h();"),
             Func("k", "00404000", None, None)]
    assert df.build_prototypes_from_decompile_results(results, funcs) == [
        {"name": "core_a.cpp_f_FUN_00401000", "c_name": "core_a_cpp_f_FUN_00401000", "address": "00401000",
         "signature": "int __cdecl core_a_cpp_f_FUN_00401000(int x)", "convention": "__cdecl"},
        {"name": "g", "c_name": "g", "address": "00402000", "signature": "void __stdcall g(void)", "convention": "__stdcall"},
        {"name": "h", "c_name": "h", "address": "00403000", "signature": "void h(void);", "convention": None},
        {"name": "k", "c_name": "k", "address": "00404000", "signature": "void k(void)", "convention": None}]
    assert logs == ["Built 4 function prototypes from decompile results"]


# --- files by address range ---------------------------------------------------------------

def item(name, address, initializer = "0x1", type_name = "int"):
    return {"name": name, "type": type_name, "address": address, "initializer": initializer, "is_initialized": True,
            "comment": None}


def test_the_constants_headers_include_the_ranges_they_name(tmp_path, logs):
    constants = [item("DAT_a", "00630000", "(void*)core_x_cpp_f_FUN_00401000", "void*"),
                 item("DAT_b", "00640000", "(void*)DAT_a", "void*")]
    functions = [{"c_name": "core_x_cpp_f_FUN_00401000", "address": "00401000"}]
    df.write_constant_files(constants, functions, str(tmp_path), {})
    master = (tmp_path / "constants.h").read_text().splitlines()
    assert [line for line in master if line.startswith("#include")] == [
        '#include "constants/constants_630000.h"', '#include "constants/constants_640000.h"']
    assert '#include "prototypes/prototypes_400000.h"' in (tmp_path / "constants" / "constants_630000.h").read_text()
    assert '#include "constants/constants_630000.h"' in (tmp_path / "constants" / "constants_640000.h").read_text()
    assert "  Constants range 0x630000 references 1 functions from 1 prototype ranges" in logs


def test_the_globals_are_declared_in_headers_and_defined_in_sources(tmp_path):
    df.write_global_files([item("g_a", "00630000"), item("g_b", "00640000")], str(tmp_path / "include"),
                          str(tmp_path / "src"), {})
    assert "extern int g_a;" in (tmp_path / "include" / "globals" / "globals_630000.h").read_text()
    assert "int g_b = 0x1;" in (tmp_path / "src" / "globals" / "globals_640000.cpp").read_text()


def test_a_program_without_data_gets_no_data_files(tmp_path):
    df.write_constant_files([], [], str(tmp_path), {})
    df.write_global_files([], str(tmp_path), str(tmp_path), {})
    assert not list(tmp_path.iterdir())
