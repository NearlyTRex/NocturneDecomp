# ghidra-stubs' class, but for restrictedSet: Ghidra documents a null one as no restriction
from ghidra.framework.cmd import BackgroundCommand
from ghidra.program.model.address import Address, AddressSetView
from ghidra.program.model.listing import Program

class DisassembleCommand(BackgroundCommand[Program]):
    def __init__(self, start: Address | AddressSetView, restrictedSet: AddressSetView | None,
                 followFlow: bool = ...) -> None: ...
