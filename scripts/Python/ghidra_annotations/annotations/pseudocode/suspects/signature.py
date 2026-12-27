"""Suspects read off a function's signature and name: a parameter count its
callers disagree with, and functions known to use the stack in unusual ways."""


def _disputes_signature(param_estimates):
    """Whether the estimate of what the callers pass is evidence against the declared count."""
    declared = param_estimates.get('declared_params')
    estimated = param_estimates.get('estimated_params')
    # Need both values and at least one call site to compare
    if declared is None or estimated is None or not param_estimates.get('call_site_count', 0):
        return False
    # `matches_declared` accounts for multi-slot params (doubles, structs) and
    # register-passed ones. JSONs written before it was stored have only the
    # stack bytes to compare.
    if (declared == estimated or param_estimates.get('matches_declared', False)
            or estimated * 4 == param_estimates.get('declared_stack_bytes')):
        return False
    call_sites = param_estimates.get('call_sites', [])
    if estimated < declared:
        # One truncated `push_count` run is enough to drag the most common
        # estimate below the declared count: its scan hit a block boundary, a
        # prior CALL or the prologue before all the PUSHes. Any site that meets
        # the declared count corroborates the signature.
        corroborated = any(cs.get('estimated_params', 0) >= declared for cs in call_sites)
    else:
        # push_count overcounts when Watcom pre-pushes args for a SUBSEQUENT call,
        # or by saved-register PUSHes at a deferred prologue landing. An `add_esp`
        # site is the ground-truth cleanup byte count.
        corroborated = any(cs.get('method') == 'add_esp' and cs.get('estimated_params', 0) <= declared
                           for cs in call_sites)
    # When every site is a push_count that stopped short, none saw enough of its
    # caller to count the PUSHes. The higher count asks for the more scrutiny.
    short_limit = max(2 * declared, 2 * estimated, 8)
    all_short = bool(call_sites) and all(
        cs.get('method') == 'push_count' and cs.get('instructions_analyzed', 0) < short_limit
        for cs in call_sites)
    return not corroborated and not all_short


def identify_param_count_mismatch(param_estimates, vtable_info, func_signature=None):
    """Detect parameter count mismatch for non-vtable functions.

    Compares declared parameter count against estimated count from call sites.
    Only applies to direct calls (non-vtable) since indirect call analysis
    is unreliable for determining push counts.

    Args:
        param_estimates: Dict with 'declared_params', 'estimated_params',
                        'call_site_count', 'confidence',
                        and 'declared_stack_bytes' (for multi-slot param
                        detection — doubles and structs take multiple slots).
        vtable_info: Dict with 'in_vtable' bool
        func_signature: Optional function signature string. Used to skip
                        variadic functions (trailing `...`) whose call sites
                        legitimately push more args than declared.

    Returns:
        A suspect dict if mismatch found, None otherwise
    """
    # Indirect call analysis is unreliable, and the callers of a variadic function
    # push arbitrary extras
    if (vtable_info or {}).get('in_vtable', False) or '...' in (func_signature or ''):
        return None
    if not param_estimates or not _disputes_signature(param_estimates):
        return None

    declared, estimated = param_estimates['declared_params'], param_estimates['estimated_params']
    too_few = estimated > declared
    return {
        'type': 'param_count_too_few' if too_few else 'param_count_too_many',
        'match': 'declared:%d vs estimated:%d' % (declared, estimated),
        'text': 'Function declares %d params but call sites push %d (%d %s)' % (
            declared, estimated, abs(estimated - declared), 'missing' if too_few else 'extra'),
        'description': ('Signature has too few params - likely missing this ptr or other params' if too_few
                        else 'Signature has too many params - likely wrong calling convention'),
        'fix_type': 'add_params' if too_few else 'remove_params',
        'declared_params': declared,
        'estimated_params': estimated,
        'call_site_count': param_estimates['call_site_count'],
        'param_delta': estimated - declared
    }


# The longest name comes first: asin has sin in it, and log10 log
_MATH_FUNCTIONS = sorted((
    'sin', 'cos', 'tan', 'asin', 'acos', 'atan', 'atan2',
    'sqrt', 'pow', 'exp', 'log', 'log10', 'log2',
    'floor', 'ceil', 'round', 'fabs', 'fmod',
    'sinh', 'cosh', 'tanh', 'ldexp', 'frexp', 'modf'
), key=len, reverse=True)

# What a CRT function's name has in it, and the kind of function that makes it
_CRT_KINDS = (
    ('stack', 'stack manipulation'),
    ('except', 'exception handling'), ('seh', 'exception handling'),
    ('security', 'security cookie'), ('cookie', 'security cookie'),
)

_CPU_PATTERNS = (
    'cpuid', 'detectintel', 'detectamd', 'detectcpu', 'getcpuinfo',
    'checkmmx', 'checksse', 'detectmmx', 'detectsse', 'cpufeature',
    'processorinfo', 'cpucaps', 'cpuident'
)


def _math_function(name):
    """The math library function a lower-case name is of, or None."""
    return next((math for math in _MATH_FUNCTIONS
                 if '_%s_' % math in name or name.endswith('_' + math)
                 or ('crt_math' in name and math in name)), None)


def _special_kind(func_name, func_addr):
    """What sets a special function apart in its suspect, or None for an ordinary one."""
    name = func_name.lower()
    if func_name == 'entry' or func_name.endswith('_entry'):
        return {
            'type': 'special_entry_point',
            'match': 'entry',
            'text': 'Program entry point at %s' % func_addr,
            'description': 'Entry point has no caller; stack state is OS-provided',
        }
    # Before the CRT, whose math unit they are in
    math = _math_function(name)
    if math:
        return {
            'type': 'special_math_intrinsic',
            'match': math,
            'text': 'Math intrinsic (%s) at %s' % (math, func_addr),
            'description': 'Math library function with FPU stack or unusual patterns',
            'math_function': math,
        }
    if 'crt_' in name or '/crt/' in name:
        crt_type = next((kind for word, kind in _CRT_KINDS if word in name), 'runtime support')
        return {
            'type': 'special_crt_function',
            'match': 'crt_',
            'text': 'CRT function (%s) at %s' % (crt_type, func_addr),
            'description': 'C runtime function with non-standard stack patterns',
            'crt_type': crt_type,
        }
    cpu = next((pattern for pattern in _CPU_PATTERNS if pattern in name), None)
    if cpu:
        return {
            'type': 'special_cpu_detection',
            'match': cpu,
            'text': 'CPU detection function at %s' % func_addr,
            'description': 'CPU detection code with EFLAGS/CPUID manipulation - expected unusual patterns',
            'cpu_function': cpu,
        }
    return None


def identify_special_functions(json_data, func_addr):
    """Identify special functions that have expected BADSPACEBASE issues.

    Categories:
    - Entry point: Program entry has no caller, unusual stack state
    - CRT functions: C runtime with unusual stack manipulation
    - Math intrinsics: Math library functions with unusual patterns

    Args:
        json_data: The function JSON data
        func_addr: Function entry address

    Returns:
        List of suspect dictionaries (detection only)
    """
    func_name = (json_data or {}).get('function', {}).get('name', '')
    special = _special_kind(func_name, func_addr)
    return [{**special, 'address': func_addr, 'function_name': func_name}] if special else []
