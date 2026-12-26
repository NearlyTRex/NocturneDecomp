# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode.suspects import cave_copy as cc
from listing_forms import FORMS, cave, disk_form, export_form, function


def types(suspects):
    return [(s["line"], s["type"]) for s in suspects]


# The cave copy blocks


@FORMS
def test_labels_after_a_cave_copy_instruction_do_not_split_its_run(form):
    # The Label note follows the instruction it labels, inside the run
    code = form(*cave(3), "00401020: RET", *cave(12, 0x401100), "00401180: NOP", *cave(2, 0x401200),
                "00401300: NOP", *cave(4, 0x401400))
    assert cc._find_cave_copy_blocks(code) == [12, 48, 16]


def test_a_blank_line_ends_a_run_and_no_listing_has_none():
    assert cc._find_cave_copy_blocks(disk_form(*cave(3)) + "\n\n" + disk_form(*cave(2))) == [12]
    assert cc._find_cave_copy_blocks("") == []


# identify_missing_cave_copy


CAVE12 = disk_form(*cave(3))
CAVE48 = disk_form(*cave(12))


@pytest.mark.parametrize("asm", [CAVE12, export_form(*cave(3))])
def test_two_locals_each_passed_once_are_the_dropped_copy(asm):
    code = function("CVector3f local_a;", "CVector3f local_b;", "int i;",
                    "get_FUN_00401000(&local_a);", "use_FUN_00402000(&local_b);")
    suspects = cc.identify_missing_cave_copy(code, asm)
    assert types(suspects) == [(3, "missing_cave_copy"), (4, "missing_cave_copy")]
    assert suspects[0]["match"] == "CVector3f local_a; ... f(&local_a, ...);"
    assert suspects[0]["text"] == "CVector3f local_a;"
    assert "the `.asm` has 1 cave-block struct copies of its size" in suspects[0]["description"]


def test_a_matrix_sized_cave_also_fits_a_3x3_destination():
    code = function("CMatrix3x3f local_a;", "CMatrix3x4f local_b;", "get_FUN_00401000(&local_a);",
                    "use_FUN_00402000(&local_b);")
    suspects = cc.identify_missing_cave_copy(code, CAVE48)
    assert [s["text"] for s in suspects] == ["CMatrix3x3f local_a;", "CMatrix3x4f local_b;"]
    # The 3x3 destination counts the 48-byte copy, the 3x4 source its own size
    assert [s["description"].split("has ")[1][:2] for s in suspects] == ["1 ", "1 "]


@pytest.mark.parametrize("code, asm", [
    ("", CAVE12), (function("CVector3f a;"), ""),
    (function("CVector3f a;", "CVector3f b;", "f_FUN_1(&a);", "g_FUN_2(&b);"), disk_form("00401000: RET")),
    # a 20-byte cave fits no struct
    (function("CVector3f a;", "CVector3f b;", "f_FUN_1(&a);", "g_FUN_2(&b);"), disk_form(*cave(5))),
    # a 12-byte cave cannot be a matrix copy
    (function("CMatrix3x4f a;", "CMatrix3x4f b;", "f_FUN_1(&a);", "g_FUN_2(&b);"), CAVE12),
])
def test_both_sides_must_show_the_copy(code, asm):
    assert cc.identify_missing_cave_copy(code, asm) == []


@pytest.mark.parametrize("use", [
    ["get_FUN_00401000(&local_b);", "x = local_b.x;"],     # used twice
    ["x = local_b.x;"],                                    # not by address
    ["same = &local_b == p;"],                             # neither passed nor kept
    # used twice on one line (computeVisibleFrustumBounds' cave-side compare)
    ["if ((get_FUN_00401000(&local_b), 0x1f400 < local_b.z)) {", "}"],
    ["if (out != &local_b) {", "}"],                       # a test, not a call
    ["n = sizeof(&local_b);"],
])
def test_only_a_local_passed_once_by_address_is_a_candidate(use):
    code = function("CVector3f local_a;", "CVector3f local_b;", "get_FUN_00401000(&local_a);", *use)
    assert cc.identify_missing_cave_copy(code, CAVE12) == []


@pytest.mark.parametrize("use", [
    ["use_FUN_00402000(1,", "                 &local_b);"],     # a wrapped call
    ["pCVar3 = &local_b;", "use_FUN_00402000(pCVar3);"],         # through a pointer
    ["pCVar3 = (CVector3f *)&local_b;"],
])
def test_an_address_passed_in_a_wrapped_call_or_through_a_pointer_counts(use):
    # The old check looked for a parenthesis on the line or the one before it,
    # so a pointer kept after a line without one was missed
    code = function("CVector3f local_a;", "CVector3f local_b;", "get_FUN_00401000(&local_a);", "x = 1;", *use)
    assert [s["text"] for s in cc.identify_missing_cave_copy(code, CAVE12)] == ["CVector3f local_a;", "CVector3f local_b;"]


@pytest.mark.parametrize("arg", ["local_5c", "&local_5c[0]", "local_5c[0]"])
def test_a_struct_array_handed_to_a_call_is_the_other_half(arg):
    # msnedit screenToWorldPosition: screenToWorldCoord(.., local_5c); the cave
    # copies local_5c[0] to local_38, which screenToWorldTransform reads
    code = function("CVector3i local_5c [3];", "CVector3i local_38;",
                    f"coord_FUN_00401000(cam,x,y,{arg});", "xform_FUN_00402000(cam,&local_38,&out);")
    suspects = cc.identify_missing_cave_copy(code, CAVE12)
    assert [s["match"] for s in suspects] == ["CVector3i local_5c[]; ... f(local_5c, ...);",
                                              "CVector3i local_38; ... f(&local_38, ...);"]


@pytest.mark.parametrize("use", [
    "x = local_5c[1].x;",                       # not passed to a call
    "coord_FUN_00401000(local_5c + 1);",        # not the array itself
    "if (p != local_5c) {",                     # a test, not a call
    "coord_FUN_00401000(local_5c;",             # a call that never closes
])
def test_a_struct_array_must_be_passed_whole(use):
    code = function("CVector3i local_5c [3];", "CVector3i local_38;", use, "xform_FUN_00402000(&local_38);")
    assert cc.identify_missing_cave_copy(code, CAVE12) == []


def test_a_struct_array_the_callee_returns_is_read_through_the_return():
    code = function("CVector3f local_g [2];", "CVector3f local_h;", "CVector3f local_i;",
                    "pv = m_FUN_00405000(local_g, &local_h);", "x = pv->x;", "use_FUN_00402000(&local_i);")
    assert [s["text"] for s in cc.identify_missing_cave_copy(code, CAVE12 + "\n" + SIGS)] == [
        "CVector3f local_h;", "CVector3f local_i;"]


def test_a_struct_array_source_names_its_first_element():
    code = function("CMatrix3x4f local_c4 [2];", "CMatrix3x4f local_f4;",
                    "getBoneModelMatrix_FUN_00403000(model, 3, local_c4);", TRANSFORM, TRANSFORM)
    suspects = cc.identify_missing_cave_copy(code, CAVE48 + "\n" + SIGS)
    assert [s["match"] for s in suspects] == [
        "CMatrix3x4f local_f4; read-only, never written; local_c4[0] written, never read "
        "(expected local_f4 = local_c4[0];)"]


SIGS = disk_form(
    "00401000: CALL m_FUN_00405000",
    "XREF to: 00405000 (UNCONDITIONAL_CALL)  ; CVector3f * m_FUN_00405000(CVector3f * out, CVector3f * in)",
    "00401005: CALL t_FUN_00406000",
    "XREF to: 00406000 (UNCONDITIONAL_CALL)  ; CVector3f * t_FUN_00406000(CVector3f * in, CVector3f * out, CMatrix3x4f * m)",
)


def test_an_output_buffer_the_callee_returns_is_read_through_the_return():
    code = function("CVector3f local_g;", "CVector3f local_h;", "CVector3f local_i;",
                    "pv = m_FUN_00405000(&local_g, &local_h);", "x = pv->x;", "use_FUN_00402000(&local_i);")
    # local_g is the returned output, local_h the input it was meant to read
    assert [s["text"] for s in cc.identify_missing_cave_copy(code, CAVE12 + "\n" + SIGS)] == [
        "CVector3f local_h;", "CVector3f local_i;"]


@pytest.mark.parametrize("statement, flagged", [
    (["pv = m_FUN_00405000(&local_g,", "                   &local_h);"], False),  # wrapped
    (["pv = m_FUN_00405000(&local_g;"], True),                                    # no closing parenthesis
    (["pv = q_FUN_00407000(&local_g);"], True),                                   # callee returns nothing known
    (["pv = m_FUN_00405000(&local_h, &local_g);"], True),                         # not at the output position
])
def test_the_returned_output_exclusion_needs_the_whole_call(statement, flagged):
    code = function("CVector3f local_g;", "CVector3f local_k;", *statement, "x = pv->x;", "use_FUN_00402000(&local_k);")
    found = [s["text"] for s in cc.identify_missing_cave_copy(code, CAVE12 + "\n" + SIGS)]
    assert ("CVector3f local_g;" in found) is flagged


def test_a_returned_output_reached_through_a_pointer_is_read_through_the_return():
    # CPathMap::findPathToDestination: pCVar1 = &local_d0; pCVar1 = convert(pCVar1, dir)
    code = function("CVector3f local_d0;", "CVector3f local_f4;", "pCVar1 = &local_d0;", "x = pCVar1 != 0;",
                    "pCVar1 = m_FUN_00405000(pCVar1, dir);", "pCVar2 = &local_f4;",
                    "pCVar2 = m_FUN_00405000(dir, pCVar2);", "y = pCVar2->x;")
    # local_d0 is the returned output; local_f4 sits at the input position
    assert [s["text"] for s in cc.identify_missing_cave_copy(code, CAVE12 + "\n" + SIGS)] == []
    other = code.replace("CVector3f local_f4;", "CVector3f local_f4;\n  CVector3f local_q;") + "\nuse_FUN_1(&local_q);"
    assert [s["text"] for s in cc.identify_missing_cave_copy(other, CAVE12 + "\n" + SIGS)] == [
        "CVector3f local_f4;", "CVector3f local_q;"]


def test_a_returned_output_whose_return_is_never_read_is_still_dead():
    code = function("CVector3f local_g;", "CVector3f local_k;", "pv = m_FUN_00405000(&local_g);",
                    "use_FUN_00402000(&local_k);")
    assert len(cc.identify_missing_cave_copy(code, CAVE12 + "\n" + SIGS)) == 2


ORPHAN = "multiply_FUN_00403000(&a, &b, (CMatrix3x4f *)&stack0x00000010);"


def test_a_destination_only_read_by_consumers_beside_an_orphan_source():
    code = function("CMatrix3x4f local_13c;", "CMatrix3x4f local_x;", "CMatrix3x4f local_unused;", "CVector3f local_v;",
                    ORPHAN, "getTranslation_FUN_00404000(&local_13c, &pos);",
                    "matrixToEulerAngles_FUN_00405000(&local_13c, &e); matrixToEulerAngles_FUN_00405000(&local_13c, &e);",
                    "getTranslation_FUN_00404000(&local_x, &pos); local_x.m[0].x = 0;",
                    "build_FUN_00406000(&local_v); build_FUN_00406000(&local_v);")
    suspects = cc.identify_missing_cave_copy(code, CAVE48)
    assert [s["text"] for s in suspects] == ["CMatrix3x4f local_13c;"]
    assert suspects[0]["match"] == ("CMatrix3x4f local_13c; (read-only by consumer, never produced; "
                                    "orphan stack0x cave source)")


def test_an_orphan_source_does_not_report_a_local_twice():
    code = function("CMatrix3x4f local_a;", "CMatrix3x4f local_b;", ORPHAN,
                    "getTranslation_FUN_00404000(&local_a, &pos);", "getTranslation_FUN_00404000(&local_b, &pos);")
    assert [s["text"] for s in cc.identify_missing_cave_copy(code, CAVE48)] == [
        "CMatrix3x4f local_a;", "CMatrix3x4f local_b;"]


def stale(*middle, consumer = "matrixToQuaternion_FUN_00402000(&stale, &q);"):
    return function("buildMatrix_FUN_00400000(&stale, 1);", "matrixToQuaternion_FUN_00402000(&early, &q);",
                    "multiplyMatrix3x4_FUN_00401000(&a, &b, &out);", "pos->x = out.m[0].z;", *middle, consumer)


def test_an_orientation_read_from_an_older_matrix_than_the_position():
    suspects = cc.identify_missing_cave_copy(stale(), CAVE48)
    assert types(suspects) == [(7, "missing_cave_copy")]
    assert suspects[0]["match"] == ("matrixTo...(&stale) reads stale matrix; cave copy `stale = out` "
                                    "(multiply output) was dropped")
    assert suspects[0]["text"] == "matrixToQuaternion_FUN_00402000(&stale, &q);"


@pytest.mark.parametrize("code, asm", [
    (stale(), CAVE12),                                                               # no matrix cave
    (stale().replace("out.m[0]", "out.x"), CAVE48),                                  # OUT not decomposed
    (stale(consumer = "matrixToQuaternion_FUN_00402000(&out, &q);"), CAVE48),        # OUT is the one read
    (stale(*["x = 1;"] * 25), CAVE48),                                               # consumer too far away
    (stale().replace("buildMatrix_FUN_00400000(&stale, 1);", "x = 1;"), CAVE48),    # stale never produced
    (function("multiplyMatrix3x4_FUN_00401000(&a, &b, &out);", "y = out.m[0].x;"), CAVE48),  # no consumer
])
def test_a_stale_read_needs_a_decomposed_output_and_a_produced_matrix(code, asm):
    assert cc.identify_missing_cave_copy(code, asm) == []


def test_matrix_production_spans_wrapped_calls():
    # The multiply pattern once stopped at a line break before the output argument
    assert cc._matrix_is_produced("multiplyMatrix3x4_FUN_1(&a,\n  &b, &m)", "m")
    assert cc._matrix_is_produced("buildMatrix_FUN_1(\n  &m, 1)", "m")
    assert not cc._matrix_is_produced("multiplyMatrix3x4_FUN_1(&m, &b, &c)", "m")


def partial(*extra, copy = "local_60.z = local_84.z;"):
    return function("CVector3f local_60;", "CVector3f local_84;", "get_FUN_00401000(&local_84);",
                    copy, *extra, "use_FUN_00402000(&local_60);")


def test_a_struct_copy_truncated_to_one_field():
    suspects = cc.identify_missing_cave_copy(partial(), CAVE12)
    assert types(suspects) == [(6, "missing_cave_copy")]
    assert suspects[0]["match"] == "local_60.z = local_84.z; (partial struct copy — expected local_60 = local_84;)"


@pytest.mark.parametrize("code", [
    partial(copy = "local_60.z = local_60.z;"),
    partial(copy = "local_60.z = local_84.y;"),
    partial(copy = "local_99.z = local_84.z;"),
    partial("local_60.x = 0;"),                                                         # another field written
    partial().replace("use_FUN_00402000(&local_60);", "x = local_60.x;"),               # not passed by address
    partial().replace("get_FUN_00401000(&local_84);", "local_84 = g;"),                 # source not filled
])
def test_a_partial_copy_is_one_field_between_two_filled_structs(code):
    assert cc.identify_missing_cave_copy(code, CAVE12) == []


def single(*partner_uses, partner = "CMatrix3x4f local_f4;"):
    return function("CMatrix3x4f local_c4;", partner, "CVector3f local_v;",
                    "getBoneModelMatrix_FUN_00403000(model, 3, &local_c4);", *partner_uses)


TRANSFORM = "t_FUN_00406000(&v, &out, &local_f4);"


def test_a_statement_is_found_whole_from_any_of_its_lines():
    lines = ["t_FUN_1(&a,", "  &b);", "x = 1;", "", "y(", "  2", "  );"]
    assert cc._statement_at(lines, 1) == (0, 1, "t_FUN_1(&a, &b);")
    assert cc._statement_at(lines, 5) == (4, 6, "y( 2 );")


@pytest.mark.parametrize("asm", [CAVE48 + "\n" + SIGS, export_form(*cave(12)) + "\n" + SIGS.replace(";   ", "//   ")])
def test_one_dead_source_and_a_partner_that_is_only_read(asm):
    code = single(TRANSFORM, "", "t_FUN_00406000(g(w),", "    &out2, &local_f4);")
    suspects = cc.identify_missing_cave_copy(code, asm)
    assert types(suspects) == [(4, "missing_cave_copy")]
    assert suspects[0]["match"] == ("CMatrix3x4f local_f4; read-only, never written; local_c4 written, never read "
                                    "(expected local_f4 = local_c4;)")


@pytest.mark.parametrize("uses", [
    ["q_FUN_00407000(&local_f4);"] * 2,                   # callee unknown
    ["t_FUN_00406000(&v, &local_f4, &m);"] * 2,           # the returned output
    ["t_FUN_00406000(&v, &out, &local_f4);", "x = local_f4.m[0].x;"],  # read directly
    [],                                                   # never used
    ["t_FUN_00406000(&v, &out, &local_f4"] * 2,           # never closed
])
def test_the_partner_must_only_be_a_read_only_argument(uses):
    assert cc.identify_missing_cave_copy(single(*uses), CAVE48 + "\n" + SIGS) == []


def test_the_partner_has_the_source_type_and_is_reported_once():
    other_type = single(TRANSFORM, TRANSFORM, partner = "CMatrix3x3f local_f4;")
    assert cc.identify_missing_cave_copy(other_type, CAVE48 + "\n" + SIGS) == []
    consumer = disk_form("XREF to: 00408000 (UNCONDITIONAL_CALL)  ; "
                         "CVector3f * matrixToEulerAngles_FUN_00408000(CMatrix3x4f * m, CVector3f * out)")
    code = single(ORPHAN, *["matrixToEulerAngles_FUN_00408000(&local_f4, &e);"] * 2)
    assert [s["text"] for s in cc.identify_missing_cave_copy(code, CAVE48 + "\n" + consumer)] == ["CMatrix3x4f local_f4;"]


# Callee signatures from the XREF notes


@pytest.mark.parametrize("signature, sigs", [
    ("CVector3f * a_FUN_00401000(CVector3f * out_euler, CQuaternion4f * quat)", {"00401000": 0}),
    ("CVector3f * a_FUN_00401000(CVector3f * in, CVector3f * dst)", {"00401000": 1}),
    ("CVector3f * a_FUN_00401000(CVector3f * out, CVector3f * result)", {}),   # two outputs
    ("CVector3f * a_FUN_00401000(CVector3f * a, CVector3f * b)", {}),          # neither named
    ("CVector3f * a_FUN_00401000(void)", {}),
    ("int a_FUN_00401000(int x)", {}),
    ("a_FUN_00401000", {}),
])
def test_a_returned_pointer_names_the_output_argument(signature, sigs):
    code = disk_form("00401000: CALL a", f"XREF to: 00401000 (UNCONDITIONAL_CALL)  ; {signature}",
                     "XREF to: 00401010 (CONDITIONAL_JUMP)  ; LAB_00401010")
    assert cc._parse_callee_signatures(code) == sigs


def test_top_level_commas_split_arguments():
    assert cc._split_top_level("f(a, b), c[1, 2], d,") == ["f(a, b)", " c[1, 2]", " d"]
