# Imports
import os
import subprocess
import sys
import tempfile

# Third-party imports
import pytest

# Local imports
from analysis_tools import pseudocode
from ghidra_annotations.annotations.pseudocode import static_analysis_tools as st


# --- run_process_group -------------------------------------------------------

def test_a_process_group_returns_what_the_tool_wrote():
    proc = st.run_process_group([sys.executable, "-c", "import sys; print('out'); print('err', file=sys.stderr); sys.exit(3)"], 30)
    assert (proc.returncode, proc.stdout, proc.stderr) == (3, "out\n", "err\n")


@pytest.mark.parametrize("killpg_fails", [False, True])
def test_a_timed_out_process_group_is_killed(killpg_fails, monkeypatch):
    if killpg_fails:
        real = os.killpg

        def killpg(pid, sig):
            real(pid, sig)
            raise OSError("already gone")
        monkeypatch.setattr(os, "killpg", killpg)
    with pytest.raises(subprocess.TimeoutExpired):
        st.run_process_group([sys.executable, "-c", "import time; time.sleep(30)"], 0.5)


# --- tool availability and file selection ---------------------------------------

def test_a_tool_is_available_when_its_version_runs(tools):
    tools(available = ("cppcheck",))
    assert st.check_tool_available(st.TOOL_CPPCHECK)
    assert not st.check_tool_available(st.TOOL_CLANG_TIDY)
    assert not st.check_tool_available("lint")


def test_a_tool_that_hangs_is_not_available(monkeypatch):
    def hang(cmd, **kwargs):
        raise subprocess.TimeoutExpired(cmd, 5)
    monkeypatch.setattr(st.subprocess, "run", hang)
    assert not st.check_tool_available(st.TOOL_CLANG_ANALYZER)


@pytest.mark.parametrize("present, expected", [
    (["f.keep.cpp", "f.cpp", "f.mmx.cpp"], ("f.keep.cpp", "keep")),
    (["f.keep.c", "f.cpp"], ("f.keep.c", "keep")),
    (["f.cpp", "f.c"], ("f.cpp", "raw")),
    (["f.c"], ("f.c", "raw")),
    (["f.mmx.cpp", "f.byval.cpp"], (None, None)),
])
def test_the_keep_is_analyzed_before_the_raw_file(tmp_path, present, expected):
    for name in present:
        (tmp_path / name).write_text("")
    path, variant = st.get_analyzable_cpp_path(str(tmp_path / "f.json"))
    assert (path and os.path.basename(path), variant) == expected


# --- output parsing ------------------------------------------------------------

def test_analyzer_warnings_carry_their_checker_and_notes():
    stderr = ("a.cpp:1:2: note: before any warning\n"
              "a.cpp:5:3: warning: Dereference of null pointer [core.NullDereference]\n"
              "a.cpp:4: note: Null stored here\n"
              "a.cpp:9:1: error: no checker on this one\n")
    assert st.parse_clang_analyzer_output(stderr) == [
        {"line": 5, "column": 3, "message": "Dereference of null pointer", "checker": "core.NullDereference",
         "path_notes": [{"line": 4, "message": "Null stored here"}]},
        {"line": 9, "column": 1, "message": "no checker on this one", "checker": "", "path_notes": []}]


@pytest.mark.parametrize("parse", [st.parse_clang_analyzer_output, st.parse_cppcheck_output, st.parse_clang_tidy_output])
def test_no_output_is_no_diagnostics(parse):
    assert parse("") == []


def test_cppcheck_lines_follow_the_template():
    stderr = "a.cpp:3:7: warning: Uninitialized variable: x [uninitvar]\nnoise\n"
    assert st.parse_cppcheck_output(stderr) == [
        {"line": 3, "column": 7, "message": "Uninitialized variable: x", "severity": "warning", "check_id": "uninitvar"}]


def test_a_tidy_diagnostic_under_several_checks_is_filed_under_the_first():
    stdout = ("a.cpp:2:4: warning: char sign [bugprone-signed-char-misuse,cert-str34-c]\n"
              "a.cpp:8: error: no column and no check\n")
    assert st.parse_clang_tidy_output(stdout) == [
        {"line": 2, "column": 4, "message": "char sign", "check_name": "bugprone-signed-char-misuse"},
        {"line": 8, "column": 0, "message": "no column and no check", "check_name": ""}]


# --- the per-file runners ------------------------------------------------------------

@pytest.mark.parametrize("shims, expected", [(True, ["-I", "include", "-I", "shims"]), (False, ["-I", "include"])])
def test_clang_sees_the_shims_the_build_compiles_with(tmp_path, shims, expected):
    flags = st._clang_include_flags(pseudocode(tmp_path, shims))
    assert flags == [f if f == "-I" else str(tmp_path / f) for f in expected]


FATAL_PROTOTYPES = (
    "void __cdecl core_main_c_displayErrorAndQuit_FUN_00506f10(char *format,...) __attribute__((format(printf, 1, 2)));\n"
    "void __cdecl crt_exit_c_ExitProcess_FUN_00602700(int exit_code);\n"
    "void __cdecl core_main_c_displayError_FUN_00506e00(char *format);\n"
    "// core_main_c_displayErrorAndQuit_FUN_00506f10(x);\n")


def with_prototypes(tmp_path, text = FATAL_PROTOTYPES):
    include = pseudocode(tmp_path)
    (tmp_path / "include" / "prototypes").mkdir()
    (tmp_path / "include" / "prototypes" / "p_500000.h").write_text(text)
    return include


def test_the_analyzer_is_told_which_functions_never_return(tmp_path, monkeypatch):
    monkeypatch.setattr(st.tempfile, "gettempdir", lambda: str(tmp_path))
    include = with_prototypes(tmp_path)
    flags = st._analyzer_hint_flags(include)
    # The same program shares one header across runs
    assert st._analyzer_hint_flags(include) == flags and flags[0] == "-include"
    with open(flags[1], encoding = "utf-8") as f:
        assert f.read() == (
            '#pragma once\n#include "nocturne.h"\n'
            "void __cdecl core_main_c_displayErrorAndQuit_FUN_00506f10(char *format,...) "
            "__attribute__((format(printf, 1, 2))) __attribute__((analyzer_noreturn));\n"
            "void __cdecl crt_exit_c_ExitProcess_FUN_00602700(int exit_code) __attribute__((analyzer_noreturn));\n")


@pytest.mark.parametrize("text", [None, "void __cdecl f_FUN_00401000(void);\n"])
def test_a_program_without_a_fatal_function_has_no_hints(tmp_path, text):
    include = pseudocode(tmp_path) if text is None else with_prototypes(tmp_path, text)
    assert st._analyzer_hint_flags(include) == []


def test_the_analyzer_reads_the_hints_before_the_file(tmp_path, tools, monkeypatch):
    monkeypatch.setattr(st.tempfile, "gettempdir", lambda: str(tmp_path))
    fake = tools(clang_ = None, **{"clang++": (0, "")})
    st.run_clang_analyzer("f.cpp", with_prototypes(tmp_path))
    cmd = fake.calls[0]
    assert cmd[-3] == "-include" and cmd[-2].startswith(str(tmp_path)) and cmd[-1] == "f.cpp"


@pytest.mark.parametrize("deep, loop, nodes", [(False, "2", "max-nodes=25000"), (True, "4", "max-nodes=150000")])
def test_the_analyzer_runs_its_checkers_at_the_asked_depth(tmp_path, tools, deep, loop, nodes):
    fake = tools(clang_ = None, **{"clang++": (0, "/repo/x/{cpp}:3:1: warning: Value stored is never read [deadcode.DeadStores]\n")})
    include = pseudocode(tmp_path)
    result = st.run_clang_analyzer("f.cpp", include, repo_dir = "/repo", deep = deep)
    cmd = fake.calls[0]
    # -analyzer-disable-all-checks would silence the checkers enabled after it
    assert "--analyzer-no-default-checks" in cmd and "-analyzer-disable-all-checks" not in cmd
    assert "-analyzer-max-nodes" not in cmd and nodes in cmd and cmd[cmd.index("-analyzer-max-loop") + 2] == loop
    assert cmd[-3:] == ["-I", os.path.join(str(tmp_path), "shims"), "f.cpp"]
    assert result == {"error": None, "diagnostic_count": 1, "diagnostics": [
        {"line": 3, "column": 1, "message": "Value stored is never read", "checker": "deadcode.DeadStores", "path_notes": []}]}


@pytest.mark.parametrize("answer, error", [
    # Nothing in a file that fails to compile is analyzed, so it is not a clean run
    ((1, "f.cpp:2:3: error: use of undeclared identifier 'stack0x0'\n"), "Does not compile: use of undeclared identifier 'stack0x0'"),
    ((0, "In file included from f.cpp:1:\ninc/a.h:9:1: fatal error: 'b.h' file not found\n"), "Does not compile: 'b.h' file not found"),
    ((1, "error: unknown argument: '-analyzer-max-nodes'\n"), "Analyzer failed: error: unknown argument: '-analyzer-max-nodes'"),
    ((139, ""), "Analyzer failed: exit 139"),
    (subprocess.TimeoutExpired("clang++", 30), "Analysis timed out after 30s"),
    (FileNotFoundError("clang++"), "Compiler 'clang++' not found"),
    (OSError("odd"), "Analysis error: odd"),
])
def test_an_analyzer_run_that_analyzed_nothing_says_why(tmp_path, tools, answer, error):
    tools(**{"clang++": answer})
    result = st.run_clang_analyzer("f.cpp", pseudocode(tmp_path), timeout = 30)
    assert result == {"diagnostics": [], "diagnostic_count": 0, "error": error}


@pytest.mark.parametrize("deep", [False, True])
def test_cppcheck_reads_the_headers_only_when_deep(tmp_path, tools, deep):
    fake = tools(cppcheck = (0, "/repo/{cpp}:4:2: warning: Null pointer [nullPointer]\n"))
    include = pseudocode(tmp_path)
    result = st.run_cppcheck("f.cpp", include, repo_dir = "/repo", deep = deep)
    cmd = fake.calls[0]
    assert "-DNOCTURNE_X=1" in cmd and (include in cmd) is deep
    assert result["diagnostic_count"] == 1 and result["diagnostics"][0]["check_id"] == "nullPointer"


@pytest.mark.parametrize("tool, runner, missing", [
    ("cppcheck", st.run_cppcheck, "cppcheck not found"),
    ("clang-tidy", st.run_clang_tidy, "clang-tidy not found"),
])
@pytest.mark.parametrize("answer, error", [
    (subprocess.TimeoutExpired("x", 7), "Analysis timed out after 7s"),
    (FileNotFoundError("x"), None),
    (OSError("odd"), "Analysis error: odd"),
])
def test_a_failed_tool_run_says_why(tmp_path, tools, tool, runner, missing, answer, error):
    tools(**{tool: answer})
    result = runner("f.cpp", pseudocode(tmp_path), timeout = 7)
    assert result == {"diagnostics": [], "diagnostic_count": 0, "error": error or missing}


@pytest.mark.parametrize("tool, runner, answer, error", [
    ("cppcheck", st.run_cppcheck, (1, "cppcheck: error: unrecognized command line option\nmore\n"),
     "cppcheck failed: cppcheck: error: unrecognized command line option"),
    ("cppcheck", st.run_cppcheck, (-11, ""), "cppcheck failed: exit -11"),
    ("clang-tidy", st.run_clang_tidy, (1, "Error: no checks enabled.\n"), "clang-tidy failed: Error: no checks enabled."),
    ("clang-tidy", st.run_clang_tidy, (-11, ""), "clang-tidy failed: exit -11"),
])
def test_a_tool_that_exits_with_an_error_has_not_cleared_the_file(tmp_path, tools, tool, runner, answer, error):
    tools(**{tool: answer})
    assert runner("f.cpp", pseudocode(tmp_path)) == {"diagnostics": [], "diagnostic_count": 0, "error": error}


def test_tidy_findings_in_a_file_that_does_not_compile_count(tmp_path, tools):
    tools(clang_tidy = (1, "{cpp}:2:1: warning: int division [bugprone-integer-division]\n"
                           "{cpp}:3:1: error: unknown type [clang-diagnostic-error]\n"))
    result = st.run_clang_tidy("f.cpp", pseudocode(tmp_path))
    assert (result["diagnostic_count"], result["error"]) == (1, None)


def test_tidy_drops_compiler_diagnostics_and_sees_the_shims(tmp_path, tools):
    fake = tools(clang_tidy = (0, "/repo/{cpp}:2:1: warning: int division [bugprone-integer-division]\n"
                                  "/repo/{cpp}:3:1: error: unknown type [clang-diagnostic-error]\n"))
    include = pseudocode(tmp_path)
    result = st.run_clang_tidy("f.cpp", include, repo_dir = "/repo")
    assert fake.calls[0][-2:] == ["-I", os.path.join(str(tmp_path), "shims")]
    assert [d["check_name"] for d in result["diagnostics"]] == ["bugprone-integer-division"]
    assert result["diagnostic_count"] == 1


# --- the cppcheck batch ----------------------------------------------------------------------

def test_an_empty_batch_runs_nothing():
    assert st.run_cppcheck_batch([], "inc") == {}


def test_a_batch_files_each_finding_under_the_path_it_was_given(tmp_path, monkeypatch):
    repo = tmp_path / "repo"
    (repo / "src").mkdir(parents = True)
    include = pseudocode(repo)
    cpp = str(repo / "src" / "f.cpp")
    seen = {}

    def run(cmd, timeout):
        listing = next(c for c in cmd if c.startswith("--file-list=")).split("=", 1)[1]
        with open(listing, encoding = "utf-8") as f:
            seen.update(cmd = cmd, timeout = timeout, files = f.read())
        os.unlink(listing)      # gone before the cleanup, which must not mind
        stderr = (f"{cpp}:4:2: warning: Null pointer [nullPointer]\n"
                  f"{cpp}:5:2: warning: Uninit [uninitvar]\n"
                  f"{repo}/include/a.h:1:1: warning: In a header [nullPointer]\n")
        return subprocess.CompletedProcess(cmd, 0, "", stderr)
    monkeypatch.setattr(st, "run_process_group", run)
    # Run from elsewhere: the repo-relative paths in the output still resolve
    monkeypatch.chdir(tmp_path)
    results = st.run_cppcheck_batch([cpp], include, num_threads = 4, repo_dir = str(repo))
    assert seen["files"] == cpp + "\n" and seen["timeout"] == 300 and "-DNOCTURNE_X=1" in seen["cmd"]
    assert results[cpp]["diagnostic_count"] == 2
    assert [d["check_id"] for d in results[cpp]["diagnostics"]] == ["nullPointer", "uninitvar"]
    assert os.path.join(str(repo), "include", "a.h") in results


def test_a_batch_without_a_repo_keeps_the_paths_cppcheck_wrote(tmp_path, monkeypatch):
    cpp = str(tmp_path / "f.cpp")
    monkeypatch.setattr(st, "run_process_group", lambda cmd, timeout: subprocess.CompletedProcess(
        cmd, 0, "", f"{cpp}:4:2: warning: Null pointer [nullPointer]\n"))
    assert list(st.run_cppcheck_batch([cpp], pseudocode(tmp_path), timeout = 9)) == [cpp]


@pytest.mark.parametrize("failure", [subprocess.TimeoutExpired("cppcheck", 9), OSError("boom")])
def test_a_failed_batch_has_no_results(tmp_path, monkeypatch, failure):
    def run(cmd, timeout):
        raise failure
    monkeypatch.setattr(st, "run_process_group", run)
    assert st.run_cppcheck_batch(["a.cpp"], pseudocode(tmp_path), timeout = 9) is None


def test_a_batch_that_exits_with_an_error_has_no_results(tmp_path, monkeypatch):
    logged = []
    monkeypatch.setattr(st, "log_info", logged.append)
    monkeypatch.setattr(st, "run_process_group", lambda cmd, timeout: subprocess.CompletedProcess(
        cmd, 1, "cppcheck: error: could not find any of the paths\n", ""))
    assert st.run_cppcheck_batch(["a.cpp"], pseudocode(tmp_path)) is None
    assert logged == ["Cppcheck batch error: cppcheck failed: cppcheck: error: could not find any of the paths"]


def test_a_batch_that_cannot_write_its_file_list_has_no_results(tmp_path, monkeypatch):
    def refuse(*args, **kwargs):
        raise OSError("read-only")
    monkeypatch.setattr(tempfile, "NamedTemporaryFile", refuse)
    assert st.run_cppcheck_batch(["a.cpp"], pseudocode(tmp_path)) is None


# --- per function and all functions ---------------------------------------------------------------

def test_a_function_runs_each_known_tool_with_the_mode_timeout(monkeypatch):
    seen = []
    for name in ("run_clang_analyzer", "run_cppcheck", "run_clang_tidy"):
        monkeypatch.setattr(st, name, lambda cpp, inc, name = name, **kw: seen.append((name, kw)) or {"tool": name})
    results = st.analyze_single_function("f.cpp", "inc", ["clang_analyzer", "cppcheck", "clang_tidy", "lint"], deep = True)
    assert results == {"clang_analyzer": {"tool": "run_clang_analyzer"}, "cppcheck": {"tool": "run_cppcheck"},
                       "clang_tidy": {"tool": "run_clang_tidy"}}
    assert {kw["timeout"] for _, kw in seen} == {300}
    st.analyze_single_function("f.cpp", "inc", ["cppcheck"])
    assert seen[-1][1]["timeout"] == 30
