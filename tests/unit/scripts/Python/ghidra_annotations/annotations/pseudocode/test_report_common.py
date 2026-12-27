# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import report_common as rc
from pseudocode_data import SAFE, fn, report, suspect


def test_a_report_that_cannot_be_written_raises(tmp_path, logs):
    with pytest.raises(FileNotFoundError):
        rc.write_report(str(tmp_path / "missing" / "r.txt"), "x", "thing report")
    assert logs == []


def test_a_written_report_logs_its_path_and_detail(tmp_path, logs):
    rc.write_report(str(tmp_path / "r.txt"), "body", "thing report", " (3 items)")
    assert report(tmp_path, "r.txt") == "body" and logs == [f"Wrote thing report: {tmp_path / 'r.txt'} (3 items)"]


@pytest.mark.parametrize("path, expected", [
    ("/a/pseudocode/src/core", "/a/pseudocode"),
    ("/a/pseudocode", "/a/pseudocode"),
    # An absolute path without one used to spin forever at '/'
    ("/a/b/src", None),
    ("a/b", None),
    ("", None),
])
def test_the_pseudocode_base_is_found_or_absent(path, expected):
    assert rc.pseudocode_base(path) == expected


def test_numbers_get_thousands_separators():
    assert rc.fmt_num(1234567) == "1,234,567"


@pytest.mark.parametrize("vfile, expected", [("crt/stdio.c", True), ("entry", True), ("core/crtx.cpp", False)])
def test_crt_and_entry_are_out_of_scope(vfile, expected):
    assert rc.is_crt_or_entry(vfile) is expected


def test_a_heading_is_a_title_between_two_rules():
    assert rc.heading("TITLE", "-") == ["-" * 100, "TITLE", "-" * 100, ""]


@pytest.mark.parametrize("record, expected", [
    (fn("f"), True),
    (fn("f", suspects = [SAFE]), True),
    (fn("f", suspects = [suspect()]), False),
])
def test_a_function_is_clean_with_no_suspects_or_only_safe_ones(record, expected):
    assert rc.is_effectively_clean(record) is expected


def test_nothing_has_a_percentage_and_an_average_of_zero():
    assert (rc.percent(1, 4), rc.percent(0, 0), rc.average([1, 2]), rc.average([])) == (25.0, 0, 1.5, 0)
