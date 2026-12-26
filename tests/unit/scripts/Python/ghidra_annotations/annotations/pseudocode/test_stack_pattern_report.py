# Local imports
from ghidra_annotations.annotations.pseudocode import stack_pattern_report as sp
from pseudocode_data import fn, suspect


def test_no_stack_patterns_is_said(tmp_path):
    text = sp.generate_stack_pattern_report([fn("a"), fn("b", stack_patterns = {"patterns": []})], str(tmp_path))
    assert "No functions with stack manipulation patterns detected." in text


def test_stack_patterns_list_by_severity_and_correlate_with_suspects(tmp_path):
    def patterned(name, severity, n = 1):
        return fn(name, suspects = [suspect()] * n, stack_patterns = {
            "severity": severity, "note": "push before call",
            "patterns": [{"pattern_id": "PUSH_ESP", "address": "00401000", "instruction": "PUSH ESP"}, {}]})
    functions = ([patterned("hi", "high", 3), patterned("odd", "unknown")]
                 + [patterned(f"med{i:02d}", "medium") for i in range(52)] + [patterned("lo", "low"), fn("plain")])
    text = sp.generate_stack_pattern_report(functions, str(tmp_path))
    assert "Functions with stack patterns: 55 / 56" in text and "  PUSH_ESP                          55" in text
    assert "    Note: push before call" in text and "    - [PUSH_ESP] at 00401000: PUSH ESP" in text
    assert "  med49" in text and "  med50" not in text and "  ... and 2 more functions" in text
    assert "avg 1.0 suspects/function" in text and "avg 0.0 suspects/function" in text


def test_no_high_or_medium_stack_patterns_leave_those_sections_out(tmp_path):
    text = sp.generate_stack_pattern_report([fn("lo", stack_patterns = {"severity": "low", "patterns": [{}]})], str(tmp_path))
    assert "HIGH SEVERITY" not in text and "MEDIUM SEVERITY" not in text and "Without stack patterns: avg 0.0" in text


def test_a_few_medium_stack_patterns_are_all_listed(tmp_path):
    text = sp.generate_stack_pattern_report(
        [fn(f"m{i}", stack_patterns = {"severity": "medium", "patterns": [{}]}) for i in range(3)], str(tmp_path))
    assert "  m2\n" in text and "more functions" not in text
