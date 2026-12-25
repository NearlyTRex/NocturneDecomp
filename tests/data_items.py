# Data types and small programs that hold data items, for the tests of their C initializers

# Imports
import struct

# Local imports
from ghidra_annotations.annotations.pseudocode import globals as gl
import ghidra_fake
import ghidra_program

Address = ghidra_fake.Address
BuiltIn = ghidra_fake.BuiltInDataType
Pointer = ghidra_fake.PointerDataType
Array = ghidra_fake.ArrayDataType
Struct = ghidra_fake.StructureDataType
Union = ghidra_fake.UnionDataType
Typedef = ghidra_fake.TypedefDataType
INT = BuiltIn("int", 4)
UINT = BuiltIn("uint", 4)
CHAR = BuiltIn("char", 1)
UNREADABLE = object()


def packed(fmt, *values):
    """The little-endian bytes of values in struct's format: packed("ii", 1, -1)."""
    return list(struct.pack("<" + fmt, *values))


class World:
    """A program holding data items, each in a memory block of its own, and what extraction makes of them."""

    def __init__(self):
        self.program = ghidra_program.Program()
        self.next = 0x630000

    def label(self, address, name):
        self.program.symbol_table.createLabel(Address(address), name, "USER_DEFINED")

    def add(self, data_type, data = None, value = None, name = "g_x"):
        """An item at the next address: data its bytes (zeros by default, UNREADABLE for none)."""
        address = self.next
        self.next += 0x1000
        if name:
            self.label(address, name)
        if data is not UNREADABLE:
            raw = bytes(data) if data is not None else bytes(data_type.getLength())
            self.program.memory.add_block("data", address, raw.ljust(data_type.getLength(), b"\0"))
        self.program.listing.add_data(address, data_type, value)
        return address

    def string(self, address, text):
        self.program.listing.add_data(address, ghidra_fake.TerminatedStringDataType(), text)

    def extract(self, **kwargs):
        globals_list, constants = gl.extract_globals_and_constants(self.program, **kwargs)
        return {e["name"]: ("global", e) for e in globals_list} | {e["name"]: ("constant", e) for e in constants}


def entry(data_type, data = None, value = None, name = "g_x", world = None, **kwargs):
    world = world or World()
    world.add(data_type, data, value, name)
    return world.extract(**kwargs)[gl.sanitize_c_identifier(name)][1]


def initializer(*args, **kwargs):
    return entry(*args, **kwargs)["initializer"]


def program(*labels, functions = (), blocks = (), types = ()):
    """A program with labels [(address, name)], functions [(address, name)], memory and data types."""
    prog = ghidra_program.Program()
    for address, name in labels:
        prog.symbol_table.createLabel(Address(address), name, "USER_DEFINED")
    for address, name in functions:
        prog.function_manager.add(name, address)
    for start, data in blocks:
        prog.memory.add_block("ram", start, data)
    prog.data_type_manager.add(*types)
    return prog


def le(*values, size = 4):
    return list(b"".join(v.to_bytes(size, "little", signed = v < 0) for v in values))


def floats(*values, fmt = "<f"):
    return list(b"".join(struct.pack(fmt, v) for v in values))
