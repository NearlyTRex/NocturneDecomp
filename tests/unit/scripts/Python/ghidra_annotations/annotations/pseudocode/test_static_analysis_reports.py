# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import static_analysis_reports as sa
from pseudocode_data import fn, report


@pytest.mark.parametrize("key, base, display", [
    ("clang_analyzer_quick", "clang_analyzer", "Clang Static Analyzer (quick)"),
    ("cppcheck", "cppcheck", "Cppcheck"),
    ("clang_tidy_deep", "clang_tidy", "Clang-Tidy (deep)"),
    ("pvs", "pvs", "pvs"),
])
def test_tool_keys_name_their_tool_and_mode(key, base, display):
    assert sa._get_tool_base(key) == base and sa._get_tool_display_name(key) == display


@pytest.mark.parametrize("tool, diag, expected", [
    ("clang_analyzer_quick", {"checker": "core.X"}, "core.X"),
    ("cppcheck_deep", {"check_id": "nullPointer"}, "nullPointer"),
    ("clang_tidy", {"check_name": "cert-x"}, "cert-x"),
    ("clang_tidy", {}, "unknown"),
    ("pvs", {"checker": "V1"}, "unknown"),
])
def test_each_tool_files_a_finding_under_its_own_check_field(tool, diag, expected):
    assert sa._get_tool_check_id(tool, diag) == expected


def test_tool_keys_leave_out_the_file_fields():
    assert sa._get_all_tool_keys({"analyzed_file": "f", "file_variant": "keep", "cppcheck_quick": {}}) == ["cppcheck_quick"]


def analyzed(name, variant = "keep", **tools):
    return fn(name, static_analysis = dict({"analyzed_file": name + ".cpp", "file_variant": variant}, **tools))


def static_functions():
    many = [{"checker": "core.Null", "line": i, "message": f"null {i}"} for i in range(16)]
    return [
        fn("none"),
        analyzed("both", clang_analyzer_quick = {"diagnostics": many + [{"checker": "deadcode.X", "line": 1, "message": "dead"}]},
                 cppcheck_quick = {"diagnostics": [{"check_id": "invalidscanf", "line": 3, "message": "scanf"}]}),
        analyzed("raw", variant = "raw", clang_analyzer_quick = {"diagnostics": [{"checker": "core.Null", "line": 2,
                                                                               "message": "x"}], "error": None}),
        analyzed("broken", clang_analyzer_quick = {"diagnostics": [], "error": "Does not compile"},
                 cppcheck_quick = None),
        analyzed("tidy", variant = "raw", clang_tidy_quick = {"diagnostics": []}),
    ]


def test_the_static_summary_counts_files_findings_and_artifacts(tmp_path):
    sa.generate_static_analysis_summary_report(static_functions(), str(tmp_path))
    text = report(tmp_path, "static_analysis_summary.txt")
    assert "  Functions with static analysis data: 4" in text and "Functions flagged by multiple tools: 1" in text
    clang = text.split("  Clang Static Analyzer (quick):")[1]
    assert clang.startswith("\n    Files analyzed:      3\n    Files with findings: 2\n    Total diagnostics:   18\n    Tool errors:         1")
    assert "core.Null" in text and "[likely decompiler artifact]" in text and "TOP FINDINGS - Clang-Tidy" not in text


def test_a_static_summary_with_no_results_says_so(tmp_path):
    sa.generate_static_analysis_summary_report([fn("a"), analyzed("b", cppcheck_quick = {})], str(tmp_path))
    assert "No static analysis results found." in report(tmp_path, "static_analysis_summary.txt")


def test_the_detailed_static_report_groups_findings_by_tool_and_check(tmp_path):
    sa.generate_static_analysis_detailed_report(static_functions(), str(tmp_path))
    text = report(tmp_path, "static_analysis_detailed.txt")
    assert "Clang Static Analyzer (quick) (18 diagnostics)" in text and "core.Null (17)" in text
    assert "Cppcheck (quick) (1 diagnostics)" in text and "Clang-Tidy" not in text
    assert "    File: core/a.cpp\n    scanf" in text


def test_a_detailed_static_report_with_no_findings_says_so(tmp_path):
    sa.generate_static_analysis_detailed_report([fn("a"), analyzed("t", clang_tidy_quick = {"diagnostics": []})], str(tmp_path))
    assert "  No static analysis results found." in report(tmp_path, "static_analysis_detailed.txt")


def test_the_by_function_static_report_puts_the_busiest_first(tmp_path):
    sa.generate_static_analysis_by_function_report(static_functions(), str(tmp_path))
    text = report(tmp_path, "static_analysis_by_function.txt")
    assert "  Functions with findings: 2" in text and "  Total diagnostics: 19" in text
    assert "  .keep.cpp files: 1, raw .cpp files: 1" in text and text.index("both  [.keep]") < text.index("raw  [.cpp]")
    assert "[.keep] [Clang Static Analyzer (quick), Cppcheck (quick)]" in text
    assert text.index("  Line    1: [deadcode.X] dead") < text.index("  Line    3: [invalidscanf] scanf")


def test_a_by_function_static_report_with_no_findings_says_so(tmp_path):
    sa.generate_static_analysis_by_function_report([analyzed("t", cppcheck_quick = {"diagnostics": []})], str(tmp_path))
    assert "  No static analysis findings." in report(tmp_path, "static_analysis_by_function.txt")
