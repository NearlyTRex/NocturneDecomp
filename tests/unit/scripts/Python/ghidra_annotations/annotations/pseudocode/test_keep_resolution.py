# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import keep_resolution as kr
from suspect_entries import kinds, suspect


def test_a_duplicate_the_keep_adds_is_introduced_and_one_it_fixed_is_resolved():
    raw, adj = suspect("raw_hex", "0x10"), suspect("adj", "p")
    in_code = [dict(raw), dict(adj), dict(adj)]
    left, resolved = kr.resolve_against_keep([*in_code, suspect("asm_x", "y")], ("", ""), (in_code, [raw, raw, adj]))
    assert kinds(left) == [("raw_hex", "0x10"), ("adj", "p"), ("asm_x", "y"), ("raw_hex", "0x10", "keep")]
    assert kinds(resolved) == [("adj", "p", "keep")]


MOVS = [suspect("unrolled_memcpy", "MOVSD.REP 0x401010"), suspect("unrolled_memcpy", "MOVSD.REP 0x401020"),
        suspect("unrolled_memcpy", None)]
STOS = [suspect("unrolled_memset", "STOSD.REP 0x401030"), suspect("unrolled_memset", "STOSD.REP 0x401040")]


@pytest.mark.parametrize("cpp, keep, memcpys, memsets", [
    # Each memcpy()/memset() the keep adds answers one REP site
    ("CPP", "void f(void)\n{\n  memcpy(a,b,4);\n  memset(c,0,4);\n  g();\n}", 1, 1),
    # A keep that is only one memcpy() stands for every REP MOVS in the binary. A call in a
    # comment adds nothing, and a brace in a comment or literal does not end the body.
    ("CPP", "// memset(x)\nvoid f(void)\n{\n  /* { */ memcpy(a, \"if\", sizeof(x));\n}", 2, 0),
    ("CPP memcpy(", "void f(void)\n{\n  return memset(a,'{',4);\n}", 0, 2),
    ("CPP", "void f(void)\n{\n  { memcpy(a,b,4); }\n}", 2, 0),
    # Not wrappers: control flow, no body, an unclosed body, or no call at all
    ("CPP", "void f(void)\n{\n  if (a) memcpy(a,b,4);\n}", 1, 0),
    ("CPP", "memcpy(a,b,4);", 1, 0),
    ("CPP", "void f(void)\n{\n  memcpy(a,b,4);\n", 1, 0),
    ("CPP memset(a", "void f(void)\n{\n  memcpy(a,b,4);\n}", 2, 0),
    ("CPP", "", 0, 0),
])
def test_memcpy_and_memset_in_the_keep_answer_the_rep_sites(cpp, keep, memcpys, memsets):
    left, found = kr.resolve_against_keep(MOVS + STOS, (cpp, keep), ([], []))
    resolved = [s["match"] for s in found]
    assert sum(m.startswith("MOVS") for m in resolved) == memcpys
    assert sum(m.startswith("STOS") for m in resolved) == memsets
    assert len(left) == 5 - memcpys - memsets


LOOP = "for (i = 4; i != 0; i = i + -1) { *d = *s; }"
WALK = "for (i = 4; s = s->n, i != 0; i = i + -1) { }"
WHILE = "while ( true ) { if (n == 0) break; n = n + -1; *d = *s; }"


@pytest.mark.parametrize("cpp, keep, detected, credited", [
    # A countdown loop the keep collapsed is one REP MOVS answered
    (LOOP, "*d = *s;", False, 1),
    (WALK, "*d = *s;", False, 1),
    (WHILE, "*d = *s;", False, 1),
    # The source detector's own match is not credited twice
    (LOOP, "*d = *s;", True, 1),
    (LOOP + LOOP, LOOP, True, 1),
    (LOOP, LOOP, False, 0),
])
def test_a_collapsed_copy_loop_answers_one_rep_movs(cpp, keep, detected, credited):
    in_code, in_keep = ([suspect("unrolled_memcpy", "for (i = 4; ...)") for _ in range(source.count("for") * detected)]
                        for source in (cpp, keep))
    _, resolved = kr.resolve_against_keep(in_code + MOVS[:2], (cpp, keep), (in_code, in_keep))
    assert sum((s["match"] or "").startswith("MOVS") for s in resolved) == credited


def test_a_keep_that_names_the_intended_global_resolves_the_displaced_access():
    displaced = [suspect("displaced_global_access", "a", intended_global = "g_Table[2].x"),
                 suspect("displaced_global_access", "b", intended_global = "g_Other"),
                 suspect("displaced_global_access", "c", intended_global = ""),
                 suspect("displaced_global_access", "d", intended_global = "[3]"),
                 suspect("displaced_global_access", "e", intended_global = "g_Tab")]
    left, resolved = kr.resolve_against_keep(displaced, ("CPP", "x = g_Table[2].x; y = g_Others;"), ([], []))
    assert [s["match"] for s in left] == ["b", "c", "d", "e"]
    assert kinds(resolved) == [("displaced_global_access", "a", "keep")]
