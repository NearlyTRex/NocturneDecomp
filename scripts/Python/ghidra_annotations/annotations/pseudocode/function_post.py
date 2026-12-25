# What is done to a function's code once it is decompiled: transforms, suspect detection
# and the contents of its files. Python only, so it can run beside the workers' Java calls.

import contextlib
import itertools
import os
import re
import time
from dataclasses import dataclass, field
from typing import Any
from ghidra_annotations.annotations.pseudocode.asm_transform import generate_byval_asm_cpp, generate_mmx_asm_cpp
from ghidra_annotations.annotations.pseudocode.chunk_transform import generate_chunked_code, is_chunked
from ghidra_annotations.annotations.pseudocode.decompiler import replace_constants_in_code
from ghidra_annotations.annotations.pseudocode.decompiler_fixes import per_function_fixes_cache
from ghidra_annotations.annotations.pseudocode.functions import extract_virtual_filename, generate_source_filename
from ghidra_annotations.annotations.pseudocode.keep_resolution import resolve_against_keep
from ghidra_annotations.annotations.pseudocode.output import FunctionMetadata, generate_function_file_contents
from ghidra_annotations.annotations.pseudocode.proto import proto_cache
from ghidra_annotations.annotations.pseudocode.prototypes import insert_calling_convention
from ghidra_annotations.annotations.pseudocode.stack_patterns import summarize_stack_patterns
from ghidra_annotations.annotations.pseudocode.suspects import (
    identify_assembly_suspects, calculate_complexity_metrics,
    identify_pcode_suspects, identify_param_count_mismatch, identify_variadic_calls,
    identify_stack_align_anchor,
    identify_direct_call_esp_uncertainty, identify_lea_esp_stack_addr,
    identify_special_functions, identify_displaced_global_access,
    detect_content_suspects,
    identify_missing_cave_copy, identify_unrolled_memset_blocks,
    identify_unrolled_memcpy_blocks, extract_unreachable_block_addrs,
    identify_phantom_float_to_int,
    identify_dropped_fyl2x,
    identify_stale_enum_name,
    get_struct_layout_map, get_struct_size_map, get_enum_value_map
)
from ghidra_annotations.annotations.pseudocode.transforms import (
    apply_all_transforms, apply_custom_replacements,
    replacements_cache, pcode_overrides_cache
)
from ghidra_session import on_failure

# Suspect types to omit from output
OMIT_SUSPECT_TYPES = {
    'call_esp_preserve', 'call_esp_anchor',
    'callind_preserve', 'callind_preserve_lost', 'callind_anchor',
    'variadic_preserve', 'variadic_preserve_ebp', 'variadic_anchor',
    'stack_align_anchor', 'lea_esp_stack_addr',
    'unnamed_local',
    'decompiler_intrinsic',
    # Classification tags for functions we're not reversing. The suspect
    # only says what a function is (CRT, math, CPU detection; expect quirky asm)
    # and points at nothing to do, so it just inflates suspect_count without
    # pointing at any fix.
    'special_entry_point', 'special_math_intrinsic',
    'special_crt_function', 'special_cpu_detection',
    'cpuid_assembly',
    # MMX and by-value struct passing are handled by dedicated .mmx.cpp /
    # .byval.cpp variant generation; the suspect tag is descriptive, not
    # actionable.
    'mmx_assembly', 'byvalue_struct_passing',
}


@contextlib.contextmanager
def recorded(errors, what):
    """Run a block whose failure is added to `errors`, so it costs the other functions nothing."""
    with on_failure(lambda error: errors.append("%s: %s" % (what, error))):
        yield


def chunked_version(json_path, code, func_name, problems):
    """(whether the function's JSON asks for chunks, its chunked code); a failure is added to problems."""
    with recorded(problems, "Chunk transform failed"):
        if is_chunked(json_path):
            return True, generate_chunked_code(code, func_name)
    return False, None


@dataclass(frozen=True)
class PostContext:
    """What the post-processing of every function shares."""
    # Where the source files go, and the JSON and .keep files are
    src_dir: str
    # Constant names to values
    constants_map: dict
    # Sorted interval map for displaced global access detection (from build_global_interval_map)
    global_interval_map: Any = None
    # The same covering BOTH globals and constants (strings), to detect raw hex
    # literals that match known symbol addresses
    address_interval_map: Any = None


@dataclass
class FunctionSource:
    """A function's code and the files that belong to it."""
    code: str
    filename: str
    # {variant: its code, None when it was not made}
    variants: dict
    replacements: list | None
    chunked: bool

    @property
    def base(self):
        return self.filename[:len(self.filename) - len(self.ext)]

    @property
    def ext(self):
        return next((ext for ext in ('.cpp', '.c') if self.filename.endswith(ext)), '')

    def keep_path(self, src_dir):
        """The path of its .keep file, None without one."""
        path = os.path.join(src_dir, self.base + '.keep' + self.ext)
        return path if self.ext and os.path.exists(path) else None


@dataclass
class Findings:
    """The suspects of a function."""
    suspects: list = field(default_factory=list)
    resolved: list = field(default_factory=list)
    # Those of `suspects` an edit of the source can fix
    tracked: list = field(default_factory=list)

    def drop_omitted(self):
        self.suspects = [s for s in self.suspects if s.get('type') not in OMIT_SUSPECT_TYPES]
        self.resolved = [s for s in self.resolved if s.get('type') not in OMIT_SUSPECT_TYPES]


def process_python_only(result, context):
    """Run all Python-only post-processing on a decompilation result.

    Called from inside DecompileWorker so the work runs in the worker thread
    pool (overlapping with other workers' Java-heavy time, where the GIL is
    released). All Java-heavy operations were done earlier in the same worker.

    Args:
        result: DecompileResult from worker (contains all Java-computed data)
        context: The PostContext

    Returns:
        Dictionary with processed result data
    """
    process_start = time.time()
    problems = []
    source = _function_source(result, context, problems)
    json_path = os.path.join(context.src_dir, source.base + '.json')
    # Loaded to be preserved in the output
    pcode_overrides = pcode_overrides_cache.load_for_function(json_path)
    proto_overrides = proto_cache.load_for_function(json_path)
    decompiler_fixes = per_function_fixes_cache.load_for_function(json_path)
    transform_time = time.time() - process_start

    stack_patterns = summarize_stack_patterns(result.stack_patterns_raw)
    findings = _find_suspects(result, source.code, context, pcode_overrides, stack_patterns)
    keep_path = source.keep_path(context.src_dir)
    if keep_path:
        with recorded(problems, "keep-resolution failed"):
            _apply_keep(findings, keep_path, source.code, result, context)
        # An omitted type the keep introduces must not leak into the JSON
        findings.drop_omitted()

    output_start = time.time()
    metadata = FunctionMetadata(
        suspects=findings.suspects, resolved_suspects=findings.resolved,
        complexity=calculate_complexity_metrics(
            source.code, result.assembly_code, findings.suspects,
            result.func_xrefs, result.func_globals, result.func_calls),
        stack_patterns=stack_patterns, replacements=source.replacements,
        pcode_overrides=pcode_overrides, proto_overrides=proto_overrides,
        decompiler_fixes=decompiler_fixes, chunked=source.chunked,
        compile_source='keep' + source.ext if keep_path else source.ext[1:] or 'c')
    contents = generate_function_file_contents(
        context.src_dir, source.filename, result, source.code, source.variants, metadata)
    now = time.time()
    return dict(
        _processed(result, contents, problems, len(findings.suspects)),
        transform_time=transform_time,
        output_time=now - output_start,
        total_time=result.decompile_time + result.assembly_time + result.metadata_time + now - process_start)


def _processed(result, contents, problems, suspect_count):
    """What the main thread needs of a processed function, but for the times of its processing."""
    # Group function for prototype generation
    virtual_filename = extract_virtual_filename(result.func_name)
    entry = {'name': result.func_name, 'address': result.func_addr, 'signature': result.func_signature}
    return {
        'success': contents is not None,
        'func_name': result.func_name,
        'func_addr': result.func_addr,
        'suspect_count': suspect_count,
        'virtual_filename': virtual_filename,
        'function_group_entry': entry if virtual_filename else None,
        'contents': contents,
        'problems': problems,
        'decompile_time': result.decompile_time,
        'assembly_time': result.assembly_time,
        'metadata_time': result.metadata_time,
    }


# --- the code -------------------------------------------------------------------------

def _function_source(result, context, problems):
    """The FunctionSource of a decompiled function; what fails on the way is added to problems."""
    _clean_signature(result)
    code = _with_signature(result.raw_decompiled_code, result.func_signature)
    # Replace constant references with their actual values
    code = replace_constants_in_code(code, context.constants_map)
    code = apply_all_transforms(code, func_name=result.func_name)

    # Versions with inline assembly for MMX and for by-value struct passing, kept
    # separate from the pseudocode and only when the transform changed the code
    variants = {'mmx': generate_mmx_asm_cpp(result, code), 'byval': generate_byval_asm_cpp(result, code)}
    variants = {name: None if text == code else text for name, text in variants.items()}

    source = FunctionSource(code, generate_source_filename(result.func_name, code), variants, None, False)
    json_path = os.path.join(context.src_dir, source.base + '.json')
    source.replacements = replacements_cache.load_for_function(json_path)
    if source.replacements:
        source.code = apply_custom_replacements(code, source.replacements)
    source.chunked, variants['chunked'] = chunked_version(json_path, source.code, result.func_name, problems)
    return source


def _clean_signature(result):
    """Insert the calling convention into the signature (Ghidra omits the default one
    after cspec changes) and normalize its spacing."""
    signature, convention = result.func_signature, result.func_convention
    if not signature:
        return
    if convention and convention.lower() != 'unknown':
        signature = insert_calling_convention(signature, convention)
    result.func_signature = re.sub(r',\s+', ',', re.sub(r'\s+\(', '(', signature))


def _with_signature(code, signature):
    """Decompiled code with its (multi-line) signature replaced by the clean one."""
    if not code or not signature or '\n\n{' not in code:
        return code
    before, body = code.split('\n\n{', 1)
    # The WARNING comments before the signature stay
    comments = itertools.takewhile(lambda line: line.strip() == '' or line.strip().startswith('/*'), before.split('\n'))
    return '\n'.join([*comments, signature]) + '\n\n{' + body


# --- the suspects ---------------------------------------------------------------------

def _content_suspects(code, result, context):
    """What the source text alone shows."""
    return list(detect_content_suspects(
        code,
        global_interval_map=context.global_interval_map,
        address_interval_map=context.address_interval_map,
        func_calls=result.func_calls,
        struct_layout_map=get_struct_layout_map(context.src_dir),
        struct_size_map=get_struct_size_map(context.src_dir),
    ))


def _crossed_suspects(code, result, context):
    """What the source shows beside the assembly."""
    return [
        # Missing Watcom cave-block struct memcpys that leave decompile locals uninitialized
        *identify_missing_cave_copy(code, result.assembly_code),
        # `(int)<float field>` casts in a function whose asm has no FIST/FISTP — a
        # conversion the binary cannot perform (§32)
        *identify_phantom_float_to_int(code, result.assembly_code, get_struct_layout_map(context.src_dir)),
        # An x87 log constant multiplied by a value in a function whose asm computes
        # FYL2X — Ghidra dropped the logarithm and left only the constant it was
        # loaded with, so ln(x) reads as 0.693*x
        *identify_dropped_fyl2x(code, result.assembly_code),
    ]


def _rep_suspects(code, result):
    """Inline `REP STOS{B,W,D}` and `REP MOVS{B,W,D}` (Watcom's inline memset and memcpy).

    Ghidra unrolls these to countdown for-loops the source-text detectors miss,
    or catch only in the typed-pointer-deref shape and not in arrow/index stores.
    One at an address Ghidra proved dead (`WARNING: Removing unreachable block`)
    is code a keep correctly omits, and is no suspect.
    """
    unreachable = extract_unreachable_block_addrs(code)
    return [*identify_unrolled_memset_blocks(result.assembly_code, unreachable),
            *identify_unrolled_memcpy_blocks(result.assembly_code, unreachable)]


def _find_suspects(result, code, context, pcode_overrides, stack_patterns):
    content, crossed = _content_suspects(code, result, context), _crossed_suspects(code, result, context)
    findings = Findings(tracked=content + crossed)
    findings.suspects = [
        *content,
        # MMX, by-value callers, etc.
        *identify_assembly_suspects(result.assembly_code, result.func_calls),
        *crossed,
        *_rep_suspects(code, result),
    ]
    _add_pcode_suspects(findings, result, pcode_overrides, stack_patterns)
    # Compiler-optimized SIB addressing crossing global boundaries
    findings.suspects += identify_displaced_global_access(result.assembly_code, context.global_interval_map)

    findings.drop_omitted()
    # Where each was resolved, for reports
    for s in findings.resolved:
        s.setdefault('resolution_source', 'pcode')
    return findings


def _add_pcode_suspects(findings, result, pcode_overrides, stack_patterns):
    """Add what the P-code and the stack show, an override's fixes among the resolved."""
    def add(found):
        suspects, resolved = found
        findings.suspects += suspects
        findings.resolved += resolved

    # Fixable patterns like CALLIND+ESP
    add(identify_pcode_suspects(result.pcode_data, result.assembly_code, pcode_overrides))

    # Parameter count mismatch (non-vtable functions only)
    param_mismatch = identify_param_count_mismatch(result.param_estimates, result.vtable_info, result.func_signature)
    if param_mismatch:
        findings.suspects.append(param_mismatch)

    # Variadic function calls that may need ESP stabilization
    has_stack_issues = any(s.get('type') in ('badspacebase', 'stack_param') for s in findings.suspects)
    add(identify_variadic_calls(
        result.pcode_data, result.func_calls, has_stack_issues, pcode_overrides, result.stack_frame))

    partial_json_data = {
        'function': {
            'name': result.func_name,
            'address': result.func_addr,
            'is_ebp_frame': result.is_ebp_frame,
        },
        'stack_patterns': stack_patterns,
        'stack_frame': result.stack_frame,
    }
    # Stack alignment that can be fixed with ESP anchor
    add(identify_stack_align_anchor(partial_json_data, result.pcode_data, pcode_overrides))
    # Direct CALL instructions with ESP uncertainty (not CALLIND, not variadic)
    add(identify_direct_call_esp_uncertainty(
        result.pcode_data, result.func_calls, pcode_overrides, partial_json_data))
    # The address of a stack variable taken in a function without an EBP frame
    findings.suspects += identify_lea_esp_stack_addr(result.pcode_data, partial_json_data)
    # Entry point, CRT, math intrinsics
    findings.suspects += identify_special_functions(partial_json_data, result.func_addr)


def _apply_keep(findings, keep_path, code, result, context):
    """Run the source detectors on the .keep file beside the code, and move what the manual rewrite
    has resolved among the resolved."""
    with open(keep_path, 'r', encoding='utf-8') as f:
        keep_source = f.read()
    in_keep = [
        *_content_suspects(keep_source, result, context),
        *_crossed_suspects(keep_source, result, context),
        # Enumerators the keep names that the freshly decompiled code no longer
        # does — an enum whose values moved under frozen keep text. The code is the
        # reference it is compared against, so every finding is the keep's own.
        *identify_stale_enum_name(keep_source, code, get_enum_value_map(context.src_dir)),
    ]
    findings.suspects, resolved = resolve_against_keep(
        findings.suspects, (code, keep_source), (findings.tracked, in_keep))
    findings.resolved += resolved
