# Imports
import json

# Third-party imports
import pytest

# Local imports
from ledger_entries import entry
import signature_ledger


@pytest.mark.parametrize("func, custom", [
    ({"conv": "__fpucall"}, True), ({"ret": "float10"}, True), ({"custom_storage": True}, True),
    ({"conv": "__stack_esi", "ret": "int"}, False), ({}, False)])
def test_custom_storage_is_an_fpu_return_or_hand_assigned(func, custom):
    assert signature_ledger.needs_custom_storage(func) is custom


def test_the_basis_is_stated_or_read_from_the_source():
    assert signature_ledger.basis_of({"basis": "derived"}) == "derived"
    assert signature_ledger.basis_of({"source": {"program": "a"}}) == "sibling"
    assert signature_ledger.basis_of({}) == "derived"


def test_a_ledger_needs_schema_1_and_a_list(tmp_path):
    path = tmp_path / "l.json"
    with pytest.raises(SystemExit, match = "no ledger"):
        signature_ledger.load_ledger(str(path))
    path.write_text(json.dumps({"schema": 2}), encoding = "utf-8")
    with pytest.raises(SystemExit, match = "unsupported schema 2"):
        signature_ledger.load_ledger(str(path))
    path.write_text(json.dumps({"schema": 1, "entries": {}}), encoding = "utf-8")
    with pytest.raises(SystemExit, match = "'entries' must be a list"):
        signature_ledger.load_ledger(str(path))
    path.write_text(json.dumps({"schema": 1, "entries": [entry()]}), encoding = "utf-8")
    assert signature_ledger.load_ledger(str(path)) == [entry()]


def test_a_clean_ledger_lints_clean(capsys):
    derived = entry(address = "00500030", name = None, basis = "derived",
                    source = {"note": "asserts", "confidence": "medium"})
    assert signature_ledger.lint_ledger([entry(), entry(address = "00500020", name = None), derived], "l.json") == 0
    assert capsys.readouterr().out == "lint l.json: 3 entries, 0 problem(s)\n  dst.exe: 3\n"


def test_lint_names_every_structural_problem(capsys):
    derived = {"note": "asserts", "program": "src.exe"}
    entries = [
        "junk",
        entry(ret = None, address = "0x500010"),
        entry(),
        entry(),
        entry(address = "00500030", params = [{"name": "a"}, {"name": "__return_storage_ptr__", "type": "int"},
                                              {"name": "__auto_this", "type": "int"}]),
        entry(address = "00500040", name = "core_a.cpp_f"),
        entry(address = "00500050", name = "core_a.cpp_f_FUN_00400010"),
        entry(address = "00500060", name = "core_a.cpp_f_FUN_00400099"),
        entry(address = "00500070", name = None, conv = "__fpucall", source = {}),
        entry(address = "00500080", name = None, basis = "guess"),
        entry(address = "00500090", name = None, basis = "derived", source = derived),
        entry(address = "005000a0", name = None, source = {"note": "n", "confidence": "sure"}),
        entry(address = "005000b0", name = None, expect = {"range": ["00500010"]}),
    ]
    assert signature_ledger.lint_ledger(entries, "l.json") == 1
    out = capsys.readouterr().out
    for problem in [
        "entry[0]: not an object",
        "entry[1] dst.exe:0x500010: missing required key 'ret'",
        "entry[1] dst.exe:0x500010: address must be lowercase hex, no 0x",
        "entry[3] dst.exe:00500010: duplicate of entry[2]",
        "params[0] needs both 'name' and 'type'",
        "params[1] is the Ghidra auto-parameter '__return_storage_ptr__'",
        "params[2] is the Ghidra auto-parameter '__auto_this'",
        "name 'core_a.cpp_f' has no _FUN_<address> suffix",
        "name suffix _FUN_00400010 does not match address 00500050  <- that is the sibling's address",
        "entry[7] dst.exe:00500060: name suffix _FUN_00400099 does not match address 00500060\n",
        "__fpucall / ret void needs CUSTOM_STORAGE",
        "entry[8] dst.exe:00500070: source.note is required",
        "basis must be one of ('sibling', 'derived'), got 'guess'",
        "basis 'derived' must not set source.program",
        "basis 'derived' requires source.confidence",
        "source.confidence must be one of ('high', 'medium', 'low'), got 'sure'",
        "basis 'sibling' requires source.program",
        "expect.range must be [start, end]",
    ]:
        assert problem in out


def test_lint_reports_an_entry_without_a_program_among_others_with_one(capsys):
    assert signature_ledger.lint_ledger([entry(program = None), entry()], "l.json") == 1
    assert capsys.readouterr().out == ("lint l.json: 2 entries, 1 problem(s)\n"
                                       "  entry[0] None:00500010: missing required key 'program'\n  dst.exe: 1\n")


def test_a_ledger_without_to_targets_its_one_program():
    assert signature_ledger.ledger_program([entry(), "junk", {"address": "1"}]) == "dst.exe"
    with pytest.raises(SystemExit, match = "names dst.exe, other.exe; pass --to"):
        signature_ledger.ledger_program([entry(), entry(program = "other.exe")])
    with pytest.raises(SystemExit, match = "names no program"):
        signature_ledger.ledger_program([])
