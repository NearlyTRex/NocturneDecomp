# Imports
import os
import runpy
import sys

# Third-party imports
import pytest

# Local imports
from repo_paths import SCRIPTS_DIR
import report_save_fields as report

VERSION = 0x0066e170
OTHER_VERSION = 0x0066e180
MODE = 0x00822000


def asm(*lines):
    """A .asm's text: each line (mnemonic, operands, comment), at addresses 0x1000 on by 0x10."""
    text = ["; header", "section .text"]
    for index, (mnemonic, operands, comment) in enumerate(lines):
        suffix = f" | {comment}" if comment else ""
        text.append(f"    {mnemonic} {operands} ; {0x1000 + index * 0x10:08x}{suffix}")
        text.append("        ;   XREF to: nothing")
    return "\n".join(text) + "\n"


def at(index):
    return f"0x{0x1000 + index * 0x10:x}"


def field(name, helper="Integer"):
    return [("PUSH", "0x600000", f'= "{name}"'),
            ("CALL", f"core_actor.cpp_archive{helper}_FUN_0040b7f0", "")]


def version_test(value, jump, target, label="g_CFooClassVersion", address=VERSION):
    return [("CMP", f"dword ptr [0x{address:08x}],{value}", label), (jump, target, "")]


def analyze(*lines):
    return report._Analysis(lines, {})


def run(tmp_path, *lines):
    path = tmp_path / "f.asm"
    path.write_text(asm(*lines))
    return report._Analysis(report.parse_asm(str(path)), {VERSION}).fields()


def gates(fields, own=VERSION):
    analysis = report._Analysis([], {})
    analysis.mode = MODE
    return [(name, report.describe(state, own, analysis, {OTHER_VERSION: "CBar"}), repeated,
             conditional) for _kind, name, state, repeated, conditional in fields]


def test_version_tests_gate_the_fields_after_them(tmp_path):
    lines = [*field("first"), *version_test("0x6", "JL", at(10)), *field("sixOn"),
             *version_test("0x9", "JGE", at(10)), *field("sixToEight"), ("RET", "", "")]
    fields = run(tmp_path, *lines)
    assert gates(fields) == [("first", "always", False, False), ("sixOn", "v ≥ 6", False, False),
                             ("sixToEight", "6 ≤ v ≤ 8", False, False)]


def test_a_version_in_a_register_is_tested_in_later_blocks(tmp_path):
    lines = [("MOV", f"EAX,dword ptr [0x{VERSION:08x}]", "g_CFooClassVersion"),
             ("CMP", "EAX,0x8", ""), ("JL", at(8), ""),
             ("CMP", "EAX,0xb", ""), ("JGE", at(8), ""), *field("eightToTen"),
             ("JMP", at(9), ""), ("NOP", "", ""), ("RET", "", "")]
    assert gates(run(tmp_path, *lines)) == [("eightToTen", "8 ≤ v ≤ 10", False, False)]


@pytest.mark.parametrize("jump, gate", [("JZ", "v ≠ 10"), ("JNZ", "v = 10"), ("JLE", "v ≥ 11"),
                                        ("JG", "v ≤ 10")])
def test_each_jump_narrows_the_version(tmp_path, jump, gate):
    lines = [*version_test("0xa", jump, at(4)), *field("x"), ("RET", "", "")]
    assert gates(run(tmp_path, *lines))[0][1] == gate.replace("v ≠ 10", "always")


def test_a_call_forgets_the_registers_it_uses(tmp_path):
    lines = [("MOV", f"EDX,dword ptr [0x{VERSION:08x}]", "g_CFooClassVersion"),
             ("CALL", "somewhere_FUN_00400000", ""), ("CMP", "EDX,0x3", ""), ("JL", at(6), ""),
             *field("x"), ("RET", "", "")]
    assert gates(run(tmp_path, *lines))[0][1] == "always"


def test_reading_and_writing_fields_are_marked(tmp_path):
    lines = [("MOV", f"ECX,dword ptr [0x{MODE:08x}]", "g_ActorReadingMode"),
             ("CMP", "ECX,0x1", ""), ("JNZ", at(6), ""),
             ("CALL", "core_inv.cpp_CInventory_load_FUN_004ff400", ""), ("JMP", at(7), ""),
             ("NOP", "", ""), ("CALL", "core_inv.cpp_CInventory_save_FUN_004ff210", ""),
             ("RET", "", "")]
    path = tmp_path / "f.asm"
    path.write_text(asm(*lines))
    analysis = report._Analysis(report.parse_asm(str(path)), set())
    described = [(name, report.describe(state, None, analysis, {}))
                 for _kind, name, state, _r, _c in analysis.fields()]
    assert described == [("load", "read only"), ("save", "written only")]


def test_a_field_some_other_test_skips_is_conditional_until_the_paths_meet(tmp_path):
    lines = [("CMP", "dword ptr [EBX + 0x158],0x3", ""), ("JNZ", at(4), ""), *field("laser"),
             *field("after"), ("RET", "", "")]
    assert gates(run(tmp_path, *lines)) == [("laser", "always", False, True),
                                            ("after", "always", False, False)]


# The loop may run no times, so its fields are conditional too.
def test_a_field_in_a_loop_is_repeated_and_a_formatted_name_kept(tmp_path):
    lines = [("XOR", "EBX,EBX", ""), ("PUSH", "0x600000", '= "keyNameList[%d]"'),
             ("CALL", "crt_stdio.c_sprintf_FUN_005fdbd0", ""),
             ("CALL", "core_actor.cpp_archiveString_FUN_0040b5c0", ""), ("INC", "EBX", ""),
             ("CMP", "EBX,ESI", ""), ("JL", at(1), ""), *field("after"), ("RET", "", "")]
    assert gates(run(tmp_path, *lines)) == [("keyNameList[%d]", "always", True, True),
                                            ("after", "always", False, False)]


def test_out_of_line_blocks_are_ordered_as_they_run(tmp_path):
    lines = [*version_test("0x7", "JL", at(7)), *field("late"), ("JMP", at(10), ""),
             ("NOP", "", ""), ("NOP", "", ""), *field("early"), ("JMP", at(2), ""),
             ("RET", "", "")]
    names = [name for _k, name, _s, _r, _c in run(tmp_path, *lines)]
    assert names == ["early", "late"]


def test_ancestors_inventories_unnamed_and_other_calls(tmp_path):
    lines = [("CALL", "core_actor.cpp_CDemonActor_archive_FUN_0040c1c0", ""),
             ("CALL", "core_actor.cpp_archiveFloat_FUN_0040b770", ""),
             ("CALL", "core_trigger.cpp_CTrigger_calculateTestRadius_FUN_00400000", ""),
             *version_test("0x2", "JL", at(7), "g_CBarClassVersion", OTHER_VERSION),
             *field("barTwo"), ("RET", "", "")]
    entries = [(kind, name) for kind, name, _s, _r, _c in run(tmp_path, *lines)]
    assert entries == [("archive", "CDemonActor"), ("float", None), ("integer", "barTwo")]
    assert gates(run(tmp_path, *lines))[-1][1] == "CBar v ≥ 2"


def test_a_test_that_can_never_pass_leaves_its_branch_unreached():
    analysis = report._Analysis([], set())
    assert analysis._narrow({VERSION: (5, 5)}, VERSION, "JZ", 6, True) is None
    assert analysis._narrow({VERSION: (5, 7)}, VERSION, "JNZ", 6, False) == {VERSION: (6, 6)}
    assert analysis._narrow({VERSION: (5, 7)}, VERSION, "JZ", 6, False) == {VERSION: (5, 7)}
    assert analysis._narrow({VERSION: (5, 7)}, VERSION, "JZ", 7, False) == {VERSION: (5, 6)}


def test_joining_keeps_the_wider_range_and_the_registers_both_agree_on():
    first = ({VERSION: (1, 3), MODE: (1, 1)}, {"EAX": VERSION, "ECX": MODE})
    second = ({VERSION: (5, 6)}, {"EAX": VERSION, "ECX": VERSION})
    assert report._join(None, second) == second
    assert report._join(first, second) == ({VERSION: (1, 6)}, {"EAX": VERSION})


@pytest.mark.parametrize("text, value", [("0x1f", 31), ("12", 12), ("-3", -3), ("EAX", None)])
def test_immediates(text, value):
    assert report._immediate(text) == value


# Another global's value in a register, a number pushed, and a jump out of the function change
# nothing a field is gated by; within the function the field follows the test either way.
def test_untracked_globals_pushes_and_far_jumps_are_passed_over(tmp_path):
    lines = [("MOV", "EAX,dword ptr [0x00700000]", "g_CVector3f_00700000.y"),
             ("MOV", f"EAX,dword ptr [0x{VERSION:08x}]", "g_CFooClassVersion"),
             ("MOV", "EAX,dword ptr [0x00700000]", "g_CVector3f_00700000.y"),
             ("PUSH", "0x1", ""), ("CMP", "EAX,0x2", ""), ("JL", "0x9000", ""), *field("x"),
             ("RET", "", "")]
    assert gates(run(tmp_path, *lines)) == [("x", "always", False, False)]


def test_nothing_to_analyze_has_no_fields():
    assert report._Analysis([], set()).fields() == []


def test_ranges_are_written_out():
    assert report._range("v", 2, 2) == "v = 2"
    assert report._range("v", float("-inf"), float("inf")) == ""


def build(root, program, files):
    for relative, text in files.items():
        path = root / program / "pseudocode" / "src" / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)


def registration(name_comment, version_comment="", info_comment="", parent="g_CBaseClassInfo",
                 version=VERSION, info=0x2fd8ce0):
    return asm(("PUSH", "0x823c14", parent), ("PUSH", "0x4", ""),
               ("PUSH", f"0x{version:x}", version_comment), ("PUSH", "0x5447a0", ""),
               ("PUSH", "0x63e2f4", name_comment), ("PUSH", f"0x{info:x}", info_comment),
               ("CALL", "core_actor.cpp_registerActorClass_FUN_0040c2e0", ""),
               ("CALL", "core_actor.cpp_registerActorClass_FUN_0040c2e0", ""), ("RET", "", ""))


def foo_archive(label="g_CFooClassVersion"):
    return asm(*field("always"), ("CMP", f"dword ptr [0x{VERSION:08x}],0x2", label),
               ("JL", at(6), ""), *field("twoOn"), ("RET", "", ""))


@pytest.fixture(name="annotations")
def fixture_annotations(tmp_path):
    build(tmp_path, "nocedit.exe", {
        "core/foo.cpp/staticInit_FUN_00544770.asm": registration('= "CFoo"'),
        "core/foo.cpp/CFoo_archive_FUN_00401000.asm": foo_archive(),
        "core/base.cpp/staticInit_FUN_00544790.asm": registration(
            "", "g_CBaseClassVersion", parent="", version=0x700000, info=0x823c14),
        "core/base.cpp/CBase_archive_FUN_00402000.asm": asm(*field("base"), ("RET", "", "")),
    })
    build(tmp_path, "bw1.exe", {
        "core/foo.cpp/staticInit_FUN_00544770.asm": registration("", parent=""),
        "core/foo.cpp/CFoo_archive_FUN_00401000.asm": foo_archive(),
        "core/bar.cpp/staticInit_FUN_00544780.asm": registration("", version=0x710000),
        "core/bar.cpp/CBar_archive_FUN_00403000.asm": asm(*field("bar"), ("RET", "", "")),
        "core/bar.cpp/CBar_archive_FUN_00403000.keep.asm": "",
        "core/bar.cpp/CBar_archive_FUN_00403000.json": "{}",
    })
    return tmp_path


def test_each_build_names_its_classes_by_string_label_or_unit(annotations):
    collected = report.collect(str(annotations))
    assert list(collected) == ["nocedit", "bw1"]
    nocedit, bw1 = collected["nocedit"], collected["bw1"]
    assert nocedit["CFoo"] == {"latest": 4, "parent": "CBase",
                               "fields": [("integer", "always", "always"),
                                          ("integer", "twoOn", "v ≥ 2")]}
    assert nocedit["CBase"]["latest"] == 4
    assert bw1["CFoo"]["latest"] == 4 and bw1["CFoo"]["parent"] is None
    assert bw1["CBar"]["latest"] == 4


def test_a_class_its_archive_names_but_nothing_registers_has_no_latest(tmp_path):
    build(tmp_path, "nocedit.exe", {"core/foo.cpp/CFoo_archive_FUN_00401000.asm": foo_archive()})
    classes = report.collect(str(tmp_path))["nocedit"]
    assert classes["CFoo"]["latest"] is None
    assert classes["CFoo"]["fields"][1] == ("integer", "twoOn", "v ≥ 2")


def test_the_page_has_a_table_per_class_and_a_column_per_build(annotations):
    page = report.render(report.collect(str(annotations)))
    assert "## CFoo\n\nLatest version: nocedit 4, bw1 4. Registered under `CBase`." in page
    assert "| Field | Kind | nocedit | bw1 |" in page
    assert "| twoOn | integer | v ≥ 2 | v ≥ 2 |" in page
    assert "| bar | integer |  | always |" in page
    assert "## CBar\n\nLatest version: bw1 4.\n" in page


def test_a_repeated_name_gets_a_row_each():
    collected = {"nocedit": {"CFoo": {"latest": None, "parent": None,
                                      "fields": [("float", "speed", "always"),
                                                 ("float", "speed", "v ≥ 2")]}}}
    page = report.render(collected)
    assert "Latest version: not found." in page
    assert page.count("| speed | float |") == 2


def test_main_writes_the_page(annotations, tmp_path, capsys):
    out = tmp_path / "fields.md"
    assert report.main(["--annotations", str(annotations), "--out", str(out)]) == 0
    assert out.read_text().startswith("# Actor fields")
    assert "4 class tables" in capsys.readouterr().out


def test_main_without_a_build_says_so(tmp_path, capsys):
    assert report.main(["--annotations", str(tmp_path), "--out", str(tmp_path / "x.md")]) == 1
    assert "no build found" in capsys.readouterr().err


def test_it_runs_as_a_script(annotations, tmp_path, monkeypatch):
    out = tmp_path / "fields.md"
    monkeypatch.setattr(sys, "argv", ["report_save_fields.py", "--annotations",
                                      str(annotations), "--out", str(out)])
    with pytest.raises(SystemExit) as stopped:
        runpy.run_path(os.path.join(SCRIPTS_DIR, "report_save_fields.py"), run_name="__main__")
    assert stopped.value.code == 0
