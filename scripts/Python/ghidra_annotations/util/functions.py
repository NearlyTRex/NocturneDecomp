def is_function_address(current_program, addr):

    # Check address
    if not addr:
        return False

    # Check if address is in memory
    memory = current_program.getMemory()
    if not memory.contains(addr):
        return False

    # Check if there's a function at this address
    function_manager = current_program.getFunctionManager()
    function = function_manager.getFunctionAt(addr)
    if function:
        return True

    # Check if there's a function entry point at this address
    ref_manager = current_program.getReferenceManager()
    refs_to = ref_manager.getReferencesTo(addr)
    for ref in refs_to:
        ref_type = ref.getReferenceType()
        if ref_type.isCall():
            return True

    # Check for function-like patterns
    listing = current_program.getListing()
    instruction = listing.getInstructionAt(addr)
    if instruction:
        block = memory.getBlock(addr)
        if block and block.isExecute():
            if is_likely_function_prologue(instruction):
                return True
    return False

def is_likely_function_prologue(instruction):

    # Invalid instruction
    if not instruction:
        return False

    # Check for common prologue patterns like:
    # push ebp/rbp
    # mov ebp, esp / mov rbp, rsp
    # sub esp, X / sub rsp, X
    # enter X, Y
    mnemonic = instruction.getMnemonicString().lower()
    operands = [instruction.getDefaultOperandRepresentation(i).lower() for i in range(instruction.getNumOperands())]
    first, second = (operands + ["", ""])[:2]
    return (mnemonic == "enter"
            or (mnemonic == "push" and "bp" in first)
            or (mnemonic == "mov" and "bp" in first and "sp" in second)
            or (mnemonic == "sub" and "sp" in first and second != ""))

def get_function_name(current_program, addr):

    # Direct check for function name
    function_manager = current_program.getFunctionManager()
    function = function_manager.getFunctionAt(addr)
    if function:
        return function.getName()

    # Use symbol name
    symbol_table = current_program.getSymbolTable()
    symbols = symbol_table.getSymbols(addr)
    if symbols:
        return symbols[0].getName()

    # Fallback
    return "func_%s" % addr.toString()
