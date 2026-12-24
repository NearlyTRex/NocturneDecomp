# Imports
import json

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import json_cache as jc


def logs(monkeypatch):
    seen = []
    monkeypatch.setattr(jc, "log_info", seen.append)
    return seen


def test_the_global_file_is_kept(tmp_path, monkeypatch):
    seen = logs(monkeypatch)
    cache = jc.JsonCacheManager("fixups")
    assert cache.get_global_cache() == []
    assert cache.preload_global(str(tmp_path), "none.json") == []
    (tmp_path / "g.json").write_text(json.dumps([{"a": 1}, {"b": 2}]))
    assert cache.preload_global(str(tmp_path), "g.json") == [{"a": 1}, {"b": 2}]
    assert cache.get_global_cache() == [{"a": 1}, {"b": 2}]
    assert seen == [f"Preloaded 2 fixups from {tmp_path / 'g.json'}"]
    cache.clear()
    assert cache.get_global_cache() == []


@pytest.mark.parametrize("text, error", [("[1, 2,", "Could not read fixups from "), ('{"not": "a list"}', "is not a list")])
def test_a_global_file_that_cannot_be_used_is_an_error(tmp_path, text, error):
    (tmp_path / "bad.json").write_text(text)
    with pytest.raises(ValueError, match = error):
        jc.JsonCacheManager("fixups").preload_global(str(tmp_path), "bad.json")


@pytest.mark.parametrize("text, error", [
    ("{", "Could not read overrides"), ('["a list root"]', "is not a dict"),
    ('{"overrides": ["wrong type"]}', "The overrides in .* is not a dict"),
])
def test_a_functions_file_that_cannot_be_used_is_an_error(tmp_path, text, error):
    (tmp_path / "f.json").write_text(text)
    cache = jc.JsonCacheManager("overrides", json_key = "overrides", default_factory = dict)
    with pytest.raises(ValueError, match = error):
        cache.preload_directory(str(tmp_path))


def test_the_directory_preload_keeps_each_functions_data_under_its_key(tmp_path, monkeypatch):
    seen = logs(monkeypatch)
    unit = tmp_path / "src" / "core"
    unit.mkdir(parents = True)
    (unit / "a.json").write_text(json.dumps({"overrides": {"0x1": "f"}}))
    (unit / "b.json").write_text(json.dumps({"overrides": {}}))          # empty: not kept
    (unit / "c.json").write_text(json.dumps({"other": 1}))
    (unit / "f.cpp").write_text("")
    cache = jc.JsonCacheManager("overrides", json_key = "overrides", default_factory = dict)
    cache.preload_directory(str(tmp_path / "src"))
    a = str(unit / "a.json")
    assert cache.load_for_function(a) == {"0x1": "f"}
    assert seen == [f"Preloaded 1 overrides from {a}"]
    cache.preload_directory(None)
    cache.preload_directory(str(tmp_path / "missing"))
    assert cache.load_for_function(str(unit / "c.json")) == {}


def test_the_function_entries_come_out_in_path_order(tmp_path, monkeypatch):
    logs(monkeypatch)
    (tmp_path / "b.json").write_text(json.dumps({"o": [3]}))
    (tmp_path / "a.json").write_text(json.dumps({"o": [1, 2]}))
    cache = jc.JsonCacheManager("o", json_key = "o")
    cache.preload_directory(str(tmp_path))
    assert cache.function_entries() == [1, 2, 3]


def test_a_function_load_falls_back_to_the_file_then_the_default(tmp_path, monkeypatch):
    logs(monkeypatch)
    cache = jc.JsonCacheManager("proto", json_key = "proto")
    path = tmp_path / "f.json"
    assert cache.load_for_function("") == [] and cache.load_for_function(str(path)) == []
    path.write_text(json.dumps({"proto": ["int f(void)"]}))
    assert cache.load_for_function(str(path)) == ["int f(void)"]
    path.write_text(json.dumps({"proto": []}))
    assert cache.load_for_function(str(path)) == []
    cache.set_cache(str(path), ["set"])
    assert cache.load_for_function(str(path)) == ["set"]
