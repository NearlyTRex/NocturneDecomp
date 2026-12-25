# Standard library imports
import json
import os
from types import SimpleNamespace

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import data_files as df
from ghidra_annotations.annotations.pseudocode import exporter as e
from ghidra_annotations.annotations.pseudocode import function_results as fr
from ghidra_annotations.annotations.pseudocode import phase_timer


@pytest.fixture(name = "logs")
def fixture_logs(monkeypatch):
    lines = []
    for module in (e, df, fr, phase_timer):
        monkeypatch.setattr(module, "log_info", lines.append)
    monkeypatch.setattr(e, "log_warning", lambda text: lines.append("WARN " + text))
    return lines


class Callback:
    """DecompileCallback / HighFunction: records registrations and clears."""

    def __init__(self):
        self.calls = []

    def __getattr__(self, name):
        def call(*args):
            self.calls.append((name,) + args)
            return True
        return call


# --- register_pcode_overrides -----------------------------------------------------------

def test_overrides_register_from_each_function_json(tmp_path, monkeypatch, logs):
    callback, cached = Callback(), []
    monkeypatch.setattr(e, "DecompileCallback", callback)
    monkeypatch.setattr(e.pcode_overrides_cache, "set_cache", lambda path, value: cached.append((os.path.basename(path), value)))
    files = {
        "a.json": {"function": {"address": "0x401000"}, "pcode_overrides": {"0x401005": ["COPY", "INT_ADD"], "401009": ["RETURN"]}},
        "no_overrides.json": {"function": {"address": "00401000"}},
    }
    (tmp_path / "sub").mkdir()
    for name, data in files.items():
        (tmp_path / "sub" / name).write_text(json.dumps(data))
    (tmp_path / "notes.txt").write_text("{}")
    assert e.register_pcode_overrides(str(tmp_path)) == 2
    assert sorted(callback.calls) == [
        ("registerPcodeOverride", 0x401000, 0x401005, ["COPY", "INT_ADD"]),
        ("registerPcodeOverride", 0x401000, 0x401009, ["RETURN"])]
    # Cached for the output JSON
    assert [name for name, _ in cached] == ["a.json"]


@pytest.mark.parametrize("data, error", [
    ("{", "Could not read pcode_overrides"),
    ({"function": {"address": "00401000"}, "pcode_overrides": ["COPY"]}, "is not a dict"),
    ({"pcode_overrides": {"00402000": ["COPY"]}}, "function"),
    ({"function": {"address": "00403000"}, "pcode_overrides": {"zz": ["COPY"]}}, "'zz'"),
])
def test_overrides_that_cannot_be_registered_are_an_error(tmp_path, monkeypatch, data, error):
    monkeypatch.setattr(e, "DecompileCallback", Callback())
    (tmp_path / "f.json").write_text(data if isinstance(data, str) else json.dumps(data))
    with pytest.raises((KeyError, ValueError), match = error):
        e.register_pcode_overrides(str(tmp_path))


def test_no_source_dir_has_no_overrides(tmp_path):
    assert e.register_pcode_overrides(str(tmp_path / "missing")) == 0


# --- export_pseudocode -------------------------------------------------------------------

class Program:
    def __init__(self, funcs):
        self.funcs = funcs

    def getListing(self):
        return SimpleNamespace(getDefinedData = lambda forward: [])

    def getFunctionManager(self):
        return SimpleNamespace(getFunctions = lambda forward: list(self.funcs))

    def getReferenceManager(self):
        return "references"

    def getSymbolTable(self):
        return "symbols"


def processed(name, suspects = 0, contents = None, virtual = None, success = True):
    return {"func_name": name, "func_addr": "0", "total_time": 1.0, "decompile_time": 0.5, "assembly_time": 0.2,
            "transform_time": 0.2, "output_time": 0.1, "success": success, "suspect_count": suspects,
            "contents": {"cpp_path": name + ".cpp", "cpp_content": "x"} if contents is None else contents,
            "virtual_filename": virtual, "function_group_entry": {"name": name} if virtual else None,
            "problems": []}


def decompiled(name, success = True, processed = None, process_error = None, code = "int f(void)"):
    return SimpleNamespace(func_name = name, success = success, error = "bad" if not success else None,
                           decompile_time = 1.0, assembly_time = 0.5, pcode_time = 0.25,
                           raw_decompiled_code = code, process_error = process_error, processed = processed)


STUBS = {
    "register_pcode_overrides": 0, "preload_decompiler_fixes": None, "preload_per_function_decompiler_fixes": None,
    "delete_pseudocode": None, "generate_callfixups_file": "callfixups.json", "register_callfixups": 0,
    "generate_proto_overrides_file": "proto.json", "register_proto_overrides": 0, "apply_proto_overrides": None,
    "generate_decompiler_fixes_file": "fixes.json", "export_header_files": {"T": "types/t.h"},
    "build_string_map": {}, "build_write_xref_addresses": set(), "extract_globals_and_constants": ([], []),
    "build_global_symbols_map": {}, "load_vtable_data": {"func_to_vtables": {"a": 1}, "vtable_addrs": {1, 2}},
    "load_switch_table_data": {"s": 1}, "load_noreturn_functions": {1}, "register_decompiler_fixes": 0,
    "build_constants_map": {}, "build_global_interval_map": [], "clear_decompiler_fixes": None,
    "dispose_decompilers": 1, "build_prototypes_from_decompile_results": [{"name": "f"}],
    "split_data_by_address_range": {"0x400000": ["a"], "0x500000": ["b"]},
    "generate_prototypes_header_file": "PROTOS", "write_header_file": None, "generate_crt_header": "",
    "generate_system_aggregate": None, "constant_range_dependencies": {"0x400000": [], "0x500000": []},
    "extract_function_references_from_constants": [], "get_function_address_ranges": [],
    "generate_constants_file": "CONSTS", "generate_globals_header_file": "GLOBALS_H",
    "generate_globals_cpp_file": "GLOBALS_CPP", "verify_headers_after_export": True,
    "verify_globals_after_export": True, "verify_shims_after_export": True, "write_batched_files": [],
    "export_function_prototypes": None, "update_vtable_indirect_callers": None,
    "compile_functions_after_export": None, "run_static_analysis_after_export": None,
    "run_static_analysis_suspects_pass": None, "generate_analysis_report": None, "generate_dat_report": None,
    "generate_struct_detection_report": None, "generate_globals_gap_report": None,
    "generate_adj_pointer_report": None, "generate_actor_cast_report": None, "generate_keep_sync_report": None,
    "generate_keep_drift_report": None,
}


class Export:
    """export_pseudocode with every collaborator recorded and answering from `answers`."""

    def __init__(self, monkeypatch, tmp_path):
        self.path = tmp_path / "nocedit.exe"
        self.path.mkdir()
        self.calls, self.answers, self.results = [], dict(STUBS), {}
        self.callback, self.high = Callback(), Callback()
        for name in STUBS:
            for module in (module for module in (e, df, fr) if hasattr(module, name)):
                monkeypatch.setattr(module, name, self.stub(name))
        monkeypatch.setattr(e, "DecompileCallback", self.callback)
        monkeypatch.setattr(e, "HighFunction", self.high)
        monkeypatch.setattr(e, "DEFAULT_NUM_THREADS", 1)
        monkeypatch.setattr(fr, "PROCESS_BATCH_SIZE", 1)
        monkeypatch.setattr(e, "is_function_external", lambda func: func == "external")
        monkeypatch.setattr(e, "DecompilerThreadLocal", lambda program: SimpleNamespace(get = lambda: "interface"))
        monkeypatch.setattr(e, "DecompileWorker", self.worker)
        for cache in (e.callfixups_cache, e.proto_cache):
            monkeypatch.setattr(cache, "preload_global", self.stub("preload_global"))
        monkeypatch.setattr(e.proto_cache, "preload_directory", self.stub("proto_preload_directory"))
        monkeypatch.setattr(e.proto_cache, "function_entries", lambda: [])
        monkeypatch.setattr(e.replacements_cache, "preload_directory", self.stub("replacements_preload_directory"))
        monkeypatch.setattr(e, "preload_chunked_flags", self.stub("preload_chunked_flags"))
        monkeypatch.setattr(e, "init_adjacency_context", self.stub("init_adjacency"))
        monkeypatch.setattr(e, "write_adjacency_report", self.stub("write_adjacency_report"))

    def stub(self, name):
        def call(*args, **kwargs):
            self.calls.append((name, args, kwargs))
            answer = self.answers.get(name)
            return answer(*args) if callable(answer) else answer
        return call

    def worker(self, func, *args, **kwargs):
        def run():
            answer = self.results[func]
            if isinstance(answer, Exception):
                raise answer
            return answer
        return run

    def called(self, name):
        return [c for c in self.calls if c[0] == name]

    def run(self, funcs, **flags):
        e.export_pseudocode(Program(funcs), str(self.path), **flags)


@pytest.fixture(name = "export")
def fixture_export(monkeypatch, tmp_path, logs):
    return Export(monkeypatch, tmp_path)


def test_a_full_export_writes_every_file_and_report(export, logs):
    export.answers.update({
        "register_pcode_overrides": 3, "register_callfixups": 2, "register_proto_overrides": 1,
        "register_decompiler_fixes": 4, "generate_crt_header": "CRT",
        "extract_globals_and_constants": (["g1", "g2"], ["c1", "c2"]),
        "extract_function_references_from_constants": lambda consts: ["f"] if consts == ["a"] else [],
        "compile_functions_after_export": {"successful": 9, "total": 10, "success_rate": 90.0},
        "run_static_analysis_after_export": {"total_files": 5, "total_diagnostics": 7}})
    for name in ("vtables", "functions", "switch_tables", "func_conventions"):
        (export.path / name).mkdir()
    (export.path / "switch_tables" / "switch_tables.json").write_text("{}")
    (export.path / "func_conventions" / "func_conventions.json").write_text('{"f": "__stdcall"}')
    every_file = {"cpp_path": "a.cpp", "cpp_content": "a", "mmx_cpp_path": "a.mmx.cpp", "mmx_cpp_content": "m",
                  "byval_cpp_path": "a.byval.cpp", "byval_cpp_content": "b", "chunked_cpp_path": "a.chunked.cpp",
                  "chunked_cpp_content": "c", "asm_path": "a.asm", "asm_content": "s", "json_path": "a.json",
                  "json_content": "j", "pcode_path": "a.pcode", "pcode_content": "p"}
    special = {0: decompiled("f0", processed = processed("f0"), code = "// Decompilation failed\n// too big"),
               4: decompiled("f4", processed = {}),
               5: decompiled("f5", processed = processed("f5", suspects = 2, contents = every_file, virtual = "core/a.cpp")),
               6: decompiled("f6", processed = processed("f6", virtual = "core/a.cpp")),
               7: decompiled("f7", processed = None),
               8: decompiled("f8", processed = processed("f8", success = False)),
               9: decompiled("f9", processed = processed("f9", contents = {}))}
    for i in range(10, 19):
        special[i] = decompiled(f"f{i}", process_error = "boom")
    funcs = ["raises", "fails", "external"] + [f"f{i}" for i in range(100)]
    export.results = {"raises": RuntimeError("worker died"), "fails": decompiled("fails", success = False)}
    for i in range(100):
        export.results[f"f{i}"] = special.get(i) or decompiled(f"f{i}", processed = processed(f"f{i}"))
    # One function's failure costs the others nothing, but the export says it was not whole
    with pytest.raises(RuntimeError, match = "14 function.s. or file.s. were not fully exported. See reports/"):
        export.run(funcs)

    include = export.path / "pseudocode" / "include"
    written = sorted(os.path.relpath(c[1][0], str(include)) for c in export.called("write_header_file"))
    assert written == ["constants.h", "constants/constants_400000.h", "constants/constants_500000.h", "globals.h",
                       "globals/globals_400000.h", "globals/globals_500000.h", "prototypes.h",
                       "prototypes/prototypes_400000.h", "prototypes/prototypes_500000.h", "system/crt.h"]
    assert (export.path / "pseudocode" / "src" / "globals" / "globals_500000.cpp").read_text() == "GLOBALS_CPP\n"
    assert "Loaded 3 P-code overrides from JSON files" in logs
    assert "Loaded 1 switch statements, 1 noreturn functions and 1 function conventions" in logs
    assert [c[0] for c in export.callback.calls] == ["hasPcodeOverrides", "hasCallFixups", "clearPcodeOverrides", "clearCallFixups"]
    assert [c[0] for c in export.high.calls] == ["hasRegisteredProtoOverrides", "clearProtoOverrides"]
    assert export.called("clear_decompiler_fixes") and export.called("update_vtable_indirect_callers")
    assert export.called("run_static_analysis_suspects_pass") and export.called("generate_system_aggregate")
    assert "WARN Decompiler refused f0: // too big" in logs
    assert export.called("export_function_prototypes")[0][1][1] == {"core/a.cpp": [{"name": "f5"}, {"name": "f6"}]}
    # Files go out in batches of 4 or more; f5's 7 fill one alone, and 2 are left for the end
    batches = [c[1][0] for c in export.called("write_batched_files")]
    assert sum(len(b) for b in batches) == 7 + 86 and [len(b) for b in batches].count(7) == 1
    assert "Writing final batch of 2 files" in logs
    assert any(line.startswith("  Constants range 0x400000 references 1 functions") for line in logs)
    assert not any(line.startswith("  Constants range 0x500000") for line in logs)
    report = (export.path / "reports" / "decompilation_errors.txt").read_text()
    assert "Decompilation failures: 2\n  - Processing failures: 12\n" in report
    assert "Decompile exception: worker died" in report and "Decompile failed fails: bad" in report
    assert "Process missing for f7" in report and "Process failed: f8" in report
    assert "Process exception f4: 'problems'" in report and "Process exception f10: boom" in report
    assert "  ... and 4 more errors (see report for full list)" in logs
    assert "Decompiled: 100/102" in " ".join(logs) and "Collected: 100/100" in " ".join(logs)
    assert "Function compilation: 9/10 successful (90.0%)" in logs
    assert "Static analysis: 5 files analyzed, 7 findings" in logs
    assert "  Found 2 suspect patterns in f5" in logs and "THROUGHPUT STATISTICS" in logs


def test_results_are_written_and_reported_in_submission_order_whichever_finishes_first(export, monkeypatch):
    monkeypatch.setattr(e, "as_completed", lambda futures: list(futures)[::-1])
    funcs = ["f0", "bad0", "f1", "bad1", "f2"]
    export.results = {name: decompiled(name, processed = processed(name)) for name in ("f0", "f1", "f2")}
    export.results.update({name: decompiled(name, success = False) for name in ("bad0", "bad1")})
    with pytest.raises(RuntimeError, match = "2 function"):
        export.run(funcs)
    written = [path for c in export.called("write_batched_files") for path, _ in c[1][0]]
    assert written == ["f0.cpp", "f1.cpp", "f2.cpp"]
    report = (export.path / "reports" / "decompilation_errors.txt").read_text()
    assert report.index("Decompile failed bad0") < report.index("Decompile failed bad1")


def test_what_an_export_could_not_do_is_reported_and_an_old_report_goes(export):
    report = export.path / "reports" / "decompilation_errors.txt"
    export.results = {"f0": decompiled("f0", processed = dict(processed("f0"), problems = ["keep-resolution failed: bad"]))}
    export.answers["write_batched_files"] = lambda files: ["f0.cpp: disk full"]
    with pytest.raises(RuntimeError, match = "2 function"):
        export.run(["f0"])
    text = report.read_text()
    assert "f0: keep-resolution failed: bad\n" in text and "WRITE FAILURES (1)" in text and "f0.cpp: disk full" in text
    export.results = {"f0": decompiled("f0", processed = processed("f0"))}
    export.answers["write_batched_files"] = []
    export.run(["f0"])
    assert not report.exists()


def test_an_export_of_nothing_skips_what_it_was_told_to(export, logs):
    export.run([], checks = {"header_compile": False, "function_compile": False, "static_analysis": False})
    assert "Skipping header, globals and shim compilation (--no-header-compile)" in logs
    assert "Skipping function compilation (--no-function-compile)" in logs
    assert "Skipping static analysis (--no-static-analysis)" in logs
    assert "Skipping vtable indirect caller analysis (no vtables directory)" in logs
    assert any(line.startswith("No switch_tables.json found") for line in logs)
    assert any(line.startswith("No functions found at") for line in logs)
    assert any(line.startswith("No func_conventions.json found") for line in logs)
    assert "Functions with zero suspects: 0 (0.0%)" in logs and "THROUGHPUT STATISTICS" not in logs
    assert not (export.path / "reports" / "decompilation_errors.txt").exists()
    assert export.callback.calls == [("clearPcodeOverrides",), ("clearCallFixups",)]
    assert not export.called("clear_decompiler_fixes")


def test_failed_checks_do_not_stop_an_export_that_is_not_strict(export, logs):
    export.answers.update({"verify_headers_after_export": False, "verify_globals_after_export": False,
                           "verify_shims_after_export": False})
    export.results = {"fails": decompiled("fails", success = False)}
    with pytest.raises(RuntimeError, match = "1 function"):
        export.run(["fails"])
    assert "  Decompile failed fails: bad" in logs and not any("more errors" in line for line in logs)
    assert "ERROR: Header compilation failed" in logs and "ERROR: Globals compilation failed" in logs
    assert "WARNING: Shim compilation had failures (non-blocking)" in logs
    assert not any(line.startswith(("Function compilation:", "Static analysis:")) for line in logs)


def test_a_broken_conventions_file_stops_the_export(export):
    (export.path / "func_conventions").mkdir()
    (export.path / "func_conventions" / "func_conventions.json").write_text("{")
    with pytest.raises(json.JSONDecodeError):
        export.run([])


@pytest.mark.parametrize("failing, message", [
    ("verify_headers_after_export", "Header compilation failed"),
    ("verify_globals_after_export", "Globals compilation failed"),
])
def test_a_strict_export_stops_at_a_failed_check(export, failing, message):
    export.answers[failing] = False
    with pytest.raises(RuntimeError, match = message):
        export.run([], strict = True)
