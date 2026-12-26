# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode.suspects import signature as sg


# param count

SITES_SHORT = [{"method": "push_count", "instructions_analyzed": 2, "estimated_params": 1}]


def estimates(declared, estimated, **fields):
    return dict({"declared_params": declared, "estimated_params": estimated, "call_site_count": 1}, **fields)


@pytest.mark.parametrize("params, vtable, sig", [
    (None, None, None),
    (estimates(2, 3), {"in_vtable": True}, None),
    (estimates(2, 3), None, "int f(char *, ...)"),
    (estimates(None, 3), None, None),
    (estimates(2, None), None, None),
    (estimates(2, 3, call_site_count = 0), None, None),
    (estimates(2, 2), None, None),
    (estimates(2, 3, matches_declared = True), None, None),
    (estimates(2, 3, declared_stack_bytes = 12), None, None),                      # a double takes two slots
    # too many: one site sees the full count, or every site ran short
    (estimates(3, 1, call_sites = [{"estimated_params": 1}, {"estimated_params": 3}]), None, None),
    (estimates(3, 1, call_sites = SITES_SHORT), None, None),
    # too few: an add_esp site agrees, or every site ran short
    (estimates(2, 3, call_sites = [{"method": "add_esp", "estimated_params": 2}]), None, None),
    (estimates(2, 3, call_sites = SITES_SHORT), None, None),
])
def test_no_param_count_suspect_without_evidence_against_the_signature(params, vtable, sig):
    assert sg.identify_param_count_mismatch(params, vtable, sig) is None


@pytest.mark.parametrize("params, kind, word, delta", [
    (estimates(2, 4, call_sites = [{"method": "add_esp", "estimated_params": 4}]), "param_count_too_few", "2 missing", 2),
    (estimates(2, 4), "param_count_too_few", "2 missing", 2),
    (estimates(3, 1, call_sites = [{"method": "add_esp", "estimated_params": 1}]), "param_count_too_many", "2 extra", -2),
    (estimates(3, 1, call_sites = [{"method": "push_count", "instructions_analyzed": 9, "estimated_params": 1}]),
     "param_count_too_many", "2 extra", -2),
])
def test_call_sites_that_disagree_with_the_signature_are_reported(params, kind, word, delta):
    suspect = sg.identify_param_count_mismatch(params, {"in_vtable": False}, "void f(int)")
    assert (suspect["type"], suspect["param_delta"], suspect["call_site_count"]) == (kind, delta, 1)
    assert word in suspect["text"]


# special functions

@pytest.mark.parametrize("name, kind, field, value", [
    ("entry", "special_entry_point", "function_name", "entry"),
    ("crt_startup_entry", "special_entry_point", "function_name", "crt_startup_entry"),
    ("crt_math_cos", "special_math_intrinsic", "math_function", "cos"),
    ("core_vec_sqrt_FUN_00401000", "special_math_intrinsic", "math_function", "sqrt"),
    # the whole function name, not the shorter one inside it
    ("crt_math.c_asin_FUN_00401000", "special_math_intrinsic", "math_function", "asin"),
    ("crt_math.c_ldexp_FUN_00401000", "special_math_intrinsic", "math_function", "ldexp"),
    ("crt_math.c_atan2_FUN_00401000", "special_math_intrinsic", "math_function", "atan2"),
    ("engine_atan2", "special_math_intrinsic", "math_function", "atan2"),
    ("crt_stackCheck", "special_crt_function", "crt_type", "stack manipulation"),
    ("crt_raiseException", "special_crt_function", "crt_type", "exception handling"),
    ("crt_sehHandler", "special_crt_function", "crt_type", "exception handling"),
    ("crt_securityInit", "special_crt_function", "crt_type", "security cookie"),
    ("crt_initCookie", "special_crt_function", "crt_type", "security cookie"),
    ("lib/crt/malloc", "special_crt_function", "crt_type", "runtime support"),
    ("engine_detectMMX_FUN_00401000", "special_cpu_detection", "cpu_function", "detectmmx"),
])
def test_special_functions_are_classified_by_name(name, kind, field, value):
    [suspect] = sg.identify_special_functions({"function": {"name": name}}, "00401000")
    assert (suspect["type"], suspect[field], suspect["address"]) == (kind, value, "00401000")


@pytest.mark.parametrize("json_data", [None, {}, {"function": {"name": "core_actor_update_FUN_00401000"}}])
def test_ordinary_functions_are_not_special(json_data):
    assert sg.identify_special_functions(json_data, "00401000") == []
