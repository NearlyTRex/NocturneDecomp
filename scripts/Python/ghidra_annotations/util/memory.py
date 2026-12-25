from ghidra.program.model.address import AddressOutOfBoundsException, AddressSet
from ghidra.program.disassemble import Disassembler
from ghidra.util.task import TaskMonitor

def get_pointer_size(current_program):
    return current_program.getLanguage().getDefaultSpace().getPointerSize()

def read_pointer_at_address(current_program, addr):

    # Get pointer size
    pointer_size = get_pointer_size(current_program)

    # Check direct values
    memory = current_program.getMemory()
    if pointer_size == 4:
        value = memory.getInt(addr) & 0xFFFFFFFF
    elif pointer_size == 8:
        value = memory.getLong(addr)
    else:
        return None

    # Handle null pointers
    if value == 0:
        return None

    # Create address
    addr_factory = current_program.getAddressFactory()
    return addr_factory.getAddress("0x%x" % value)

def parse_address(current_program, addr_str):

    # Skip invalid address
    if not addr_str:
        return None

    # Try different address formats, in order: as-is, with a 0x prefix, as a hex
    # offset in the default space, and qualified with the default space's name
    addr_factory = current_program.getAddressFactory()
    default_space = addr_factory.getDefaultAddressSpace()
    attempts = [lambda: addr_factory.getAddress(addr_str)]
    if not addr_str.lower().startswith("0x"):
        attempts.append(lambda: addr_factory.getAddress("0x" + addr_str))
    attempts.append(lambda: default_space.getAddress(int(addr_str, 16)))
    attempts.append(lambda: addr_factory.getAddress(default_space.getName() + ":" + addr_str))
    for attempt in attempts:
        try:
            addr = attempt()
        except (ValueError, AddressOutOfBoundsException):
            continue
        if addr:
            return addr
    return None

def get_addr_obj(current_program, addr_str, validate_memory = True):

    # Skip invalid address
    if not addr_str:
        return None

    # Parse the address
    addr = parse_address(current_program, addr_str)
    if not addr:
        return None

    # No memory validation is needed
    if not validate_memory:
        return addr

    # Return address
    return addr if current_program.getMemory().contains(addr) else None

def is_addr_disassembled(current_program, addr_obj):
    instruction = current_program.getListing().getInstructionAt(addr_obj)
    return instruction is not None

def disassemble_at_addr(current_program, start_addr_obj, end_addr_obj, follow_flow = True):

    # Clear any existing data at this location
    listing = current_program.getListing()
    code_unit = listing.getCodeUnitAt(start_addr_obj)
    if code_unit and code_unit.isDefined():
        listing.clearCodeUnits(start_addr_obj, end_addr_obj, False)

    # Get disassembler
    disassembler = Disassembler.getDisassembler(
        current_program,
        TaskMonitor.DUMMY,
        None)

    # Perform disassembly
    address_set = AddressSet(start_addr_obj, end_addr_obj)
    disasm_result = disassembler.disassemble(address_set, None, follow_flow)
    return disasm_result and not disasm_result.isEmpty()
