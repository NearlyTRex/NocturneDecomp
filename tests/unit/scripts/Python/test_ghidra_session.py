# Imports
import sys

# Third-party imports
import pytest

# Local imports
from fake_pyghidra import FakePyghidra
from ghidra_fake import DuplicateNameException
from ghidra_program import Program
import ghidra_session as gs


@pytest.fixture(name = "exits")
def fixture_exits(monkeypatch):
    codes = []
    monkeypatch.setattr("os._exit", codes.append)
    return codes


def test_a_transaction_is_kept_only_when_its_block_finishes():
    program = Program()
    with gs.transaction(program, "good"):
        pass
    with pytest.raises(ValueError), gs.transaction(program, "bad"):
        raise ValueError("no")
    assert program.transactions == [["good", True], ["bad", False]]


def test_an_interrupted_transaction_is_rolled_back():
    program = Program()
    with pytest.raises(KeyboardInterrupt), gs.transaction(program, "stopped"):
        raise KeyboardInterrupt
    assert program.transactions == [["stopped", False]]


def test_a_reported_transaction_says_whether_it_was_kept(capsys):
    program = Program()
    with gs.reported_transaction(program, "good") as outcome:
        assert not outcome.ok
    assert outcome.ok and capsys.readouterr().out == ""
    with gs.reported_transaction(program, "bad") as outcome:
        raise ValueError("half done")
    printed = capsys.readouterr()
    assert not outcome.ok and "ERROR during apply: half done" in printed.out and "Traceback" in printed.err
    assert program.transactions == [["good", True], ["bad", False]]


def test_only_what_ghidra_throws_is_a_java_error():
    with pytest.raises(gs.java_error(), match = "taken"):
        raise DuplicateNameException("taken")
    assert not issubclass(ValueError, gs.java_error())


def test_saving_persists_the_program(capsys):
    program = Program()
    gs.save(program)
    assert program.getDomainFile().saves == 1
    assert capsys.readouterr().out == "Saving program database...\nSaved.\n"


@pytest.mark.parametrize("answer, code", [(None, 0), (0, 0), (3, 3)])
def test_the_process_ends_with_the_works_code(exits, answer, code):
    gs.exit_with(lambda: answer)
    assert exits == [code]


def test_work_that_raises_ends_the_process_with_1(exits, capsys):
    gs.exit_with(lambda: 1 / 0)
    printed = capsys.readouterr()
    assert exits == [1] and "ERROR: division by zero" in printed.out and "Traceback" in printed.err


def test_starting_pyghidra_makes_the_scripts_importable(monkeypatch):
    fake = FakePyghidra(None)
    monkeypatch.setitem(sys.modules, "pyghidra", fake)
    monkeypatch.setattr(sys, "path", ["elsewhere"])
    assert gs.start_pyghidra() is fake and gs.start_pyghidra() is fake
    assert sys.path == [gs.THIS_DIR, "elsewhere"]


def test_a_missing_pyghidra_says_how_to_get_it(monkeypatch):
    monkeypatch.setitem(sys.modules, "pyghidra", None)
    with pytest.raises(RuntimeError, match = "pyghidra is not installed"):
        gs.start_pyghidra()


@pytest.mark.parametrize("work, code", [(lambda program: None, 0), (lambda program: 2, 2), (lambda program: 1 / 0, 1)])
def test_the_project_is_closed_however_the_work_ends(exits, monkeypatch, tmp_path, work, code):
    fake = FakePyghidra(Program())
    monkeypatch.setitem(sys.modules, "pyghidra", fake)
    gs.run_on_program(str(tmp_path), "Proj", "game.exe", work)
    assert exits == [code] and fake.closed == 1
    assert fake.opened == [(str(tmp_path), "Proj"), "/game.exe"]
