# The files that hold the program's data and prototypes, split by address range

import os
import re
from ghidra_annotations.util.annotations import make_dirs
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.globals import (
    generate_constants_file, constant_range_dependencies, generate_globals_header_file, split_data_by_address_range,
    generate_globals_cpp_file, extract_function_references_from_constants, get_function_address_ranges
)
from ghidra_annotations.annotations.pseudocode.headers import write_header_file, generate_system_aggregate
from ghidra_annotations.annotations.pseudocode.prototypes import (
    generate_crt_header, generate_prototypes_header_file, insert_calling_convention
)


def build_prototypes_from_decompile_results(decompile_results, functions_to_process):
    """Build function prototype list from decompilation results.

    Uses the signatures extracted from actual decompiled code, which are more
    accurate than getPrototypeString(). Falls back to getPrototypeString() for
    functions that failed to decompile.

    Args:
        decompile_results: List of successful DecompileResult objects
        functions_to_process: List of all Ghidra Function objects (for fallback)

    Returns:
        List of function prototype dictionaries with keys:
        - name: Original function name
        - c_name: C-compatible name (dots replaced with underscores)
        - address: Function address as string
        - signature: Function signature string
        - convention: Calling convention name
    """
    # Build a map of address -> decompile result for quick lookup
    result_by_addr = {}
    for result in decompile_results:
        result_by_addr[result.func_addr] = result

    functions_list = []
    for func in functions_to_process:
        func_name = func.getName()
        func_addr = str(func.getEntryPoint())
        c_name = func_name.replace('.', '_')

        # Get calling convention
        calling_convention = func.getCallingConventionName()
        if calling_convention and calling_convention.lower() == "unknown":
            calling_convention = None
        elif calling_convention and not calling_convention.startswith("__"):
            calling_convention = "__" + calling_convention

        # Try to get signature from decompile result first (includes calling convention)
        signature = None
        if func_addr in result_by_addr:
            signature = result_by_addr[func_addr].func_signature

        # Fall back to getPrototypeString if no decompile result
        if not signature:
            signature = func.getPrototypeString(True, False)

        # Build the C-compatible signature
        if signature:
            c_signature = signature.replace(func_name, c_name)
        else:
            c_signature = "void %s(void)" % c_name

        # Normalize prototype for C compatibility
        # Remove __unknown calling convention if present
        c_signature = c_signature.replace('__unknown ', '')
        # Normalize empty parameter list to (void) for proper C declaration
        c_signature = re.sub(r'(\w+)\(\)$', r'\1(void)', c_signature)
        c_signature = re.sub(r'(\w+)\(\);$', r'\1(void);', c_signature)

        # Always insert calling convention (Ghidra omits the default convention)
        if calling_convention:
            c_signature = insert_calling_convention(c_signature, calling_convention)

        functions_list.append({
            'name': func_name,
            'c_name': c_name,
            'address': func_addr,
            'signature': c_signature,
            'convention': calling_convention
        })

    log_info("Built %d function prototypes from decompile results" % len(functions_list))
    return functions_list


def _write_range_headers(include_dir, kind, title, ranges, content_of):
    """Write <kind>/<kind>_<range>.h for each address range, and <kind>.h, which includes them all.

    content_of gives a range's header from its key and its entries.
    """
    folder = os.path.join(include_dir, kind)
    make_dirs(folder)
    master = [
        "#pragma once",
        "",
        "// =============================================================================",
        "// %s - Master Include" % title,
        "// =============================================================================",
        "",
    ]
    for range_key, entries in sorted(ranges.items()):
        filename = "%s_%s.h" % (kind, range_key.replace("0x", ""))
        master.append('#include "%s/%s"' % (kind, filename))
        write_header_file(os.path.join(folder, filename), content_of(range_key, entries))
        log_info("Created %s range file: %s with %d %s" % (kind, filename, len(entries), kind))
    master.append("")
    path = os.path.join(include_dir, kind + ".h")
    write_header_file(path, "\n".join(master))
    log_info("Created master %s file: %s" % (kind, path))


def write_prototype_files(functions, include_dir, type_to_path_map):
    _write_range_headers(
        include_dir, "prototypes", "FUNCTION PROTOTYPES", split_data_by_address_range(functions),
        lambda range_key, entries: generate_prototypes_header_file(entries, range_key, type_to_path_map))


def write_crt_header(functions_to_process, include_dir):
    """Write system/crt.h for C runtime library includes."""
    system_dir = os.path.join(include_dir, "system")
    make_dirs(system_dir)
    crt_path = os.path.join(system_dir, "crt.h")
    write_header_file(crt_path, generate_crt_header(functions_to_process))
    log_info("Created CRT header: %s" % crt_path)
    # Regenerate system.h to include crt.h (it was generated before crt.h existed)
    generate_system_aggregate(include_dir)


def write_constant_files(constants_list, functions, include_dir, type_to_path_map):
    """Write the constants headers, each with the prototypes and the other constants its initializers name."""
    if not constants_list:
        return
    ranges = split_data_by_address_range(constants_list)
    dependencies = constant_range_dependencies(ranges)

    def content_of(range_key, entries):
        referenced_funcs = extract_function_references_from_constants(entries)
        needed_proto_ranges = get_function_address_ranges(functions, referenced_funcs)
        if referenced_funcs:
            log_info("  Constants range %s references %d functions from %d prototype ranges" % (
                range_key, len(referenced_funcs), len(needed_proto_ranges)))
        return generate_constants_file(entries, type_to_path_map, needed_proto_ranges, dependencies[range_key])

    _write_range_headers(include_dir, "constants", "CONSTANTS", ranges, content_of)


def write_global_files(globals_list, include_dir, src_dir, type_to_path_map):
    """Write the globals' headers, and a .cpp in src/globals/ for each range."""
    if not globals_list:
        return
    ranges = split_data_by_address_range(globals_list)
    _write_range_headers(
        include_dir, "globals", "GLOBALS", ranges,
        lambda range_key, entries: generate_globals_header_file(entries, range_key, type_to_path_map))

    globals_src_dir = os.path.join(src_dir, "globals")
    make_dirs(globals_src_dir)
    for range_key, entries in sorted(ranges.items()):
        filename = "globals_%s.cpp" % range_key.replace("0x", "")
        with open(os.path.join(globals_src_dir, filename), 'w', encoding='utf-8') as f:
            f.write(generate_globals_cpp_file(entries, range_key) + "\n")
        log_info("Created globals cpp file: %s with %d globals" % (filename, len(entries)))
