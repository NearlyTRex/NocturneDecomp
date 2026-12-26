# Local imports
from plugin_script import run_plugin
from ghidra_annotations.util import log, string


class Selection:
    def getMinAddress(self):
        return "min"


def run_with(monkeypatch, selection):
    made = []
    monkeypatch.setattr(log, "setup_logging", lambda **kw: made.append(kw["name"]))
    monkeypatch.setattr(string, "create_or_replace_string", lambda p, a: made.append((p, a)))
    run_plugin("create_terminated_string.py", currentProgram = "prog", currentSelection = selection,
               currentAddress = "cursor")
    return made


def test_the_string_starts_at_the_cursor_or_the_start_of_the_selection(monkeypatch):
    assert run_with(monkeypatch, None) == ["ghidra_string", ("prog", "cursor")]
    assert run_with(monkeypatch, Selection()) == ["ghidra_string", ("prog", "min")]
