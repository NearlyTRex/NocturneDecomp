# Local imports
from ghidra_annotations.annotations.pseudocode import param_mismatch_report as pm
from pseudocode_data import fn


def estimate(declared, estimated, confidence = "high", sites = None, **extra):
    data = {"declared_params": declared, "estimated_params": estimated, "confidence": confidence,
            "call_site_count": len(sites) if sites is not None else 3, "call_sites": sites or []}
    data.update(extra)
    return data


def test_param_mismatches_are_sorted_by_confidence_and_size(tmp_path):
    site = {"caller": "c" * 40, "call_addr": "00402000", "reg_params": ["ECX"], "stack_params": 2, "stack_bytes": 8}
    functions = [
        fn("none"),
        fn("lonely", param_estimates = estimate(1, 2, sites = [])),
        fn("same", param_estimates = estimate(2, 2)),
        # A double takes two slots: 1 declared param, 2 estimated, the same 8 bytes
        fn("double", param_estimates = estimate(1, 2, sites = [{"stack_bytes": 8}], declared_stack_bytes = 8)),
        fn("big", param_estimates = estimate(1, 4, sites = [site, site, {"stack_bytes": 12}, {}])),
        fn("small", param_estimates = estimate(3, 1, sites = [{"reg_params": []}])),
        fn("odd", param_estimates = estimate(1, 2, confidence = "weird")),
    ] + [fn(f"med{i:02d}", param_estimates = estimate(1, 3, "medium")) for i in range(52)] + [
        fn(f"lo{i:02d}", param_estimates = estimate(2, 1, "low")) for i in range(11)]
    text = pm.generate_param_mismatch_report(functions, str(tmp_path))
    assert "Functions with parameter estimates: 69" in text and "Functions with no callers: 1" in text
    assert "Parameter mismatches detected: 66" in text and "Signature accuracy rate: 2.9%" in text
    assert text.index("  big") < text.index("  small")
    assert "    Declared: 1 params (4 bytes), Estimated: 4 stack slots (8 bytes) [+3]" in text
    assert f"      {'c' * 30} at 00402000: 1 reg [ECX], 2 stack (8 bytes, via push_count)" in text
    assert "    Declared: 3 params (12 bytes), Estimated: 1 stack slots (4 bytes) [-2]" in text
    assert "  ... and 2 more" in text and "  12 functions with low-confidence mismatches" in text
    assert "lo09" not in text and "  +2 params: 52 functions" in text and "  -1 params: 11 functions" in text
    assert "Functions where declaration has MORE params than estimated: 12" in text


def test_a_mismatch_without_recorded_call_sites_shows_none(tmp_path):
    text = pm.generate_param_mismatch_report([fn("high", param_estimates = estimate(1, 3)),
                                              fn("med", param_estimates = estimate(1, 2, "medium"))], str(tmp_path))
    assert "    Signature: void __cdecl high(void)\n\n" in text and "Sample call sites" not in text
    assert "  med " in text and "more" not in text


def test_param_estimates_with_only_uncalled_functions_have_no_accuracy(tmp_path):
    text = pm.generate_param_mismatch_report([fn("lonely", param_estimates = estimate(1, 1, sites = []))], str(tmp_path))
    assert "Signature accuracy rate: 0.0%" in text and "HIGH CONFIDENCE" not in text


def test_no_param_estimates_leave_out_the_accuracy_rate(tmp_path):
    assert "accuracy rate" not in pm.generate_param_mismatch_report([fn("a")], str(tmp_path))
