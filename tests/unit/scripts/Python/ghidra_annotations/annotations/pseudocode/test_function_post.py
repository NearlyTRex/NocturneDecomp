# Imports
from types import SimpleNamespace

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import function_post as fp
from suspect_entries import kinds, suspect


class Post:
    """process_python_only's collaborators, answering from tables keyed by source text."""

    def __init__(self, monkeypatch, tmp_path):
        self.src = tmp_path / "src"
        self.src.mkdir()
        self.source = "core/a.cpp/f_FUN_00401000.cpp"
        self.content, self.cave, self.phantom, self.fyl2x, self.stale = {}, {}, {}, {}, {}
        self.asm, self.memcpy, self.memset, self.displaced, self.special = [], [], [], [], []
        self.pcode, self.pcode_resolved = [], []
        self.variadic, self.variadic_resolved = [], []
        self.align, self.align_resolved, self.call_esp, self.call_esp_resolved = [], [], [], []
        self.lea, self.param_mismatch, self.replacements, self.chunked = [], None, None, False
        self.mmx = self.byval = None
        self.virtual = "core/a.cpp"
        self.output, self.seen = None, {}
        self.contents = {"cpp_path": "x"}
        def table(name):
            return lambda code, *a, **k: [dict(s) for s in getattr(self, name).get(code, [])]

        def fixed(name):
            return lambda *a, **k: [dict(s) for s in getattr(self, name)]

        def pair(a, b):
            return lambda *x, **k: ([dict(s) for s in getattr(self, a)], [dict(s) for s in getattr(self, b)])

        patches = {
            "replace_constants_in_code": self.see("constants", lambda code, constants: code),
            "apply_all_transforms": lambda code, func_name = None: code,
            "generate_source_filename": lambda name, code: self.source,
            "apply_custom_replacements": lambda code, replacements: code + "\n// replaced",
            "summarize_stack_patterns": lambda raw: {"raw": raw},
            "detect_content_suspects": table("content"),
            "get_struct_layout_map": lambda src: {},
            "get_struct_size_map": lambda src: {},
            "get_enum_value_map": lambda src: {},
            "identify_assembly_suspects": fixed("asm"),
            "identify_missing_cave_copy": table("cave"),
            "identify_phantom_float_to_int": table("phantom"),
            "identify_dropped_fyl2x": table("fyl2x"),
            "identify_stale_enum_name": table("stale"),
            "extract_unreachable_block_addrs": lambda code: set(),
            "identify_unrolled_memset_blocks": fixed("memset"),
            "identify_unrolled_memcpy_blocks": fixed("memcpy"),
            "identify_pcode_suspects": pair("pcode", "pcode_resolved"),
            "identify_param_count_mismatch": lambda *a: self.param_mismatch,
            "identify_variadic_calls": self.see("variadic", pair("variadic", "variadic_resolved")),
            "identify_stack_align_anchor": pair("align", "align_resolved"),
            "identify_direct_call_esp_uncertainty": pair("call_esp", "call_esp_resolved"),
            "identify_lea_esp_stack_addr": fixed("lea"),
            "identify_special_functions": fixed("special"),
            "identify_displaced_global_access": fixed("displaced"),
            "calculate_complexity_metrics": lambda *a: {"lines": 1},
            "extract_virtual_filename": lambda name: self.virtual,
            "generate_function_file_contents": self.write,
        }
        for name, value in patches.items():
            monkeypatch.setattr(fp, name, value)
        for cache, value in ((fp.replacements_cache, lambda: self.replacements), (fp.pcode_overrides_cache, lambda: {"p": 1}),
                             (fp.proto_cache, lambda: {"q": 2}), (fp.per_function_fixes_cache, lambda: {"r": 3})):
            monkeypatch.setattr(cache, "load_for_function", self.see("json_path", lambda path, value = value: value()))
        monkeypatch.setattr(fp, "generate_mmx_asm_cpp", lambda result, code: self.mmx or code)
        monkeypatch.setattr(fp, "generate_byval_asm_cpp", lambda result, code: self.byval or code)
        monkeypatch.setattr(fp, "is_chunked", self.is_chunked)
        monkeypatch.setattr(fp, "generate_chunked_code", lambda code, name: "CHUNKED")

    def see(self, key, func):
        def call(*args, **kwargs):
            self.seen[key] = args
            return func(*args, **kwargs)
        return call

    def is_chunked(self, path):
        if self.chunked == "raise":
            raise ValueError("bad config")
        return self.chunked

    def write(self, _base, _source, result, code, variants, metadata):
        self.output = dict(vars(metadata), decompiled_code = code, variants = variants,
                           func_signature = result.func_signature)
        return self.contents

    def keep(self, text, ext = ".keep.cpp"):
        base = self.source.rsplit(".", 1)[0]
        path = self.src / (base + ext)
        path.parent.mkdir(parents = True, exist_ok = True)
        path.write_text(text)

    def run(self, code = "CPP", **fields):
        result = SimpleNamespace(
            func_name = "core_a.cpp_f_FUN_00401000", func_addr = "00401000", raw_decompiled_code = code,
            func_convention = "__cdecl", func_signature = "", stack_patterns_raw = "raw", func_globals = [],
            func_calls = [], assembly_code = "ASM", pcode_data = {}, param_estimates = {}, vtable_info = None,
            stack_frame = {}, is_ebp_frame = False, func_xrefs = [], func_addr_range = [],
            decompile_time = 1.0, assembly_time = 2.0, metadata_time = 3.0)
        for name, value in fields.items():
            setattr(result, name, value)
        processed = fp.process_python_only(result, fp.PostContext(str(self.src), {"K": 1}))
        return processed, self.output


@pytest.fixture(name = "post")
def fixture_post(monkeypatch, tmp_path):
    return Post(monkeypatch, tmp_path)


def test_a_function_without_a_keep_reports_every_detector(post):
    post.content = {"CPP": [suspect("raw_hex", "0x10"), suspect("decompiler_intrinsic", "ROUND")]}
    post.cave = {"CPP": [suspect("missing_cave_copy", "a")]}
    post.asm = [suspect("mmx_assembly", "PADDW"), suspect("asm_x", "y")]
    post.pcode, post.pcode_resolved = [suspect("badspacebase", "b")], [suspect("callind", "c")]
    post.param_mismatch = suspect("param_count_mismatch", "3")
    post.variadic_resolved = [suspect("variadic", "v", resolution_source = "proto")]
    post.align, post.call_esp, post.lea = [suspect("stack_align_anchor", "s")], [suspect("call_esp", "e")], [suspect("lea", "l")]
    post.special, post.displaced = [suspect("special_crt_function", "crt")], [suspect("displaced_global_access", "d")]
    post.align_resolved, post.call_esp_resolved = [suspect("a_r", "1")], [suspect("c_r", "2")]
    processed, out = post.run()
    assert kinds(out["suspects"]) == [("raw_hex", "0x10"), ("asm_x", "y"), ("missing_cave_copy", "a"),
                                      ("badspacebase", "b"), ("param_count_mismatch", "3"), ("call_esp", "e"),
                                      ("lea", "l"), ("displaced_global_access", "d")]
    # Resolved entries carry where they were resolved; pcode is the default
    assert kinds(out["resolved_suspects"]) == [("callind", "c", "pcode"), ("variadic", "v", "proto"),
                                               ("a_r", "1", "pcode"), ("c_r", "2", "pcode")]
    # The stack issue reaches the variadic detector
    assert post.seen["variadic"][2] is True
    assert out["compile_source"] == "cpp" and out["chunked"] is False
    assert out["variants"] == {"mmx": None, "byval": None, "chunked": None}
    assert out["replacements"] is None and out["decompiled_code"] == "CPP"
    assert (out["pcode_overrides"], out["proto_overrides"], out["decompiler_fixes"]) == ({"p": 1}, {"q": 2}, {"r": 3})
    assert post.seen["json_path"] == (str(post.src / "core/a.cpp/f_FUN_00401000.json"),)
    assert processed["success"] and processed["suspect_count"] == 8 and processed["virtual_filename"] == "core/a.cpp"
    assert processed["function_group_entry"] == {"name": "core_a.cpp_f_FUN_00401000", "address": "00401000", "signature": ""}
    assert processed["contents"] == {"cpp_path": "x"}
    assert processed["total_time"] >= 6.0


def test_the_variants_replacements_and_chunks_reach_the_output(post):
    post.mmx, post.byval, post.replacements, post.chunked, post.virtual = "MMX", "BYVAL", [{"a": "b"}], True, None
    post.contents = None
    processed, out = post.run()
    assert out["variants"] == {"mmx": "MMX", "byval": "BYVAL", "chunked": "CHUNKED"}
    assert out["decompiled_code"] == "CPP\n// replaced" and out["replacements"] == [{"a": "b"}]
    assert out["chunked"] is True
    assert processed["function_group_entry"] is None and processed["success"] is False


def test_a_chunk_config_that_fails_leaves_the_function_unchunked(post):
    post.chunked = "raise"
    result, out = post.run()
    assert out["chunked"] is False and result["problems"] == ["Chunk transform failed: bad config"]


@pytest.mark.parametrize("code, signature, convention, expected_sig, expected_code", [
    # The convention goes in and the spacing is normalized; warnings before the signature stay
    ("/* WARNING: x */\n\nint\nf(int a,\n  int b)\n\n{\n}", "int f (int a, int b)", "__stdcall",
     "int __stdcall f(int a,int b)", "/* WARNING: x */\n\nint __stdcall f(int a,int b)\n\n{\n}"),
    ("int\nf(void)\n\n{\n}", "int f(void)", "unknown", "int f(void)", "int f(void)\n\n{\n}"),
    ("/* WARNING: y */\n\n{\n}", "int f(void)", None, "int f(void)", "/* WARNING: y */\nint f(void)\n\n{\n}"),
    # No body to find: the code is left as it is
    ("int f(void);", "int f(void)", None, "int f(void)", "int f(void);"),
])
def test_the_signature_in_the_code_is_the_clean_one(post, code, signature, convention, expected_sig, expected_code):
    out = post.run(code, func_signature = signature, func_convention = convention)[1]
    assert out["func_signature"] == expected_sig and post.seen["constants"] == (expected_code, {"K": 1})


@pytest.mark.parametrize("source, keep_ext, compile_source", [
    ("core/a.c/f_FUN_00401000.c", ".keep.c", "keep.c"),
    ("core/a.c/f_FUN_00401000.c", None, "c"),
    ("core/a.cpp/f_FUN_00401000.cpp", ".keep.c", "cpp"),
    ("core/a/f_FUN_00401000", None, "c"),
])
def test_the_compile_source_is_the_keep_when_there_is_one(post, source, keep_ext, compile_source):
    post.source = source
    if keep_ext:
        post.keep("KEEP", keep_ext)
    assert post.run()[1]["compile_source"] == compile_source


def test_a_keep_resolves_what_it_fixed_and_reports_what_it_introduced(post):
    a, b, c = suspect("raw_hex", "0x10"), suspect("adj", "p"), suspect("new_in_keep", "n")
    post.content = {"CPP": [a, a, b], "KEEP": [a, c, suspect("decompiler_intrinsic", "ROUND")]}
    post.cave = {"CPP": [suspect("missing_cave_copy", "m")]}
    post.phantom = {"CPP": [suspect("phantom_f2i", "f")], "KEEP": [suspect("phantom_f2i", "f")]}
    post.fyl2x = {"KEEP": [suspect("dropped_fyl2x", "l")]}
    post.stale = {"KEEP": [suspect("stale_enum_name", "E_X")]}
    post.asm = [suspect("asm_x", "y")]
    post.keep("KEEP")
    out = post.run()[1]
    assert kinds(out["suspects"]) == [
        ("raw_hex", "0x10"), ("asm_x", "y"), ("phantom_f2i", "f"),
        ("new_in_keep", "n", "keep"), ("dropped_fyl2x", "l", "keep"), ("stale_enum_name", "E_X", "keep")]
    assert kinds(out["resolved_suspects"]) == [("raw_hex", "0x10", "keep"), ("adj", "p", "keep"),
                                               ("missing_cave_copy", "m", "keep")]
    assert out["compile_source"] == "keep.cpp"


def test_a_keep_the_detectors_cannot_read_keeps_the_raw_suspects(post, monkeypatch):
    def detect(code, **kwargs):
        if code == "KEEP":
            raise ValueError("bad keep")
        return [suspect("raw_hex", "0x10"), suspect("decompiler_intrinsic", "ROUND")]
    monkeypatch.setattr(fp, "detect_content_suspects", detect)
    post.keep("KEEP")
    result, out = post.run()
    assert kinds(out["suspects"]) == [("raw_hex", "0x10")] and out["resolved_suspects"] == []
    assert result["problems"] == ["keep-resolution failed: bad keep"]
