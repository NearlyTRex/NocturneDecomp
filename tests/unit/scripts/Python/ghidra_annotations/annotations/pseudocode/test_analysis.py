# Imports
import json
import os

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import analysis as an
from pseudocode_data import SAFE, fn, report, suspect


def write_function(folder, name, address, sources = (".cpp",), text = None):
    os.makedirs(folder, exist_ok = True)
    with open(os.path.join(folder, name + ".json"), "w", encoding = "utf-8") as f:
        f.write(text if text is not None else json.dumps({"function": {"name": name, "address": address}}))
    for ext in sources:
        with open(os.path.join(folder, name + ext), "w", encoding = "utf-8"):
            pass


def test_functions_load_with_their_unit_and_the_source_the_build_uses(tmp_path):
    pseudo = tmp_path / "pseudocode"
    unit = str(pseudo / "src" / "core" / "a.cpp")
    write_function(unit, "keep", "3", (".keep.cpp", ".cpp"))
    write_function(unit, "keepc", "2", (".keep.c", ".c"))
    write_function(unit, "plain", "1")
    write_function(unit, "cfile", "5", (".c",))
    write_function(unit, "none", "4", ())
    with open(os.path.join(unit, "notes.txt"), "w", encoding = "utf-8"):
        pass
    # Handed the pseudocode dir, the unit still drops its src/ prefix
    functions = an.load_function_data(str(pseudo))
    assert [f["function"]["name"] for f in functions] == ["plain", "keepc", "keep", "none", "cfile"]
    assert set(f["_virtual_file"] for f in functions) == {os.path.join("core", "a.cpp")}
    paths = {f["function"]["name"]: os.path.basename(f["_cpp_path"]) for f in functions}
    assert paths == {"keep": "keep.keep.cpp", "keepc": "keepc.keep.c", "plain": "plain.cpp", "cfile": "cfile.c",
                     "none": "none.cpp"}
    assert functions[0]["_asm_path"] == os.path.join(unit, "plain.asm")
    write_function(unit, "broken", "9", text = "{")
    with pytest.raises(json.JSONDecodeError):
        an.load_function_data(str(pseudo))


def test_only_the_extension_becomes_asm(tmp_path):
    # The whole path went through replace('.json', '.asm')
    unit = str(tmp_path / "src" / "notes.json.d")
    write_function(unit, "f", "1")
    assert an.load_function_data(str(tmp_path / "src"))[0]["_asm_path"] == os.path.join(unit, "f.asm")


def test_units_total_their_clean_and_suspect_functions():
    files = an.analyze_by_virtual_file([
        fn("a", lines = 5), fn("b", suspects = [SAFE], lines = 7),
        fn("c", suspects = [suspect(), suspect("stack_param")], lines = 1), {"function": {"name": "bare"}}])
    unit = files["core/a.cpp"]
    assert (unit["total_count"], unit["clean_count"], unit["suspect_count"], unit["total_lines"]) == (3, 2, 2, 13)
    assert dict(unit["suspect_types"]) == {"register_param": 1, "stack_param": 1}
    assert unit["remaining"] == 1 and round(unit["clean_percent"], 1) == 66.7
    assert files["unknown"]["clean_percent"] == 100.0


def test_the_csvs_hold_one_row_per_unit_and_function(tmp_path):
    functions = [fn("a", suspects = [suspect()]), fn("b", vfile = "core/b.cpp")]
    an.generate_csv_data(functions, an.analyze_by_virtual_file(functions), str(tmp_path))
    assert report(tmp_path, "virtual_files.csv").splitlines() == [
        "virtual_file,total_functions,clean_functions,remaining,clean_percent,total_lines,total_suspects",
        "core/a.cpp,1,0,1,0.0,10,1", "core/b.cpp,1,1,0,100.0,10,0"]
    with open(tmp_path / "functions.csv", newline = "", encoding = "utf-8") as f:
        assert f.read().split("\r\n")[1] == "a,00401000,core/a.cpp,10,1,register_param,1"


def test_the_summary_skips_a_program_with_only_crt(tmp_path, logs):
    an.generate_summary_report([fn("crt", vfile = "crt/x.c")], {}, str(tmp_path))
    assert logs == ["No function data found for report"] and not os.listdir(tmp_path)


def summary_functions(root):
    functions = [fn(f"clean{i:02d}", lines = i, score = i, _cpp_path = os.path.join(root, "src", f"c{i:02d}.cpp"))
                 for i in range(52)]
    functions += [fn(f"sus{i:02d}", suspects = [suspect()], score = 100 + i, address = f"0050{i:04d}",
                     _cpp_path = "/elsewhere/s.cpp", compilation_status = {"success": i % 2 == 0}) for i in range(12)]
    functions[-1]["suspects"].append(suspect("stack_param"))
    functions[-1]["complexity"]["suspect_types"].append("stack_param")
    return functions


def test_the_summary_reports_totals_and_relative_file_lists(tmp_path):
    repo = tmp_path / "repo"
    (repo / ".git").mkdir(parents = True)
    out = repo / "annotations" / "reports"
    out.mkdir(parents = True)
    functions = summary_functions(str(repo))
    an.generate_summary_report(functions + [fn("crt", vfile = "crt/x.c")], an.analyze_by_virtual_file(functions), str(out))
    text = report(out, "analysis_report.txt")
    assert "Total functions: 64" in text and "Clean functions: 52 (81.2%)" in text
    assert "Functions compiled: 12" in text and "Successful: 6 (50.0%)" in text
    assert "  Min: 0, Max: 51, Average: 22.6" in text and "  ... and 2 more" in text
    assert text.index("score: 111") < text.index("score: 110") and "  register_param (12 functions):" in text
    assert "    ... and 2 more" in text and "  stack_param (1 functions):\n    00500011: sus11" in text
    listed = report(out, "zero_suspect_functions.txt").splitlines()
    assert listed[0] == os.path.join("src", "c00.cpp") and len(listed) == 52
    assert report(out, "functions_by_complexity.txt").splitlines()[-1] == "/elsewhere/s.cpp"


def test_the_summary_without_a_repo_keeps_paths_under_the_reports(tmp_path):
    functions = [fn("a", _cpp_path = str(tmp_path / "x.cpp")), fn("b")]
    an.generate_summary_report(functions, an.analyze_by_virtual_file(functions), str(tmp_path))
    text = report(tmp_path, "analysis_report.txt")
    assert "COMPILATION STATUS" not in text and report(tmp_path, "zero_suspect_functions.txt") == "x.cpp\n\n"


def test_the_summary_from_a_relative_reports_dir_stops_at_the_top(tmp_path, monkeypatch):
    monkeypatch.chdir(tmp_path)
    os.makedirs("reports")
    an.generate_summary_report([fn("a", _cpp_path = "reports/a.cpp")], {}, "reports")
    assert report(tmp_path / "reports", "zero_suspect_functions.txt") == "a.cpp\n"


def test_pass_by_value_sites_come_from_each_listing(tmp_path, monkeypatch):
    good, other = tmp_path / "good.asm", tmp_path / "other.asm"
    good.write_text("x")
    other.write_text("x")
    seen = []
    monkeypatch.setattr(an, "analyze_single_file", lambda path: ([os.path.basename(path)], 3, 1))
    monkeypatch.setattr(an, "format_report", lambda sites, movsd, count: seen.append((sites, movsd, count)) or "R")
    functions = [fn("a", _asm_path = str(good)), fn("b", _asm_path = str(other)), fn("c", _asm_path = str(tmp_path / "no.asm")),
                 fn("d")]
    assert an.generate_pass_by_value_report(functions, str(tmp_path)) == "R"
    assert seen == [(["good.asm", "other.asm"], 6, 2)] and report(tmp_path, "pass_by_value_report.txt") == "R"
