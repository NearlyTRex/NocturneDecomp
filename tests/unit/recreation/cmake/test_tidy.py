# Imports
import importlib.util
import json
import os
import runpy
import subprocess
import sys

# Third-party imports
import pytest

# Local imports
from repo_paths import REPO_ROOT

SCRIPT = os.path.join(REPO_ROOT, "recreation", "cmake", "tidy.py")
spec = importlib.util.spec_from_file_location("tidy", SCRIPT)
tidy = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tidy)


class Result:
    def __init__(self, stdout, returncode = 0, stderr = ""):
        self.stdout, self.returncode, self.stderr = stdout, returncode, stderr


def fake_run(command, cwd = None, capture_output = True, check = False, text = False):
    """clang-tidy --version, the preprocessor (-E) and clang-tidy itself, by file name."""
    assert capture_output and (cwd is None or os.path.isdir(cwd))
    if command[-1] == "--version":
        return Result(b"clang-tidy 23\n")
    if "-E" in command:
        assert "-c" not in command and "out.o" not in command
        source = command[command.index("-E") - 1]
        if "broken" in source:
            raise subprocess.CalledProcessError(1, command)
        with open(source, "rb") as handle:
            return Result(handle.read())
    name = os.path.basename(command[-1])
    if name.startswith("bad"):
        return Result("bad.cpp:1: warning: x\n", 0, "1 warning\n")
    if name.startswith("crash"):
        return Result("", 1)
    return Result("")


def project(tmp_path):
    src, build = tmp_path / "src", tmp_path / "build"
    (src / "core").mkdir(parents = True, exist_ok = True)
    (src / ".clang-tidy").write_text("Checks: '*'\n")
    (src / "core" / "a.cpp").write_text('#include "core/a.h"\n')
    (src / "core" / "a.h").write_text("")
    for name in ("bad.cpp", "broken.cpp", "crash.cpp"):
        (src / name).write_text("int x;\n")
    checks = build / "header_checks"
    (checks / "core").mkdir(parents = True, exist_ok = True)
    (checks / "tests").mkdir(exist_ok = True)
    for header in ("core/a.h.cpp", "core/lone.h.cpp", "tests/t.h.cpp"):
        (checks / header).write_text("")
    def entry(path, style = "command"):
        if style == "command":
            return {"directory": str(build), "file": str(path),
                    "command": f"clang++ -I. -o out.o -c {path}"}
        return {"directory": str(build), "file": str(path),
                "arguments": ["clang++", "-o", "out.o", "-c", str(path)]}
    entries = [entry(src / "core" / "a.cpp"), entry(src / "bad.cpp", "arguments"),
               entry(src / "broken.cpp"), entry(src / "crash.cpp"),
               entry(checks / "core" / "a.h.cpp"), entry(checks / "core" / "lone.h.cpp"),
               entry(checks / "tests" / "t.h.cpp"), entry(tmp_path / "elsewhere.cpp")]
    (build / "compile_commands.json").write_text(json.dumps(entries))
    return src, build


def test_selection_keeps_sources_and_headers_nothing_includes(tmp_path):
    src, build = project(tmp_path)
    entries = json.loads((build / "compile_commands.json").read_text())
    chosen = [os.path.relpath(e["file"], tmp_path) for e in tidy.select(entries, src, build)]
    assert chosen == ["src/core/a.cpp", "src/bad.cpp", "src/broken.cpp", "src/crash.cpp",
                      "build/header_checks/core/lone.h.cpp"]
    assert tidy.included_headers(src) == {"core/a.h"}


def run_main(monkeypatch, tmp_path, *extra):
    src, build = project(tmp_path)
    monkeypatch.setattr(tidy.subprocess, "run", fake_run)
    return tidy.main(["--clang-tidy", "clang-tidy", "--source-dir", str(src), "--build-dir", str(build),
                      "-j", "2", *extra])


def test_shared_code_is_checked_with_the_source_directorys_config(monkeypatch, tmp_path, capsys):
    src, build = project(tmp_path)
    shared = tmp_path / "shared" / "lib"
    shared.mkdir(parents = True)
    source = shared / "s.cpp"
    source.write_text("int s;\n")
    commands = []

    def recording_run(command, **options):
        commands.append(command)
        return fake_run(command, **options)

    monkeypatch.setattr(tidy.subprocess, "run", recording_run)
    (build / "compile_commands.json").write_text(json.dumps(
        [{"directory": str(build), "file": str(source), "command": f"clang++ -c {source}"}]))
    assert tidy.main(["--clang-tidy", "clang-tidy", "--source-dir", str(src), "--build-dir",
                      str(build), "--shared-dir", str(tmp_path / "shared")]) == 0
    assert "checked shared/lib/s.cpp" in capsys.readouterr().out
    assert f"--config-file={src / '.clang-tidy'}" in commands[-1]


def test_a_clean_file_is_cached_and_skipped_next_time(monkeypatch, tmp_path, capsys):
    summary = tmp_path / "summary.md"
    monkeypatch.setenv("GITHUB_STEP_SUMMARY", str(summary))
    cache = tmp_path / "cache"
    cache.mkdir()
    (cache / "stale").write_text("")
    assert run_main(monkeypatch, tmp_path, "--cache-dir", str(cache)) == 1
    out = capsys.readouterr().out
    assert "clang-tidy: 5 files, 0 cached, 5 checked, 2 failed" in out
    assert "\nFailed:\n  bad.cpp\n  crash.cpp\n" in out
    assert "] checked broken.cpp" in out           # no cache key, so clang-tidy still runs
    assert "bad.cpp:1: warning: x\n1 warning\n" in out
    markers = sorted(os.listdir(cache))
    assert len(markers) == 2 and "stale" not in markers      # a.cpp and lone.h; failures never cached
    text = summary.read_text()
    assert text.startswith("### clang-tidy: 5 files") and "| Slowest | Seconds |" in text
    assert "**Failed:**\n\n- `bad.cpp`\n- `crash.cpp`\n" in text

    assert run_main(monkeypatch, tmp_path, "--cache-dir", str(cache)) == 1
    out = capsys.readouterr().out
    assert "] cached  core/a.cpp" in out and "] cached  header_checks/core/lone.h.cpp" in out
    assert "5 files, 2 cached, 3 checked" in out


def test_a_change_to_a_nested_config_checks_the_files_again(monkeypatch, tmp_path, capsys):
    cache = tmp_path / "cache"
    run_main(monkeypatch, tmp_path, "--cache-dir", str(cache))
    capsys.readouterr()
    (tmp_path / "src" / "core" / ".clang-tidy").write_text("Checks: '-clang-analyzer-*'\n")
    run_main(monkeypatch, tmp_path, "--cache-dir", str(cache))
    assert "5 files, 0 cached, 5 checked" in capsys.readouterr().out


def test_without_a_cache_every_file_runs(monkeypatch, tmp_path, capsys):
    monkeypatch.delenv("GITHUB_STEP_SUMMARY", raising = False)
    src, build = project(tmp_path)
    entries = json.loads((build / "compile_commands.json").read_text())
    (build / "compile_commands.json").write_text(json.dumps(entries[:1]))
    monkeypatch.setattr(tidy.subprocess, "run", fake_run)
    assert tidy.main(["--clang-tidy", "ct", "--source-dir", str(src), "--build-dir", str(build)]) == 0
    out = capsys.readouterr().out
    assert "checked core/a.cpp" in out and "1 files, 0 cached, 1 checked, 0 failed" in out


def test_an_empty_run_writes_a_bare_summary(monkeypatch, tmp_path):
    summary = tmp_path / "summary.md"
    monkeypatch.setenv("GITHUB_STEP_SUMMARY", str(summary))
    src, build = project(tmp_path)
    (build / "compile_commands.json").write_text("[]")
    monkeypatch.setattr(tidy.subprocess, "run", fake_run)
    assert tidy.main(["--clang-tidy", "ct", "--source-dir", str(src), "--build-dir", str(build)]) == 0
    assert summary.read_text().startswith("### clang-tidy: 0 files") and "Slowest" not in summary.read_text()


def test_an_interrupt_stops_the_run_without_the_files_left(monkeypatch, tmp_path, capsys):
    src, build = project(tmp_path)
    ran = []

    def interrupted(command, **kwargs):
        if command[-1] != "--version" and "-E" not in command:
            ran.append(command[-1])
            raise KeyboardInterrupt
        return fake_run(command, **kwargs)

    monkeypatch.setattr(tidy.subprocess, "run", interrupted)
    assert tidy.main(["--clang-tidy", "ct", "--source-dir", str(src), "--build-dir", str(build),
                      "--jobs", "1"]) == 130
    assert len(ran) == 1
    assert "clang-tidy: interrupted" in capsys.readouterr().err


def test_the_jobs_default_to_every_core_up_to_six_or_the_gates_limit(monkeypatch):
    monkeypatch.delenv("NOCTURNE_RECREATION_JOBS", raising = False)
    monkeypatch.setattr(tidy.os, "cpu_count", lambda: 4)
    assert tidy.default_jobs() == 4
    monkeypatch.setattr(tidy.os, "cpu_count", lambda: 16)
    assert tidy.default_jobs() == 6
    monkeypatch.setattr(tidy.os, "cpu_count", lambda: None)
    assert tidy.default_jobs() == 1
    monkeypatch.setenv("NOCTURNE_RECREATION_JOBS", "12")
    assert tidy.default_jobs() == 12
    monkeypatch.setenv("NOCTURNE_RECREATION_JOBS", "")
    assert tidy.default_jobs() == 1


def test_runs_as_a_script(monkeypatch):
    monkeypatch.setattr(sys, "argv", ["tidy.py", "--help"])
    with pytest.raises(SystemExit) as exit_info:
        runpy.run_path(SCRIPT, run_name = "__main__")
    assert exit_info.value.code == 0
