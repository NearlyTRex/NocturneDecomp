# Imports
from types import SimpleNamespace

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import function_results as fr


@pytest.fixture(name = "logs")
def fixture_logs(monkeypatch):
    lines = []
    monkeypatch.setattr(fr, "log_info", lines.append)
    return lines


def result(name, seconds = 0.0, **fields):
    processed = {"func_name": name, "total_time": seconds, "decompile_time": seconds, "assembly_time": 0.0,
                 "transform_time": seconds, "output_time": 0.0, "success": True, "suspect_count": 0, "problems": [],
                 "virtual_filename": None, "function_group_entry": None, "contents": {}, **fields}
    return SimpleNamespace(func_name = name, process_error = None, processed = processed, decompile_time = seconds,
                           assembly_time = 0.0, pcode_time = 0.0)


def test_a_functions_files_are_written_in_one_order(monkeypatch, logs):
    written = []
    monkeypatch.setattr(fr, "write_batched_files", lambda files: written.append(files) or [])
    contents = {"json_path": "a.json", "json_content": "{}", "cpp_path": "a.cpp", "cpp_content": "x",
                "asm_path": "a.asm", "asm_content": None}
    collected = fr.collect_results([result("a", contents = contents), result("b", suspect_count = 3)])
    assert written == [[("a.cpp", "x"), ("a.json", "{}")]]
    assert (collected.files_created, collected.total_suspects, collected.zero_suspect_count) == (2, 3, 1)
    assert "Writing final batch of 2 files" in logs


def test_the_times_are_shares_of_all_and_the_slowest_come_first(logs):
    results = [result("quick", 1.0), result("x" * 50, 3.0)]
    collected = fr.collect_results(results)
    fr.log_function_times(collected, results, lambda seconds: f"{seconds:.0f}s")
    lines = [line.split() for line in logs]
    assert ["Decompilation", "4s", "(", "50.0%)"] in lines and ["Transforms", "4s", "(", "50.0%)"] in lines
    slowest = logs[logs.index("TOP 20 SLOWEST FUNCTIONS") + 2:-1]
    assert "x" * 42 + "..." in slowest[0] and "quick" in slowest[1]


def test_progress_is_logged_every_hundred(monkeypatch, logs):
    monkeypatch.setattr(fr.time, "time", iter([0.0, 10.0]).__next__)
    progress = fr.Progress("Decompiled", 300)
    for _ in range(199):
        progress.step()
    assert logs == ["Decompiled: 100/300 (10.0/sec, ETA: 20s)"]
