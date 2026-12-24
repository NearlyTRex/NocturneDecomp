# What Ghidra's Script Manager puts in a menu script's globals
from generic.jar import ResourceFile
from ghidra.program.model.address import Address
from ghidra.program.model.listing import Program
from ghidra.program.util import ProgramSelection

currentProgram: Program
currentAddress: Address
currentSelection: ProgramSelection | None

def getSourceFile() -> ResourceFile: ...
