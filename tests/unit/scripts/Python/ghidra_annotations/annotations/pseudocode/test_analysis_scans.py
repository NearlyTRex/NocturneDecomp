# Imports
import json
import os

# Local imports
from ghidra_annotations.annotations.pseudocode import analysis as an
from pseudocode_data import asm, write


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
