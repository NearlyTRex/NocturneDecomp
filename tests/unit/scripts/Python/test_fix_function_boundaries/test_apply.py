# Imports
import os
import runpy
import sys

# Third-party imports
import pytest

# Local imports
from boundary_program import (BASE, BoundaryProgram, at, described_function, finding, function, gapped, label,
                              padded, put)
from fake_pyghidra import FakePyghidra
from ghidra_program import Instruction
from repo_paths import SCRIPTS_DIR
from ghidra_fake import JavaException
import fix_function_boundaries as ffb


# --- apply --------------------------------------------------------------------------------------

def test_an_overlap_is_deleted_and_its_bytes_undefined(capsys):
    program, victim, func = gapped()
    label(program, 0x0c, func.name)
    findings = [{**finding("OVERLAP"), "entry": at(BASE + 0x0c), "correct": at(BASE), "name": func.name,
                 "func": func, "other": victim}]
    assert ffb.apply(program, findings, True) == (True, True)
    assert program.getFunctionManager().getFunctionAt(at(BASE + 0x0c)) is None
    assert program.getListing().cleared == [(at(BASE + 0x0c), at(BASE + 0x0c), False)]
    assert program.symbol_table.symbols == []
    printed = capsys.readouterr().out
    assert "OVERLAP  deleted 0000100c (FUN_0000100c) + undefined body" in printed
    assert "cleared 1 stale symbol(s) left at vacated entry addresses" in printed


def test_an_overlap_already_gone_or_not_removable_changes_nothing(monkeypatch):
    program = BoundaryProgram()
    assert ffb.apply(program, [finding("OVERLAP")], True) == (True, False)
    func = function(program, 2)
    monkeypatch.setattr(program.getFunctionManager(), "removeFunction", lambda _entry: False)
    assert ffb.apply(program, [{**finding("OVERLAP"), "func": func}], True) == (True, False)
    assert program.transactions == [["Fix function boundaries", True]] * 2


def test_a_split_is_absorbed_into_the_function_before_it(capsys):
    program = BoundaryProgram()
    a = function(program, 0, size = 0x10)
    b = function(program, 0x10)
    label(program, 0x10, b.name)
    assert ffb.apply(program, [{**finding("SPLIT"), "entry": at(BASE + 0x10), "correct": at(BASE),
                                "name": b.name, "other": a, "func": b}], True) == (True, True)
    assert program.fixups == [BASE] and program.getFunctionManager().getFunctionAt(at(BASE + 0x10)) is None
    assert "SPLIT  removed 00001010, re-absorbed into 00001000 -> body[00001000-0000100f]" in capsys.readouterr().out


def split(function_, owner, kind = "SPLIT"):
    return {**finding(kind), "entry": function_.entry, "correct": owner.entry, "name": function_.name,
            "other": owner, "func": function_}


def test_a_chain_of_splits_is_absorbed_into_its_first_function(capsys):
    program = BoundaryProgram()
    a, b, c = (function(program, offset, size = 4) for offset in (0, 4, 8))
    for offset in (4, 8):
        put(program, offset, "MOV", "EAX", "EBX", length = 4)
    # c's finding names b, which is part of a by the time c is reached
    assert ffb.apply(program, [split(b, a), split(c, b)], True) == (True, True)
    assert list(program.getFunctionManager().functions.values()) == [a]
    assert program.fixups == [BASE, BASE] and a.body.getMaxAddress() == at(BASE + 0x0b)
    assert "SPLIT  removed 00001008, re-absorbed into 00001000 -> body[00001000-0000100b]" in capsys.readouterr().out


def test_a_split_after_its_owners_entry_moved_goes_to_the_function_now_before_it():
    program = BoundaryProgram()
    a, b = function(program, 0x0e, size = 6), function(program, 0x14)
    put(program, 0x10, "PUSH", "EBX", length = 4)
    early = {**finding("ENTRY_EARLY"), "entry": a.entry, "correct": at(BASE + 0x10), "name": a.name, "func": a}
    assert ffb.apply(program, [early, split(b, a)], False) == (True, True)
    assert [f.entry for f in program.getFunctionManager().getFunctions(True)] == [at(BASE + 0x10)]
    assert program.fixups == [BASE + 0x10]


def test_a_split_whose_owner_is_gone_is_left_alone(capsys):
    program = BoundaryProgram()
    b = function(program, 0x10)
    for entry in (b.entry, at(0)):
        lost = {**finding("SPLIT(manual)"), "entry": entry, "correct": at(BASE), "func": b}
        assert ffb.apply(program, [lost], True) == (True, False)
    assert program.getFunctionManager().getFunctionAt(b.entry) is b and program.fixups == []
    assert "!! SPLIT  00001010: no function holds 00001000 any more; left as it is" in capsys.readouterr().out


def test_a_split_that_loses_the_function_still_reports(capsys):
    program = BoundaryProgram()
    program.fixup_drops = True
    function(program, 0, size = 0x10)
    assert ffb.apply(program, [{**finding("SPLIT(manual)"), "entry": at(BASE + 0x10), "correct": at(BASE)}],
                     True) == (True, True)
    assert "SPLIT  removed 00001010, re-absorbed into 00001000 -> body[?-?]" in capsys.readouterr().out


def test_a_late_entry_is_rebuilt_at_its_true_start_with_its_signature(capsys):
    program = BoundaryProgram()
    func = described_function(program)
    label(program, 0x10, func.name)
    program.disassembly = {BASE + 0x0c: [(BASE + 0x0c, Instruction("PUSH", "EBX"))]}
    assert ffb.apply(program, [{**finding("ENTRY_LATE"), "entry": at(BASE + 0x10), "correct": at(BASE + 0x0c),
                                "name": func.name, "func": func}], True) == (True, True)
    nf = program.getFunctionManager().getFunctionAt(at(BASE + 0x0c))
    assert nf.name == "Thing_FUN_0000100c" and program.disassembled == [BASE + 0x0c]
    assert program.getListing().cleared == [(at(BASE + 0x0c), at(BASE + 0x13), False)]
    assert ("ENTRY_LATE  00001010 -> 0000100c  (restored: name+signature, renamed -> Thing_FUN_0000100c)"
            "  body[0000100c-0000100f]") in capsys.readouterr().out


def test_an_early_entry_keeps_its_code_and_only_its_name_without_preserving(capsys):
    program = BoundaryProgram()
    func = function(program, 0x0e, size = 4, name = "Thing_FUN_0000100e")
    put(program, 0x10, "PUSH", "EBX")
    assert ffb.apply(program, [{**finding("ENTRY_EARLY"), "entry": at(BASE + 0x0e), "name": func.name,
                                "func": func}], False) == (True, True)
    assert program.disassembled == []
    assert program.getFunctionManager().getFunctionAt(at(BASE + 0x10)).name == "Thing_FUN_0000100e"
    assert "(name restored: Thing_FUN_0000100e)" in capsys.readouterr().out


def test_an_unnamed_function_with_no_old_body_is_rebuilt_quietly(capsys):
    program = BoundaryProgram()
    assert ffb.apply(program, [finding("ENTRY_LATE(manual)"), {**finding("ENTRY_EARLY"), "skip": "--kind"}],
                     False) == (True, True)
    assert "ENTRY_LATE(manual) 00001002 -> 00001010  body[00001010-00001013]" in capsys.readouterr().out


def test_a_rebuild_that_creates_nothing_says_so_and_lists_what_did_not_restore(capsys):
    program = BoundaryProgram()
    program.uncreatable = {BASE + 0x10}
    func = described_function(program)
    assert ffb.apply(program, [{**finding("ENTRY_EARLY"), "entry": at(BASE + 0x10), "name": func.name,
                                "func": func}, {**finding("ENTRY_LATE(manual)"), "entry": at(BASE + 0x10)}], True) == (True, True)
    printed = capsys.readouterr().out
    assert "!! 00001010 -> 00001010 produced NO function; the address is now undefined" in printed
    assert "!! 1 function(s) did not restore cleanly - re-check these in Ghidra:" in printed
    assert "   00001010 Thing_FUN_00001010\n       - function was not recreated" in printed
    assert "  (restored: name+signature, 1 issue(s))  body[?-?]" in printed


def test_stale_code_that_cannot_be_cleared_is_warned_about(monkeypatch, capsys):
    program = BoundaryProgram()
    func = function(program, 0x0e)

    def refuse(*_args):
        raise JavaException("locked")

    monkeypatch.setattr(program.getListing(), "clearCodeUnits", refuse)
    assert ffb.apply(program, [{**finding("ENTRY_EARLY"), "entry": at(BASE + 0x0e), "func": func}], False) == (True, True)
    assert "WARN: could not clear stale code units at 0000100e: locked" in capsys.readouterr().out


def test_an_error_mid_apply_rolls_the_transaction_back(monkeypatch, capsys):
    program = BoundaryProgram()
    func = function(program, 2)

    def refuse(*_args):
        raise JavaException("locked")

    monkeypatch.setattr(program.getFunctionManager(), "removeFunction", refuse)
    assert ffb.apply(program, [{**finding("ENTRY_LATE"), "func": func}], False) == (False, False)
    assert program.transactions == [["Fix function boundaries", False]]
    assert "ERROR during apply: locked" in capsys.readouterr().out


# --- main ---------------------------------------------------------------------------------------

class BrokenPyghidra(FakePyghidra):
    def open_project(self, directory, name):
        raise RuntimeError("no such project")


def test_main_reports_without_applying_to_the_default_path(launch, tmp_path, monkeypatch, capsys):
    monkeypatch.chdir(tmp_path)
    program, _ = padded()
    pyghidra = FakePyghidra(program)
    assert launch(pyghidra, "projects", "Proj", "bw1.exe") == 0
    report = (tmp_path / "bw1.exe_boundary_fixes.txt").read_text(encoding = "utf-8")
    assert "findings: 1  actionable: 1  mode: report  preserve: yes" in report
    assert "[dry-run] re-run with --apply to execute." in capsys.readouterr().out
    assert pyghidra.closed == 1 and program.getDomainFile().saves == 0


def test_main_applies_and_saves(launch, tmp_path, capsys):
    program, _ = padded()
    out = tmp_path / "r.txt"
    assert launch(FakePyghidra(program), "projects", "Proj", "bw1.exe", "--apply", "--no-preserve",
                  "--allow-patched", "--out", str(out)) == 0
    assert "mode: APPLY  preserve: no" in out.read_text(encoding = "utf-8")
    printed = capsys.readouterr().out
    assert "(ignored: --allow-patched)" in printed and "Saved." in printed
    assert program.getDomainFile().saves == 1


def test_main_applies_manual_fixes_and_skips_saving_when_nothing_changed(launch, tmp_path, capsys, monkeypatch):
    program = BoundaryProgram()
    function(program, 0x10)
    out = tmp_path / "r.txt"
    monkeypatch.setattr(ffb, "apply", lambda *_args: (True, False))
    assert launch(FakePyghidra(program), "projects", "Proj", "bw1.exe", "--apply", "--fix", "1010=100c",
                  "--out", str(out)) == 0
    assert "Using 1 manual --fix override(s)." in capsys.readouterr().out
    assert program.getDomainFile().saves == 0
    assert "SKIP" not in out.read_text(encoding = "utf-8")


def test_main_exits_nonzero_and_saves_nothing_when_applying_rolled_back(launch, tmp_path, monkeypatch, capsys):
    program, _ = padded()

    def refuse(*_args):
        raise JavaException("locked")
    monkeypatch.setattr(program.getFunctionManager(), "removeFunction", refuse)
    assert launch(FakePyghidra(program), "projects", "Proj", "bw1.exe", "--apply", "--no-preserve",
                  "--allow-patched", "--out", str(tmp_path / "r.txt")) == 1
    assert "ERROR during apply: locked" in capsys.readouterr().out
    assert program.getDomainFile().saves == 0


def test_main_with_nothing_actionable_neither_applies_nor_suggests_it(launch, tmp_path, capsys):
    program, _ = padded()
    out = tmp_path / "r.txt"
    assert launch(FakePyghidra(program), "projects", "Proj", "bw1.exe", "--apply", "--kind", "split",
                  "--out", str(out)) == 0
    printed = capsys.readouterr().out
    assert "[apply]" not in printed and "[dry-run]" not in printed
    assert "SKIP: --kind" in out.read_text(encoding = "utf-8")


def test_main_refuses_unknown_kinds(launch, capsys):
    assert launch(FakePyghidra(BoundaryProgram()), "projects", "Proj", "--kind", "ENTRY_EARLY,BOGUS") == 2
    assert "unknown --kind value(s): BOGUS" in capsys.readouterr().err


def test_main_fails_when_the_project_cannot_open(launch, capsys):
    assert launch(BrokenPyghidra(BoundaryProgram()), "projects", "Proj") == 1
    assert "ERROR: no such project" in capsys.readouterr().out


def test_running_the_script_runs_main(monkeypatch, capsys):
    monkeypatch.setattr(os, "_exit", sys.exit)
    monkeypatch.setitem(sys.modules, "pyghidra", BrokenPyghidra(BoundaryProgram()))
    monkeypatch.setattr(sys, "argv", ["fix_function_boundaries.py", "projects", "Proj"])
    with pytest.raises(SystemExit) as stop:
        runpy.run_path(os.path.join(SCRIPTS_DIR, "fix_function_boundaries.py"), run_name = "__main__")
    assert stop.value.code == 1
    assert "ERROR: no such project" in capsys.readouterr().out
