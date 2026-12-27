"""The general registers of 32-bit x86, and which of them an instruction writes."""

GENERAL_REGISTERS = {'EAX', 'EBX', 'ECX', 'EDX', 'ESI', 'EDI', 'EBP'}

# The register each 16- or 8-bit part belongs to; a write to a part changes the whole
SUB_REGISTERS = {
    'AX': 'EAX', 'AL': 'EAX', 'AH': 'EAX', 'BX': 'EBX', 'BL': 'EBX', 'BH': 'EBX',
    'CX': 'ECX', 'CL': 'ECX', 'CH': 'ECX', 'DX': 'EDX', 'DL': 'EDX', 'DH': 'EDX',
    'SI': 'ESI', 'DI': 'EDI', 'BP': 'EBP',
}

# Mnemonics whose first operand is read, not written
READ_ONLY = {'CMP', 'TEST', 'PUSH', 'CALL', 'RET', 'NOP'}

# Registers an instruction writes without naming them
IMPLICIT_WRITES = {
    'CDQ': ('EDX',), 'MUL': ('EAX', 'EDX'), 'DIV': ('EAX', 'EDX'), 'IDIV': ('EAX', 'EDX'),
    'STOSD': ('EDI', 'ECX'), 'MOVSD': ('ESI', 'EDI', 'ECX'), 'MOVSB': ('ESI', 'EDI', 'ECX'),
}


def whole_register(name):
    """The general register a name stands for or is a part of (al -> EAX), or None."""
    name = name.strip().upper()
    return name if name in GENERAL_REGISTERS else SUB_REGISTERS.get(name)


def written_register(ops):
    """The general register that an instruction's first operand is, or is a part of, or None."""
    return whole_register(ops.split(',')[0])
