# Imports
import json
import re

# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import movsd_report as mr
from pseudocode_data import asm, report, write


MOVSD = "MOVSD ES:EDI,ESI"


def movsd_tree(tmp_path, caves = None):
    src = tmp_path / "pseudocode" / "src"
    unit = src / "core" / "m.cpp"
    # Two copies that borrow the MOV after them, and a small REP copy: all fixable,
    # the pseudocode has the bVar artifact
    write(unit / "fix.asm", asm((0x401000, "PUSH ESI"), (0x401001, MOVSD), (0x401002, MOVSD), (0x401003, MOVSD),
                                (0x401004, "MOV EAX,0x1"), (0x401009, MOVSD), (0x40100a, MOVSD), (0x40100b, MOVSD),
                                (0x40100c, "MOV EAX,0x1"), (0x401011, "MOV ECX,0x2"), (0x401016, "MOVSD.REP ES:EDI,ESI"),
                                (0x401018, "RET")))
    write(unit / "fix.cpp", "p = bVar1 * -4;\n")
    # The same shape with a .c and no artifact
    write(unit / "ok.asm", asm((0x402000, MOVSD), (0x402001, "MOV EAX,0x1"), (0x402006, MOVSD), (0x402007, "MOV EAX,0x1"),
                               (0x40200c, "RET")))
    write(unit / "ok.c", "clean\n")
    # No pseudocode at all
    write(unit / "bare.asm", asm((0x402100, MOVSD), (0x402101, "MOV EAX,0x1"), (0x402106, "RET")))
    # Hemmed in by a CALL and a RET, twice
    write(unit / "tight.asm", asm((0x403000, "CALL 0x00409000"), (0x403005, MOVSD), (0x403006, "RET"), (0x403007, MOVSD),
                                  (0x403008, "RET")))
    # The instruction before is in another range
    write(unit / "gapbefore.asm", asm((0x300000, "MOV EAX,0x1"), (0x406200, MOVSD), (0x406201, "RET")))
    # A jump lands on the copy itself, inside the patch range
    write(unit / "target.asm", asm((0x404000, "MOV EAX,EBX"), (0x404002, MOVSD), (0x404003, "MOV ECX,EDX"),
                                   (0x404005, "JMP 0x00404002")))
    # The instruction after is a jump target; so is the one before
    write(unit / "edges.asm", asm((0x405000, "MOV EAX,EBX"), (0x405002, MOVSD), (0x405003, "MOV ECX,EDX"),
                                  (0x405005, "JZ 0x00405003"), (0x405007, "JNZ 0x00405000")))
    # The next listed instruction is in another address range: a gap is not a size
    write(unit / "gap.asm", asm((0x406000, MOVSD), (0x500000, "MOV EAX,0x1")))
    # The last instruction has no next one to size it by
    write(unit / "last.asm", asm((0x406100, "PUSH EAX"), (0x406101, MOVSD), (0x406102, "MOV EAX,0x1")))
    write(unit / "patched.asm", asm((0x407000, MOVSD), (0x407001, "RET"), (0x407002, "MOVSD.REP ES:EDI,ESI")))
    # Pass-by-value: the copy lands on a SUB ESP'd stack through EDI = ESP
    write(unit / "byval.asm", asm((0x408000, "SUB ESP,0x10"), (0x408003, "SUB ESP,8"), (0x408006, "MOV EDI,ESP"),
                                  (0x408008, "MOV ECX,0x4"), (0x40800d, "MOVSD.REP ES:EDI,ESI")))
    # The nearest MOV ECX is the count
    write(unit / "repfix.asm", asm((0x408100, "MOV ECX,0x2"), (0x408105, "MOV ECX,3"), (0x40810a, "MOVSD.REP ES:EDI,ESI")))
    write(unit / "repfix.cpp", "q = bVar2 * -8;\n")
    write(unit / "repbig.asm", asm((0x408200, "MOV ECX,0x20"), (0x408205, "MOVSD.REP ES:EDI,ESI")))
    write(unit / "repdyn.asm", asm((0x408300, "MOV ECX,EAX"), (0x408302, "MOVSD.REP ES:EDI,ESI")))
    write(unit / "repok.asm", asm((0x409000, "MOV ECX,0x5"), (0x409005, "MOVSD.REP ES:EDI,ESI"),
                                  (0x409007, "MOV ECX,0x6"), (0x40900c, "MOVSD.REP ES:EDI,ESI")))
    write(unit / "short.asm", asm((0x40a000, MOVSD)))
    write(src / "crt" / "memory.c" / "realloc.asm", asm((0x601000, "MOV ECX,0x2"), (0x601005, "MOVSD.REP ES:EDI,ESI")))
    if caves is not None:
        write(tmp_path / "code_caves.json", caves)
    return str(src)


def test_movsd_sites_are_sorted_into_fixable_and_not(tmp_path, logs):
    caves = json.dumps({"caves": [{"allocations": [{"name": "movsd_407000"}, {"name": "movsd_407002"}, {"name": "thunk"}]}]})
    mr.generate_movsd_report(movsd_tree(tmp_path, caves), str(tmp_path))
    text = report(tmp_path, "movsd_analysis.txt")
    assert "Already patched (cave):    2 sites" in text and "  patched " not in text
    assert "Consecutive MOVSD groups:  12" in text and "  3x MOVSD (12 bytes):   2 sites" in text
    assert "  1x MOVSD ( 4 bytes):   10 sites" in text and "  Fixable (cave patch):   2" in text
    assert "  No artifacts (OK):      3" in text and "  Unfixable:              7" in text
    assert "  Est. cave space:        ~66 bytes" in text
    assert re.search(r"\n  fix +2 sites  ~66 bytes\n", text) and re.search(r"\n  ok +2 sites\n", text)
    assert "    0x00401001  3x MOVSD (12 bytes copy, 8 bytes borrowable)" in text
    assert "    0x00406200  1x MOVSD (4 bytes copy)  only 1 bytes available (need 5)" in text
    assert re.search(r"\n  tight +2 sites\n", text)
    assert "    0x00403005  1x MOVSD (4 bytes copy)  only 1 bytes available (need 5)" in text
    assert "    0x00404002  1x MOVSD (4 bytes copy)  branch target inside patch range" in text
    # A gap to another range used to count as a 1 MB borrowable instruction
    assert "    0x00406000  1x MOVSD (4 bytes copy)  only 1 bytes available (need 5)" in text
    assert "    0x00406101  1x MOVSD (4 bytes copy)  only 2 bytes available (need 5)" in text
    assert "    0x00405002  1x MOVSD (4 bytes copy)  only 1 bytes available (need 5)" in text
    assert "REP MOVSD sites:           7" in text and "  Pass-by-value:          1" in text
    fixable_rep = text.split("FIXABLE REP MOVSD")[1]
    assert "    0x0040810a  REP MOVSD 3 dwords (12 bytes)" in fixable_rep
    assert "    0x00401016  REP MOVSD 2 dwords (8 bytes)" in fixable_rep
    assert "    0x00408205  REP MOVSD 32 dwords (128 bytes)" in text and "    0x0040800d  REP MOVSD 4 dwords" in text
    assert "    0x00408302  REP MOVSD (dynamic count)" in text and "    unknown count:        1 sites" in text
    no_artifacts_rep = text.split("NO ARTIFACTS")[-1]
    assert "    0x00409005  REP MOVSD 5 dwords" in no_artifacts_rep and "    0x0040900c  REP MOVSD 6 dwords" in no_artifacts_rep
    # CRT is not game code, wherever its path puts it
    assert "realloc" not in text and "short" not in text
    assert logs[-1].endswith("(12 consecutive [2 fixable], 7 REP [2 fixable, 2 no-artifact, 1 too-large, 1 dynamic, 1 byval])")


def test_an_unreadable_cave_file_is_an_error(tmp_path):
    with pytest.raises(json.JSONDecodeError):
        mr.generate_movsd_report(movsd_tree(tmp_path, "{"), str(tmp_path))


def test_no_movsd_sites_leave_only_the_summary(tmp_path):
    src = tmp_path / "elsewhere" / "src"
    write(src / "core" / "a.cpp" / "f.asm", asm((0x401000, "NOP"), (0x401001, "RET")))
    mr.generate_movsd_report(str(src), str(tmp_path))
    text = report(tmp_path, "movsd_analysis.txt")
    assert "Total MOVSD sites:         0" in text and "REP MOVSD by copy size" not in text and "FIXABLE" not in text


@pytest.mark.parametrize("setup, dwords", [
    # An inlined memcpy loads the bytes, keeps them for the tail, and shifts them down to dwords
    (("MOV ECX,0x30", "MOV EDX,ECX", "SHR ECX,0x2"), 12),
    (("MOV ECX,0x100", "SHR ECX,2"), 64),
    # Only comparing or saving ECX leaves it be, and so does a call: the count would be no use before one
    (("MOV ECX,0xc", "PUSH ECX", "CMP ECX,EAX", "TEST ECX,ECX", "MOV EAX,ECX", "CALL 0x00563a30"), 12),
    (("MOV ECX,0xc", "MOV ECX,dword ptr [EBP + 0x8]"), None),
    (("MOV ECX,0xc", "POP ECX"), None),
    (("MOV ECX,0xc", "MOV CL,0x1"), None),
    (("MOV ECX,0xc", "XCHG EAX,ECX"), None),
    # A copy counts ECX down to 0
    (("MOV ECX,0xc", "MOVSD.REP ES:EDI,ESI"), None),
    (("SHR ECX,0x2",), None),
    (("MOV ECX,0xc", *["NOP"] * 8), None),
    (("NOP",), None),
])
def test_a_rep_copys_size_is_what_ecx_holds_by_then(tmp_path, setup, dwords):
    insns = [*setup, "MOVSD.REP ES:EDI,ESI"]
    src = tmp_path / "pseudocode" / "src"
    write(src / "core" / "a.cpp" / "f.asm", asm(*((0x401000 + 4 * i, text) for i, text in enumerate(insns))))
    mr.generate_movsd_report(str(src), str(tmp_path))
    size = "REP MOVSD (dynamic count)" if dwords is None else f"REP MOVSD {dwords} dwords ({dwords * 4} bytes)"
    assert f"    0x{0x401000 + 4 * len(setup):08x}  {size}\n" in report(tmp_path, "movsd_analysis.txt")
