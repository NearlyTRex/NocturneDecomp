# Local imports
from ghidra_annotations.annotations.pseudocode import dat_report as dr
from pseudocode_data import asm_line, function, report_lines, section, write_tree


DAT_TREE = {
    "core/a.json": function(
        "f",
        ("IMAGE_DOS_HEADER_00400000", "00400000", "IMAGE_DOS_HEADER"),
        ("g_Table", "00500000", "int[4]"),
        ("s_hello_00500100", "00500100", "TerminatedCString"),
        ("g_End", "00600000", "int"),
        ("DAT_00500004", "00500004", "undefined4"),
        ("DAT_00500110", "00500110", "undefined4"),
        ("DAT_00002424", "00002424", "undefined4"),
        ("DAT_00550000", "00550000", "undefined4"),
        ("DAT_00500200", "00500200", "undefined4"),
        ("DAT_00510000", "00510000", "undefined4"),
        ("DAT_00540000", "00540000", "float"),
        ("DAT_00520000", "00520000", "undefined4"),
        ("DAT_00530000", "00530000", "undefined4"),
        ("DAT_005fff00", "005fff00", "undefined4"),
        ("DAT_zz", "", "undefined4")),
    "core/b.json": function("g", ("DAT_00510000", "00510000", "undefined4")),
    "core/a.cpp/f_FUN_00401000.asm": (
        asm_line("MOV EDX,0x550000", "DAT_00550000")
        + asm_line("FLD dword ptr [0x00500200]", "DAT_00500200")
        + asm_line("MOV byte ptr [0x00510000],AL", "DAT_00510000")
        + asm_line("CMP byte ptr [0x00540000],0x1", "DAT_00540000")
        + asm_line("PUSH 0x520000", "DAT_00520000")
        + asm_line("MOV EAX,[0x00520000]", "DAT_00520000")
        + asm_line("MOV EAX,[0x00530000]", "DAT_00530000")
        + asm_line("MOV EAX,[0x005fff00]", "DAT_005fff00")
        + asm_line("MOV EAX,[0x00002424]", "DAT_00002424")),
    "core/a.cpp/f_FUN_00401000.cpp": "DAT_00500200 = 1.5;\nstrcpy(buf, DAT_00510000);\nx = DAT_00002424;\n",
}


def test_the_dat_report_sorts_dats_by_how_sure_their_type_is(tmp_path):
    src = write_tree(tmp_path, DAT_TREE)
    assert dr.generate_dat_report(src, str(tmp_path)) == 6
    lines = report_lines(tmp_path, "dat_globals_analysis.txt")
    # DAT_zz has no address, so it is counted but sorted nowhere
    assert lines[4:10] == ["Total DAT_ globals found: 11", "Filtered out (inside named data): 2",
                           "Outside the program image: 1", "Immediate constants (not real globals): 1",
                           "Real globals remaining: 6", ""]
    assert lines[10:13] == ["Current type breakdown:", f"  {'undefined4':<30} 5", f"  {'float':<30} 1"]
    assert "DAT_ globals with type hints: 4 / 6" in lines
    assert section(lines, "HIGH CONFIDENCE") == [
        f"  {'DAT_00500200':<30}  addr={'00500200':<10}  current={'undefined4':<14}  likely={'float':<14}  refs=1",
        "    nearby: s_hello_00500100 (TerminatedCString) at offset +256",
        # the strcpy() names it better than the byte store does
        f"  {'DAT_00510000':<30}  addr={'00510000':<10}  current={'undefined4':<14}  likely={'char *':<14}  refs=2",
        ""]
    assert section(lines, "MEDIUM CONFIDENCE") == [
        f"  {'DAT_00540000':<30}  addr={'00540000':<10}  current={'float':<14}  likely={'byte':<14}  refs=1", ""]
    assert section(lines, "LOW CONFIDENCE") == [
        f"  {'DAT_00520000':<30}  addr={'00520000':<10}  current={'undefined4':<14}  maybe={'void *':<14}  refs=1", ""]
    assert section(lines, "NO TYPE HINTS") == [
        f"  {'DAT_00530000':<30}  addr={'00530000':<10}  type={'undefined4':<14}  refs=1",
        f"  {'DAT_005fff00':<30}  addr={'005fff00':<10}  type={'undefined4':<14}  refs=1  nearby: g_End at -256",
        ""]
    most = section(lines, "MOST REFERENCED")
    assert most[0] == (f"  {'DAT_00510000':<30}  addr={'00510000':<10}  refs=2     type={'undefined4':<14}"
                       "  likely=char *")
    assert f"  {'DAT_00530000':<30}  addr={'00530000':<10}  refs=1     type={'undefined4':<14}" in most
    assert section(lines, "IMMEDIATE CONSTANTS") == [
        "These DAT_ globals are never dereferenced as memory addresses.",
        "They appear only as inline constant values.", "",
        f"  {'DAT_00550000':<30}  value={'0x550000':<14}  refs=1", ""]
    assert section(lines, "OUTSIDE THE PROGRAM IMAGE") == [
        "No global lives at these addresses: they are constants, or addresses Ghidra",
        "computed from a register value.", "", "  DAT_00002424", ""]
    assert section(lines, "FILTERED OUT") == [
        "These DAT_ globals fall within the address range of a named",
        "string, array, or struct and are not standalone globals.", "",
        f"  {'DAT_00500004':<30}  inside g_Table", f"  {'DAT_00500110':<30}  inside s_hello_00500100", "", ""]


def test_a_dat_report_with_nothing_to_set_aside_has_no_such_sections(tmp_path):
    src = write_tree(tmp_path, {"a.json": function("f", ("g_A", "00500000", "int"), ("g_Z", "00600000", "int"),
                                                   ("DAT_00510000", "00510000", "undefined4"))})
    assert dr.generate_dat_report(src, str(tmp_path)) == 1
    text = (tmp_path / "dat_globals_analysis.txt").read_text()
    assert ("IMMEDIATE" not in text and "OUTSIDE THE" not in text and "FILTERED OUT" not in text
            and "NO TYPE HINTS (1)" in text)


def test_the_dat_reports_are_the_types_the_structs_and_the_gaps(tmp_path):
    dr.generate_dat_reports(write_tree(tmp_path, DAT_TREE), str(tmp_path))
    assert [report_lines(tmp_path, name)[1] for name in (
        "dat_globals_analysis.txt", "dat_struct_detection.txt", "globals_gap_analysis.txt")] == [
            "DAT_ GLOBALS ANALYSIS REPORT", "DAT_ STRUCT/ARRAY DETECTION REPORT", "GLOBALS GAP ANALYSIS REPORT"]
