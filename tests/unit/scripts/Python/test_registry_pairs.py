# Imports
import json

# Third-party imports
import pytest

# Local imports
import registry_pairs


def test_a_mapping_is_read_both_ways_in_lower_case(tmp_path):
    path = tmp_path / "m.json"
    path.write_text(json.dumps({"pairs": [{"a": "0040AB00", "b": "0041CD00"}]}), encoding = "utf-8")
    assert registry_pairs.load_pairs(str(path)) == ({"0040ab00": "0041cd00"}, {"0041cd00": "0040ab00"})


def test_without_a_mapping_there_are_no_pairs():
    assert registry_pairs.load_pairs(None) == ({}, {})


def test_written_pairs_read_back(tmp_path, capsys):
    path = str(tmp_path / "out.json")
    registry_pairs.write_pairs(path, "a.exe", "b.exe", [{"a": "1", "b": "2"}])
    assert registry_pairs.load_pairs(path) == ({"1": "2"}, {"2": "1"})
    assert f"wrote {path} (1 pairs)" in capsys.readouterr().out


@pytest.mark.parametrize("conflicts, fail, code", [([], True, 0), (["x"], False, 0), (["x"], True, 2)])
def test_conflicts_fail_the_run_only_when_asked(conflicts, fail, code, capsys):
    assert registry_pairs.exit_code(conflicts, fail) == code
    assert ("FAILING" in capsys.readouterr().out) == (code == 2)
