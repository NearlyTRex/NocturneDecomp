# Imports
import json
import runpy
import sys

# Third-party imports
import pytest

# Local imports
from analysis_tools import pseudocode
from ghidra_annotations.annotations.pseudocode import static_analysis as sa


# --- all functions ------------------------------------------------------------------------------

def function(folder, name, sources = (".cpp",), json_text = None, static = None):
    """A function's .json, naming it, and its source variants."""
    folder.mkdir(parents = True, exist_ok = True)
    data = {"function": {"name": name}}
    if static is not None:
        data["static_analysis"] = static
    (folder / f"{name}.json").write_text(json_text if json_text is not None else json.dumps(data))
    for ext in sources:
        (folder / f"{name}{ext}").write_text("int x;\n")
    return folder / f"{name}.json"


def tree(tmp_path):
    src = tmp_path / "pseudocode" / "src"
    pseudocode(tmp_path / "pseudocode")
    jsons = {
        "kept": function(src / "core", "kept", (".keep.cpp", ".cpp")),
        "raw": function(src / "core", "raw"),
        "crt": function(src / "crt", "crt", (".keep.cpp",)),
        "entry": function(src / "entry" / "sub", "entry", (".keep.cpp",)),
        "nameless": function(src / "core", "", (".keep.cpp",)),
        "sourceless": function(src / "core", "sourceless", ()),
    }
    (src / "core" / "notes.txt").write_text("")
    return src, jsons


def load(path):
    return json.loads(path.read_text())


def test_no_available_tool_analyzes_nothing(tmp_path, tools):
    tools(available = ())
    assert sa.analyze_all_functions(str(tmp_path)) == {}


def test_a_tree_without_function_files_analyzes_nothing(tmp_path, tools):
    tools()
    assert sa.analyze_all_functions(str(tmp_path), tools = ["cppcheck"]) == {}


def test_every_function_but_the_skipped_dirs_is_analyzed_and_its_json_updated(tmp_path, tools):
    tools(available = ("clang++", "clang-tidy"),
          clang_tidy = (0, "{cpp}:1:1: warning: int division [bugprone-integer-division]\n"))
    src, jsons = tree(tmp_path)
    results = sa.analyze_all_functions(str(src.parent), keep_only = False, num_threads = 2)
    assert sorted(results) == ["kept", "raw"]
    assert results["kept"]["variant"] == "keep" and results["raw"]["variant"] == "raw"
    assert load(jsons["kept"])["static_analysis"] == {
        "analyzed_file": "kept.keep.cpp", "file_variant": "keep",
        "clang_tidy_quick": results["kept"]["tool_results"]["clang_tidy"]}
    assert "static_analysis" not in load(jsons["crt"])
    # Only the keep, by default
    assert sorted(sa.analyze_all_functions(str(src.parent))) == ["kept"]


def test_progress_is_logged_every_hundred_functions(tmp_path, tools, monkeypatch):
    tools(available = ("cppcheck",))
    for i in range(100):
        function(tmp_path / "src", f"f{i}", (".keep.cpp",))
    logged = []
    monkeypatch.setattr(sa, "log_info", logged.append)
    assert len(sa.analyze_all_functions(str(tmp_path), tools = ["cppcheck"])) == 100
    assert "  Analyzed 100/100 functions..." in logged


@pytest.mark.parametrize("step", ["analyze_single_function", "update_function_json_with_analysis"])
def test_a_step_that_crashes_is_an_error(tmp_path, tools, monkeypatch, step):
    tools(available = ("cppcheck",))
    src, _ = tree(tmp_path)

    def fail(*args, **kwargs):
        raise RuntimeError("worker died")
    monkeypatch.setattr(sa, step, fail)
    with pytest.raises(RuntimeError, match = "worker died"):
        sa.analyze_all_functions(str(src.parent), tools = ["cppcheck"])


def test_a_function_whose_json_is_broken_is_an_error(tmp_path, tools):
    tools(available = ("cppcheck",))
    src, _ = tree(tmp_path)
    function(src / "core", "broken", (".keep.cpp",), json_text = "{")
    with pytest.raises(json.JSONDecodeError):
        sa.analyze_all_functions(str(src.parent), tools = ["cppcheck"])


@pytest.mark.parametrize("tool_list, per_file", [(["cppcheck"], False), (["cppcheck", "clang_tidy"], True)])
def test_deep_cppcheck_runs_once_over_every_file(tmp_path, tools, monkeypatch, tool_list, per_file):
    tools()
    src, jsons = tree(tmp_path)
    found = {"diagnostics": [{"line": 1}], "diagnostic_count": 1, "error": None}
    batches = []

    def batch(paths, include, num_threads, repo_dir):
        batches.append(paths)
        return {paths[0]: found}
    monkeypatch.setattr(sa, "run_cppcheck_batch", batch)
    ran = []
    monkeypatch.setattr(sa, "analyze_single_function",
                        lambda cpp, inc, tools, repo, deep: ran.append(tools) or {})
    results = sa.analyze_all_functions(str(src.parent), tools = tool_list, deep = True, keep_only = False)
    assert len(batches) == 1 and len(batches[0]) == 2
    assert bool(ran) is per_file and all(t == ["clang_tidy"] for t in ran)
    first = next(n for n, r in results.items() if r["cpp_path"] == batches[0][0])
    assert results[first]["tool_results"]["cppcheck"] is found
    assert load(jsons[first])["static_analysis"]["cppcheck_deep"] == found


# --- the JSON update ---------------------------------------------------------------------

def test_a_mode_replaces_only_its_own_findings(tmp_path):
    path = function(tmp_path, "f", static = {"analyzed_file": "f.cpp", "file_variant": "raw",
                                              "cppcheck_quick": {"old": 1}, "cppcheck_deep": {"deep": 1}})
    assert sa.update_function_json_with_analysis(str(path), {"analyzed_file": "f.keep.cpp", "file_variant": "keep",
                                                             "clang_tidy_quick": {"new": 1}}, "quick")
    assert load(path)["static_analysis"] == {"analyzed_file": "f.keep.cpp", "file_variant": "keep",
                                             "cppcheck_deep": {"deep": 1}, "clang_tidy_quick": {"new": 1}}


def test_a_tool_that_did_not_finish_keeps_its_last_findings(tmp_path):
    path = function(tmp_path, "f", static = {"cppcheck_deep": {"old": 1}, "clang_tidy_deep": {"old": 2}})
    assert sa.update_function_json_with_analysis(str(path), {"unfinished": ["cppcheck_deep"]}, "deep")
    assert load(path)["static_analysis"] == {"analyzed_file": "", "file_variant": "", "cppcheck_deep": {"old": 1}}


@pytest.mark.parametrize("error, kept", [
    ("Cppcheck batch did not finish", True), ("Analysis timed out after 30s", True),
    ("Exception: worker died", True), ("Does not compile: x.cpp:1: error", False), (None, False)])
def test_only_a_run_that_did_not_finish_leaves_old_findings(error, kept):
    assert sa._did_not_finish({"error": error}) is kept


def test_a_timed_out_deep_batch_leaves_every_function_its_findings(tmp_path, tools, monkeypatch):
    tools()
    src, jsons = tree(tmp_path)
    for path in jsons.values():
        data = load(path)
        data["static_analysis"] = {"cppcheck_deep": {"old": 1}}
        path.write_text(json.dumps(data))
    monkeypatch.setattr(sa, "run_cppcheck_batch", lambda paths, include, num_threads, repo_dir: None)
    results = sa.analyze_all_functions(str(src.parent), tools = ["cppcheck"], deep = True)
    assert results["kept"]["tool_results"]["cppcheck"]["error"] == "Cppcheck batch did not finish"
    assert load(jsons["kept"])["static_analysis"]["cppcheck_deep"] == {"old": 1}


def test_a_tool_that_did_not_run_keeps_its_last_findings(tmp_path, tools):
    tools(available = ("cppcheck", "clang-tidy"))
    src, jsons = tree(tmp_path)
    old = {f"{tool}_quick": {"old": 1} for tool in ("clang_analyzer", "cppcheck", "clang_tidy")}
    path = jsons["kept"]
    path.write_text(json.dumps({"function": {"name": "kept"}, "static_analysis": old}))
    # clang-tidy was not asked for and clang++ is not installed
    sa.analyze_all_functions(str(src.parent), tools = ["cppcheck", "clang_analyzer"])
    assert load(path)["static_analysis"] == {
        "analyzed_file": "kept.keep.cpp", "file_variant": "keep",
        "clang_analyzer_quick": {"old": 1}, "clang_tidy_quick": {"old": 1}}


def test_functions_of_the_same_name_are_each_updated(tmp_path, tools):
    tools(available = ("cppcheck",), cppcheck = (0, "{cpp}:4:2: warning: Null pointer [nullPointer]\n"))
    (tmp_path / "include").mkdir()
    paths = [function(tmp_path / "src" / unit, "twin", (".keep.cpp",)) for unit in ("a", "b")]
    sa.analyze_all_functions(str(tmp_path), tools = ["cppcheck"])
    assert all(load(path)["static_analysis"]["cppcheck_quick"]["diagnostic_count"] == 1 for path in paths)


@pytest.mark.parametrize("static", [{"analyzed_file": "f.cpp", "cppcheck_quick": {"old": 1}}, None])
def test_a_function_left_with_no_findings_has_no_static_analysis(tmp_path, static):
    path = function(tmp_path, "f", static = static)
    assert sa.update_function_json_with_analysis(str(path), {}, "quick")
    assert "static_analysis" not in load(path)


def test_an_unreadable_json_is_not_overwritten(tmp_path):
    path = function(tmp_path, "f", json_text = "not json")
    with pytest.raises(json.JSONDecodeError):
        sa.update_function_json_with_analysis(str(path), {}, "quick")
    assert path.read_text() == "not json"


# --- the exporter entry point and the CLI -------------------------------------------------------------

@pytest.mark.parametrize("make", ["", "src"])
def test_a_pseudocode_dir_without_src_and_include_is_skipped(tmp_path, make):
    if make:
        (tmp_path / make).mkdir()
    assert sa.run_static_analysis_after_export(str(tmp_path)) is None


def test_the_export_summary_counts_files_and_findings(tmp_path, tools):
    tools(available = ("clang-tidy",), clang_tidy = (0, "{cpp}:1:1: warning: a [bugprone-integer-division]\n"
                                                         "{cpp}:2:1: warning: b [bugprone-integer-division]\n"))
    tree(tmp_path)
    summary = sa.run_static_analysis_after_export(str(tmp_path / "pseudocode"), keep_only = True)
    assert summary == {"total_files": 1, "files_with_findings": 1, "total_diagnostics": 2}
    tools(available = ("clang-tidy",))
    summary = sa.run_static_analysis_after_export(str(tmp_path / "pseudocode"))
    assert summary == {"total_files": 2, "files_with_findings": 0, "total_diagnostics": 0}


def test_an_export_with_nothing_to_analyze_has_no_summary(tmp_path, tools):
    tools()
    pseudocode(tmp_path)
    (tmp_path / "src").mkdir()
    assert sa.run_static_analysis_after_export(str(tmp_path)) is None


@pytest.mark.parametrize("extra, printed", [(["--tools", "clang-tidy", "cppcheck"], True), ([], False)])
def test_the_cli_prints_the_summary(tmp_path, tools, monkeypatch, capsys, extra, printed):
    tools(available = ("clang-tidy",) if printed else (),
          clang_tidy = (0, "{cpp}:1:1: warning: a [bugprone-integer-division]\n"))
    tree(tmp_path)
    monkeypatch.setattr(sys, "argv", ["static_analysis.py", str(tmp_path / "pseudocode"), "--threads", "2", *extra])
    monkeypatch.delitem(sys.modules, sa.__name__)
    runpy.run_module(sa.__name__, run_name = "__main__")
    out = capsys.readouterr().out
    assert ("Files analyzed: 1" in out) is printed
