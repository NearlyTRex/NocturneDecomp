# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import compilation_reports as cr
from pseudocode_data import fn, report, suspect


COMPILE_REPORTS = [
    (cr.generate_compilation_summary_report, "compilation_summary.txt"),
    (cr.generate_compilation_detailed_report, "compilation_detailed.txt"),
    (cr.generate_compilation_by_function_report, "compilation_by_function.txt"),
]


@pytest.mark.parametrize("generate, filename", COMPILE_REPORTS)
def test_a_compile_report_without_compile_data_says_so(tmp_path, generate, filename):
    text = generate([fn("a")], str(tmp_path))
    assert "No compilation status data available." in text and report(tmp_path, filename) == text


def failing(name, errors):
    return fn(name, suspects = [suspect()], compilation_status = {"success": False, "errors": errors})


def compile_functions():
    return ([fn("ok", compilation_status = {"success": True}), fn("ok_sus", suspects = [suspect()],
                                                                    compilation_status = {"success": True}),
             failing("bad_one", [{"category": "syntax", "message": "expected ';'", "line": 4}]),
             failing("bad_two", [{"category": "syntax", "message": "", "line": 9},
                                 {"category": "syntax", "message": "again", "line": 2}, {"message": "m" * 90}]),
             failing("bad_none", [])]
            + [failing(f"many{i:02d}", [{"category": "types", "message": f"unknown type {i}", "line": i}])
               for i in range(31)])


def test_the_compile_summary_groups_errors_and_dedups_each_function(tmp_path):
    text = cr.generate_compilation_summary_report(compile_functions(), str(tmp_path))
    assert "Total functions compiled: 36" in text and "Successful: 2 (5.6%)" in text and "Failed: 34" in text
    assert "  types                             31" in text and "CATEGORY: syntax (3 errors)" in text
    assert "  bad_two\n  bad_one\n    Line 4: expected ';'..." in text
    assert "    Line 0: " + "m" * 80 + "..." in text and "  ... and 1 more errors" in text
    assert "Average suspects in successfully compiled functions: 0.50" in text
    assert "Average suspects in failed compilations: 1.00" in text
    assert "Functions that compile but have suspect patterns: 1" in text


def test_a_compile_summary_with_every_function_passing_has_no_categories(tmp_path):
    text = cr.generate_compilation_summary_report([fn("ok", compilation_status = {"success": True})], str(tmp_path))
    assert "ERROR CATEGORIES" not in text and "failed compilations" not in text


def test_a_compile_summary_with_every_function_failing_has_no_success_average(tmp_path):
    text = cr.generate_compilation_summary_report([failing("bad", [])], str(tmp_path))
    assert "successfully compiled functions" not in text and "ERROR CATEGORIES" not in text


def test_the_detailed_compile_report_keeps_every_function(tmp_path):
    text = cr.generate_compilation_detailed_report(compile_functions(), str(tmp_path))
    assert "    Line 30: unknown type 30" in text and "    Line 0: " + "m" * 90 in text
    assert "  bad_two\n  bad_one" in text and "more errors" not in text


def test_the_detailed_compile_report_without_errors_has_no_categories(tmp_path):
    text = cr.generate_compilation_detailed_report([fn("ok", compilation_status = {"success": True})], str(tmp_path))
    assert "ERROR CATEGORIES" not in text and "Successful: 1 (100.0%)" in text


def test_the_by_function_compile_report_lists_errors_by_line(tmp_path):
    text = cr.generate_compilation_by_function_report(compile_functions(), str(tmp_path))
    assert "bad_one (1 error)\n" in text and "bad_two (3 errors)" in text and "bad_none" not in text
    assert text.index("  Line 0 [other]") < text.index("  Line 2 [syntax]: again") < text.index("  Line 9 [syntax]: ")
