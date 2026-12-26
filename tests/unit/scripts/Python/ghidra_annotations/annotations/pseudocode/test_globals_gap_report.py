# Local imports
from ghidra_annotations.annotations.pseudocode import globals_gap_report as gg
from pseudocode_data import function, report_lines, section, write_tree


GAP_TREE = {
    "a.json": function(
        "f",
        ("IMAGE_DOS_HEADER_00400000", "00400000", "IMAGE_DOS_HEADER"),
        ("g_A", "00500000", "int[4]"),
        ("g_B", "00500020", "int"),
        ("g_C", "00500022", "undefined4"),
        ("s_D_00500100", "00500100", "TerminatedCString"),
        ("g_E", "00600000", "int"),
        ("g_F", "00700000", "int"),
        ("DAT_00600010", "00600010", "undefined4"),
        ("DAT_00500020", "00500020", "undefined4"),
        ("DAT_00000065", "00000065", "undefined4"),
        ("DAT_zz", "", "undefined4")),
}


def test_the_gap_report_measures_the_space_between_globals(tmp_path):
    src = write_tree(tmp_path, GAP_TREE)
    gg.generate_globals_gap_report(src, str(tmp_path))
    lines = report_lines(tmp_path, "globals_gap_analysis.txt")
    assert lines[4:15] == [
        # DAT_00500020 shares g_B's address, and the named global is kept
        "Total globals analyzed:      8", "  Named globals:             7", "  DAT_ globals:              2",
        "Gaps found:                  6", "  With exact size bounds:    2", "  With estimated bounds:     4",
        f"Total gap bytes:             {0xfffff + 0x10 + 0xda + 0xffe00 + 0xc + 0xfffec:,}",
        f"  Exact gap bytes:           {0x10 + 0xc:,}", "Overlaps (known sizes):      1", "", "-" * 80]
    assert section(lines, "GAP SIZE DISTRIBUTION") == [
        f"  {'5-16 bytes (small vars)':<45} 2", f"  {'65-256 bytes (medium data)':<45} 1",
        f"  {'64+ KB':<45} 3", ""]
    largest = section(lines, "LARGEST GAPS")
    assert largest[0:3] == [
        f"  {0xfffff:>10,} bytes ~  at 0x00400001",
        f"    after: {'IMAGE_DOS_HEADER_00400000':<40} {'IMAGE_DOS_HEADER':<20} at 0x00400000  size=?",
        f"    before: {'g_A':<40} {'int[4]':<20} at 0x00500000"]
    assert largest[6:8] == [f"  {0xffe00:>10,} bytes ~  at 0x00500200",
                            f"    after: {'s_D_00500100':<40} {'TerminatedCString':<20} at 0x00500100  size=256"]
    # g_C is undefined4, a label with no data: the gap after it is an estimate
    assert f"  {0xda:>10,} bytes ~  at 0x00500026" in largest
    assert section(lines, "ALL EXACT GAPS") == [
        f"  {0x10:>10,} bytes  at 0x00500010  between {'g_A':<30} and g_B",
        f"  {0xc:>10,} bytes  at 0x00600004  between {'g_E':<30} and DAT_00600010", ""]
    assert section(lines, "OVERLAPS") == [
        "  2 bytes overlap", f"    {'g_B':<40} {'int':<20} at 0x00500020  size=4",
        f"    {'g_C':<40} {'undefined4':<20} at 0x00500022", "", ""]


def test_a_gap_report_without_exact_gaps_or_overlaps_lists_neither(tmp_path):
    src = write_tree(tmp_path, {"a.json": function("f", ("g_S", "00500000", "SUnknown"),
                                                   ("g_T", "00500100", "int"))})
    gg.generate_globals_gap_report(src, str(tmp_path))
    text = (tmp_path / "globals_gap_analysis.txt").read_text()
    assert "ALL EXACT GAPS" not in text and "OVERLAPS (" not in text and "Gaps found:                  1" in text


def test_no_gap_report_without_two_named_globals(tmp_path):
    src = write_tree(tmp_path, {"a.json": function("f", ("g_S", "00500000", "int"))})
    assert gg.generate_globals_gap_report(src, str(tmp_path)) is None
    assert not (tmp_path / "globals_gap_analysis.txt").exists()
