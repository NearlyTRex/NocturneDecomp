# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode.suspects import assembly as sa
from listing_forms import FORMS, disk_form, export_form, function


def single_suspect(found):
    """found's one entry, failing the test when there are more or none."""
    if len(found) != 1:
        pytest.fail(f"expected one suspect, got {found}")
    return found[0]


# identify_assembly_suspects


@FORMS
def test_mmx_is_one_suspect_named_by_its_instructions(form):
    code = form("00401000: PUSH EBX", "00401001: MOVQ MM0,qword ptr [EAX]", "Label: LAB_00401001",
                "00401004: EMMS", "00401005: POP EBX")
    assert sa.identify_assembly_suspects(code) == [{
        "line": 2, "type": "mmx_assembly", "match": "EMMS, MOVQ", "text": "Function uses MMX instructions",
        "description": "MMX/SIMD assembly - may not decompile to clean C code"}]


def test_an_mm_register_alone_is_mmx_too_and_marks_the_first_line():
    code = export_form("00401000: MOV EAX,MM3", "00401003: MOVQ MM1,MM3", "00401006: MOV EBX,MM1")
    suspect = single_suspect(sa.identify_assembly_suspects(code))
    assert (suspect["line"], suspect["match"]) == (1, "MOVQ")
    alone = sa.identify_assembly_suspects(export_form("00401000: MOV EAX,MM3"))
    assert [(s["line"], s["match"]) for s in alone] == [(1, "MMX")]


@pytest.mark.parametrize("note", [
    "XREF to: 00405000 (UNCONDITIONAL_CALL)  ; void f_FUN_00405000(int por, int mm0)",
    "Label: cpuid",
])
def test_a_note_is_not_an_instruction_in_the_export_form(note):
    assert sa.identify_assembly_suspects(export_form("00401000: CALL f", note)) == []


@pytest.mark.parametrize("lines, description", [
    (("00401000: PUSHFD", "00401001: CPUID", "00401003: CPUID"), "CPU detection code using CPUID with EFLAGS manipulation"),
    (("00401000: XOR EAX,EAX", "00401002: CPUID"), "CPU detection code using CPUID"),
])
def test_cpuid_is_reported_once_with_or_without_flag_juggling(lines, description):
    suspects = sa.identify_assembly_suspects(disk_form(*lines) + "\n\n")
    assert [(s["type"], s["description"]) for s in suspects] == [
        ("cpuid_assembly", f"{description} - expected unusual decompilation patterns")]
    assert suspects[0]["line"] == len(lines) - (1 if len(lines) == 3 else 0)


def test_calls_to_by_value_callees_are_named():
    code = export_form("00401000: RET")
    calls = [{"name": "engine_line.cpp_clipAndDrawLine2D_FUN_00407d70"}, {"name": "other_FUN_00401000"},
             {"name": "sound_sfx.cpp_CSfxSlot_mix_FUN_00571420"}, {"name": "engine_line.cpp_clipAndDrawLine2D_FUN_00407d70"}]
    suspect = single_suspect(sa.identify_assembly_suspects(code, calls))
    assert suspect["match"] == "CSfxSlot_mix, clipAndDrawLine2D"
    assert suspect["description"] == "Calls CSfxSlot_mix, clipAndDrawLine2D - decompiler cannot recognize by-value pattern"
    assert sa.identify_assembly_suspects(code, [{"name": "other_FUN_00401000"}]) == []
    assert sa.identify_assembly_suspects("", calls) == []


# identify_displaced_global_access


GLOBALS = [
    (0x500000, 0x500008, "g_Pair", "int[2]"),
    (0x500008, 0x50000c, "g_Next", "int"),
    (0x500010, 0x500040, "g_Table", "int[12]"),
    (0x500040, 0x500044, "DAT_00500040", "int"),
    (0x500044, 0x500048, "g_Tiny", "int"),
    (0x500048, 0x50004c, "g_AfterTiny", "int"),
    (0x500050, 0x500060, "switchdata_00500050", "int[4]"),
    (0x500060, 0x500064, "g_AfterSwitch", "int"),
]


@FORMS
def test_an_index_base_shifted_into_the_next_global_is_named_with_its_instruction(form):
    code = form("00401000: MOV EAX,dword ptr [ECX*0x8 + 0x500004]", "Label: LAB_00401000",
                "00401007: MOV EBX,dword ptr [EDX*0x8 + 0x500004]",
                "0040100e: MOV EBX,dword ptr [EDX*0x8 + 0x500004]  ; g_Pair")
    suspects = sa.identify_displaced_global_access(code, GLOBALS)
    # Each instruction is its own suspect; the export form once gave them all
    # an empty address and kept only the first
    assert [(s["line"], s["instruction_address"]) for s in suspects] == [
        (1, "00401000"), (3, "00401007"), (4, "0040100e")]
    assert suspects[0]["description"] == (
        "Compiler displaced index base: [reg*8 + 0x500004] lands in g_Pair but intended target is "
        "g_Next at 0x500008 (displaced by 4 bytes)")
    assert (suspects[0]["displaced_from"], suspects[0]["intended_global"], suspects[0]["scale"],
            suspects[0]["displacement"], suspects[0]["severity"]) == ("g_Pair", "g_Next", 8, "0x500004", "moderate")


def test_one_instruction_is_reported_once():
    line = "    MOV EAX,dword ptr [ECX*0x8 + 0x500004]  ; 00401000\n"
    assert len(sa.identify_displaced_global_access(line * 2, GLOBALS)) == 1
    # an instruction without an address still counts once
    bare = "MOV EAX,dword ptr [ECX*0x8 + 0x500004]\n"
    assert sa.identify_displaced_global_access(bare * 2, GLOBALS)[0]["instruction_address"] == ""


@pytest.mark.parametrize("operand", [
    "[ECX*0x1 + 0x500004]",     # not an array stride
    "[ECX*0x80 + 0x500004]",    # beyond any element size
    "[ECX*0x4 + 0x600000]",     # in no global
    "[ECX*0x4 + 0x500010]",     # the start of an array big enough for the stride
    "[ECX*0x2 + 0x500012]",     # inside g_Table, no other global within 2 bytes
    "[ECX*0x4 + 0x500058]",     # switch table data
])
def test_ordinary_indexing_is_not_displaced(operand):
    code = f"    MOV EAX,dword ptr {operand}  ; 00401000\n;   MOV EAX,[ECX*0x8 + 0x500004]\n\n"
    assert sa.identify_displaced_global_access(code, GLOBALS) == []


def test_an_unnamed_global_just_past_the_end_is_a_target_but_one_inside_is_not():
    found = sa.identify_displaced_global_access("MOV EAX,[ECX*0x8 + 0x50003c]", GLOBALS)
    assert [s["intended_global"] for s in found] == ["DAT_00500040"]
    inside = [(0x500000, 0x500010, "g_Arr", "int[4]"), (0x500004, 0x500008, "DAT_00500004", "int"),
              (0x500004, 0x500008, "g_Arr[1]", "int")]
    assert sa.identify_displaced_global_access("MOV EAX,[ECX*0x4 + 0x500002]", inside[:2]) == []
    assert sa.identify_displaced_global_access("MOV EAX,[ECX*0x4 + 0x500002]", [inside[0], inside[2]]) == []
    dotted = [inside[0], (0x500004, 0x500008, "g_Arr.next", "int")]
    assert sa.identify_displaced_global_access("MOV EAX,[ECX*0x4 + 0x500002]", dotted) == []


def test_a_small_global_at_its_own_start_can_still_be_displaced():
    found = sa.identify_displaced_global_access("MOV EAX,[ECX*0x4 + 0x500044]  ; 00401000", GLOBALS)
    assert [(s["displaced_from"], s["intended_global"]) for s in found] == [("g_Tiny", "g_AfterTiny")]


@pytest.mark.parametrize("container, target", [("switchdata_00500000", "g_B"), ("PTR_caseD_0", "g_B"),
                                               ("g_A", "switchdata_00500004"), ("g_A", "PTR_caseD_1")])
def test_switch_tables_are_not_globals(container, target):
    intervals = [(0x500000, 0x500004, container, "int"), (0x500004, 0x500008, target, "int")]
    assert sa.identify_displaced_global_access("MOV EAX,[ECX*0x4 + 0x500002]", intervals) == []


@pytest.mark.parametrize("code, intervals", [("", GLOBALS), ("MOV EAX,[ECX*0x8 + 0x500004]", None)])
def test_displacement_needs_code_and_a_global_map(code, intervals):
    assert sa.identify_displaced_global_access(code, intervals) == []


# identify_phantom_float_to_int


LAYOUT = {"CQuat": [{"name": "z", "offset": 8, "len": 4, "n": None, "type": "float"},
                    {"name": "count", "offset": 12, "len": 4, "n": None, "type": "int"}]}
NO_FIST = disk_form("00401000: FLD dword ptr [EAX]", "00401002: FSTP dword ptr [EBX]")


def test_a_float_field_cast_to_int_without_any_fist_is_fabricated():
    code = function("CQuat local_6c;", "", "// (int)local_6c.z in a comment", "blend_FUN_1(t, (int)local_6c.z);")
    suspect = single_suspect(sa.identify_phantom_float_to_int(code, NO_FIST, LAYOUT))
    assert (suspect["line"], suspect["match"], suspect["text"]) == (6, "(int)local_6c.z", "blend_FUN_1(t, (int)local_6c.z);")
    assert suspect["description"].startswith("`(int)local_6c.z` numerically converts float field `local_6c.z`")


@pytest.mark.parametrize("line", [
    "x = (int)local_6c.count;",                  # an int field
    "x = (int)local_6c.z < 0x40c00001;",         # bit-pattern compare
    "x = 0x40c00001 < (int)local_6c.z;",
    "x = (int)local_6c.z >> 1 + g_FastSqrtMagic;",
    "x = (int)pq.z;", "x = (int)arr.z;", "x = (int)sp.z;",   # pointer and array roots
])
def test_casts_other_detectors_own_or_that_are_real_are_left(line):
    code = ("// Signature: void f(CQuat * sp,int n)\n"
            + function("CQuat local_6c;", "CQuat *pq;", "CQuat arr[2];", line))
    assert sa.identify_phantom_float_to_int(code, NO_FIST, LAYOUT) == []


@pytest.mark.parametrize("code, asm, layout", [
    ("", NO_FIST, LAYOUT), ("x = (int)q.z;", "", LAYOUT), ("x = (int)q.z;", NO_FIST, None),
    (function("CQuat q;", "x = (int)q.z;"), disk_form("00401000: FISTP dword ptr [EAX]"), LAYOUT),
])
def test_a_fist_or_missing_input_means_no_phantom(code, asm, layout):
    assert sa.identify_phantom_float_to_int(code, asm, layout) == []


# The REP string instructions


def test_unreachable_block_addresses_are_normalized():
    code = "/* WARNING: Removing unreachable block (ram,0x0040100a) */\n/* warning: removing unreachable block (ram,0x00401100) */"
    assert sa.extract_unreachable_block_addrs(code) == {"40100a", "401100"}
    assert sa.extract_unreachable_block_addrs("") == set()


@FORMS
def test_a_dword_fill_and_its_byte_tail_are_one_memset(form):
    code = form("00401000: MOV ECX,0x10", "00401005: STOSD.REP ES:EDI", "Label: LAB_00401005",
                "XREF to: 00401020 (CONDITIONAL_JUMP)", "00401007: MOV ECX,EDX", "00401009: AND ECX,0x3",
                "Label: LAB_00401009", "XREF to: 00401030 (CONDITIONAL_JUMP)", "0040100c: NOP", "0040100d: NOP",
                "0040100e: STOSB.REP ES:EDI")
    suspect = single_suspect(sa.identify_unrolled_memset_blocks(code))
    assert (suspect["line"], suspect["match"]) == (2, "STOSD.REP")
    assert suspect["description"] == (
        "Watcom inline memset (REP STOSD at 00401005, 4-byte stride). Ghidra reconstructs this as a countdown "
        "for-loop with element-by-element writes; replace the loop with memset(dst, value, count * 4) in a .keep.")


@pytest.mark.parametrize("lines, matches", [
    (("00401000: STOSW.REP ES:EDI", "00401002: STOSB.REP ES:EDI"), ["STOSW.REP"]),
    (("00401000: STOSD.REP ES:EDI", "00401002: STOSD.REP ES:EDI"), ["STOSD.REP", "STOSD.REP"]),
    (("00401000: STOSB.REP ES:EDI", "00401002: STOSB.REP ES:EDI"), ["STOSB.REP", "STOSB.REP"]),
    (("00401000: STOSD.REP ES:EDI", *[f"0040100{k}: NOP" for k in range(6)], "00401008: STOSB.REP ES:EDI"),
     ["STOSD.REP", "STOSB.REP"]),
    (("00401000: STOSD ES:EDI",), []),
])
def test_only_a_chunk_then_byte_pair_close_together_is_one_site(lines, matches):
    assert [s["match"] for s in sa.identify_unrolled_memset_blocks(disk_form(*lines))] == matches


def test_a_memset_in_an_unreachable_block_or_without_an_address():
    code = disk_form("00401000: STOSD.REP ES:EDI", "0040100a: STOSW.REP ES:EDI")
    assert [s["match"] for s in sa.identify_unrolled_memset_blocks(code, {"40100a"})] == ["STOSD.REP"]
    assert "(REP STOSB at ????????," in sa.identify_unrolled_memset_blocks("STOSB.REP ES:EDI")[0]["description"]
    assert sa.identify_unrolled_memset_blocks("") == []


@FORMS
def test_a_copy_into_the_outgoing_arguments_is_a_by_value_pass(form):
    code = form("00401000: SUB ESP,0xc", "00401003: MOV EDI,ESP", "Label: LAB_00401003", "00401005: MOV ECX,0x3",
                "00401008: MOVSD.REP ES:EDI,ESI", "0040100a: CALL f")
    assert sa.identify_unrolled_memcpy_blocks(code) == []


@pytest.mark.parametrize("lines", [
    ("00401000: MOV EDI,ESP", "00401002: LEA EDI,[EBP + -0x20]", "00401005: MOVSD.REP ES:EDI,ESI"),
    ("00401000: MOV EDI,ESP", *[f"{0x401002 + k:08x}: NOP" for k in range(24)], "00401020: MOVSD.REP ES:EDI,ESI"),
    ("00401000: MOVSD.REP ES:EDI,ESI",),
])
def test_a_copy_aimed_elsewhere_is_a_memcpy(lines):
    suspect = single_suspect(sa.identify_unrolled_memcpy_blocks(disk_form(*lines)))
    assert suspect["type"] == "unrolled_memcpy" and suspect["match"] == "MOVSD.REP"


def test_a_cave_that_jumps_back_to_the_copy_carries_its_setup():
    by_value = disk_form("00401000: MOVSD.REP ES:EDI,ESI", "00401002: CALL f", "00401007: RET",
                         "00402000: SUB ESP,0xc", "00402003: MOV EDI,ESP", "00402005: JMP 0x00401000")
    assert sa.identify_unrolled_memcpy_blocks(by_value) == []
    elsewhere = by_value.replace("MOV EDI,ESP", "MOV EDI,EAX")
    assert [s["line"] for s in sa.identify_unrolled_memcpy_blocks(elsewhere)] == [1]


def test_memcpy_pairs_byte_tails_and_skips_unreachable_or_unaddressed_copies():
    code = disk_form("00401000: MOVSD.REP ES:EDI,ESI", "00401002: MOVSB.REP ES:EDI,ESI", "0040100a: MOVSW.REP ES:EDI,ESI")
    suspect = single_suspect(sa.identify_unrolled_memcpy_blocks(code, {"40100a"}))
    assert suspect["description"] == (
        "Watcom inline memcpy (REP MOVSD at 00401000, 4-byte stride). Ghidra reconstructs this as a countdown "
        "for-loop with element-by-element copies; replace the loop with memcpy(dst, src, count * 4) or a struct "
        "assignment in a .keep.")
    assert "REP MOVSB at ????????" in sa.identify_unrolled_memcpy_blocks("MOVSB.REP ES:EDI,ESI")[0]["description"]
    assert sa.identify_unrolled_memcpy_blocks("") == []


# identify_dropped_fyl2x


FYL2X = disk_form("00401000: FLDLN2", "00401002: FXCH", "00401004: FYL2X", "00401006: FYL2X")


def test_a_log_constant_times_a_value_is_a_dropped_logarithm():
    code = function("x = 0.6931471805599453 * (float10)v;", "y = scale * 1.4426950408889634;",
                    "// 0.6931471805599453 * v", "* 0.6931471805599453 * v", "z = log(v) * 0.6931471805599453;",
                    "w = 0.6931471805599453;", "u = v * 2.0;")
    suspects = sa.identify_dropped_fyl2x(code, FYL2X)
    assert [(s["line"], s["severity"]) for s in suspects] == [(3, "major"), (4, "major")]
    assert suspects[0]["description"].startswith("x87 log constant multiplied by `v` in a function whose asm has 2 FYL2X.")
    assert "multiplied by `scale`" in suspects[1]["description"]


@pytest.mark.parametrize("code, asm", [("", FYL2X), ("x = 0.6931471805599453 * v;", ""),
                                       ("x = 0.6931471805599453 * v;", NO_FIST)])
def test_a_logarithm_is_only_dropped_where_the_asm_computes_one(code, asm):
    assert sa.identify_dropped_fyl2x(code, asm) == []
