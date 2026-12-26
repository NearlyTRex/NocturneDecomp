# Local imports
from ghidra_annotations.annotations.pseudocode.analysis import analyze_by_virtual_file
from ghidra_annotations.annotations.pseudocode import suspect_reports as sr
from pseudocode_data import fn, report, suspect


def test_the_unit_report_sorts_units_into_completion_bands(tmp_path):
    functions = ([fn("done", vfile = "core/done.cpp")]
                 + [fn(f"n{i}", vfile = "core/ninety.cpp") for i in range(9)]
                 + [fn("bad9", vfile = "core/ninety.cpp", suspects = [suspect()])]
                 + [fn("half", vfile = "core/half.cpp"), fn("bad2", vfile = "core/half.cpp", suspects = [suspect()])]
                 + [fn("bad3", vfile = "core/low.cpp", suspects = [suspect()]),
                    fn("bad4", vfile = "core/low.cpp", suspects = [suspect()]), fn("low_ok", vfile = "core/low.cpp"),
                    fn("crt", vfile = "crt/a.c")])
    text = sr.generate_virtual_file_report(analyze_by_virtual_file(functions), str(tmp_path))
    assert "Total virtual files: 4" in text and "Clean functions: 12 (75.0%)" in text
    assert "  core/done.cpp: 1 functions, 10 lines" in text
    assert "   90.0% | core/ninety.cpp" in text and "           - bad9 (10 lines) [register_param]" in text
    assert "   50.0% | core/half.cpp" in text and "           - bad2 (10 lines)" in text
    assert "   33.3% | core/low.cpp" in text and "           - bad3 (10 lines)" in text and "low_ok" not in text
    assert "crt/a.c" not in text and report(tmp_path, "virtual_file_completion.txt") == text


def test_an_empty_unit_report_still_has_its_sections(tmp_path):
    text = sr.generate_virtual_file_report({}, str(tmp_path))
    assert "Clean functions: 0 (0.0%)" in text and text.count("Total: 0 files") == 4


def test_the_breakdown_groups_one_suspect_functions_by_type(tmp_path):
    functions = [fn("clean"), fn("one", suspects = [suspect(text = "y" * 80)], lines = 30),
                 fn("one_b", suspects = [suspect()], lines = 3), fn("odd", lines = 1),
                 fn("two", suspects = [suspect(), suspect("stack_param")]),
                 fn("crt", vfile = "crt/a.c", suspects = [suspect()])]
    # A count of one with no suspect listed has no type to file it under
    functions[3]["complexity"]["suspect_count"] = 1
    text = sr.generate_function_breakdown(functions, str(tmp_path))
    assert "  0 suspects: 1 functions" in text and "  1 suspects: 3 functions" in text
    assert "  [register_param] (2 functions)" in text and text.index("one_b") < text.index("one ")
    assert "      " + "y" * 60 + "..." in text and "odd" not in text
    assert "    File: core/a.cpp, Lines: 10, Types: ['register_param', 'stack_param']" in text and "crt" not in text


def test_the_suspect_type_analysis_counts_patterns_and_functions(tmp_path):
    functions = [fn("a", suspects = [suspect(), suspect()]), fn("b", suspects = [suspect(match = "in_EDX")]),
                 fn("c", suspects = [suspect("stack_param", "in_stack_4")]), fn("crt", vfile = "crt/x.c", suspects = [suspect()]),
                 {"function": {}, "suspects": [{}]}]
    text = sr.generate_suspect_type_analysis(functions, str(tmp_path))
    assert "  register_param                     3 ( 60.0%)" in text and "  unknown" in text
    assert "     2x  in_ECX" in text and "TYPE: stack_param (1 occurrences)" in text
    assert text.index("TYPE: register_param") < text.index("TYPE: stack_param")


def test_easy_wins_list_each_function_once_by_priority(tmp_path):
    almost = [fn("a1", vfile = "core/almost.cpp", suspects = [suspect()]), fn("a2", vfile = "core/almost.cpp")]
    ninety = [fn(f"n{i}", vfile = "core/ninety.cpp") for i in range(19)] + [
        fn("n_bad", vfile = "core/ninety.cpp", suspects = [suspect()], lines = 80)]
    many = [fn(f"m{i}", vfile = "core/many.cpp", suspects = [suspect(), suspect()]) for i in range(4)]
    # A count of one with no suspect listed counts as clean, so it is no win to list
    blank = fn("blank", vfile = "core/many.cpp", lines = 2)
    blank["complexity"]["suspect_count"] = 1
    functions = almost + ninety + many + [blank, fn("crt", vfile = "crt/x.c", suspects = [suspect()])]
    files = analyze_by_virtual_file(functions)
    text = sr.generate_easy_wins_list(functions, files, str(tmp_path))
    assert "  core/almost.cpp (1 remaining of 2)" in text and "      Suspects: register_param" in text
    assert "  [register_param] - 1 functions" in text and "a1" in text.split("PRIORITY 3", maxsplit = 1)[0]
    assert "  core/ninety.cpp (95.0% complete)" in text and "      n_bad (80 lines)" in text
    remaining = text.split("ALL REMAINING FILES")[1]
    assert "core/many.cpp" in remaining and "almost" not in remaining and "ninety" not in remaining
    assert "crt" not in text


def test_suspects_by_function_list_every_suspect_by_line(tmp_path):
    functions = [fn("b", suspects = [suspect(line = 9, text = "  later  "), suspect("stack_param", line = 2)]),
                 fn("a", vfile = ""), fn("clean"), fn("crt", vfile = "crt/x.c", suspects = [suspect()])]
    functions[1]["suspects"] = [{}]
    text = sr.generate_suspect_by_function_report(functions, str(tmp_path))
    assert "Total functions analyzed: 3" in text and "Clean: 1 (33.3%)" in text and "Total suspects: 3" in text
    assert "a (1 suspect)\n====" in text and "b (2 suspects)\n  File: core/a.cpp" in text
    assert text.index("  Line 2 [stack_param]") < text.index("  Line 9 [register_param]: later")


def test_suspects_by_function_with_no_functions_is_empty(tmp_path):
    assert "Clean: 0 (0.0%)" in sr.generate_suspect_by_function_report([], str(tmp_path))
