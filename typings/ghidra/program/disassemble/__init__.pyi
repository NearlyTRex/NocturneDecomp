# ghidra-stubs' class, but for what Ghidra documents as null: no listener, and no restriction
from ghidra.program.model.address import Address, AddressSet, AddressSetView
from ghidra.program.model.listing import Program
from ghidra.util.task import TaskMonitor

class Disassembler:
    @staticmethod
    def getDisassembler(program: Program, monitor: TaskMonitor, listener: object | None) -> Disassembler: ...
    def disassemble(self, start: Address | AddressSetView, restrictedSet: AddressSetView | None,
                    doFollowFlow: bool = ...) -> AddressSet: ...
