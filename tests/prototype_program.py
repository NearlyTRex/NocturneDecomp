# Local imports
from ghidra_fake import JavaException
import ghidra_fake
import ghidra_program as gp

# A few data types, and a function whose prototype Ghidra can refuse, for the
# scripts that write prototypes

INT = ghidra_fake.DataType("int", 4)
CHAR = ghidra_fake.DataType("char", 1)
CBOX = ghidra_fake.DataType("CBox", 8, category = "/Nocturne/Struct")


def dtm():
    return gp.DataTypeManager([INT, CHAR, CBOX])


class Func(gp.Function):
    """A function whose prototype Ghidra can refuse, or accept and leave unreadable."""

    def __init__(self, name, entry, reject = False, breaks = False, stuck = False, custom_raises = False,
                 strip_raises = False, rename_raises = False):
        super().__init__(name, gp.Address(entry))
        self.reject, self.breaks, self.stuck = reject, breaks, stuck
        self.custom_raises, self.strip_raises, self.rename_raises = custom_raises, strip_raises, rename_raises
        self.broken = False
        self.updates = []

    def getProgram(self):
        return None

    def getSignature(self):
        if self.broken:
            raise JavaException("storage half-assigned")
        return self.name

    def setCustomVariableStorage(self, value):
        if self.custom_raises:
            raise JavaException("custom storage")
        super().setCustomVariableStorage(value)

    def setName(self, name, source):
        if self.rename_raises:
            raise JavaException("duplicate name")
        super().setName(name, source)

    def updateFunction(self, convention, ret, params, update_type, force, source):
        self.updates.append((convention, list(params), source))
        if not params:  # make_readable stripping the prototype
            if self.strip_raises:
                raise JavaException("strip")
            self.broken = self.stuck
            return
        if self.reject:
            self.broken = self.breaks
            raise ghidra_fake.IllegalArgumentException("no storage for ST0")
        super().updateFunction(convention, ret, params, update_type, force, source)
        self.broken = self.breaks
