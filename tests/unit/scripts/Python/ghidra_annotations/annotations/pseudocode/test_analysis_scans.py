# Imports
import json
import os

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import analysis as an
from pseudocode_data import asm, report, write


# --- wrong global resolution -----------------------------------------------------------------

def function_files(src, name, globals_list, code, ext = ".cpp", json_text = None):
    unit = os.path.join(src, "core", "a.cpp")
    write(os.path.join(unit, name + ".json"),
          json_text if json_text is not None else json.dumps({"function": {"name": "core_a.cpp_" + name},
                                                              "globals": [{"name": g} for g in globals_list]}))
    if code is not None:
        write(os.path.join(unit, name + ext), code)


def test_globals_from_the_json_drop_fields_and_indexes(tmp_path):
    write(tmp_path / "f.json", json.dumps({"globals": [{"name": "g_A.x"}, {"name": "g_B[3]"}, {"name": ""}, {}]}))
    write(tmp_path / "bad.json", "{")
    assert an._extract_json_globals(str(tmp_path / "f.json")) == {"g_A", "g_B"}
    with pytest.raises(json.JSONDecodeError):
        an._extract_json_globals(str(tmp_path / "bad.json"))
    assert an._extract_json_globals(str(tmp_path / "none.json")) == set()


def test_globals_in_the_code_skip_comments_and_keep_their_lines(tmp_path):
    write(tmp_path / "f.cpp", "// g_Header\n#include g_Inc\nx = g_A.y + DAT_00401000;\ny = g_A;\n")
    assert an._extract_cpp_globals(str(tmp_path / "f.cpp")) == {"g_A": [3, 4], "DAT_00401000": [3]}
    assert an._extract_cpp_globals(str(tmp_path / "none.cpp")) == {}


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
    an.generate_wrong_global_report(src, str(tmp_path))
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
    an.generate_wrong_global_report(src, str(tmp_path))
    assert "  No suspicious global resolutions detected." in report(tmp_path, "wrong_global_resolution.txt")


@pytest.mark.parametrize("ext, shown, hidden", [
    (".keep.cpp", ".keep files with issues: 1", "Raw .cpp files"),
    (".cpp", "Raw .cpp files with issues: 1", ".keep files with issues"),
])
def test_a_lone_issue_lists_only_its_own_kind(tmp_path, ext, shown, hidden):
    src = str(tmp_path / "src")
    function_files(src, "f", [], "d = g_Shifted;\n", ext)
    an.generate_wrong_global_report(src, str(tmp_path))
    text = report(tmp_path, "wrong_global_resolution.txt")
    assert shown in text and hidden not in text


# --- code caves -----------------------------------------------------------------------------------

@pytest.mark.parametrize("files, message", [
    (None, "Skipping code cave report: annotations dir not found"),
    ({}, "Skipping code cave report: %s not found"),
    ({"code_caves.json": "{}"}, "No code caves found in code_caves.json"),
])
def test_a_missing_or_empty_cave_file_writes_no_report(tmp_path, logs, files, message):
    for name, text in (files or {}).items():
        write(tmp_path / name, text)
    an.generate_code_cave_report(str(tmp_path) if files is not None else None, str(tmp_path))
    expected = message % (tmp_path / "code_caves.json") if "%s" in message else message
    assert logs[0].startswith(expected) and not (tmp_path / "code_cave_analysis.txt").exists()


def test_the_cave_report_lists_each_cave_and_its_allocations(tmp_path, logs):
    caves = {"caves": [
        {"name": "full", "start": "00402000", "total_size": 16, "free_offset": 16, "removed_functions": ["deadA"],
         "allocations": [{"name": "movsd_401000", "offset": 0, "size": 16, "used_by": ["f", "g"], "description": "copy"}]},
        {"name": "part", "start": "00401000", "total_size": 32, "free_offset": 8,
         "allocations": [{"name": "thunk", "offset": 0, "size": 8}]},
        {"name": "free", "start": "00403000", "total_size": 64},
    ]}
    write(tmp_path / "code_caves.json", json.dumps(caves))
    an.generate_code_cave_report(str(tmp_path), str(tmp_path))
    text = report(tmp_path, "code_cave_analysis.txt")
    assert "Total caves:        3" in text and "Total bytes:        112" in text and "Total free:         88" in text
    assert text.index("part") < text.index("full") < text.index("  free")
    assert "[FULL]" in text and "[8/32 used]" in text and "[FREE]" in text and "    removed: deadA" in text
    assert "      +0x0000   16 bytes  movsd_401000               f, g\n               copy" in text
    assert "    Free space: 24 bytes (offset 0x0008 - 0x0020)" in text and "(entirely free" in text
    assert logs[-1].endswith(" (3 caves)")


def test_an_unreadable_cave_file_is_an_error(tmp_path):
    write(tmp_path / "code_caves.json", "{")
    with pytest.raises(json.JSONDecodeError):
        an.generate_code_cave_report(str(tmp_path), str(tmp_path))


# --- the whole run -------------------------------------------------------------------------------

def program_tree(tmp_path, data_types = True):
    exe = tmp_path / "annotations" / "x.exe"
    unit = exe / "pseudocode" / "src" / "core" / "a.cpp"
    write(unit / "f.json", json.dumps({"function": {"name": "core_a.cpp_f_FUN_00401000", "address": "00401000"},
                                       "suspects": [], "complexity": {"suspect_count": 0}}))
    write(unit / "f.cpp", "int f(void) { return 0; }\n")
    write(unit / "f.asm", asm((0x401000, "RET"), (0x401001, "NOP")))
    if data_types:
        write(exe / "data_types" / "data_types.json", "{}")
    reports = tmp_path / "reports"
    reports.mkdir()
    return str(exe / "pseudocode" / "src"), str(reports)


def test_the_run_writes_every_report(tmp_path, logs, monkeypatch):
    structs = []
    monkeypatch.setattr(an, "generate_struct_report", lambda types, src, out: structs.append(types))
    src, reports = program_tree(tmp_path)
    an.generate_analysis_report(src, reports)
    assert structs == [str(tmp_path / "annotations" / "x.exe" / "data_types" / "data_types.json")]
    assert {"analysis_report.txt", "annotation_quality.txt", "movsd_analysis.txt", "overall_progress.svg",
            "static_analysis_summary.txt", "functions.csv"} <= set(os.listdir(reports))
    assert f"Skipping code cave report: {tmp_path / 'annotations' / 'x.exe' / 'code_caves.json'} not found" in logs
    assert "  Clean functions: 1 (100.0%)" in logs and "  Files at 100%: 1" in logs


def test_a_program_without_data_types_skips_the_struct_report(tmp_path, logs):
    src, reports = program_tree(tmp_path, data_types = False)
    an.generate_analysis_report(src, reports)
    assert any(m.startswith("Skipping struct report: ") and m.endswith("not found") for m in logs)


def test_a_tree_outside_a_pseudocode_dir_still_reports(tmp_path, logs):
    # An absolute path with no pseudocode dir above it used to loop forever at '/'
    src = tmp_path / "loose" / "src"
    write(src / "core" / "a.cpp" / "f.json", json.dumps({"function": {"name": "f"}, "suspects": [{"type": "x"}],
                                                          "complexity": {"suspect_count": 1}}))
    reports = tmp_path / "reports"
    reports.mkdir()
    an.generate_analysis_report(str(src), str(reports))
    assert "Skipping struct report: could not locate pseudocode base dir" in logs
    assert "Skipping code cave report: annotations dir not found" in logs and "  Clean functions: 0 (0.0%)" in logs


def test_no_function_data_writes_no_reports(tmp_path, logs):
    an.generate_analysis_report(str(tmp_path), str(tmp_path))
    assert logs[-1] == "No function data found for report generation" and not os.listdir(tmp_path)


def test_a_program_of_only_crt_has_no_clean_rate(tmp_path, logs):
    src = tmp_path / "pseudocode" / "src"
    write(src / "crt" / "x.c" / "f.json", json.dumps({"function": {"name": "f"}}))
    reports = tmp_path / "reports"
    reports.mkdir()
    an.generate_analysis_report(str(src), str(reports))
    assert "  Total functions: 0" in logs and "  Clean functions: 0 (0.0%)" in logs
