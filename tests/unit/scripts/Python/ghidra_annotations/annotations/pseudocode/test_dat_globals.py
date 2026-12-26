# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import dat_globals as dg
from pseudocode_data import asm_line, function, write_tree


@pytest.mark.parametrize("mnemonic, operands, expected", [
    ("FLD", "float ptr [0x500000]", ("float", "high")),
    ("FSTP.X", "dword ptr [0x500000]", ("float", "high")),
    ("FLD", "qword ptr [0x500000]", ("double", "high")),
    ("FLD", "double [0x500000]", ("double", "high")),
    ("FSUBR", "float ptr [0x500000]", ("float", "high")),
    ("FLD", "extended double ptr [0x500000]", ("float10", "high")),
    ("FLDZ", "", ("float", "medium")),
    # These convert an integer in memory
    ("FILD", "dword ptr [0x500000]", ("int", "high")),
    ("FISTP", "word ptr [0x500000]", ("short", "high")),
    ("FIADD", "qword ptr [0x500000]", ("longlong", "high")),
    ("FINIT", "", (None, None)),
    ("MOVSX", "EAX,byte ptr [0x500000]", ("char", "high")),
    ("MOVZX", "EAX,byte ptr [0x500000]", ("byte", "high")),
    ("CMP", "byte ptr [0x500000],0x1", ("byte", "medium")),
    ("ADD", "byte ptr [0x500000],0x1", (None, None)),
    ("MOVSX", "EAX,word ptr [0x500000]", ("short", "high")),
    ("MOVZX", "EAX,word ptr [0x500000]", ("ushort", "high")),
    ("MOV", "word ptr [0x500000],AX", ("short", "medium")),
    # A qword is not a word
    ("MOVQ", "MM0,qword ptr [0x500000]", (None, None)),
    ("LEA", "ESI,[EBX + 0x500000]", ("void *", "low")),
    ("MOV", "EAX,dword ptr [0x500000]", (None, None)),
    ("PUSH", "0x500000", ("void *", "low")),
    ("PUSH", "dword ptr [EAX + 0x500000]", (None, None)),
    ("PUSH", "EAX", (None, None)),
])
def test_an_instructions_operand_size_names_the_type(mnemonic, operands, expected):
    assert dg.infer_type_from_asm(mnemonic, operands, "DAT_00500000") == expected


@pytest.mark.parametrize("line, hints", [
    ("x = (float)DAT_1;", [("float", "high")]),
    ("p = (int *)&DAT_1;", [("int", "high")]),
    ("p = (int **)&DAT_1;", [("int *", "high")]),
    ("p = (int *)DAT_1;", [("int *", "high")]),
    # Its address as a number, or as a pointer to anything, tells nothing of it
    ("n = (uint)&DAT_1;", []),
    ("f((void *)&DAT_1);", []),
    ("DAT_1 = 1.5;", [("float", "medium")]),
    ("if (DAT_1 > 0.0) {", [("float", "medium")]),
    ("x = DAT_1[i];", [("array", "medium")]),
    ("x = (&DAT_1)[i];", [("array", "medium")]),
    ("(*DAT_1)(x);", [("function_ptr", "high")]),
    ("f = (code *)DAT_1;", [("code *", "high"), ("function_ptr", "high")]),
    ("strcpy(buf, DAT_1);", [("char *", "high")]),
    ("x = DAT_1;", []),
])
def test_pseudocode_use_names_the_type(line, hints):
    assert dg.infer_type_from_pseudocode([line], "DAT_1") == hints


def test_the_five_named_globals_closest_either_side_are_nearby():
    all_globals = {f"g_{i}": {"addr": f"{0x1000 + i * 0x10:x}", "type": "int"} for i in range(-8, 9) if i}
    all_globals.update({"DAT_1": {"addr": "1001"}, "g_bad": {"addr": "zz"}, "g_noaddr": {},
                        "g_far": {"addr": "2000"}, "g_same": {"addr": "1000"}})
    assert dg.find_nearby_named_globals(0x1000, all_globals) == [
        ("g_-1", "int", 0x10), ("g_1", "int", -0x10), ("g_-2", "int", 0x20), ("g_2", "int", -0x20),
        ("g_-3", "int", 0x30)]


@pytest.mark.parametrize("gtype, sizes, expected", [
    ("", {}, (4, False)),
    ("int[100]", {}, (400, True)),
    ("char[241][320]", {}, (241 * 320, True)),
    ("SFog[16]", {"SFog": 8}, (128, True)),
    ("SUnknown[6]", {}, (24, False)),
    ("uchar[257]", {}, (257, True)),
    ("wchar_t[260]", {}, (520, True)),
    ("CLight*[96]", {}, (384, True)),
    ("DWORD", {}, (4, True)),
    ("string", {}, (256, False)),
    ("CStringTable", {"CStringTable": 0x20}, (0x20, True)),
    ("CStringTable *", {}, (4, True)),
    ("TerminatedCString", {}, (256, False)),
    ("s_thing", {}, (256, False)),
    ("char[]", {}, (256, False)),
    ("double", {}, (8, True)),
    ("CActor *", {}, (4, True)),
    ("CActor", {"CActor": 0x40}, (0x40, True)),
    ("CActor", {}, (0, False)),
])
def test_a_globals_size_comes_from_its_type(gtype, sizes, expected):
    assert dg.estimate_global_size(gtype, sizes) == expected


def test_a_struct_without_sizes_is_not_measured():
    assert dg.estimate_global_size("CActor") == (0, False)


@pytest.mark.parametrize("name, base", [
    ("g_Foo[0].bar.baz", "g_Foo"), ("g_Foo.x", "g_Foo"), ("g_Foo[3]", "g_Foo"), ("g_Foo[1][2]", "g_Foo"),
    ("g_Bar[0].x", None), ("g_Foo", None), ("g_Foo+4", None),
])
def test_a_sub_reference_names_its_base_global(name, base):
    assert dg._find_base_global_name(name, {"g_Foo": {}}) == base


def test_the_address_map_holds_only_top_level_named_globals():
    all_globals = {
        "g_Path": {"addr": "00500000", "type": "char[264]"},
        "g_Path+4": {"addr": "00500004", "type": "undefined4"},        # part of g_Path
        "g_Path+0x108": {"addr": "00500108", "type": "undefined4"},    # past its end
        "g_Path[0]+1": {"addr": "00500001", "type": "undefined4"},     # part of its first element
        "s_text_00500200": {"addr": "00500200", "type": "TerminatedCString"},
        "s_text_00500200+1": {"addr": "00500201", "type": "undefined4"},  # bounds the string's guess
        "g_Path[2]": {"addr": "00500002", "type": "char"},
        "DAT_00500300": {"addr": "00500300", "type": "undefined4"},
        "g_bad": {"addr": "zz"}, "g_noaddr": {},
        "g_Untyped": {"addr": "00400000"},
    }
    assert [e[1] for e in dg.build_global_address_map(all_globals)] == [
        "g_Untyped", "g_Path", "g_Path+0x108", "s_text_00500200", "s_text_00500200+1"]


CONTAINERS = {
    "g_Table": {"addr": "00500000", "type": "int[4]"},
    "g_Empty": {"addr": "00500100", "type": "int[0]"},
    "s_text_00500200": {"addr": "00500200", "type": "TerminatedCString"},
    "g_Thing": {"addr": "00501000", "type": "SThing"},
    "g_Next": {"addr": "00501100", "type": "int"},
    "g_Big": {"addr": "00502000", "type": "SBig"},
    "g_Far": {"addr": "00508000", "type": "int"},
    "g_Last": {"addr": "00600000", "type": "SLast"},
}


@pytest.mark.parametrize("addr, container", [
    (0x4fffff, None),                  # before every global
    (0x500000, None),                  # a global's own address
    (0x500008, "g_Table"),             # inside a known size
    (0x500010, None),                  # just past it
    (0x500104, None),                  # a zero-size array holds nothing
    (0x5002ff, "s_text_00500200"),     # within a string's 256-byte guess
    (0x500300, None),                  # past it
    (0x501080, "g_Thing"),             # unknown struct, well inside the gap to the next global
    (0x5010f0, None),                  # in the last quarter of that gap
    (0x502100, None),                  # a gap of 16KB or more is no bound
    (0x600100, None),                  # the last global has no next one to bound it
])
def test_a_dat_inside_a_named_globals_data_is_found(addr, container):
    assert dg.is_inside_named_global(addr, CONTAINERS) == container


def test_a_string_typed_by_name_gets_the_strings_bound():
    address_map = [(0x500000, "s_a", "s_a", 0, False)]
    assert dg.is_inside_named_global(0x500010, {}, address_map) == "s_a"


@pytest.mark.parametrize("operands, memory", [
    ("EAX,[0x00665f3a]", True),
    ("EAX,dword ptr [ECX + 0x665f3a]", True),
    ("EDX,0x665f3a", False),
    ("EDX,0x00665f3a", False),
    ("dword ptr [ESI + 0x18],0x665f3a", False),
    # no literal: Ghidra tracked the address in a register
    ("EAX,dword ptr [EAX + 0x14d144]", True),
    ("EAX", True),
    # 0x665f3a is not in 0x665f3ab or 0x1665f3a
    ("EDX,0x665f3ab", True),
    ("EDX,0x1665f3a", True),
])
def test_only_a_bracketed_literal_or_a_tracked_register_is_a_memory_use(operands, memory):
    assert dg.is_memory_reference(operands, "00665f3a") is memory


def test_a_dat_used_only_as_a_value_is_an_immediate(tmp_path):
    src = write_tree(tmp_path, {
        "a.cpp/f_FUN_00401000.asm": (asm_line("MOV EDX,0x550000", "DAT_00550000")
                                     + asm_line("MOV EAX,[0x00560000]", "DAT_00560000 | DAT_00550000")
                                     + asm_line("MOV EAX,0x1", "DAT_00570000")
                                     + asm_line("MOV EAX,0x1", "DAT_99999999")
                                     + ";   undefined4 DAT_00550000 | header\n"
                                     + "    MOV EAX,0x1 ; 00401000 DAT_00550000\n"),
    })
    results = dg.detect_immediate_references(src, {"DAT_00550000": {"addr": "00550000"},
                                                   "DAT_00560000": {"addr": "00560000"},
                                                   "DAT_00570000": {"addr": ""}})
    assert results["DAT_00550000"] == {
        "all_immediate": False, "immediate_count": 1, "memory_count": 1,
        "references": [("f", asm_line("MOV EDX,0x550000", "DAT_00550000").strip()),
                       ("f", asm_line("MOV EAX,[0x00560000]", "DAT_00560000 | DAT_00550000").strip())]}
    assert results["DAT_00560000"]["memory_count"] == 1
    assert results["DAT_00570000"] == {"all_immediate": True, "references": [], "immediate_count": 0,
                                       "memory_count": 0}


def test_globals_are_collected_with_every_function_that_uses_them(tmp_path):
    src = write_tree(tmp_path, {
        "a/f.json": function("f", ("g_A", "00500000", "int")),
        "a/g.json": function("g", ("g_A", "00500004", "float")),
        "a/h.json": {"globals": [{"name": "g_B"}]},
    })
    assert dg.collect_globals(src) == {
        "g_A": {"addr": "00500000", "type": "int", "funcs": {"f", "g"}},
        "g_B": {"addr": "", "type": "unknown", "funcs": {"?"}}}


def test_dat_globals_are_sorted_into_real_inside_outside_and_immediates(tmp_path):
    src = write_tree(tmp_path, {"a.cpp/f_FUN_00401000.asm": asm_line("MOV EDX,0x550000", "DAT_00550000")})
    all_globals = {
        "IMAGE_DOS_HEADER_00400000": {"addr": "00400000", "type": "IMAGE_DOS_HEADER"},
        "g_Table": {"addr": "00500000", "type": "int[4]"},
        "g_End": {"addr": "00600000", "type": "int"},
        "DAT_00500004": {"addr": "00500004", "type": "undefined4"},
        "DAT_00002424": {"addr": "00002424", "type": "undefined4"},
        "DAT_00600004": {"addr": "00600004", "type": "undefined4"},
        "DAT_00550000": {"addr": "00550000", "type": "undefined4"},
        "DAT_00560000": {"addr": "00560000", "type": "undefined4", "funcs": {"f"}},
        "DAT_zz": {"addr": "", "type": "undefined4"},
    }
    dats = dg.sort_dat_globals(src, all_globals)
    assert dats.total == 6 and dats.real == {"DAT_00560000": {"addr": "00560000", "type": "undefined4", "funcs": {"f"}}}
    assert dats.real["DAT_00560000"] is not all_globals["DAT_00560000"]
    assert dats.inside == {"DAT_00500004": "g_Table"}
    assert dats.outside == ["DAT_00002424", "DAT_00600004"]
    assert list(dats.immediates) == ["DAT_00550000"]


def test_with_no_named_globals_no_dat_is_outside(tmp_path):
    src = write_tree(tmp_path, {})
    dats = dg.sort_dat_globals(src, {"DAT_00002424": {"addr": "00002424", "type": "x"}})
    assert (list(dats.real), dats.outside) == (["DAT_00002424"], [])


def test_each_instruction_naming_a_dat_first_is_read(tmp_path):
    src = write_tree(tmp_path, {"a.cpp/f.asm": (asm_line("FLD dword ptr [0x00510000]", "DAT_00510000")
                                                 + asm_line("MOV EAX,[0x00510000]", "g_Foo | DAT_00510000")
                                                 + "    MOV EAX,DAT_00510000 ; 00401000 |\n"
                                                 + ";   undefined4 DAT_00510000 | DAT_00510000\n"
                                                 + "    MOV EAX,DAT_00510000\n")})
    assert list(dg.dat_instructions(src)) == [("DAT_00510000", "FLD", "dword ptr [0x00510000]")]


@pytest.mark.parametrize("hints, best", [
    ([("byte", "medium"), ("char *", "high")], ("char *", "high")),
    ([("void *", "low"), ("byte", "medium"), ("short", "medium")], ("byte", "medium")),
    ([("void *", "low"), ("int", "low")], ("void *", "low")),
])
def test_the_most_confident_hint_is_reported(hints, best):
    assert dg.best_hint(hints) == best


def test_a_directory_named_like_a_source_file_is_skipped(tmp_path):
    src = write_tree(tmp_path, {"drender.cpp/f.cpp": "x\n"})
    assert [path.rsplit("/", 2)[-2:] for path, _ in dg.source_files(src, "*.cpp")] == [["drender.cpp", "f.cpp"]]
