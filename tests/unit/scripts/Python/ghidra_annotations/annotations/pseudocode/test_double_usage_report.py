# Local imports
from ghidra_annotations.annotations.pseudocode import double_usage_report as du
from pseudocode_data import fn, suspect


def test_double_usage_lists_returns_and_params(tmp_path):
    split = {"type": "sub84_truncation", "match": "SUB84(x,0)"}
    functions = [
        fn("ret", suspects = [split, {"type": "decompiler_intrinsic", "match": "CONCAT44(a,b)"}, suspect()]),
        fn("param", stack_frame = {"variables": [{"is_param": True, "type": "double", "name": "dist"},
                                                 {"is_param": False, "type": "double"}]}),
        fn("sig_only"), fn("pointer", signature = "double * __cdecl pointer(double *max_dimensions)"),
        fn("plain"), fn("crt", vfile = "crt/math.c"),
    ]
    functions[0]["function"]["signature"] = "double __cdecl ret(void)"
    functions[2]["function"]["signature"] = "void __cdecl sig_only(long double x)"
    functions[4]["function"]["signature"] = "void plain"
    functions[5]["function"]["signature"] = "double __cdecl crt(double x)"
    text = du.generate_double_usage_report(functions, str(tmp_path))
    assert "Functions returning double:         1" in text and "Functions with double parameter(s): 2" in text
    assert "    Address: 00401000  File: core/a.cpp [2 double-related suspects]" in text
    assert "    Double params: dist" in text and "    Double params: (from signature)" in text
    # A double * is a pointer, returned or passed like any other
    assert "pointer" not in text and "crt" not in text


def test_no_double_usage_is_none_in_both_sections(tmp_path):
    assert du.generate_double_usage_report([], str(tmp_path)).count("  (none)") == 2
