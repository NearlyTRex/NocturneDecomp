"""Reading and decoding a program's bytes without changing it.

Each helper answers None where Ghidra throws because there is nothing there: a
hole in memory, the end of the address space, bytes that are no instruction.
Any other error is a defect, and is raised.
"""


# Each names the exceptions for one case, looked up only once one was thrown:
# their classes exist only after the JVM is up.

def unreadable():
    from ghidra.program.model.mem import MemoryAccessException
    return MemoryAccessException


def outside_the_space():
    from ghidra.program.model.address import AddressOutOfBoundsException
    return AddressOutOfBoundsException


def undecodable():
    from ghidra.program.model.lang import (
        InsufficientBytesException, UnknownContextException, UnknownInstructionException)
    return InsufficientBytesException, UnknownContextException, UnknownInstructionException


def read_byte(program, addr):
    """The unsigned byte at addr, or None if unreadable."""
    try:
        return program.getMemory().getByte(addr) & 0xFF
    except unreadable():
        return None


def read_short(program, addr):
    """The unsigned 16-bit value at addr, or None if unreadable."""
    try:
        return program.getMemory().getShort(addr) & 0xFFFF
    except unreadable():
        return None


def read_dword(program, addr):
    """The unsigned 32-bit value at addr, or None if unreadable."""
    try:
        return program.getMemory().getInt(addr) & 0xFFFFFFFF
    except unreadable():
        return None


def step(addr, count):
    """The address `count` bytes on (back, when negative), or None outside the space."""
    try:
        return addr.add(count) if count >= 0 else addr.subtract(-count)
    except outside_the_space():
        return None


def pseudo_disassembler(program):
    """A disassembler that decodes at an address without changing the program."""
    from ghidra.app.util import PseudoDisassembler
    return PseudoDisassembler(program)


def decode(pseudo, addr):
    """The instruction at addr, or None where the bytes are not one."""
    try:
        return pseudo.disassemble(addr)
    except undecodable():
        return None
