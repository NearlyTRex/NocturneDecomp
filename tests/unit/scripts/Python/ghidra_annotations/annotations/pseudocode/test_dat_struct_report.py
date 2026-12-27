# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import dat_struct_report as ds
from pseudocode_data import asm_line, function, report_lines, section, write_tree


def items(*addrs, funcs = ("f",)):
    return [(a, f"DAT_{a:08x}", {"funcs": set(funcs), "_name": f"DAT_{a:08x}", "type": "undefined4"})
            for a in addrs]


@pytest.mark.parametrize("addrs, clusters", [
    ((0, 4, 0x200, 0x400, 0x404, 0x504, 0x800), [[0, 4], [0x400, 0x404, 0x504]]),
    ((0, 0x200, 0x204), [[0x200, 0x204]]),
])
def test_dats_within_256_bytes_of_each_other_form_a_cluster(addrs, clusters):
    assert [[c[0] for c in cluster] for cluster in ds.detect_clusters(items(*addrs))] == clusters


@pytest.mark.parametrize("addrs, expected", [
    ((0, 4, 8), {"strides": [4, 4], "uniform": True, "stride": 4}),
    ((0, 4, 12, 16, 24), {"strides": [4, 8, 4, 8], "uniform": False, "stride": None,
                          "repeating_pattern": [4, 8], "repeating_period": 2, "struct_size": 12}),
    ((0, 4, 8, 88, 92, 96, 176), {"strides": [4, 4, 80, 4, 4, 80], "uniform": False, "stride": None,
                                  "repeating_pattern": [4, 4, 80], "repeating_period": 3, "struct_size": 88}),
    ((0, 4, 12, 16, 20), {"strides": [4, 8, 4, 4], "uniform": False, "stride": None}),
    ((0, 4, 12), {"strides": [4, 8], "uniform": False, "stride": None}),
])
def test_a_clusters_strides_show_its_layout(addrs, expected):
    assert ds.analyze_cluster_stride(items(*addrs)) == expected


@pytest.mark.parametrize("addrs, floats, classification, details", [
    ((0, 1, 2), 0, "char_array", {"type": "char[4]", "confidence": "high", "reason": "3 consecutive bytes"}),
    (tuple(range(0, 32, 4)), 5, "array",
     {"type": "float[8]", "confidence": "high", "reason": "8 elements at stride 4"}),
    ((0, 4, 8, 12), 2, "array", {"type": "int[4]", "confidence": "medium", "reason": "4 elements at stride 4"}),
    ((0, 12), 0, "struct_array", {"type": "CVector3f[2] or CVector3i[2]", "confidence": "medium",
                                  "reason": "2 elements at stride 12 (sizeof CVector3)"}),
    ((0, 8, 16), 0, "struct_array", {"type": "struct_8bytes[3]", "confidence": "medium",
                                     "reason": "3 elements at stride 8"}),
    ((0, 4, 8, 88, 92, 96, 176), 0, "struct_array",
     {"type": "struct { int/float a,b,c; char pad[76]; }[2]", "confidence": "medium",
      "reason": "repeating pattern [4, 4, 80], struct_size=88"}),
    # Two bytes on, the next field overlaps the third int
    ((0, 4, 8, 10, 14, 18, 20), 0, "struct_array",
     {"type": "struct_10bytes[2]", "confidence": "low", "reason": "repeating stride pattern [4, 4, 2]"}),
    ((0, 4, 12, 16, 24), 0, "struct_array",
     {"type": "struct_12bytes[2]", "confidence": "low", "reason": "repeating stride pattern [4, 8]"}),
    ((0, 4, 8, 108, 112, 116, 123), 0, "vector_groups",
     {"type": "likely contains CVector3i/f fields", "confidence": "medium",
      "reason": "2 groups of 3 consecutive ints found"}),
    ((0, 1, 2, 3, 8), 0, "byte_blob", {"type": "char[] or byte[]", "confidence": "medium",
                                        "reason": "3/4 strides are 1 byte"}),
    ((0, 4, 12, 28), 0, "struct", {"type": "struct (28 bytes span, 4 fields)", "confidence": "low",
                                   "reason": "mixed strides, shared by 1 functions"}),
    ((0, 4, 12), 0, "unknown", {"type": "unknown grouping", "confidence": "low", "reason": "3 items, span=12 bytes"}),
    ((0, 4), 0, "unknown", {"type": "unknown grouping", "confidence": "low", "reason": "2 items, span=4 bytes"}),
    ((0, 8), 0, "unknown", {"type": "unknown grouping", "confidence": "low", "reason": "2 items, span=8 bytes"}),
    ((0, 2, 4), 0, "unknown", {"type": "unknown grouping", "confidence": "low", "reason": "3 items, span=4 bytes"}),
])
def test_a_cluster_is_classified_by_its_strides(addrs, floats, classification, details):
    cluster = items(*addrs)
    hints = {entry[1]: [("float", "high")] for entry in cluster[:floats]}
    assert ds.classify_cluster(cluster, ds.analyze_cluster_stride(cluster), hints) == (classification, details)


def struct_tree():
    named = [("IMAGE_DOS_HEADER_00400000", "00400000", "IMAGE_DOS_HEADER"), ("g_Anchor", "00700000", "int"),
             ("g_Mid", "00800080", "int"), ("g_Table", "00740000", "int[4]"), ("g_End", "03000000", "int")]
    array = [(f"DAT_{0x700100 + i * 4:08x}", f"{0x700100 + i * 4:08x}", "undefined4") for i in range(8)]
    chars = [(f"DAT_{0x710000 + i:08x}", f"{0x710000 + i:08x}", "undefined1") for i in range(3)]
    vectors = [("DAT_00720000", "00720000", "undefined4"), ("DAT_0072000c", "0072000c", "undefined4")]
    pattern = [(f"DAT_{0x730000 + o:08x}", f"{0x730000 + o:08x}", "undefined4") for o in (0, 4, 12, 16, 24)]
    isolated = [(f"DAT_{0x800000 + i * 0x1000:08x}", f"{0x800000 + i * 0x1000:08x}", "undefined4")
                for i in range(51)]
    others = [("DAT_00750000", "00750000", "undefined4"), ("DAT_02000000", "02000000", "undefined4"),
              ("DAT_00740004", "00740004", "undefined4"), ("DAT_00000065", "00000065", "undefined4")]
    long_operand = "dword ptr [ESI + EAX*0x1 + 0x18]," + "0x750000" + " " * 80
    asm = ("".join(asm_line(f"FLD dword ptr [0x{int(a, 16):08x}]", n) for n, a, _ in array[:5])
           + asm_line("MOVZX EAX,word ptr [0x00801000]", "DAT_00801000")
           + asm_line("MOV EAX,dword ptr [0x00720000]", "DAT_00720000")     # names no type
           + asm_line("MOV EDX,0x750000", "DAT_00750000")
           + asm_line("MOV ECX,0x750000", "DAT_00750000")
           + asm_line("MOV EAX,0x2000000", "DAT_02000000"))
    return {
        "a.json": function("f", *named, *array, *chars, *vectors, *pattern, *isolated, *others),
        "b.json": function("g", isolated[0]),
        "a.cpp/f_FUN_00401000.asm": asm,
        "b.cpp/g_FUN_00402000.asm": f"    MOV {long_operand} ; 00402000 | DAT_00750000\n",
    }


def test_the_struct_report_groups_neighbouring_dats(tmp_path):
    src = write_tree(tmp_path, struct_tree())
    assert ds.generate_struct_detection_report(src, str(tmp_path)) == 4
    lines = report_lines(tmp_path, "dat_struct_detection.txt")
    assert lines[4:13] == ["Total DAT_ globals found: 73", "Filtered out (inside named data): 1",
                           "Outside the program image: 1", "Immediate constants (not real globals): 2",
                           "Real globals remaining: 69", "Clusters detected: 4", "DAT_ globals in clusters: 18", "",
                           "Classification summary:"]
    assert sorted(lines[13:16]) == [f"  {'array':<20} 1 clusters", f"  {'char_array':<20} 1 clusters",
                                    f"  {'struct_array':<20} 2 clusters"]
    imm = section(lines, "LIKELY IMMEDIATE CONSTANTS")
    assert imm[4:7] == ["  DAT_00750000  value=0x750000 (7667712)  refs=3", "    f",
                        "      " + asm_line("MOV EDX,0x750000", "DAT_00750000").strip()]
    assert imm[7] == "    g" and imm[8].endswith("...") and len(imm[8]) == 6 + 103
    assert imm[10] == "  DAT_02000000  value=0x2000000  refs=1"
    high = section(lines, "HIGH CONFIDENCE")
    assert high[1:7] == ["  0x00700100 - 0x0070011c  (8 items, 28 bytes span)", "    Classification: array",
                         "    Likely type: float[8]", "    Reason: 8 elements at stride 4",
                         "    Referenced by: 1 functions", "     near: g_Anchor (int) at +256"]
    assert high[7] == "      0x00700100  DAT_00700100  undefined4 [float]"
    assert high[12:14] == ["      0x00700114  DAT_00700114  undefined4", "      ... +2 more"]
    assert "    Classification: char_array" in high
    assert "    Likely type: CVector3f[2] or CVector3i[2]" in section(lines, "MEDIUM CONFIDENCE")
    assert "    Likely type: struct_12bytes[2]" in section(lines, "LOW CONFIDENCE")
    isolated = section(lines, "ISOLATED DAT_ GLOBALS")
    assert isolated[0] == (f"  {'DAT_00800000':<30}  addr={'00800000':<10}  type={'undefined4':<14}  refs=2"
                           "  near: g_Mid(-128)")
    assert f"  {'DAT_00801000':<30}  addr={'00801000':<10}  type={'undefined4':<14}  refs=1 [likely ushort]" in isolated
    assert isolated[-2:] == ["  ... +1 more", ""]
    assert section(lines, "OUTSIDE THE PROGRAM IMAGE")[3] == "  DAT_00000065"
    assert section(lines, "FILTERED OUT")[0] == f"  {'DAT_00740004':<30}  inside g_Table"


def test_a_struct_report_with_nothing_found_has_only_its_summary(tmp_path):
    src = write_tree(tmp_path, {"a.json": function("f", ("g_A", "00500000", "int"))})
    assert ds.generate_struct_detection_report(src, str(tmp_path)) == 0
    lines = report_lines(tmp_path, "dat_struct_detection.txt")
    assert [line for line in lines if "CONFIDENCE" in line or "IMMEDIATE" in line or "FILTERED" in line] == []
    assert "ISOLATED DAT_ GLOBALS (0 - not part of any cluster)" in lines
