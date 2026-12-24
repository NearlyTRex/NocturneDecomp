# Imports
import sys

# Third-party imports
import pytest

# Local imports
from module_loading import load_module


def test_a_file_becomes_a_module_that_is_not_registered(tmp_path):
    (tmp_path / "tool.py").write_text("ANSWER = 42\n", encoding = "utf-8")
    assert load_module("loaded_tool", str(tmp_path / "tool.py")).ANSWER == 42
    assert "loaded_tool" not in sys.modules


def test_a_registered_package_finds_its_submodules(tmp_path, monkeypatch):
    (tmp_path / "__init__.py").write_text("from loaded_package import part\n", encoding = "utf-8")
    (tmp_path / "part.py").write_text("ANSWER = 42\n", encoding = "utf-8")
    monkeypatch.setitem(sys.modules, "loaded_package", None)
    monkeypatch.setitem(sys.modules, "loaded_package.part", None)
    monkeypatch.delitem(sys.modules, "loaded_package.part")
    package = load_module("loaded_package", str(tmp_path / "__init__.py"), str(tmp_path), register = True)
    assert package.part.ANSWER == 42 and sys.modules["loaded_package"] is package


def test_a_file_that_is_not_python_is_refused(tmp_path):
    with pytest.raises(ImportError, match = "notes.txt is not a Python file"):
        load_module("notes", str(tmp_path / "notes.txt"))
