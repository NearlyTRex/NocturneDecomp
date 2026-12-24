# Parallel processing classes for pseudocode export
# Provides thread-local decompiler interfaces and function processing workers
#
# Architecture: Workers do ALL Java-heavy operations (runs in parallel),
# main thread handles Python-only processing (avoids GIL contention).

import time
import threading
from ghidra.app.decompiler import DecompInterface
from ghidra.app.decompiler import DecompileOptions

# Import Java-heavy functions for workers
from ghidra_annotations.annotations.pseudocode.decompiler import (
    decompile_function_raw, export_stack_frame
)
from ghidra_annotations.annotations.pseudocode.assembly import (
    generate_assembly_code_rich
)
from ghidra_annotations.annotations.pseudocode.functions import (
    get_function_xrefs, get_function_globals, get_function_calls,
    estimate_call_site_params
)
from ghidra_annotations.annotations.pseudocode.stack_patterns import (
    detect_stack_patterns_from_listing
)
from ghidra_annotations.annotations.pseudocode.pcode import (
    extract_function_pcode, apply_cfg_esp_tracking
)

# Default number of worker threads for parallel processing
# With the restructured approach (Java in workers, Python in main thread),
# we can use more threads since the GIL contention is minimized.
# Java operations via jpype/pyghidra release the GIL, so 10-12 threads
# work well on modern multi-core systems.
DEFAULT_NUM_THREADS = 12

# Batch size for processing results in main thread
# Larger batches reduce I/O overhead but use more memory
PROCESS_BATCH_SIZE = 100


def detect_ebp_frame(program_listing, func):
    """Detect if a function uses an EBP frame (can be used as anchor).

    Checks for prologue pattern (within first 10 instructions):
       push ebp
       mov ebp, esp  (immediately after push ebp)

    The push ebp / mov ebp, esp may not be the first instructions - some
    functions save other registers (push ebx, push esi, etc.) before setting
    up the frame.

    Once EBP is set to ESP, it remains stable throughout the function and
    can be used as an anchor for stack-relative addressing.

    Args:
        program_listing: The program's listing
        func: The function to check

    Returns:
        True if the function sets up an EBP frame, False otherwise
    """
    try:
        entry_point = func.getEntryPoint()
        instr = program_listing.getInstructionAt(entry_point)
        if not instr:
            return False

        # Scan first 10 instructions looking for "push ebp" followed by "mov ebp, esp"
        for _ in range(10):
            if not instr:
                break

            mnemonic = str(instr.getMnemonicString()).lower()

            # Check for "push ebp"
            if mnemonic == 'push' and instr.getNumOperands() >= 1:
                operand = str(instr.getDefaultOperandRepresentation(0)).lower()
                if operand == 'ebp':
                    # Check if next instruction is "mov ebp, esp"
                    next_instr = instr.getNext()
                    if next_instr:
                        next_mnemonic = str(next_instr.getMnemonicString()).lower()
                        if next_mnemonic == 'mov' and next_instr.getNumOperands() >= 2:
                            op1 = str(next_instr.getDefaultOperandRepresentation(0)).lower()
                            op2 = str(next_instr.getDefaultOperandRepresentation(1)).lower()
                            if op1 == 'ebp' and op2 == 'esp':
                                return True

            instr = instr.getNext()

        return False
    except Exception:
        return False


class DecompilerThreadLocal:
    """Thread-local storage for DecompInterface instances.

    Each worker thread gets its own decompiler interface to avoid
    thread-safety issues with the Ghidra decompiler.
    """

    def __init__(self, currentProgram):
        self.currentProgram = currentProgram
        self._local = threading.local()
        self._init_lock = threading.Lock()

    def get(self):
        """Get the thread-local DecompInterface, creating one if needed."""
        if hasattr(self._local, 'interface'):
            return self._local.interface
        with self._init_lock:
            if not hasattr(self._local, 'interface'):
                interface = DecompInterface()
                interface.setOptions(DecompileOptions())
                interface.openProgram(self.currentProgram)
                self._local.interface = interface
                with _open_interfaces_lock:
                    _open_interfaces.append(interface)
        return self._local.interface


# Every DecompInterface opened above owns a native decompiler process. Worker
# threads exit without closing theirs, so they are tracked here and disposed
# explicitly; otherwise each program in an --all-programs run leaks a pool.
_open_interfaces = []
_open_interfaces_lock = threading.Lock()


def dispose_decompilers():
    """Dispose every interface opened by DecompilerThreadLocal. Returns the count."""
    with _open_interfaces_lock:
        interfaces = list(_open_interfaces)
        del _open_interfaces[:]
    for interface in interfaces:
        try:
            interface.dispose()
        except Exception:
            pass
    return len(interfaces)


class DecompileResult:
    """Container for all Java-heavy operation results.

    Contains data from all Java-heavy operations (decompilation, assembly,
    xrefs, globals, calls, stack analysis, pcode). Python-only processing
    (transforms, JSON, file generation) is also performed in the worker
    (Option A) so it overlaps with other workers' Java-heavy time. The
    main thread only consumes `processed` and writes files.
    """
    __slots__ = [
        'success', 'error',
        'func', 'func_name', 'func_addr',
        'func_signature', 'func_addr_range', 'func_convention',
        'raw_decompiled_code', 'assembly_code', 'pcode_data',
        'func_xrefs', 'func_globals', 'func_calls',
        'stack_frame', 'stack_patterns_raw', 'param_estimates', 'vtable_info',
        'is_ebp_frame',
        'decompile_time', 'assembly_time', 'metadata_time', 'pcode_time',
        'processed', 'process_error', 'process_time'
    ]

    def __init__(self):
        self.success = False
        self.error: str | None = None
        self.func = None
        self.func_name = ""
        self.func_addr = ""
        self.func_signature = ""
        self.func_addr_range = None
        self.func_convention = ""
        self.raw_decompiled_code = ""
        self.assembly_code = ""
        self.pcode_data = []
        self.func_xrefs = []
        self.func_globals = []
        self.func_calls = []
        self.stack_frame: dict | None = None
        self.stack_patterns_raw = []
        self.param_estimates = None
        self.vtable_info = None
        self.is_ebp_frame = False
        self.decompile_time = 0.0
        self.assembly_time = 0.0
        self.metadata_time = 0.0
        self.pcode_time = 0.0
        self.processed = None
        self.process_error: str | None = None
        self.process_time = 0.0


class DecompileWorker:
    """Worker that does ALL Java-heavy operations AND Python post-processing.

    This worker performs all operations that involve Java/Ghidra API calls
    (GIL released during JVM calls) and then runs the Python-only
    post-processing (transforms, suspect detection, output content build) in
    the same task. Because the GIL is released during sibling workers' JVM
    calls, the per-task Python work overlaps with other workers' Java work,
    so wall-clock for the post-decompile phase shrinks substantially.

    The main thread only consumes `result.processed` and writes files.
    """

    def __init__(self, func, currentProgram, decompiler_tls,
                 symbol_table, reference_manager, program_listing,
                 string_map, global_symbols, vtable_data=None, switch_targets=None,
                 noreturn_addrs=None, func_conventions=None,
                 pseudocode_src_dir=None, constants_map=None,
                 global_interval_map=None, address_interval_map=None):
        self.func = func
        self.currentProgram = currentProgram
        self.decompiler_tls = decompiler_tls
        self.symbol_table = symbol_table
        self.reference_manager = reference_manager
        self.program_listing = program_listing
        self.string_map = string_map
        self.global_symbols = global_symbols
        self.vtable_data = vtable_data
        self.switch_targets = switch_targets
        self.noreturn_addrs = noreturn_addrs
        self.func_conventions = func_conventions
        # Inputs for in-worker post-processing (Option A).
        self.pseudocode_src_dir = pseudocode_src_dir
        self.constants_map = constants_map
        self.global_interval_map = global_interval_map
        self.address_interval_map = address_interval_map

    def __call__(self):
        """Execute all Java-heavy operations and return results."""
        result = DecompileResult()
        try:
            func = self.func
            result.func = func
            result.func_name = func.getName()
            result.func_addr = str(func.getEntryPoint())
            result.func_signature = func.getPrototypeString(True, False)
            result.func_addr_range = func.getBody()
            result.func_convention = func.getCallingConventionName()

            # Get thread-local decompiler interface
            interface = self.decompiler_tls.get()

            # === JAVA-HEAVY: Decompilation (GIL released during JVM call) ===
            decompile_start = time.time()
            result.raw_decompiled_code = decompile_function_raw(
                interface, func, self.symbol_table, self.string_map, timeout=60)
            result.decompile_time = time.time() - decompile_start

            # Extract actual signature from decompiled code (more accurate than getPrototypeString)
            from ghidra_annotations.annotations.pseudocode.decompiler import extract_signature_from_decompiled_code
            extracted_sig = extract_signature_from_decompiled_code(result.raw_decompiled_code)
            if extracted_sig:
                result.func_signature = extracted_sig

            # === JAVA-HEAVY: Assembly generation (GIL released during JVM calls) ===
            assembly_start = time.time()
            result.assembly_code = generate_assembly_code_rich(
                self.currentProgram, func, self.symbol_table, self.reference_manager,
                self.program_listing, self.string_map, self.global_symbols)
            result.assembly_time = time.time() - assembly_start

            # === JAVA-HEAVY: Get globals early (needed for ESP tracking) ===
            result.func_globals = get_function_globals(self.currentProgram, func)

            # === JAVA-HEAVY: P-code extraction (GIL released during JVM calls) ===
            pcode_start = time.time()
            result.pcode_data = extract_function_pcode(self.currentProgram, func)
            # Apply CFG-aware ESP tracking to resolve ESP values across branches
            # Pass func_conventions and func_globals for CALLIND stdcall handling
            apply_cfg_esp_tracking(result.pcode_data, self.switch_targets, self.noreturn_addrs,
                                   self.func_conventions, result.func_globals)
            result.pcode_time = time.time() - pcode_start

            # === JAVA-HEAVY: Function metadata (xrefs, calls) ===
            metadata_start = time.time()
            result.func_xrefs = get_function_xrefs(self.currentProgram, func)
            result.func_calls = get_function_calls(self.currentProgram, func)
            result.stack_frame = export_stack_frame(func)
            result.is_ebp_frame = detect_ebp_frame(self.program_listing, func)
            result.stack_patterns_raw = detect_stack_patterns_from_listing(
                self.program_listing, func)
            # Parameter estimation is optional - don't fail function if it errors
            try:
                param_result = estimate_call_site_params(
                    self.currentProgram, func, self.vtable_data)
                # Extract vtable_info to top level (it's function metadata, not param-specific)
                if param_result and 'vtable_info' in param_result:
                    result.vtable_info = param_result.pop('vtable_info')
                result.param_estimates = param_result
            except Exception:
                result.param_estimates = None
            result.metadata_time = time.time() - metadata_start

            result.success = True
        except Exception as e:
            result.error = str(e)
            result.success = False
            return result

        # === PYTHON-ONLY: Post-processing (transforms, suspects, output build) ===
        # Runs in the worker so it overlaps with other workers' Java time.
        # Lazy-imported to avoid a parallel.py <-> exporter.py circular import.
        if self.pseudocode_src_dir is not None and self.constants_map is not None:
            try:
                from ghidra_annotations.annotations.pseudocode.exporter import (
                    process_python_only,
                )
                process_start = time.time()
                result.processed = process_python_only(
                    result, self.pseudocode_src_dir, self.constants_map,
                    self.global_interval_map, self.address_interval_map)
                result.process_time = time.time() - process_start
            except Exception as e:
                result.process_error = str(e)
        return result
