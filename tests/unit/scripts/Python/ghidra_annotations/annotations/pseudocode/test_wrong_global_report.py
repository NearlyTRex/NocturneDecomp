# Imports
import json
import os

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import wrong_global_report as wg
from pseudocode_data import report, write


def function_files(src, name, globals_list, code, ext = ".cpp", json_text = None):
    unit = os.path.join(src, "core", "a.cpp")
    write(os.path.join(unit, name + ".json"),
          json_text if json_text is not None else json.dumps({"function": {"name": "core_a.cpp_" + name},
                                                              "globals": [{"name": g} for g in globals_list]}))
    if code is not None:
        write(os.path.join(unit, name + ext), code)


def test_globals_from_the_json_drop_fields_indexes_and_offsets():
    names = ["g_A.x", "g_B[3]", "g_C+4", "g_D[0].y+0x8", ""]
    assert wg._json_globals({"globals": [{"name": name} for name in names] + [{}]}) == {"g_A", "g_B", "g_C", "g_D"}


def test_an_unreadable_function_record_is_an_error(tmp_path):
    function_files(str(tmp_path), "f", [], "x = g_A;\n", json_text = "{")
    with pytest.raises(json.JSONDecodeError):
        wg.generate_wrong_global_report(str(tmp_path), str(tmp_path))


def test_globals_in_the_code_skip_comments_and_keep_their_lines(tmp_path):
    write(tmp_path / "f.cpp", "// g_Header\n#include g_Inc\nx = g_A.y + DAT_00401000;\ny = g_A;\n")
    assert wg._cpp_globals(str(tmp_path / "f.cpp")) == {"g_A": [3, 4], "DAT_00401000": [3]}


def test_globals_the_code_uses_but_the_references_lack_are_suspicious(tmp_path):
    src = str(tmp_path / "src")
    many = "".join(f"x = DAT_{i:08x};\n" for i in range(22))
    function_files(src, "raw", ["g_Known"], "a = g_Known;\nb = g_Shifted;\n" * 6 + "c = FLOAT_00405000;\n")
    function_files(src, "kept", [], many + "d = g_Shifted;\n", ".keep.cpp")
    function_files(src, "keptc", [], "e = g_C;\n", ".keep.c")
    function_files(src, "plainc", ["g_C"], "e = g_C;\n", ".c")
    function_files(src, "noglobals", [], "return 0;\n")
    function_files(src, "nocode", [], None)
    function_files(src, "f.mmx", [], "f = g_M;\n", ".cpp")
    function_files(src, "nameless", [], "g = g_B;\n", json_text = "{}")
    wg.generate_wrong_global_report(src, str(tmp_path))
    text = report(tmp_path, "wrong_global_resolution.txt")
    assert "  Functions checked: 6" in text and "  Functions with suspicious globals: 4" in text
    assert "  Total suspicious global references: 26" in text and "    g_Shifted" in text
    assert "  .keep files with issues: 2 (these need manual review)" in text and "  Raw .cpp files with issues: 2" in text
    assert text.index("core_a.cpp_kept  [.keep]") < text.index("core_a.cpp_keptc  [.keep]") < text.index("[.cpp]")
    assert "    Used at lines: 2, 4, 6, 8, 10, ...\n" in text and "nameless  [.cpp]" in text and "g_M" not in text
    assert "FLOAT_" not in text and "    Used at lines: 1\n" in text


def test_no_suspicious_globals_is_said(tmp_path):
    src = str(tmp_path / "src")
    function_files(src, "raw", ["g_Known"], "a = g_Known;\n")
    wg.generate_wrong_global_report(src, str(tmp_path))
    assert "  No suspicious global resolutions detected." in report(tmp_path, "wrong_global_resolution.txt")


@pytest.mark.parametrize("ext, shown, hidden", [
    (".keep.cpp", ".keep files with issues: 1", "Raw .cpp files"),
    (".cpp", "Raw .cpp files with issues: 1", ".keep files with issues"),
])
def test_a_lone_issue_lists_only_its_own_kind(tmp_path, ext, shown, hidden):
    src = str(tmp_path / "src")
    function_files(src, "f", [], "d = g_Shifted;\n", ext)
    wg.generate_wrong_global_report(src, str(tmp_path))
    text = report(tmp_path, "wrong_global_resolution.txt")
    assert shown in text and hidden not in text
