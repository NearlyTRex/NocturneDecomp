# Function-related utilities for pseudocode export
# Provides function analysis, cross-references, and metadata extraction

import os
import re
import json
import glob
from ghidra_annotations.util.data_type import resolve_data_type_name


def get_function_xrefs(current_program, function):
    """Get cross-references to a function's entry point.

    Args:
        current_program: The Ghidra program
        function: The function to analyze

    Returns:
        A list of dictionaries with xref info (name, addr, from_addr, type)
    """
    xrefs = []
    refs_to = current_program.getReferenceManager().getReferencesTo(function.getEntryPoint())
    referencing_functions = set()
    for ref in refs_to:
        from_addr = ref.getFromAddress()
        ref_function = current_program.getFunctionManager().getFunctionContaining(from_addr)
        if ref_function and ref_function != function:
            func_name = ref_function.getName()
            func_addr = str(ref_function.getEntryPoint())
            ref_type = str(ref.getReferenceType())
            if func_addr not in referencing_functions:
                referencing_functions.add(func_addr)
                xrefs.append({
                    'name': func_name,
                    'addr': func_addr,
                    'from_addr': str(from_addr),
                    'type': ref_type
                })
    xrefs.sort(key=lambda x: x['name'])
    return xrefs


_UNDEFINED_TYPES = ('undefined', 'undefined1', 'undefined2', 'undefined4', 'undefined8')
# The labels Ghidra gives to code, not to a variable
_CODE_LABELS = ("FUN_", "LAB_", "LOOP_", "SWITCH_")


def _initializer(data):
    """The text of a defined datum's value; None for a string, undefined bytes or no value."""
    if data.hasStringValue() or data.getDataType().getName() in _UNDEFINED_TYPES:
        return None
    value = data.getValue()
    return None if value is None else str(value)


def _global_at(current_program, addr):
    """The global at an address, or None when it holds neither typed data nor a variable's label."""
    symbol = current_program.getSymbolTable().getPrimarySymbol(addr)
    data = current_program.getListing().getDefinedDataAt(addr)
    if data:
        data_type = data.getDataType()
        if not data_type:
            return None
        return {
            'type': resolve_data_type_name(current_program, data_type),
            'name': symbol.getName() if symbol else "DAT_%s" % str(addr).replace("0x", "").upper(),
            'addr': str(addr),
            'value': _initializer(data)
        }
    if not symbol or symbol.isExternal() or symbol.getName().startswith(_CODE_LABELS):
        return None
    return {'type': 'undefined4', 'name': symbol.getName(), 'addr': str(addr), 'value': None}


def get_function_globals(current_program, function):
    """Get global variables referenced by a function.

    Args:
        current_program: The Ghidra program
        function: The function to analyze

    Returns:
        A list of dictionaries with global info (type, name, addr, value)
    """
    found = {}
    function_body = function.getBody()
    ref_manager = current_program.getReferenceManager()
    func_manager = current_program.getFunctionManager()

    # Iterate through instructions instead of every byte - MUCH faster
    for instr in current_program.getListing().getInstructions(function_body, True):
        for ref in ref_manager.getReferencesFrom(instr.getAddress()):
            to_addr = ref.getToAddress()
            # The function's own code and the functions it calls are not globals
            if str(to_addr) in found or function_body.contains(to_addr) or func_manager.getFunctionAt(to_addr):
                continue
            entry = _global_at(current_program, to_addr)
            if entry:
                found[str(to_addr)] = entry
    return sorted(found.values(), key=lambda x: int(x['addr'].replace("0x", ""), 16))


def get_function_calls(current_program, function):
    """Get functions called by this function.

    Args:
        current_program: The Ghidra program
        function: The function to analyze

    Returns:
        A list of dictionaries with called function info (name, addr, is_variadic)
    """
    function_calls = []
    seen_functions = set()
    function_name = function.getName()
    listing = current_program.getListing()
    ref_manager = current_program.getReferenceManager()
    func_manager = current_program.getFunctionManager()
    symbol_table = current_program.getSymbolTable()

    # Iterate through instructions instead of every byte - MUCH faster
    for instr in listing.getInstructions(function.getBody(), True):
        refs = ref_manager.getReferencesFrom(instr.getAddress())

        for ref in refs:
            ref_type = ref.getReferenceType()
            if not ref_type.isCall():
                continue

            to_addr = ref.getToAddress()
            target_function = func_manager.getFunctionAt(to_addr)

            if target_function:
                func_name = target_function.getName()
                if func_name != function_name and func_name not in seen_functions:
                    function_calls.append({
                        'name': func_name,
                        'addr': str(to_addr),
                        'is_variadic': target_function.hasVarArgs()
                    })
                    seen_functions.add(func_name)
            else:
                symbol = symbol_table.getPrimarySymbol(to_addr)
                if symbol and symbol.isExternal():
                    func_name = symbol.getName()
                    if func_name not in seen_functions:
                        function_calls.append({
                            'name': func_name,
                            'addr': str(to_addr),
                            'is_variadic': False  # Can't determine for externals
                        })
                        seen_functions.add(func_name)

    function_calls.sort(key=lambda x: x['name'].lower())
    return function_calls


def extract_virtual_filename(func_name):
    """Extract virtual filename from a function name for header generation.

    Args:
        func_name: The function name (e.g., "engine_2d.c_plotPixel_FUN_00401140")

    Returns:
        Virtual path like "engine/2d.h" or None if not extractable
    """
    if "FUN_" not in func_name:
        return None

    parts = func_name.split("_FUN_")
    if len(parts) < 2:
        return None

    prefix = parts[0]
    if ".cpp_" in prefix:
        path_part = prefix.split(".cpp_")[0]
        virtual_path = path_part.replace("_", "/") + ".h"
        return virtual_path
    if ".c_" in prefix:
        path_part = prefix.split(".c_")[0]
        virtual_path = path_part.replace("_", "/") + ".h"
        return virtual_path
    if "_cpp_" in prefix:
        path_part = prefix.split("_cpp_")[0]
        virtual_path = path_part.replace("_", "/") + ".h"
        return virtual_path
    if "_c_" in prefix:
        path_part = prefix.split("_c_")[0]
        virtual_path = path_part.replace("_", "/") + ".h"
        return virtual_path
    if ".c" in prefix:
        # The name is only the unit ("engine_2d.c"); ".c" also matches ".cpp"
        ext = ".cpp" if ".cpp" in prefix else ".c"
        return prefix.split(ext)[0].replace("_", "/") + ".h"
    return None


def extract_cpp_function_name(func_name):
    """Extract C++ style function name from Ghidra function name.

    Args:
        func_name: The Ghidra function name

    Returns:
        C++ style name like "ClassName::methodName" or the original name
    """
    if "FUN_" not in func_name:
        return func_name

    parts = func_name.split("_FUN_")
    if len(parts) < 2:
        return func_name

    prefix = parts[0]
    fun_address = parts[1]
    function_part = None
    is_cpp = True
    if ".cpp_" in prefix:
        function_part = prefix.split(".cpp_", 1)[1]
    elif ".c_" in prefix:
        function_part = prefix.split(".c_", 1)[1]
        is_cpp = False
    elif "_cpp_" in prefix:
        function_part = prefix.split("_cpp_", 1)[1]
    elif "_c_" in prefix:
        function_part = prefix.split("_c_", 1)[1]
        is_cpp = False
    elif ".c" in prefix:
        return "FUN_%s" % fun_address
    else:
        return func_name

    if not function_part:
        return "FUN_%s" % fun_address

    # C has no classes: crt_stdlib.c__qsort is _qsort and
    # crt_memory.c_operator_new is operator_new, not ::qsort / operator::new.
    class_name, _, method_name = function_part.partition("_")
    if is_cpp and class_name and method_name:
        return "%s::%s" % (class_name, method_name)
    return function_part


def split_parameters(params_str):
    """The parameters of a C parameter list; a comma inside parentheses separates nothing."""
    params = ['']
    depth = 0
    for ch in params_str:
        if ch == ',' and depth == 0:
            params.append('')
            continue
        depth += {'(': 1, ')': -1}.get(ch, 0)
        params[-1] += ch
    return [param.strip() for param in params]


# What the name of a printf-like function has in it
_PRINTF_WORDS = ('print', 'log', 'error', 'trace', 'message', 'warning')


def _format_kind(param_name, func_name):
    """'scanf' or 'printf' by the names of a variadic function and its last parameter, or None."""
    param_name, func_name = param_name.lower(), func_name.lower()
    if 'scanf' in func_name or 'scan' in param_name:
        return 'scanf'
    if 'format' in param_name or 'fmt' in param_name or any(word in func_name for word in _PRINTF_WORDS):
        return 'printf'
    return None


def detect_format_attribute(params_str, func_name):
    """Detect if a variadic function is printf/scanf-like and return the attribute string.

    Args:
        params_str: The parameter string (e.g. "char *format,...")
        func_name: The function name for pattern matching

    Returns:
        Attribute string like ' __attribute__((format(printf, 1, 2)))' or empty string.
    """
    params = split_parameters(params_str)
    # The format is the parameter before the ..., counted from 1 in the attribute
    fmt_idx = params.index('...') if '...' in params else 0
    if not fmt_idx:
        return ''
    format_param = params[fmt_idx - 1]
    # A char ** is no format string
    if not re.search(r'\bchar\s*\*(?!\s*\*)', format_param):
        return ''
    kind = _format_kind(format_param.split()[-1].lstrip('*'), func_name)
    return ' __attribute__((format(%s, %d, %d)))' % (kind, fmt_idx, fmt_idx + 1) if kind else ''


def generate_function_prototype(func_signature, original_func_name, cpp_func_name):
    """Generate a C function prototype from signature.

    Args:
        func_signature: The full function signature
        original_func_name: Original Ghidra function name
        cpp_func_name: C++ style function name

    Returns:
        A prototype string like "void ClassName::methodName(int x);"
    """
    if not func_signature:
        return "// Unable to generate prototype for %s" % original_func_name

    paren_pos = func_signature.find('(')
    if paren_pos == -1:
        return "// Invalid signature for %s" % original_func_name

    before_paren = func_signature[:paren_pos].strip()
    parts = before_paren.split()
    if len(parts) < 2:
        return "// Invalid signature format for %s" % original_func_name

    return_type = " ".join(parts[:-1])
    params_start = paren_pos + 1
    params_end = func_signature.rfind(')')
    if params_end == -1:
        return "// Invalid signature format for %s" % original_func_name

    params_str = func_signature[params_start:params_end].strip()
    format_attr = detect_format_attribute(params_str, cpp_func_name)
    prototype = "%s %s(%s)%s;" % (return_type, cpp_func_name, params_str, format_attr)
    return prototype


def load_vtable_bucket_files(vtables_dir):
    """Load raw vtable data from bucket JSON files.

    Args:
        vtables_dir: Path to vtables directory containing vtables_bucket_*.json files

    Returns:
        List of vtable dictionaries from all bucket files
    """
    bucket_pattern = os.path.join(vtables_dir, 'vtables_bucket_*.json')
    bucket_files = sorted(glob.glob(bucket_pattern))
    vtables = []
    for bucket_file in bucket_files:
        with open(bucket_file, 'r', encoding='utf-8') as f:
            bucket_data = json.load(f)
        if isinstance(bucket_data, list):
            vtables.extend(bucket_data)
    return vtables


def load_vtable_data(vtables_dir):
    """Load vtable data from bucket JSON files and build lookup structures.

    Args:
        vtables_dir: Path to vtables directory containing vtables_bucket_*.json files

    Returns:
        Dictionary with:
        - func_to_vtables: {func_addr -> [(vtable_addr, offset, class_name)]}
        - vtable_info: {vtable_addr -> {offset -> func_info}}
        - vtable_addrs: set of all vtable addresses (for quick lookup)
    """
    result = {
        'func_to_vtables': {},
        'vtable_info': {},
        'vtable_addrs': set()
    }

    vtables = load_vtable_bucket_files(vtables_dir)

    for vtable in vtables:
        vtable_addr = vtable.get('addr', '').lower()
        if not vtable_addr:
            continue

        result['vtable_addrs'].add(vtable_addr)
        result['vtable_info'][vtable_addr] = {}

        # Extract class name from first function if available
        class_name = "Unknown"
        functions = vtable.get('functions', [])
        if functions:
            first_func = functions[0].get('func_name', '')
            # Parse class name from function name like "core_actor.cpp_CDemonActor_setup_FUN_..."
            if '_' in first_func:
                parts = first_func.split('_')
                for part in parts:
                    if part.startswith('C') and len(part) > 1 and part[1].isupper():
                        class_name = part
                        break

        for func_entry in functions:
            func_addr = func_entry.get('func_addr', '').lower()
            offset = func_entry.get('offset', 0)
            func_name = func_entry.get('func_name', '')

            if not func_addr:
                continue

            # Build reverse lookup: func_addr -> list of vtable entries
            if func_addr not in result['func_to_vtables']:
                result['func_to_vtables'][func_addr] = []
            result['func_to_vtables'][func_addr].append({
                'vtable_addr': vtable_addr,
                'offset': offset,
                'class_name': class_name,
                'func_name': func_name
            })

            # Build forward lookup: vtable_addr -> offset -> func_info
            result['vtable_info'][vtable_addr][offset] = {
                'func_addr': func_addr,
                'func_name': func_name
            }

    return result


# Extensions that mark the source-file component of a namespaced function name
# ("core_box.cpp_DAT_00423310") or of an embedded __FILE__ path literal.
SOURCE_EXTENSIONS = (".c", ".cpp")


def _split_on_source_component(func_name, file_extension):
    """Split a namespaced function name on its <file>.c/.cpp component.

    "crt_wsock32.c_inet_addr"    -> "crt/wsock32.c/inet_addr.c"
    "core_box.cpp_DAT_00423310"  -> "core/box.cpp/DAT_00423310.cpp"

    Returns None when the name has no source-file component.
    """
    parts = func_name.split("_")
    for i, part in enumerate(parts):
        if part.endswith(SOURCE_EXTENSIONS):
            directory = "/".join(parts[:i + 1])
            remainder = "_".join(parts[i + 1:])
            if not remainder:
                # The name is only a file path; it already carries an extension.
                return directory
            return os.path.join(directory, remainder + file_extension)
    return None


def generate_source_filename(func_name, decompiled_code):
    """Generate source filename from function name and decompiled code.

    Args:
        func_name: The function name
        decompiled_code: The decompiled code (may contain path hints)

    Returns:
        A path like "engine/2d.c/plotPixel_FUN_00401140.c"
    """
    file_extension = ".c"
    if ".cpp" in func_name:
        file_extension = ".cpp"

    # Special case: entry function goes in entry/ folder
    if func_name == "entry":
        return os.path.join("entry", func_name + file_extension)

    if "FUN_" not in func_name:
        split_path = _split_on_source_component(func_name, file_extension)
        if split_path:
            return split_path

    def process_hybrid_path(func_name, separator):
        parts = func_name.split(separator)
        path_components = parts[0].replace("_", "/").split("/")

        for i, component in enumerate(path_components):
            if ".cpp" in component or ".c" in component:
                directory = "/".join(path_components[:i+1])
                filename_prefix = "_".join(path_components[i+1:]) if i+1 < len(path_components) else ""
                filename = (filename_prefix + separator if filename_prefix else separator.lstrip("_")) + parts[1] + file_extension
                return os.path.join(directory, filename) if directory else filename

        if len(path_components) > 1:
            directory = "/".join(path_components[:-1])
            filename = path_components[-1] + separator + parts[1] + file_extension
            return os.path.join(directory, filename)
        return path_components[0] + separator + parts[1] + file_extension

    if "_thunk_FUN_" in func_name:
        return process_hybrid_path(func_name, "_thunk_FUN_")
    if "_FUN_" in func_name:
        return process_hybrid_path(func_name, "_FUN_")

    # Fall back to a __FILE__-style path literal embedded in the code, e.g.
    # "..\\shape\\edittool.cpp". Ghidra escapes backslashes in string literals,
    # so a genuine path separator always shows up doubled. A single backslash is
    # a C escape sequence -- "..\t\t(DIR)" is two tabs, not ../t/t(DIR) -- and
    # reading it as a path lands the function outside the src/ tree entirely.
    if "..\\\\" in decompiled_code or "../" in decompiled_code:
        matches = re.finditer(r'"[^"]*(\.\.(?:\\\\|/)[^"]*)"', decompiled_code)
        for match in matches:
            guessed_path = match.group(1).replace("\\\\", "/")
            guessed_path = os.path.normpath(guessed_path).replace(os.sep, "/")
            # Drop the leading "../" hops so the result stays under src/.
            guessed_path = re.sub(r'^(?:\.\./)+', '', guessed_path)
            # Only a real source path names a directory; skip "..\\shape\\cramlog.txt"
            # and anything else that merely happens to start with "..".
            if not guessed_path.endswith(SOURCE_EXTENSIONS):
                continue
            if guessed_path.endswith(".cpp"):
                file_extension = ".cpp"
            return os.path.join(guessed_path, func_name + file_extension)

    return func_name + file_extension
