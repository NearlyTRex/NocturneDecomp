# Third-party imports

# Local imports
from ghidra_annotations.annotations.pseudocode import vtable_union_report as vu
from pseudocode_data import report, write


CLASSES = {
    "CDemonActor": None, "CCharacter": "CDemonActor", "CHero": "CCharacter", "CEnemy": "CCharacter",
    "CWeapon": "CDemonActor", "CItem": None,
}
VTABLES = {
    "CDemonActor_vtable.h": [("process", 0x0)],
    "CCharacter_vtable.h": [("walk", 0x0), ("getMuzzle_c", 0x8)],
    "CWeapon_vtable.h": [("getMuzzlePoint", 0x8), ("fire", 0x0)],
    "CHero_vtable.h": [("heroThing", 0x0)],
}


def vtable_tree(tmp_path, sources):
    classes = tmp_path / "pseudocode" / "include" / "types" / "classes"
    for name, base in CLASSES.items():
        member = f"    {base} base; // 0x0\n" if base else "    int x; // 0x0\n"
        write(classes / (name + ".h"), f"typedef struct {name} {{\n{member}}} {name};\n")
    write(classes / "SFoo.h", "typedef struct SFoo {\n    CDemonActor base; // 0x0\n} SFoo;\n")
    write(classes / "CItem_full_vtable.h", "typedef struct CItem_full_vtable {\n    CDemonActor base; // 0x0\n};\n")
    for name, methods in VTABLES.items():
        write(classes / name, "".join(f"    F_{m}* {m}; // 0x{off:x}\n" for m, off in methods) + "  junk\n")
    src = tmp_path / "pseudocode" / "src"
    for path, text in sources.items():
        write(src / path, text)
    return str(src)


VTABLE_SOURCE = """\
void __cdecl core_w_cpp_f_FUN_1(CWeapon *this_ptr)
{
  CHero *hero;
  CEnemy *enemy = 0;
  CItem *item;
  CCharacter *ch;
  (*((this_ptr->base).vtable._uc)->walk)(this_ptr);
  (*(((hero->base).base.vtable._uw)->_uw).getMuzzlePoint)(hero);
  (*(((enemy->base).base.vtable._uh)->_uh).heroThing)(enemy);
  (*(((enemy->base).base.vtable._uw)->_uw).fire)(enemy);
  use(hero.vtable._uw, 1);
  (*((item->base).vtable._uc)->walk)(item);
  (*((ch->base).vtable._uc)->walk)(ch);
  (*((stranger->base).vtable._uc)->walk)(stranger);
  (*((this_ptr->base).vtable._ub)->process)(this_ptr);
  (*(base.vtable._uc)->walk)(x);
  this_ptr->base.vtable._uc = &g_Table;
  p = this_ptr->base.vtable._uc;
}
"""


def test_wrong_union_members_name_the_member_and_method_to_use(tmp_path, logs):
    no_this = "void h(void)\n{\n  CWeapon *w;\n  (*((w->base).vtable._uc)->walk)(w);\n}\n"
    src = vtable_tree(tmp_path, {"core/w.cpp/f_FUN_1.cpp": VTABLE_SOURCE, "core/w.cpp/g_FUN_2.cpp": "int x;\n",
                                 "core/w.cpp/h_FUN_3.cpp": no_this})
    vu.generate_vtable_union_mismatch_report(src, str(tmp_path))
    text = report(tmp_path, "vtable_union_mismatches.txt")
    # Only the classes with a base member: CDemonActor and CItem are roots
    assert logs[0] == "Vtable union report: 4 classes in hierarchy"
    assert "  Total mismatches found: 6" in text and "    h_FUN_3" in text
    assert "    f_FUN_1" in text and "this_ptr on CWeapon          used _uc, need _uw  walk -> fire" in text
    # A hero's slot at 0xec+8 is CCharacter's, not CHero's: _uh starts at 0x154
    assert "hero on CHero            used _uw, need _uc  getMuzzlePoint -> getMuzzle_c" in text
    assert "enemy on CEnemy           used _uh, need _ue  heroThing -> ?" in text
    assert "enemy on CEnemy           used _uw, need _uc  fire -> walk" in text
    assert "hero on CHero            used _uw, need _uh\n" in text
    assert "  0xf4      getMuzzle_c                     getMuzzlePoint" in text
    assert "  0x154     -                               heroThing" in text
    assert "    _uc (CCharacter_vtable): 2" in text and "    CHero                     2  (CHero -> CCharacter -> CDemonActor)" in text


def test_no_wrong_union_members_is_said(tmp_path, logs):
    src = vtable_tree(tmp_path, {"core/w.cpp/f.cpp": "void f(CCharacter *this_ptr)\n{\n  (this_ptr->base).vtable._uc;\n}\n"})
    vu.generate_vtable_union_mismatch_report(src, str(tmp_path))
    assert "  No mismatches detected." in report(tmp_path, "vtable_union_mismatches.txt")


def test_no_class_headers_skip_the_union_report(tmp_path, logs):
    vu.generate_vtable_union_mismatch_report(str(tmp_path / "pseudocode" / "src"), str(tmp_path))
    assert logs == ["Skipping vtable union mismatch report: headers dir not found"]
