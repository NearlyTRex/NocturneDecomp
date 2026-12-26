# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import annotation_quality as aq
from pseudocode_data import fn, report
from suspect_entries import suspect


@pytest.mark.parametrize("name, vfile, expected", [
    ("core_a.cpp_CFoo_run_FUN_00401000", "core/a.cpp", "CFoo_run"),
    ("core_a.cpp_FUN_00401000", "core/a.cpp", "FUN_00401000"),
    ("core_a.cpp__FUN_00401000", "core/a.cpp", "FUN_00401000"),
    ("other_b.cpp_run_FUN_00401000", "core/a.cpp", "other_b.cpp_run"),
    ("run_FUN_00401000", "", "run"),
    ("plainName", "core/a.cpp", "plainName"),
])
def test_a_display_name_drops_the_unit_and_address(name, vfile, expected):
    assert aq.function_display_name({"function": {"name": name}, "_virtual_file": vfile}) == expected


@pytest.mark.parametrize("name, vfile, expected", [
    ("FUN_00401000", "", True),
    ("run_FUN_00401000", "", False),
    ("core_a.cpp_FUN_00401000", "core/a.cpp", True),
    ("core_a.cpp_FUN_zz", "core/a.cpp", False),
    ("core_a.cpp_CGabriella_FUN_004d4890", "core/a.cpp", True),
    ("core_a.cpp_SDamageInfo_FUN_004d4890", "core/a.cpp", True),
    ("core_a.cpp_CGabriella_process_FUN_004d4890", "core/a.cpp", False),
    # A named export that starts with a capital is not a bare class name: all 37
    # of tridx7's APIDLL functions were reported unnamed
    ("dll_dx7.cpp_APIDLLkill_FUN_10002460", "dll/dx7.cpp", False),
    ("other_b.cpp_CFoo_FUN_00401000", "core/a.cpp", False),
])
def test_a_function_is_unnamed_while_ghidra_named_it(name, vfile, expected):
    assert aq.is_unnamed_function({"function": {"name": name}, "_virtual_file": vfile}) is expected


def test_callers_count_each_calling_function_once():
    functions = [{"function_calls": [{"addr": "a"}, {"addr": "a"}, {"addr": "b"}, {}]}, {"function_calls": [{"addr": "a"}]}, {}]
    assert dict(aq._build_caller_counts(functions)) == {"a": 2, "b": 1}


def frame(*variables):
    return {"variables": [dict(zip(("name", "type", "is_param"), v)) for v in variables]}


def quality_functions():
    unnamed = [fn("core_a.cpp_FUN_00401000", function_calls = [{"addr": "00402000"}]),
               fn("core_a.cpp_FUN_00402000", address = "00402000"),
               fn("core_b.cpp_FUN_00403000", vfile = "core/b.cpp", address = "00403000",
                  function_calls = [{"addr": "00402000"}])]
    return unnamed + [
        fn("core_a.cpp_params_FUN_00404000", address = "00404000",
           stack_frame = frame(("param_1", "int", True), ("count", "int", True), ("param_2", "char *", True))),
        fn("core_a.cpp_only_FUN_00405000", address = "00405000", stack_frame = frame(("param_1", "undefined4", True))),
        fn("core_a.cpp_voidret_FUN_00406000", address = "00406000",
           suspects = [suspect("extra_output", "extraout_EAX"), suspect("extra_output", "extraout_ECX")]),
        fn("core_a.cpp_wide_FUN_00407000", address = "00407000", signature = "longlong __cdecl wide(void)",
           suspects = [suspect("extra_output", "extraout_EDX"), suspect("extra_output", "extraout_EAX_EAX")]),
        fn("core_a.cpp_eaxeax_FUN_00408000", address = "00408000", suspects = [suspect("extra_output", "extraout_EAX_EAX")]),
        fn("core_a.cpp_nothing_FUN_00409000", address = "00409000", signature = "int __cdecl nothing(void)",
           suspects = [suspect("extra_output", "extraout_EAX")]),
        fn("core_a.cpp_thiscall_FUN_0040a000", address = "0040a000", suspects = [suspect("register_param", "in_ECX")]),
        fn("core_a.cpp_fastcall_FUN_0040b000", address = "0040b000",
           suspects = [suspect("register_param", "in_ECX"), suspect("register_param", "in_EDX")]),
        fn("core_a.cpp_eax_FUN_0040c000", address = "0040c000", suspects = [suspect("register_param", "in_EAX")]),
        fn("core_a.cpp_unaff_FUN_0040d000", address = "0040d000", suspects = [suspect("unaffected_reg", "unaff_EBX"),
                                                                                suspect("stack_param", "in_stack_4")],
           stack_frame = frame(("uVar1", "undefined4", False), ("param_1", "undefined2", True), ("ok", "int", False))),
        fn("core_a.cpp_keep_FUN_0040e000", address = "0040e000", _cpp_path = "x/keep_FUN_0040e000.keep.cpp",
           suspects = [suspect("unaffected_reg", "unaff_ESI"), suspect("stack_param", "in_stack_8")],
           stack_frame = frame(("uVar1", "undefined4", False))),
        fn("core_a.cpp_mmx_FUN_0040f000", address = "0040f000", _cpp_path = "x/mmx_FUN_0040f000.mmx.cpp",
           suspects = [suspect("unaffected_reg", "unaff_EDI"), suspect("stack_param", "in_stack_c")],
           stack_frame = frame(("uVar1", "undefined1", False))),
        fn("core_a.cpp_mmxtag_FUN_00410000", address = "00410000",
           suspects = [suspect("register_param", "in_EAX"), suspect("mmx_assembly", "MMX")]),
        fn("core_a.cpp_byval_FUN_00411000", address = "00411000",
           suspects = [suspect("unaffected_reg", "unaff_EBP"), suspect("stack_param", "in_stack_10"),
                       suspect("byvalue_struct_passing", "REP MOVSD")],
           stack_frame = frame(("local", "undefined8", False))),
        # Renamed at a new address without its suffix following
        fn("core_a.cpp_moved_FUN_00412000", address = "00499000"),
        fn("core_a.cpp_dup_FUN_00413000", address = "00413000", signature = "void dup(" + "int a, " * 10 + "int z)"),
        fn("core_a.cpp_dup_FUN_00414000", address = "00414000", signature = "no parens"),
        fn("crt_x.c_FUN_00415000", vfile = "crt/x.c", address = "00415000"),
    ]


def test_the_quality_report_lists_names_params_and_type_issues(tmp_path):
    text = aq.generate_annotation_quality_report(quality_functions(), str(tmp_path))
    assert "  Total functions analyzed:          20" in text and "Unnamed functions (FUN_):          3 (15.0%)" in text
    assert "  Functions with type issues:        9 (45.0%)" in text and "    Missing register params:           4" in text
    assert "  core/a.cpp (2 unnamed)\n    0x00402000  __cdecl       2 callers\n    0x00401000" in text
    assert text.index("core/a.cpp (2 unnamed)") < text.index("core/b.cpp (1 unnamed)")
    assert "    Unnamed: param_1 (int), param_2 (char *)\n    Named:   count (int)" in text
    assert "  only\n    Address: 0x00405000  File: core/a.cpp\n    Unnamed: param_1 (undefined4)\n\n" in text
    assert "    Params:  param_1 (undefined4)\n    Suggested: Resolve" in text
    assert "    Evidence: extraout_EAX\n    Signature: void __cdecl core_a.cpp_voidret_FUN_00406000(void)\n" \
           "    Suggested: Likely returns int or void*" in text
    assert "Likely returns longlong or void*" in text and "    Evidence: extraout_EDX\n" in text
    assert "Likely __thiscall (ECX = this pointer)" in text and "Likely __fastcall (ECX, EDX params)" in text
    assert text.count("Likely register-based calling convention") == 2
    assert "    Params:  param_1 (undefined2)\n    Locals:  uVar1 (undefined4)" in text
    assert "  Excluded (.keep / MMX / by-value):   3 functions" in text
    assert "Wrong calling convention - .keep overrides (1)" in text and "Undefined types - by-value struct passing (1)" in text
    assert "Wrong calling convention - MMX functions (1)" in text and "Unresolved stack params - MMX functions (1)" in text
    assert "    FUN_ says: 0x00412000   actual: 0x00499000   file: core/a.cpp" in text
    # The unnamed functions used to form a "duplicate" group named after their unit
    assert "DUPLICATE FUNCTION NAMES (1 groups)" in text and "    0x00414000  (?)" in text
    assert "  core_a.cpp  (" not in text
    assert "    0x00413000  (" + ("int a, " * 10)[:57] + "...)" in text and "crt_x" not in text
    assert report(tmp_path, "annotation_quality.txt") == text


def test_a_clean_program_has_nothing_to_annotate(tmp_path):
    text = aq.generate_annotation_quality_report([fn("core_a.cpp_run_FUN_00401000"), fn("bare", address = "")], str(tmp_path))
    assert text.count("  (none)") == 8 and "EXCLUDED" not in text
    assert "  No mismatches found." in text and "  No duplicate names found." in text


def test_an_empty_program_has_no_percentages(tmp_path):
    assert "Total functions analyzed:          0" in aq.generate_annotation_quality_report([], str(tmp_path))


@pytest.mark.parametrize("excluded, shown, hidden", [
    ("unaffected_reg", "Wrong calling convention - .keep", "Unresolved stack params - .keep"),
    ("stack_param", "Unresolved stack params - .keep", "Undefined types - .keep"),
])
def test_only_the_override_kinds_present_are_listed(tmp_path, excluded, shown, hidden):
    keep = fn("core_a.cpp_k_FUN_00401000", _cpp_path = "k.keep.cpp", suspects = [suspect(excluded, "x")])
    text = aq.generate_annotation_quality_report([keep], str(tmp_path))
    assert shown in text and hidden not in text
