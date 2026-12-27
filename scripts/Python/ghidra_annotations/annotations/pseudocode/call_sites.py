# What the call sites of a function show of its parameters
# Reads the caller's instructions around each CALL: its stack cleanup, its PUSHes and its register loads

from collections import Counter


def _call_cleanup(add_esp, caller_func, listing):
    """The bytes an ADD ESP,N after a call removes as its arguments, or None if it is not a cleanup."""
    src = add_esp.getDefaultOperandRepresentation(1)
    try:
        val = int(src, 16) if src.lower().startswith('0x') else int(src)
    except (ValueError, TypeError):
        return None
    # Sanity cap: more than 64 args (256 bytes) is essentially never
    # a real call cleanup. The cap was 64 historically but Watcom
    # `REP MOVSD`-based struct pass-by-value can legitimately push
    # large structs (e.g. 2x SRenderVertex = 96 bytes for
    # `clipAndDrawLine2D`/`3D`), so allow up to 256.
    if val > 256 or _could_undo_frame(add_esp, val, caller_func, listing):
        return None
    return val


def _scan_forward_for_add_esp(listing, call_addr, caller_func):
    """Scan forward from a CALL instruction for ADD ESP,N to determine stack cleanup.

    For __cdecl functions, the caller cleans the stack with ADD ESP,N after the call.
    This gives us the exact number of stack bytes used for parameters, including any
    early-pushed params that were pushed before intervening calls.

    Args:
        listing: Program listing
        call_addr: Address of the CALL instruction
        caller_func: The function containing the call

    Returns:
        Number of stack bytes cleaned, or None if no ADD ESP found
    """
    caller_body = caller_func.getBody()
    call_instr = listing.getInstructionAt(call_addr)
    if not call_instr:
        return None

    current_instr = call_instr.getNext()
    instructions_checked = 0
    max_forward = 15  # ADD ESP is usually within a few instructions

    while current_instr and instructions_checked < max_forward:
        if not caller_body.contains(current_instr.getAddress()):
            break

        mnemonic = current_instr.getMnemonicString().upper()
        instructions_checked += 1

        # Found ADD ESP,N
        if mnemonic == 'ADD' and current_instr.getDefaultOperandRepresentation(0).upper() == 'ESP':
            return _call_cleanup(current_instr, caller_func, listing)

        # Stop if we hit another CALL, RET, PUSH, or any branch, conditional or
        # not (meaning cleanup didn't happen immediately — could be batched or
        # callee-cleaned, or we'd be crossing into an unrelated basic block).
        if mnemonic in ('CALL', 'RET', 'RETN', 'PUSH') or mnemonic.startswith('J'):
            break

        current_instr = current_instr.getNext()

    return None


def _could_undo_frame(add_esp, added, func, listing):
    """Whether this `ADD ESP,added` could undo the function's own stack frame.

    `SUB ESP,N ; ... ; CALL X ; ... ; ADD ESP,N ; RET` passes X nothing. (See
    `generateRandomValue`, `invertTransformMatrix`.) That takes a RET/RETN/POP
    after it, and an ADD no smaller than the frame; any other is cleaning up
    arguments. The frame is the function's first `SUB ESP,N`: a later one makes
    room for an argument, as for a double. A SUB of anything but a plain number
    could be of any size.
    """
    after = add_esp.getNext()
    if not after or after.getMnemonicString().upper() not in ('RET', 'RETN', 'POP'):
        return False
    for instr in listing.getInstructions(func.getBody(), True):
        if instr.getMnemonicString().upper() != 'SUB':
            continue
        if (instr.getDefaultOperandRepresentation(0) or '').upper() != 'ESP':
            continue
        try:
            return added >= int(instr.getDefaultOperandRepresentation(1), 0)
        except (ValueError, TypeError):
            return True
    return False


_CALLEE_SAVED_REGS = ('EBX', 'ESI', 'EDI', 'EBP')


def _get_caller_prologue_save_regs(caller_func, listing):
    """Return the set of callee-saved registers the caller spills as prologue.

    Combines two sources:
    - Entry-PUSH chain: PUSHes of EBX/ESI/EDI/EBP at the function's first
      instruction, walked forward until any non-PUSH-of-callee-saved-reg.
    - Pre-RET POP chain: POPs of those same regs immediately before each RET
      in the function, walked backward.

    The pre-RET source catches *deferred prologues* — functions whose entry
    starts with a CMP/branch and only spills callee-saved regs at a later
    basic-block landing (e.g. `reinitializeGraphicsSystem` does
    `CMP ; JNZ LAB ; RET ; LAB: PUSH EDI ; PUSH ESI ; PUSH EBX ; ...`).
    Without the epilogue check, the entry walk sees CMP and stops empty,
    so the deferred PUSHes look like real arg pushes to backward scans.

    Returns:
        Set of register names (upper-case strings) that are spilled at
        prologue and restored at epilogue. Used to filter out prologue-spill
        PUSHes from the per-callsite arg estimate.
    """
    saves = set()
    callee_saved = set(_CALLEE_SAVED_REGS)

    # Source 1: entry-PUSH chain.
    instr = listing.getInstructionAt(caller_func.getEntryPoint())
    while instr:
        mnemonic = instr.getMnemonicString().upper()
        if mnemonic != 'PUSH':
            break
        operand = instr.getDefaultOperandRepresentation(0)
        if not operand:
            break
        op_upper = operand.upper()
        if op_upper not in callee_saved:
            break
        saves.add(op_upper)
        instr = instr.getNext()

    # Source 2: any POP of a callee-saved register anywhere in the function.
    # Watcom emits epilogue POPs interleaved with the return-value setup
    # (e.g. `POP EBX ; POP ESI ; MOV EAX,1 ; POP EBP ; POP EDI ; RET`),
    # so a strict pre-RET-POP-chain walk breaks at the MOV and misses the
    # earlier POPs. Since callee-saved POPs in compiled code are virtually
    # always epilogue restores of values the function spilled, scanning the
    # whole body catches deferred prologues without false positives.
    body = caller_func.getBody()
    addr_iter = body.getAddresses(True)
    for addr in addr_iter:
        ri = listing.getInstructionAt(addr)
        if not ri:
            continue
        if ri.getMnemonicString().upper() != 'POP':
            continue
        pop_op = ri.getDefaultOperandRepresentation(0)
        if pop_op:
            pu = pop_op.upper()
            if pu in callee_saved:
                saves.add(pu)

    return saves


def _compute_declared_stack_bytes(params):
    """Compute the expected stack bytes from declared parameter types.

    Only counts stack parameters (skips register params like ESI in __stack_esi).
    Each stack parameter takes at least 4 bytes (dword-aligned).
    Doubles and long longs take 8 bytes.

    Args:
        params: List of Ghidra Parameter objects

    Returns:
        Total expected stack bytes
    """
    total = 0
    for param in params:
        # Skip register parameters (e.g. ESI in __stack_esi conventions)
        if param.isRegisterVariable():
            continue
        size = param.getDataType().getLength()
        # Stack params are dword-aligned (minimum 4 bytes)
        aligned_size = max(4, ((size + 3) // 4) * 4)
        total += aligned_size
    return total


def _call_site_estimate(method, stack_params=0, reg_params=(), instructions_analyzed=0):
    """What a call site shows of its callee's parameters, each stack one a dword."""
    return {
        'estimated_params': len(reg_params) + stack_params,
        'reg_params': sorted(reg_params),
        'stack_params': stack_params,
        'stack_bytes': stack_params * 4,
        'method': method,
        'instructions_analyzed': instructions_analyzed
    }


def _ends_prologue(instr, mnemonic):
    """Whether this instruction comes after a prologue's register saves.

    `SUB ESP,N` makes the frame, `AND ESP,0xfffffff8` aligns it for doubles
    (Watcom's) and `MOV EBP,ESP` sets the frame pointer.
    """
    dest = (instr.getDefaultOperandRepresentation(0) or '').upper()
    if mnemonic in ('SUB', 'AND'):
        return dest == 'ESP'
    if mnemonic == 'MOV':
        return dest == 'EBP' and (instr.getDefaultOperandRepresentation(1) or '').upper() == 'ESP'
    return False


# FPU register conventions don't use stack for params
FPU_REG_CONVENTIONS = {'__fpustack', '__fpustack_safe', '__fpureg', '__fpureg_safe',
                       '__fpu_thunk'}
NO_PARAM_CONVENTIONS = {'__mathinternal', '__stk_probe'}
# Default Watcom register-param order: EAX, EDX, EBX, ECX.
WATCOM_REG_PARAMS = {'EAX', 'EDX', 'EBX', 'ECX', 'eax', 'edx', 'ebx', 'ecx'}
# Per-convention register set. Conventions not listed here use
# WATCOM_REG_PARAMS when register-params are enabled. Each entry maps a
# convention to the registers it loads parameters into BEFORE the CALL.
# Without this mapping, call-site analysis for these conventions misses
# the register loads and reports spurious param-count mismatches.
CONVENTION_REG_PARAMS = {
    '__esi': {'ESI'},
    '__edx': {'EDX'},
    '__edi_esi_ebx': {'EDI', 'ESI', 'EBX'},
    '__stack_esi': {'ESI'},
    '__stack2_esi': {'ESI'},
    '__stack3_esi': {'ESI'},
    '__stack4_esi': {'ESI'},
    '__stack5_esi': {'ESI'},
    '__stackdbl_esi': {'ESI'},
    '__stack_esi_edi': {'ESI', 'EDI'},
    '__stack2_esi_edi': {'ESI', 'EDI'},
}
# Conventions where the CALLER cleans up with ADD ESP (extrapop="unknown")
CALLER_CLEANUP_CONVENTIONS = {'__cdecl', '__crtmath', '__fastcall',
                              '__stack_esi', '__stackdbl_esi', '__stack2_esi', '__stack3_esi',
                              '__stack4_esi', '__stack5_esi',
                              '__stack_esi_edi', '__stack2_esi_edi',
                              None, 'unknown', ''}


def _param_registers(calling_convention, uses_register_params):
    """The registers a call of this convention may load parameters into.

    A convention of its own registers comes before the default Watcom ones.
    """
    if calling_convention in CONVENTION_REG_PARAMS:
        return CONVENTION_REG_PARAMS[calling_convention]
    return WATCOM_REG_PARAMS if uses_register_params else set()


class _PushScan:
    """The PUSHes and register loads before a CALL, read from the CALL backwards.

    A PUSH of a register the caller saves in its prologue is not an argument when
    it belongs to the run of them the scan ends on, each register once: that run is
    the prologue, entered late in functions that branch first. Any other
    instruction breaks the run, as an argument usually has a load before its PUSH.
    """

    def __init__(self, prologue_regs, reg_set):
        self.prologue_regs = prologue_regs
        self.reg_set = reg_set
        self.reg_params = set()
        self.instructions = 0
        self.pushes = 0
        self.prologue_run = set()
        # POPs passed on the way back whose PUSH is still to come: that pair saved
        # a register before the call (`PUSH EBX ; XOR EBX,EBX ; ... ; POP EBX`)
        self.unmatched_pops = 0

    @property
    def stack_params(self):
        return self.pushes - len(self.prologue_run)

    def push(self, instr):
        if self.unmatched_pops:
            self.unmatched_pops -= 1
            self.prologue_run = set()
            return
        self.pushes += 1
        operand = (instr.getDefaultOperandRepresentation(0) or '').upper()
        if operand in self.prologue_regs and operand not in self.prologue_run:
            self.prologue_run.add(operand)
        else:
            self.prologue_run = set()

    def step(self, instr, mnemonic):
        if mnemonic == 'PUSH':
            self.push(instr)
            return
        self.prologue_run = set()
        if mnemonic == 'POP':
            self.unmatched_pops += 1
        loaded = _loaded_param_register(instr, mnemonic, self.reg_set)
        if loaded:
            self.reg_params.add(loaded)


def _ends_push_scan(instr, mnemonic, caller_entry):
    """Whether nothing from this instruction back can be an argument of the call after it."""
    if mnemonic in _BLOCK_ENDS or _ends_prologue(instr, mnemonic) or instr.getAddress() == caller_entry:
        return True
    # A jump that is itself jumped to starts a block: pushes before it
    # belong to only one of the ways here
    return mnemonic.startswith('J') and any(
        r.getReferenceType().isJump() for r in instr.getReferenceIteratorTo())


def _count_pushes(listing, call_addr, caller_func, reg_set):
    """The estimate of a call site without a stack cleanup, by the PUSHes before the CALL."""
    scan = _PushScan(_get_caller_prologue_save_regs(caller_func, listing), reg_set)
    for instr, mnemonic in _instructions_before(listing, call_addr, caller_func):
        scan.instructions += 1
        if _ends_push_scan(instr, mnemonic, caller_func.getEntryPoint()):
            break
        scan.step(instr, mnemonic)
    return _call_site_estimate('push_count', scan.stack_params, scan.reg_params, scan.instructions)


def analyze_call_site(listing, call_addr, caller_func, uses_register_params=True,
                      calling_convention=None):
    """Analyze a single call site to estimate parameter count.

    Primary method: For __cdecl functions, scans FORWARD from the CALL for ADD ESP,N
    to determine the exact stack cleanup bytes. This naturally handles early-pushed
    parameters that were pushed before intervening function calls.

    Fallback method: Walks backward from the CALL counting PUSH instructions.

    Args:
        listing: Program listing
        call_addr: Address of the CALL instruction
        caller_func: The function containing the call
        uses_register_params: If True, count register params (Watcom).
                              If False, only count stack params (__cdecl/__stdcall).
        calling_convention: The calling convention name of the target function

    Returns:
        Dictionary with analysis results or None on failure
    """
    if calling_convention in FPU_REG_CONVENTIONS:
        return _call_site_estimate('fpu_register')
    if calling_convention in NO_PARAM_CONVENTIONS:
        return _call_site_estimate('no_params')

    reg_set = _param_registers(calling_convention, uses_register_params)
    # The cleanup is the most reliable: it covers the parameters pushed early, too
    if calling_convention in CALLER_CLEANUP_CONVENTIONS:
        stack_bytes = _scan_forward_for_add_esp(listing, call_addr, caller_func)
        if stack_bytes is not None and stack_bytes > 0:
            return _call_site_estimate('add_esp', stack_bytes // 4, _scan_backward_for_reg_params(
                listing, call_addr, caller_func, reg_set))

    if not listing.getInstructionAt(call_addr):
        return None
    return _count_pushes(listing, call_addr, caller_func, reg_set)


def _instructions_before(listing, call_addr, caller_func):
    """(instruction, mnemonic) of the caller's up to 30 instructions before a CALL, the nearest first."""
    caller_body = caller_func.getBody()
    call_instr = listing.getInstructionAt(call_addr)
    instr = call_instr.getPrevious() if call_instr else None
    for _ in range(30):
        if not instr or not caller_body.contains(instr.getAddress()):
            return
        yield instr, instr.getMnemonicString().upper()
        instr = instr.getPrevious()


def _scan_backward_for_reg_params(listing, call_addr, caller_func, reg_set):
    """Scan backward from CALL to find register parameter setup.

    Args:
        listing: Program listing
        call_addr: Address of the CALL instruction
        caller_func: The function containing the call
        reg_set: Set of register names to look for

    Returns:
        Set of register names found as parameters
    """
    found = set()
    for instr, mnemonic in _instructions_before(listing, call_addr, caller_func):
        if mnemonic in _BLOCK_ENDS:
            break
        found.add(_loaded_param_register(instr, mnemonic, reg_set))
    return found - {None}


# What a scan back from a CALL stops at
_BLOCK_ENDS = ('CALL', 'RET', 'RETN', 'JMP')
_REG_LOADS = ('MOV', 'LEA', 'XOR', 'MOVSX', 'MOVZX')


def _loaded_param_register(instr, mnemonic, reg_set):
    """The register of `reg_set` this instruction loads, upper-case, or None.

    The destination must be the register itself: EDI is not EDX, EBP is not
    EBX and ESP is not ESI, though each shares the first two letters.
    """
    if mnemonic not in _REG_LOADS:
        return None
    dest = (instr.getDefaultOperandRepresentation(0) or '').upper()
    return dest if dest in {reg.upper() for reg in reg_set} else None


# Conventions that pass every parameter on the stack
STACK_ONLY_CONVENTIONS = {'__watcallStack', '__stdcall', '__cdecl', '__syscall', '__crtmath', '__thiscall'}


def _vtable_info(function, vtable_data):
    """The vtable slots that hold a function, the first five listed, or None when none does."""
    func_addr = str(function.getEntryPoint()).lower().replace('0x', '')
    entries = (vtable_data or {}).get('func_to_vtables', {}).get(func_addr, [])
    if not entries:
        return None
    return {
        'in_vtable': True,
        'vtable_count': len(entries),
        'entries': [{'class_name': e.get('class_name', 'Unknown'),
                     'vtable_addr': e.get('vtable_addr', ''),
                     'offset': e.get('offset', 0)} for e in entries[:5]]
    }


def _direct_call_sites(current_program, function, uses_register_params):
    """The estimates of up to 50 of the calls other functions make to this one."""
    listing = current_program.getListing()
    func_manager = current_program.getFunctionManager()
    call_sites = []
    for ref in current_program.getReferenceManager().getReferencesTo(function.getEntryPoint()):
        if len(call_sites) >= 50:
            break
        from_addr = ref.getFromAddress()
        caller_func = func_manager.getFunctionContaining(from_addr) if ref.getReferenceType().isCall() else None
        if not caller_func or caller_func == function:
            continue
        site_info = analyze_call_site(listing, from_addr, caller_func, uses_register_params,
                                      function.getCallingConventionName())
        if site_info:
            site_info['caller'] = caller_func.getName()
            site_info['call_addr'] = str(from_addr)
            site_info['call_type'] = 'direct'
            call_sites.append(site_info)
    return call_sites


def _confidence(matches_declared, sites, agreement):
    """How far to trust an estimate that this share of the call sites agrees on."""
    strong = sites >= 3 and agreement >= 0.9
    fair = sites >= 2 and agreement >= 0.7
    if matches_declared:
        return 'high' if strong or fair else 'medium'
    if strong:
        return 'high'
    return 'medium' if fair else 'low'


def _most_common_estimate(call_sites, declared_params, declared_stack_bytes):
    """What most call sites pass, and whether the declaration agrees with it.

    The same stack bytes agree whatever the counts: a double or a struct takes
    several slots.
    """
    estimated, agreeing = Counter(site['estimated_params'] for site in call_sites).most_common(1)[0]
    stack_params = Counter(site['stack_params'] for site in call_sites
                           if site['estimated_params'] == estimated).most_common(1)[0][0]
    matches = estimated == declared_params or stack_params * 4 == declared_stack_bytes
    return {
        'estimated_params': estimated,
        'confidence': _confidence(matches, len(call_sites), agreeing / len(call_sites)),
        'matches_declared': matches,
    }


def estimate_call_site_params(current_program, function, vtable_data=None):
    """Estimate parameter counts by analyzing call sites to this function.

    For Watcom register calling convention, parameters are passed in:
    - Registers: EAX, EDX, EBX, ECX (first 4 params)
    - Stack: Additional params via PUSH

    For __cdecl/__stdcall, all parameters are passed via PUSH on the stack.

    Optionally includes vtable membership info if vtable_data is provided.
    Note: Indirect caller detection is done in a second pass by vtable_calls.py.

    Args:
        current_program: The Ghidra program
        function: The function to analyze
        vtable_data: Optional vtable lookup data from load_vtable_data()

    Returns:
        Dictionary with parameter estimation results, optionally including vtable info
    """
    params = function.getParameters() or ()
    calling_convention = function.getCallingConventionName()
    if calling_convention in NO_PARAM_CONVENTIONS or calling_convention in FPU_REG_CONVENTIONS:
        # Their parameters aren't visible in assembly
        result = {
            'declared_params': len(params),
            'estimated_params': len(params),
            'call_site_count': 0,
            'confidence': 'skipped',
            'call_sites': [],
            'skip_reason': 'fpu_or_no_param_convention'
        }
    else:
        declared_stack_bytes = _compute_declared_stack_bytes(params)
        call_sites = _direct_call_sites(current_program, function, calling_convention not in STACK_ONLY_CONVENTIONS)
        result = {
            'declared_params': len(params),
            'estimated_params': len(params),
            'declared_stack_bytes': declared_stack_bytes,
            'call_site_count': len(call_sites),
            'confidence': 'unknown',
            # Without a call site nothing speaks against the declaration
            'matches_declared': True,
            'call_sites': call_sites[:10]
        }
        if call_sites:
            result.update(_most_common_estimate(call_sites, len(params), declared_stack_bytes))

    vtable_info = _vtable_info(function, vtable_data)
    if vtable_info:
        result['vtable_info'] = vtable_info
    return result
