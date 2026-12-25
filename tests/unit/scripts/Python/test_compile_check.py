"""Unit tests for scripts/Python/compile_check.py"""

import compile_check


def test_the_error_lines_are_kept_with_a_missing_type_shortened():
    assert compile_check.parse_error_message("a: warning: x\nb: error: unknown type name 'CBat'\nc: Error: expected ';'") == [
        "Missing type: CBat", "c: Error: expected ';'"]


def test_an_output_without_error_lines_is_cut_short():
    assert compile_check.parse_error_message("x" * 300) == ["x" * 200]
    assert compile_check.parse_error_message("") == [""]
