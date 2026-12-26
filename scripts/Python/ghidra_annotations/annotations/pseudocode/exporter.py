# Main pseudocode export function
# Entry point for pseudocode export functionality
#
# Architecture: Workers do Java-heavy decompilation in parallel (GIL released),
# main thread does Python-heavy processing sequentially (no GIL contention).

import functools
import os
import json
from concurrent.futures import ThreadPoolExecutor, as_completed
from dataclasses import dataclass

from java.util import ArrayList
from ghidra.app.decompiler import DecompileCallback
from ghidra.program.model.pcode import HighFunction
from ghidra_annotations.util.annotations import make_dirs
from ghidra_annotations.util.log import log_info, log_warning
from ghidra_annotations.annotations.functions import is_function_external
from ghidra_annotations.annotations.pseudocode.actor_cast_report import generate_actor_cast_report
from ghidra_annotations.annotations.pseudocode.adj_report import generate_adj_pointer_report
from ghidra_annotations.annotations.pseudocode.adjacency_sentinel_transform import (
    init_context as init_adjacency_context, write_rewrite_report as write_adjacency_report
)
from ghidra_annotations.annotations.pseudocode.analysis import generate_analysis_report
from ghidra_annotations.annotations.pseudocode.assembly import build_global_symbols_map
from ghidra_annotations.annotations.pseudocode.callfixups import (
    register_callfixups, generate_callfixups_file, callfixups_cache, CALLFIXUPS_FILENAME
)
from ghidra_annotations.annotations.pseudocode.chunk_transform import preload_chunked_flags
from ghidra_annotations.annotations.pseudocode.cleanup import delete_pseudocode
from ghidra_annotations.annotations.pseudocode.compiler_config import DEFAULT_COMPILER
from ghidra_annotations.annotations.pseudocode.dat_report import (
    generate_dat_report, generate_struct_detection_report, generate_globals_gap_report
)
from ghidra_annotations.annotations.pseudocode.data_files import (
    build_prototypes_from_decompile_results, write_constant_files, write_crt_header, write_global_files,
    write_prototype_files
)
from ghidra_annotations.annotations.pseudocode.decompiler import build_constants_map
from ghidra_annotations.annotations.pseudocode.decompiler_fixes import (
    preload_decompiler_fixes, generate_decompiler_fixes_file, register_decompiler_fixes,
    clear_decompiler_fixes, preload_per_function_decompiler_fixes
)
from ghidra_annotations.annotations.pseudocode.function_compile import compile_functions_after_export
from ghidra_annotations.annotations.pseudocode.function_post import PostContext, process_python_only
from ghidra_annotations.annotations.pseudocode.function_results import (
    ERROR_REPORT, Progress, collect_results, log_function_times, log_summary, write_error_report
)
from ghidra_annotations.annotations.pseudocode.functions import load_vtable_data
from ghidra_annotations.annotations.pseudocode.globals import (
    extract_globals_and_constants, build_write_xref_addresses
)
from ghidra_annotations.annotations.pseudocode.header_compile import (
    verify_headers_after_export, verify_globals_after_export
)
from ghidra_annotations.annotations.pseudocode.headers import export_header_files
from ghidra_annotations.annotations.pseudocode.json_cache import read_json
from ghidra_annotations.annotations.pseudocode.keep_drift_report import generate_keep_drift_report
from ghidra_annotations.annotations.pseudocode.keep_sync_report import generate_keep_sync_report
from ghidra_annotations.annotations.pseudocode.output import export_function_prototypes
from ghidra_annotations.annotations.pseudocode.parallel import (
    DecompileContext, DecompilerThreadLocal, DecompileWorker, DEFAULT_NUM_THREADS, dispose_decompilers
)
from ghidra_annotations.annotations.pseudocode.pcode import load_switch_table_data, load_noreturn_functions
from ghidra_annotations.annotations.pseudocode.phase_timer import PhaseTimer
from ghidra_annotations.annotations.pseudocode.proto import (
    register_proto_overrides, apply_proto_overrides, generate_proto_overrides_file, proto_cache,
    PROTO_OVERRIDES_FILENAME
)
from ghidra_annotations.annotations.pseudocode.shim_compile import verify_shims_after_export
from ghidra_annotations.annotations.pseudocode.static_analysis import run_static_analysis_after_export
from ghidra_annotations.annotations.pseudocode.static_analysis_suspects import (
    run_after_static_analysis as run_static_analysis_suspects_pass
)
from ghidra_annotations.annotations.pseudocode.strings import build_string_map
from ghidra_annotations.annotations.pseudocode.suspects import build_global_interval_map
from ghidra_annotations.annotations.pseudocode.transforms import replacements_cache, pcode_overrides_cache
from ghidra_annotations.annotations.pseudocode.vtable_calls import (
    update_function_json_files as update_vtable_indirect_callers
)
from ghidra_session import on_failure


def register_pcode_overrides(src_dir):
    """Load pcode overrides from JSON files and register them with DecompileCallback.

    Scans JSON files in src_dir for 'pcode_overrides' key which should be a dict
    mapping instruction addresses (as hex strings) to lists of pcode operation strings.

    Also populates the Python cache for preserving overrides in output JSON.

    Returns the count of overrides registered.
    """

    # Check source dir
    if not os.path.isdir(src_dir):
        return 0

    # Find json file
    override_count = 0
    for root, _dirs, files in os.walk(src_dir):
        for filename in files:
            if not filename.endswith('.json'):
                continue

            # Load json
            filepath = os.path.join(root, filename)

            # Get overrides
            data = read_json(filepath, "pcode_overrides", dict)
            overrides = data.get('pcode_overrides')
            if not overrides:
                continue
            if not isinstance(overrides, dict):
                raise ValueError("The pcode_overrides in %s is not a dict" % filepath)

            # Cache for preservation in output JSON
            pcode_overrides_cache.set_cache(filepath, overrides)

            # Parse function address
            func_addr = int(data['function']['address'], 16)

            # Register each override with decompiler
            for instr_addr_str, pcode_lines in overrides.items():
                instr_addr = int(instr_addr_str, 16)
                java_list = ArrayList()
                for line in pcode_lines:
                    java_list.add(line)
                log_info("Registering pcode override: func=0x%x instr=0x%x (%d ops)" % (func_addr, instr_addr, len(pcode_lines)))
                DecompileCallback.registerPcodeOverride(func_addr, instr_addr, java_list)
                override_count += 1
    return override_count


# What an export checks once its files are written, and whether it does by default:
#   header_compile    compile the generated headers, globals and shims
#   function_compile  compile each function's .cpp on its own
#   static_analysis   run clang-analyzer, cppcheck and clang-tidy on the
#                     functions, and promote their findings to suspects
DEFAULT_CHECKS = {'header_compile': True, 'function_compile': True, 'static_analysis': True}


@dataclass(frozen=True)
class ExportPaths:
    """The folders of one program's annotations."""
    root: str

    @property
    def pseudocode(self):
        return os.path.join(self.root, "pseudocode")

    @property
    def include(self):
        return os.path.join(self.pseudocode, "include")

    @property
    def src(self):
        return os.path.join(self.pseudocode, "src")

    @property
    def reports(self):
        return os.path.join(self.root, "reports")

    @property
    def vtables(self):
        return os.path.join(self.root, "vtables")

    @property
    def repo(self):
        return os.path.dirname(os.path.dirname(self.root))


def _preload(paths, timer):
    """Cache what users have written into the last export's files, which the cleanup deletes.

    The pcode overrides are cached by register_pcode_overrides.
    """
    with timer.phase("Preload callfixups"):
        log_info("Pre-loading global callfixups.json...")
        callfixups_cache.preload_global(paths.pseudocode, CALLFIXUPS_FILENAME)
    with timer.phase("Preload proto_overrides"):
        log_info("Pre-loading global proto_overrides.json...")
        proto_cache.preload_global(paths.pseudocode, PROTO_OVERRIDES_FILENAME)
        log_info("Pre-loading per-function proto_overrides from existing JSON files...")
        proto_cache.preload_directory(paths.src)
    with timer.phase("Preload decompiler_fixes"):
        log_info("Pre-loading global decompiler_fixes.json...")
        preload_decompiler_fixes(paths.pseudocode)
        log_info("Pre-loading per-function decompiler_fixes from existing JSON files...")
        preload_per_function_decompiler_fixes(paths.src)
    with timer.phase("Preload custom replacements"):
        log_info("Pre-loading custom replacements from existing JSON files...")
        replacements_cache.preload_directory(paths.src)
    with timer.phase("Preload chunked flags"):
        log_info("Pre-loading chunked flags from existing JSON files...")
        preload_chunked_flags(paths.src)


def _register_overrides(current_program, paths):
    """Write the global override files again from the cached data, and register them with the decompiler."""
    # For CRT functions (e.g., stack_probe)
    if register_callfixups(generate_callfixups_file(paths.pseudocode)) > 0:
        log_info("Java hasCallFixups() returns: %s" % DecompileCallback.hasCallFixups())

    # For variadic/ambiguous calls
    proto_overrides_path = generate_proto_overrides_file(paths.pseudocode)
    proto_override_count = register_proto_overrides(proto_overrides_path, proto_cache.function_entries())
    apply_proto_overrides(current_program)
    if proto_override_count > 0:
        log_info("Java hasRegisteredProtoOverrides() returns: %s" % HighFunction.hasRegisteredProtoOverrides())

    generate_decompiler_fixes_file(paths.pseudocode)


def _load_if_present(path, load, missing):
    """What load makes of a file or folder of the export; without one, None and a log line that says so."""
    if os.path.exists(path):
        return load(path)
    log_info("No %s found at %s - %s" % (os.path.basename(path), path, missing))
    return None


def _load_json(path):
    with open(path, 'r', encoding='utf-8') as f:
        return json.load(f)


def _load_lookups(paths, timer):
    """DecompileContext's lookups from the categories exported before this one."""
    with timer.phase("Load vtable data"):
        vtable_data = _load_if_present(paths.vtables, load_vtable_data, "skipping vtable analysis")
        if vtable_data:
            log_info("Loaded vtable data: %d vtable addresses, %d functions in vtables" % (
                len(vtable_data.get('vtable_addrs', set())), len(vtable_data.get('func_to_vtables', {}))))
    # Switch targets and noreturn functions make the ESP tracking follow the control flow
    with timer.phase("Load switch table data"):
        switch_targets = _load_if_present(os.path.join(paths.root, "switch_tables", "switch_tables.json"),
                                          load_switch_table_data, "switch target tracking disabled")
    with timer.phase("Load noreturn function data"):
        noreturn_addrs = _load_if_present(os.path.join(paths.root, "functions"),
                                          load_noreturn_functions, "noreturn tracking disabled")
    # For the CALLIND stdcall handling
    with timer.phase("Load function conventions"):
        func_conventions = _load_if_present(os.path.join(paths.root, "func_conventions", "func_conventions.json"),
                                            _load_json, "CALLIND convention tracking disabled")
    log_info("Loaded %d switch statements, %d noreturn functions and %d function conventions" % (
        len(switch_targets or ()), len(noreturn_addrs or ()), len(func_conventions or ())))
    return {'vtable_data': vtable_data, 'switch_targets': switch_targets, 'noreturn_addrs': noreturn_addrs,
            'func_conventions': func_conventions}


def _extract_data(current_program, paths, timer):
    """(string map, globals, constants) of the program."""
    with timer.phase("Build string map"):
        log_info("Building string map for symbol replacement")
        string_map = build_string_map(current_program.getListing().getDefinedData(True))
        log_info("Built string map with %d entries" % len(string_map))
    with timer.phase("Build write xref addresses"):
        log_info("Building write xref addresses set from cross-references")
        write_xref_addrs = frozenset(build_write_xref_addresses(paths.root))
    with timer.phase("Extract globals and constants"):
        log_info("Extracting globals and constants")
        return (string_map, *extract_globals_and_constants(current_program, string_map, write_xref_addrs))


def _post_context(paths, globals_list, constants_list, timer):
    with timer.phase("Build constants map"):
        log_info("Building constants map for inline replacement")
        constants_map = build_constants_map(constants_list)
        log_info("Built constants map with %d inline-able constants" % len(constants_map))
    with timer.phase("Build global interval maps"):
        global_interval_map = build_global_interval_map(globals_list)
        address_interval_map = build_global_interval_map(globals_list + constants_list)
        log_info("Built interval maps with %d entries for displaced access detection and %d for raw-address "
                 "constant detection" % (len(global_interval_map), len(address_interval_map)))
    return PostContext(paths.src, constants_map, global_interval_map, address_interval_map)


def _worker_result(future):
    """(the function's result, None), or (None, why it has none)."""
    errors = []
    with on_failure(errors.append):
        result = future.result()
        if result.success:
            return result, None
        return None, "Decompile failed %s: %s" % (result.func_name, result.error)
    return None, "Decompile exception: %s" % errors[0]


def _run_workers(functions_to_process, worker_of, num_threads):
    """(the decompilation results, the errors), both in the order of the functions.

    The files' batches, the log and the report must not hang on which thread finished first.
    """
    progress = Progress("Decompiled", len(functions_to_process))
    log_info("Submitting %d decompilation tasks" % len(functions_to_process))
    with ThreadPoolExecutor(max_workers=num_threads) as executor:
        futures = [executor.submit(worker_of(func)) for func in functions_to_process]
        for _ in as_completed(futures):
            progress.step()
    outcomes = [_worker_result(future) for future in futures]
    return [result for result, _ in outcomes if result], [error for _, error in outcomes if error]


def _decompile(functions_to_process, context, post_context, num_threads):
    """Decompile and post-process the functions on worker threads: _run_workers' results and errors."""
    # The per-function fixes (e.g., MULTIEQUAL stack trace fix) go to the C++
    # global registry, so any interface can register them for all
    fixes_interface = context.decompilers.get()
    fixes_count = register_decompiler_fixes(fixes_interface)
    if fixes_count > 0:
        log_info("Registered decompiler fixes for %d functions" % fixes_count)
    process = functools.partial(process_python_only, context=post_context)
    results, errors = _run_workers(
        functions_to_process, lambda func: DecompileWorker(func, context, process), num_threads)
    if fixes_count > 0:
        clear_decompiler_fixes(fixes_interface)
    log_info("Disposed %d decompiler interfaces" % dispose_decompilers())

    refused = [r for r in results if r.raw_decompiled_code.startswith("// Decompilation failed")]
    log_info("Decompilation complete: %d succeeded, %d failed, %d refused by decompiler" % (
        len(results) - len(refused), len(errors), len(refused)))
    for r in refused[:5]:
        log_warning("Decompiler refused %s: %s" % (r.func_name, r.raw_decompiled_code.splitlines()[-1]))
    return results, errors


def _verify_data_files(paths, num_threads, strict, timer):
    """Compile the generated headers, globals and shims. A strict export stops at the first two that fail."""
    make_dirs(paths.reports)
    options = {'max_workers': num_threads, 'reports_dir': paths.reports, 'repo_dir': paths.repo}
    for kind, report, verify in (("Header", "header_compilation.txt", verify_headers_after_export),
                                 ("Globals", "globals_compilation.txt", verify_globals_after_export)):
        with timer.phase("Verify %s compile" % kind.lower()):
            compiled = verify(paths.pseudocode, **options)
        if not compiled:
            log_info("ERROR: %s compilation failed" % kind)
            if strict:
                raise RuntimeError("%s compilation failed. See reports/%s for details." % (kind, report))
    with timer.phase("Verify shims compile"):
        if not verify_shims_after_export(paths.pseudocode, **options):
            log_info("WARNING: Shim compilation had failures (non-blocking)")


def _compile_functions(paths, num_threads, timer):
    with timer.phase("Function compilation verification"):
        compile_result = compile_functions_after_export(
            paths.pseudocode, compiler=DEFAULT_COMPILER, num_threads=num_threads,
            reports_dir=paths.reports, repo_dir=paths.repo)
        if compile_result:
            log_info("Function compilation: %d/%d successful (%.1f%%)" % (
                compile_result['successful'], compile_result['total'], compile_result['success_rate']))


def _analyse_functions(paths, num_threads, deep_analysis, timer):
    with timer.phase("Static analysis"):
        log_info("Running static analysis...")
        # Far more memory-hungry than decompilation: each worker runs clang-tidy,
        # clang-analyzer and cppcheck, every one re-parsing the ~6MB header tree.
        sa_result = run_static_analysis_after_export(
            paths.pseudocode, num_threads=num_threads, repo_dir=paths.repo, deep=deep_analysis)
        if sa_result:
            log_info("Static analysis: %d files analyzed, %d findings" % (
                sa_result['total_files'], sa_result['total_diagnostics']))
    # Promote whitelisted static-analysis findings into per-function suspects
    with timer.phase("Static-analysis suspects"):
        run_static_analysis_suspects_pass(paths.pseudocode)


def _write_reports(paths, timer):
    """Write the reports on the exported code, after its compilation, whose status the analysis includes."""
    make_dirs(paths.reports)
    for name, generators in (
            ("analysis report", (generate_analysis_report,)),
            ("DAT globals report", (generate_dat_report, generate_struct_detection_report, generate_globals_gap_report)),
            ("ADJ pointer types report", (generate_adj_pointer_report,)),
            ("actor cast mismatch report", (generate_actor_cast_report,)),
            # .keep files the export has left behind: orphaned by a rename, or with a
            # definition or header that no longer matches the .cpp/.c just written
            ("keep-sync report", (generate_keep_sync_report,)),
            # .keep files the export has caught up with: identical code, or a few lines off
            ("keep-drift report", (generate_keep_drift_report,))):
        with timer.phase("Generate " + name):
            log_info("Generating %s..." % name)
            for generate in generators:
                generate(paths.src, paths.reports)
    # Every adjacency-sentinel rewrite applied during this export. Grepping this
    # file is the fastest way to audit the transform's output.
    with timer.phase("Write adjacency-sentinel rewrites report"):
        write_adjacency_report(paths.reports)


def _prepare(current_program, paths, timer):
    """Carry the overrides over from the last export, delete its files and register the overrides."""
    pcode_override_count = register_pcode_overrides(paths.src)
    if pcode_override_count > 0:
        log_info("Loaded %d P-code overrides from JSON files" % pcode_override_count)
        log_info("Java hasPcodeOverrides() returns: %s" % DecompileCallback.hasPcodeOverrides())
    _preload(paths, timer)
    with timer.phase("Cleanup existing files"):
        log_info("Cleaning up existing pseudocode files before export")
        delete_pseudocode(paths.root)
        make_dirs(paths.pseudocode)
    _register_overrides(current_program, paths)


def _write_data_files(paths, functions, data, type_to_path_map, timer):
    """Write the prototypes, the constants and the globals.

    functions are the Ghidra functions and their decompilation results, whose
    signatures are more accurate than getPrototypeString().
    """
    functions_to_process, decompile_results = functions
    globals_list, constants_list = data
    with timer.phase("Generate prototype files"):
        prototypes = build_prototypes_from_decompile_results(decompile_results, functions_to_process)
        write_prototype_files(prototypes, paths.include, type_to_path_map)
        write_crt_header(functions_to_process, paths.include)
    with timer.phase("Generate constants files"):
        write_constant_files(constants_list, prototypes, paths.include, type_to_path_map)
    with timer.phase("Generate globals files"):
        write_global_files(globals_list, paths.include, paths.src, type_to_path_map)


def _finish_functions(paths, collected, timer):
    """Write what needs every function's data."""
    with timer.phase("Generate function prototypes"):
        log_info("Generating function prototype headers")
        log_info("Found %d function groups: %s" % (len(collected.function_groups), list(collected.function_groups)))
        export_function_prototypes(paths.pseudocode, collected.function_groups)
    # Second pass: update the JSON files with the indirect callers
    with timer.phase("Vtable indirect caller analysis"):
        if os.path.isdir(paths.vtables):
            log_info("Running second pass: analyzing vtable indirect callers...")
            update_vtable_indirect_callers(paths.src, paths.vtables)
        else:
            log_info("Skipping vtable indirect caller analysis (no vtables directory)")


def _log_throughput(files_created, total_time, num_threads):
    if files_created > 0 and total_time > 0:
        log_info("")
        log_info("THROUGHPUT STATISTICS")
        log_info("=" * 60)
        log_info("  Functions per second:     %.2f" % (files_created / total_time))
        log_info("  Avg time per function:    %.3fs" % (total_time / files_created))
        log_info("  Thread count:             %d" % num_threads)
        log_info("=" * 60)


def _functions_of(current_program, timer):
    """The functions of the program that are its own."""
    with timer.phase("Collect functions"):
        functions = [func for func in current_program.getFunctionManager().getFunctions(True)
                     if not is_function_external(func)]
        log_info("Found %d functions to process" % len(functions))
        return functions


def _decompile_context(current_program, paths, string_map, globals_list, timer):
    """The DecompileContext, with the adjacency-sentinel transform's own ready too."""
    with timer.phase("Build global symbols map"):
        # Once, as it is expensive
        log_info("Building global symbols map for assembly annotations")
        global_symbols = build_global_symbols_map(current_program.getSymbolTable())
        log_info("Built global symbols map with %d symbols" % len(global_symbols))
    # The globals give the pool array counts, the symbols the next global after
    # a pool, which gates each rewrite
    with timer.phase("Init adjacency-sentinel context"):
        init_adjacency_context(globals_list, global_symbols)
    return DecompileContext(current_program, DecompilerThreadLocal(current_program), string_map, global_symbols,
                            **_load_lookups(paths, timer))


def export_pseudocode(current_program, path, strict=False, deep_analysis=False, checks=None):
    """Export pseudocode for all functions in the program.

    Args:
        current_program: The Ghidra program
        path: Base directory for output files
        strict: If True, raise RuntimeError when compilation fails.
                If False (default), errors are logged to reports but export continues.
        deep_analysis: If True, use deep static analysis mode (longer timeouts).
        checks: {check: whether to run it}, over DEFAULT_CHECKS.
    """
    checks = dict(DEFAULT_CHECKS, **(checks or {}))
    paths = ExportPaths(os.path.abspath(path))
    timer = PhaseTimer()
    timer.start_total()

    _prepare(current_program, paths, timer)
    with timer.phase("Export header files"):
        type_to_path_map = export_header_files(current_program, paths.include)
    string_map, globals_list, constants_list = _extract_data(current_program, paths, timer)

    # Decompiled first, for the signatures the prototypes take
    context = _decompile_context(current_program, paths, string_map, globals_list, timer)
    functions = _functions_of(current_program, timer)
    num_threads = min(DEFAULT_NUM_THREADS, max(1, len(functions)))
    post_context = _post_context(paths, globals_list, constants_list, timer)
    with timer.phase("Parallel decompile+process (%d threads)" % num_threads):
        results, decompile_errors = _decompile(functions, context, post_context, num_threads)

    _write_data_files(paths, (functions, results), (globals_list, constants_list), type_to_path_map, timer)
    if checks['header_compile']:
        _verify_data_files(paths, num_threads, strict, timer)
    else:
        log_info("Skipping header, globals and shim compilation (--no-header-compile)")

    with timer.phase("Collect processed results (main thread)"):
        collected = collect_results(results)
    error_count = write_error_report(paths.reports, [
        ("Decompilation failures", decompile_errors), ("Processing failures", collected.process_errors),
        ("Write failures", collected.write_errors)])
    log_function_times(collected, results, timer.format_duration)
    log_summary(collected)

    _finish_functions(paths, collected, timer)
    if checks['function_compile']:
        _compile_functions(paths, num_threads, timer)
    else:
        log_info("Skipping function compilation (--no-function-compile)")
    if checks['static_analysis']:
        _analyse_functions(paths, num_threads, deep_analysis, timer)
    else:
        log_info("Skipping static analysis (--no-static-analysis)")
    _write_reports(paths, timer)
    _log_throughput(collected.files_created, timer.log_summary(), num_threads)

    # To free memory
    DecompileCallback.clearPcodeOverrides()
    DecompileCallback.clearCallFixups()
    HighFunction.clearProtoOverrides()

    # Last, so that one bad function costs the others nothing
    if error_count:
        raise RuntimeError("%d function(s) or file(s) were not fully exported. "
                           "See reports/%s for details." % (error_count, ERROR_REPORT))
    log_info("Export complete - created %d pseudocode files" % collected.files_created)
