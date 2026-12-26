# Output file generation for pseudocode export
# Provides file writing for .cpp, .asm, and .json files

import os
import re
import json
from dataclasses import dataclass
from ghidra_annotations.util.annotations import make_dirs, with_generated_notice, write_if_changed
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.strings import sanitize_string
from ghidra_annotations.annotations.pseudocode.functions import (
    extract_cpp_function_name, generate_function_prototype
)
from ghidra_annotations.annotations.pseudocode.pcode import (
    generate_pcode_file_content, create_pcode_summary
)


def create_lean_cpp_content(func_name, func_addr, func_addr_range, func_convention,
                            func_signature, decompiled_code):
    """Create lean .cpp file content with just the pseudocode.

    Args:
        func_name: Function name
        func_addr: Function address
        func_addr_range: Function address range
        func_convention: Calling convention
        func_signature: Function signature
        decompiled_code: Decompiled C code

    Returns:
        File content as string
    """
    # Use sanitize_string with preserve_newlines=True for multi-line code blocks
    safe_decompiled = sanitize_string(decompiled_code, preserve_newlines=True)
    # Use sanitize_string (default) for single-line metadata
    safe_signature = sanitize_string(func_signature)
    safe_func_name = sanitize_string(func_name)
    safe_convention = sanitize_string(func_convention or "unknown")
    safe_addr_range = sanitize_string(str(func_addr_range))
    template_parts = [
        "// Name: {func_name}",
        "// Address: {func_addr}",
        "// Address Range: {func_addr_range}",
        "// Convention: {func_convention}",
        "// Signature: {func_signature}",
        "",
        "#include \"nocturne.h\"",
        "{func_decomp_code}"
    ]
    template = "\n".join(template_parts)
    return template.format(
        func_name=safe_func_name,
        func_addr=func_addr,
        func_addr_range=safe_addr_range,
        func_convention=safe_convention,
        func_signature=safe_signature,
        func_decomp_code=safe_decompiled).strip()


def create_asm_content(func_signature, assembly_code, stack_frame, func_xrefs, func_globals, func_calls):
    """Create richly annotated .asm file content.

    Args:
        func_signature: Function signature
        assembly_code: Assembly code
        stack_frame: Stack frame info
        func_xrefs: Cross-references
        func_globals: Referenced globals
        func_calls: Called functions

    Returns:
        File content as string
    """
    # Use sanitize_string with preserve_newlines=True for multi-line assembly
    safe_assembly = sanitize_string(assembly_code, preserve_newlines=True)
    safe_signature = sanitize_string(func_signature) if func_signature else "unknown"
    asm_lines = []

    # Function Header Block
    asm_lines.append("; " + "*" * 77)
    asm_lines.append("; " + " " * 30 + "FUNCTION")
    asm_lines.append("; " + "*" * 77)
    asm_lines.append("; %s" % safe_signature)
    asm_lines.append(";")

    # Parameters and locals from stack frame
    if stack_frame:
        params = []
        locals_list = []
        for var in stack_frame.get('variables', []):
            var_type = var.get('type', 'undefined4')
            var_name = var.get('name', 'unknown')
            var_offset = var.get('offset', 0)
            var_size = var.get('size', 4)

            if var_offset >= 0:
                params.append("; %-16s Stack[0x%x]:%d   %s" % (var_type, var_offset, var_size, var_name))
            else:
                locals_list.append("; %-16s Stack[-0x%x]:%d  %s" % (var_type, abs(var_offset), var_size, var_name))

        if params:
            asm_lines.append("; Parameters:")
            asm_lines.extend(params)
        if locals_list:
            asm_lines.append("; Local Variables:")
            asm_lines.extend(locals_list)
        asm_lines.append(";")

    # Cross-references to this function
    if func_xrefs:
        xref_count = len(func_xrefs)
        asm_lines.append("; XREF[%d]:" % xref_count)
        for xref in func_xrefs[:10]:
            asm_lines.append(";   %s at %s" % (sanitize_string(xref.get('name', 'unknown')), xref.get('from_addr', '?')))
        if xref_count > 10:
            asm_lines.append(";   ... and %d more" % (xref_count - 10))
        asm_lines.append(";")

    # Globals referenced
    if func_globals:
        asm_lines.append("; Referenced Globals:")
        for glob in func_globals[:15]:
            glob_type = sanitize_string(glob.get('type', 'undefined'))
            glob_name = sanitize_string(glob.get('name', 'unknown'))
            glob_value = glob.get('value')
            if glob_value:
                asm_lines.append(";   %s %s = %s" % (glob_type, glob_name, sanitize_string(str(glob_value))))
            else:
                asm_lines.append(";   %s %s" % (glob_type, glob_name))
        if len(func_globals) > 15:
            asm_lines.append(";   ... and %d more" % (len(func_globals) - 15))
        asm_lines.append(";")

    # Functions called
    if func_calls:
        asm_lines.append("; Called Functions:")
        for call in func_calls[:15]:
            asm_lines.append(";   %s" % sanitize_string(call.get('name', 'unknown')))
        if len(func_calls) > 15:
            asm_lines.append(";   ... and %d more" % (len(func_calls) - 15))
        asm_lines.append(";")

    asm_lines.append("; " + "*" * 77)
    asm_lines.append("")
    asm_lines.append("section .text")
    asm_lines.append("")

    # Assembly Instructions: "// <addr>: <instruction>[  ; comments]" lines, each
    # followed by its indented "//   XREF to: ..." and "//   Label: ..." notes
    for line in safe_assembly.split('\n'):
        line = line.strip()
        if not line:
            asm_lines.append("")
            continue

        # Remove the leading // from assembly lines
        if line.startswith('// '):
            line = line[3:]
        elif line.startswith('//'):
            line = line[2:]

        colon_pos = line.find(': ')
        if colon_pos > 0 and not line.startswith(' '):
            addr_part = line[:colon_pos].strip()
            rest = line[colon_pos + 2:]
            if '  ; ' in rest:
                instr_part, comment_part = rest.split('  ; ', 1)
                asm_lines.append("    %-35s ; %s | %s" % (instr_part.strip(), addr_part, comment_part))
            else:
                asm_lines.append("    %-35s ; %s" % (rest.strip(), addr_part))
        else:
            asm_lines.append("        ; %s" % line)

    return "\n".join(asm_lines)


# The extra versions of a function's source, each written beside it as <name>.<variant>.cpp
VARIANTS = ('mmx', 'byval', 'chunked')


@dataclass
class FunctionMetadata:
    """What the post-processing found for a function and what its JSON must preserve."""
    suspects: list[dict]
    complexity: dict
    # Suspects fixed by an override or a .keep file
    resolved_suspects: list | None = None
    # Stack manipulation that affects the decompilation
    stack_patterns: list | dict | None = None
    # Hand-written entries kept from the previous export's JSON
    replacements: list | None = None
    pcode_overrides: dict | list | None = None
    proto_overrides: list | dict | None = None
    decompiler_fixes: list | dict | None = None
    # Whether the chunk transform is enabled for the function
    chunked: bool = False
    # The file the build system compiles ('cpp' | 'c' | 'keep.cpp' | 'keep.c').
    # Reports use it to separate suspect counts that a .keep has already addressed.
    compile_source: str | None = None


def create_function_json(result, metadata):
    """Create function metadata JSON.

    Args:
        result: The function's DecompileResult
        metadata: Its FunctionMetadata

    Returns:
        Dictionary for JSON serialization, each optional section only if it has content
    """
    # Extract ranges from format like "[[0055a810, 0055c9e6] [0055ca7e, 0055fef3]]"
    ranges = [list(pair) for pair in re.findall(
        r'\[([0-9a-fA-F]+),\s*([0-9a-fA-F]+)\]', str(result.func_addr_range))]
    function_obj = {
        "name": result.func_name,
        "address": result.func_addr,
        "address_range": ranges or [[result.func_addr, result.func_addr]],
        "convention": result.func_convention or "unknown",
        "signature": result.func_signature
    }
    if result.is_ebp_frame:
        function_obj["is_ebp_frame"] = True
    optional = {
        "pcode_overrides": metadata.pcode_overrides,
        "proto_overrides": metadata.proto_overrides,
        "decompiler_fixes": metadata.decompiler_fixes,
        "replacements": metadata.replacements,
        "stack_patterns": metadata.stack_patterns,
        "param_estimates": result.param_estimates,
        "vtable_info": result.vtable_info,
        "resolved_suspects": metadata.resolved_suspects,
        "chunked": metadata.chunked,
        "compile_source": metadata.compile_source,
        "pcode_summary": create_pcode_summary(result.pcode_data) if result.pcode_data else None,
    }
    return {
        "function": function_obj,
        "stack_frame": result.stack_frame,
        "suspects": metadata.suspects,
        "complexity": metadata.complexity,
        "cross_references": result.func_xrefs or [],
        "globals": result.func_globals or [],
        "function_calls": result.func_calls or [],
        **{section: value for section, value in optional.items() if value}
    }


def generate_function_file_contents(output_base_path, source_filename, result, code, variants, metadata):
    """Generate file contents for a function without writing to disk.

    Args:
        output_base_path: Base directory for output
        source_filename: Source file name
        result: The function's DecompileResult
        code: The processed C code, for the source file
        variants: {variant: C code} for the VARIANTS that were made; each is written to
            a file of its own (.mmx.cpp with inline MMX asm, .byval.cpp with by-value
            struct arguments, .chunked.cpp split into static helper functions)
        metadata: Its FunctionMetadata

    Returns:
        Dictionary with paths and contents: {cpp_path, cpp_content, asm_path, asm_content,
                                            json_path, json_content, pcode_path, pcode_content},
        and {variant}_cpp_path and {variant}_cpp_content, None for a variant not made
    """
    base_name = re.sub(r'\.(cpp|c)$', '', source_filename)
    base_path = os.path.join(output_base_path, base_name)
    ext = '.cpp' if source_filename.endswith('.cpp') else '.c'

    def source_text(text):
        return create_lean_cpp_content(
            result.func_name, result.func_addr, result.func_addr_range, result.func_convention,
            result.func_signature, text) + "\n"

    contents: dict[str, str | None] = {
        'cpp_path': os.path.join(output_base_path, source_filename),
        'cpp_content': source_text(code),
        'asm_path': base_path + '.asm',
        'asm_content': create_asm_content(
            result.func_signature, result.assembly_code, result.stack_frame, result.func_xrefs,
            result.func_globals, result.func_calls) + "\n",
        'json_path': base_path + '.json',
        'json_content': json.dumps(create_function_json(result, metadata), indent=2, sort_keys=True),
        'pcode_path': base_path + '.pcode',
        'pcode_content': None,
    }
    for variant in VARIANTS:
        text = variants.get(variant)
        contents[variant + '_cpp_path'] = "%s.%s%s" % (base_path, variant, ext) if text else None
        contents[variant + '_cpp_content'] = source_text(text) if text else None

    if result.pcode_data:
        has_badspacebase = any('BADSPACEBASE' in s.get('pattern', '') for s in metadata.suspects)
        contents['pcode_content'] = generate_pcode_file_content(
            result.func_name, result.func_addr, result.func_signature, result.pcode_data,
            has_badspacebase) + "\n"
    return contents


def write_batched_files(file_list):
    """Write multiple files in a batch.

    Args:
        file_list: List of (path, content) tuples

    Returns:
        "<path>: <error>" for each file that could not be written
    """
    failures = []
    dirs_created = set()

    for path, content in file_list:
        if not path or not content:
            continue

        # A file whose directory cannot be made fails alone, like a failed write
        try:
            dir_path = os.path.dirname(path)
            if dir_path and dir_path not in dirs_created:
                make_dirs(dir_path)
                dirs_created.add(dir_path)
            write_if_changed(path, content)
        except OSError as e:
            failures.append("%s: %s" % (path, e))

    return failures


def export_function_prototypes(pseudocode_dir, function_groups):
    """Export function prototype header files.

    Args:
        pseudocode_dir: Base directory for prototypes
        function_groups: Dictionary mapping virtual filenames to function lists
    """
    prototypes_dir = os.path.join(pseudocode_dir, "prototypes")
    make_dirs(prototypes_dir)

    headers_created = 0
    for virtual_filename, functions in function_groups.items():
        # Create the directory structure
        header_path = os.path.join(prototypes_dir, virtual_filename)
        header_dir = os.path.dirname(header_path)
        make_dirs(header_dir)

        # Generate header content
        content = []
        content.append("#pragma once")
        content.append("")
        content.append("// Function prototypes for %s" % virtual_filename.replace(".h", ".cpp"))
        content.append("// Generated from Ghidra function signatures")
        content.append("")

        # Sort functions by address for consistent output
        sorted_functions = sorted(functions, key=lambda f: f['address'])
        for func_info in sorted_functions:
            original_name = func_info['name']
            cpp_name = extract_cpp_function_name(original_name)
            content.append("// Original: %s" % original_name)
            content.append("// Address: %s" % func_info['address'])
            prototype = generate_function_prototype(func_info['signature'], original_name, cpp_name)
            content.append(prototype)
            content.append("")

        # Write the header file
        if write_if_changed(header_path, with_generated_notice("\n".join(content))):
            log_info("Created prototype header: %s with %d functions" % (virtual_filename, len(functions)))
        headers_created += 1
    log_info("Created %d function prototype headers" % headers_created)
