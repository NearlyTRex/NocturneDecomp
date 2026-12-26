# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import report_common as rc
from pseudocode_data import report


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
