# Imports
import os
from xml.etree import ElementTree

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode.analysis import analyze_by_virtual_file
from ghidra_annotations.annotations.pseudocode import progress_svg as ps
from pseudocode_data import fn, report, suspect


@pytest.mark.parametrize("data", [[], [("a", 0), ("b", 0)]])
def test_an_empty_pie_is_not_drawn(tmp_path, data):
    ps.create_pie_chart_svg(data, "T", "p.svg", str(tmp_path))
    assert not (tmp_path / "p.svg").exists()


def test_a_pie_draws_each_nonzero_slice_and_a_legend_of_nine(tmp_path, logs):
    data = [("big", 60), ("none", 0), ("a_very_long_label_here", 30)] + [(f"s{i}", 1) for i in range(10)]
    ps.create_pie_chart_svg(data, "Title", "p.svg", str(tmp_path))
    svg = report(tmp_path, "p.svg")
    # The 60% slice spans more than half the circle
    assert svg.count("<path") == 12 and " 0 1,1 " in svg and "a_very_long_lab...</text>" in svg
    assert "none" not in svg and svg.count('class="label"') == 8 and logs[0].startswith("Wrote SVG pie chart")


@pytest.mark.parametrize("name", ["p.svg", "d.svg"])
def test_a_chart_is_valid_svg_on_a_white_background(tmp_path, name):
    ps.create_pie_chart_svg([("a", 1), ("b", 2)], "T", "p.svg", str(tmp_path))
    ps.create_all_files_decompilation_svg({"core/a.cpp": {"total_count": 1}}, str(tmp_path / "d.svg"))
    background = ElementTree.parse(tmp_path / name).getroot().find("{http://www.w3.org/2000/svg}rect")
    assert background is not None
    assert background.attrib == {"width": "100%", "height": "100%", "fill": "white"}


def test_a_single_slice_is_a_whole_circle(tmp_path):
    ps.create_pie_chart_svg([("all", 5)], "T", "p.svg", str(tmp_path), colors = ["#123456"])
    svg = report(tmp_path, "p.svg")
    assert '<circle cx="180" cy="180" r="140" fill="#123456"' in svg and "<path" not in svg


def test_no_functions_draw_no_progress(tmp_path):
    ps.create_overall_progress_svg([], {}, str(tmp_path / "o.svg"))
    assert not (tmp_path / "o.svg").exists()


def test_progress_counts_only_the_functions_in_scope(tmp_path):
    functions = [fn("a"), fn("b", suspects = [suspect()]), fn("c"), fn("crt", vfile = "crt/x.c")]
    # The compile results hold the CRT function too; it used to push "Compiles" past 100%
    results = {"a": {"success": True}, "b": {"success": True}, "crt": {"success": True}, "c": {"success": False}}
    ps.create_overall_progress_svg(functions, results, str(tmp_path / "o.svg"))
    svg = report(tmp_path, "o.svg")
    assert "33.3% (1/3)" in svg and "66.7%</text>" in svg
    assert "3 functions total | 2 clean | 2 compile | 1 fully complete" in svg


def test_progress_with_nothing_done_draws_only_the_backgrounds(tmp_path):
    ps.create_overall_progress_svg([fn("a", suspects = [suspect()])], None, str(tmp_path / "o.svg"))
    svg = report(tmp_path, "o.svg")
    assert svg.count("<rect") == 4 and "0.0% (0/1)" in svg


def test_no_files_draw_no_decompilation_chart(tmp_path):
    ps.create_all_files_decompilation_svg({}, str(tmp_path / "d.svg"))
    assert not (tmp_path / "d.svg").exists()


def test_the_decompilation_chart_stacks_clean_on_suspect(tmp_path):
    files = {
        "core/" + "x" * 50: {"total_count": 4, "clean_count": 1, "clean_percent": 25.0},
        "core/clean.cpp": {"total_count": 2, "clean_count": 2, "clean_percent": 100.0},
        "core/dirty.cpp": {"total_count": 2, "clean_count": 0, "clean_percent": 0.0},
        "core/empty.cpp": {"total_count": 0, "clean_count": 0, "clean_percent": 0.0},
        "crt/stdio.c": {"total_count": 9, "clean_count": 0, "clean_percent": 0.0},
    }
    ps.create_all_files_decompilation_svg(files, str(tmp_path / "d.svg"))
    svg = report(tmp_path, "d.svg")
    assert "(All 4 Files)" in svg and "crt/" not in svg and ">..." + "x" * 39 + "</text>" in svg
    assert "4 files | 3/8 functions clean (37.5%)" in svg and "1/4 (25%)" in svg


def test_no_results_draw_no_compilation_chart(tmp_path):
    ps.create_all_files_compilation_svg({}, str(tmp_path), str(tmp_path / "c.svg"))
    ps.create_all_files_compilation_svg({"f": {"cpp_path": str(tmp_path / "crt" / "a.c" / "f.c")}}, str(tmp_path),
                                        str(tmp_path / "c.svg"))
    assert not (tmp_path / "c.svg").exists()


def test_the_compilation_chart_groups_results_by_unit(tmp_path):
    src = str(tmp_path)
    long_unit = "core/" + "y" * 50
    results = {
        "a": {"cpp_path": os.path.join(src, "core/a.cpp/a.cpp"), "success": True},
        "b": {"cpp_path": os.path.join(src, "core/a.cpp/b.cpp"), "success": False},
        "c": {"cpp_path": os.path.join(src, long_unit, "c.cpp"), "success": True},
        "d": {"cpp_path": os.path.join(src, "core/d.cpp/d.cpp"), "success": False},
        "nopath": {"success": True},
    }
    ps.create_all_files_compilation_svg(results, src, str(tmp_path / "c.svg"))
    svg = report(tmp_path, "c.svg")
    assert "(All 3 Files)" in svg and "3 files | 2/4 functions compile (50.0%)" in svg
    assert ">..." + "y" * 39 + "</text>" in svg and "1/2 (50%)" in svg


def test_a_unit_relpath_cannot_reach_falls_back_to_its_directory(tmp_path, monkeypatch):
    def different_drive(path, start):
        raise ValueError("path is on mount 'C:', start on mount 'D:'")
    monkeypatch.setattr(ps.os.path, "relpath", different_drive)
    ps.create_all_files_compilation_svg({"a": {"cpp_path": "/x/core/a.cpp/a.cpp", "success": True}}, "/src",
                                        str(tmp_path / "c.svg"))
    assert "/x/core/a.cpp</text>" in report(tmp_path, "c.svg")


def test_no_compile_results_draw_no_overview(tmp_path):
    ps.create_compilation_overview_svg({"f": {"cpp_path": "src/entry/f.cpp"}}, str(tmp_path / "v.svg"))
    assert not (tmp_path / "v.svg").exists()


def test_the_overview_shows_the_split_and_the_top_error_categories(tmp_path):
    results = {"ok": {"cpp_path": "core/a.cpp/ok.cpp", "success": True},
               "crt": {"cpp_path": "src\\crt\\x.c\\crt.c", "success": False, "errors": [{"category": "skip_me"}]}}
    for i in range(9):
        results[f"bad{i}"] = {"cpp_path": "core/b.cpp/bad.cpp", "success": False,
                              "errors": [{"category": f"cat_{i}"}] * (20 - 2 * i) + [{}]}
    ps.create_compilation_overview_svg(results, str(tmp_path / "v.svg"))
    svg = report(tmp_path, "v.svg")
    # Eight categories: cat_7 (6) and cat_8 (4) lose to "other" (9)
    assert "skip_me" not in svg and "Cat 7" not in svg and svg.count("<path") == 2
    # A long bar holds its label; a short one puts it beside the bar
    assert 'class="bar-label">Cat 0<' in svg and 'class="bar-label">Other<' in svg
    assert 'class="bar-label-dark">Cat 6<' in svg
    assert "Successful: 1 (10.0%)" in svg and "10 functions total | 1 successful | 10.0% success rate" in svg


def test_an_all_success_overview_is_a_whole_circle_with_no_bars(tmp_path):
    ps.create_compilation_overview_svg({"ok": {"cpp_path": "core/a.cpp/ok.cpp", "success": True}}, str(tmp_path / "v.svg"))
    svg = report(tmp_path, "v.svg")
    assert "<circle" in svg and "Error Categories" not in svg and "Failed:" not in svg


def test_the_graphs_cover_progress_completion_suspects_and_files(tmp_path):
    functions = [fn("a", compilation_status = {"success": True}), fn("b", suspects = [suspect()]),
                 fn("c", vfile = "crt/x.c", suspects = [suspect("crt_only")], compilation_status = {"skipped": True})]
    files = analyze_by_virtual_file(functions)
    ps.generate_graphs(functions, files, str(tmp_path))
    assert sorted(os.listdir(tmp_path)) == ["all_files_decompilation.svg", "completion_pie.svg", "overall_progress.svg",
                                            "suspect_breakdown.svg"]
    assert "crt_only" not in report(tmp_path, "suspect_breakdown.svg")
    assert "(2 total)" in report(tmp_path, "completion_pie.svg")


def test_clean_functions_draw_no_suspect_chart(tmp_path):
    ps.generate_graphs([fn("a")], analyze_by_virtual_file([fn("a")]), str(tmp_path))
    assert not (tmp_path / "suspect_breakdown.svg").exists()
