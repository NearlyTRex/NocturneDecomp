# Imports
import importlib

# Third-party imports
import pytest

# Local imports
from ghidra_fake import Address, AddressOutOfBoundsException, UnknownInstructionException
from ghidra_program import Program
import program_bytes as pb

BASE = 0x1000


# An address at an end of its space: any step raises what Ghidra throws there, or `error`
class EdgeAddress(Address):
    def __init__(self, offset, error = AddressOutOfBoundsException):
        super().__init__(offset)
        self.error = error

    def add(self, displacement):
        raise self.error(displacement)

    subtract = add


class Pseudo:
    def __init__(self, answer):
        self.answer = answer

    def disassemble(self, _addr):
        if isinstance(self.answer, Exception):
            raise self.answer
        return self.answer


@pytest.fixture(name = "program")
def fixture_program():
    program = Program()
    program.getMemory().add_block(".text", BASE, b"\xff\xfe\xfd\xfc", execute = True)
    return program


@pytest.mark.parametrize("read, value", [(pb.read_byte, 0xff), (pb.read_short, 0xfeff), (pb.read_dword, 0xfcfdfeff)])
def test_bytes_are_read_unsigned_and_a_hole_reads_as_none(program, read, value):
    assert read(program, Address(BASE)) == value
    assert read(program, Address(BASE + 0x100)) is None


def test_an_error_that_is_not_a_hole_is_raised():
    with pytest.raises(AttributeError):
        pb.read_byte(None, Address(BASE))


def test_a_step_goes_either_way_and_ends_with_the_space():
    assert pb.step(Address(BASE), 4) == Address(BASE + 4)
    assert pb.step(Address(BASE), -4) == Address(BASE - 4)
    assert pb.step(EdgeAddress(BASE), 1) is None and pb.step(EdgeAddress(BASE), -1) is None
    with pytest.raises(TypeError):
        pb.step(EdgeAddress(BASE, TypeError), 1)


def test_bytes_that_are_no_instruction_decode_to_none():
    assert pb.decode(Pseudo("NOP"), Address(BASE)) == "NOP"
    assert pb.decode(Pseudo(UnknownInstructionException("no")), Address(BASE)) is None
    with pytest.raises(ValueError):
        pb.decode(Pseudo(ValueError("defect")), Address(BASE))


def test_the_disassembler_is_ghidras(monkeypatch):
    monkeypatch.setattr(importlib.import_module("ghidra.app.util"), "PseudoDisassembler", lambda program: ("on", program))
    assert pb.pseudo_disassembler("program") == ("on", "program")
