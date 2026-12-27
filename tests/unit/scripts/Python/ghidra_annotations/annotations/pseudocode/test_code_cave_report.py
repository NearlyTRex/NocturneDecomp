# Imports
import json

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import code_cave_report as cc
from pseudocode_data import report, write


@pytest.mark.parametrize("files, message", [
    (None, "Skipping code cave report: annotations dir not found"),
    ({}, "Skipping code cave report: %s not found"),
    ({"code_caves.json": "{}"}, "No code caves found in code_caves.json"),
])
def test_a_missing_or_empty_cave_file_writes_no_report(tmp_path, logs, files, message):
    for name, text in (files or {}).items():
        write(tmp_path / name, text)
    cc.generate_code_cave_report(str(tmp_path) if files is not None else None, str(tmp_path))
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
    cc.generate_code_cave_report(str(tmp_path), str(tmp_path))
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
        cc.generate_code_cave_report(str(tmp_path), str(tmp_path))
