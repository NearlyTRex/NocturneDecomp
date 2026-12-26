# Third-party imports
import pytest

# Local imports
from infer_globals_world import BSS, CODE, Asm, build, function
import global_evidence as ge


def test_access_types_from_the_instruction():
    assert ge.access_type("fld", 8) == "double"
    assert ge.access_type("fistp", 2) == "short"
    assert ge.access_type("fnstcw", 2) == "ushort"
    assert ge.access_type("movsx", 2) == "short"
    assert ge.access_type("movzx", 1) == "uchar"
    assert ge.access_type("mov", 4) is None


def test_void_pointers_are_plain_pointers():
    assert ge.Evidence(0, "argument", type = "void*").type == "pointer"


def test_aligned_addresses_skip_instructions_whose_operands_differ():
    a = [("mov", (1,)), ("push", (2,)), ("ret", ())]
    b = [("mov", ()), ("push", (5,)), ("ret", ())]
    assert list(ge.aligned_addresses(a, b)) == [(2, 5)]


def test_pointee():
    assert ge.pointee("CGame *") == "CGame"
    assert ge.pointee("void*") is None
    assert ge.pointee("undefined4*") is None
    assert ge.pointee("int") is None


def test_type_sizes_through_typedefs_arrays_and_the_reference(tmp_path, monkeypatch):
    build(tmp_path, monkeypatch, Asm().ret(), b"", [function(CODE, "f", 1)],
          types = {"structs": [{"name": "CVec", "len": 12}],
                   "typedefs": [{"name": "HANDLE", "base": "void*"}, {"name": "HGLOBAL", "base": "HANDLE"},
                                {"name": "LOOP", "base": "LOOP"}, {"name": "LOST", "base": "CGone"},
                                {"name": "BARE"}]})
    program = ge.Program("dst.exe")
    assert (program.size_of("HGLOBAL"), program.size_of("CVec[3]"), program.size_of("wchar_t")) == (4, 36, 2)
    assert program.size_of("LOOP") is None and program.size_of("LOST") is None
    assert program.size_of("CGone[2]") is None
    program.borrowed = ge.Program("dst.exe")
    program.borrowed.type_sizes = {"CGone": 6}
    assert (program.size_of("LOST"), program.size_of("CGone[2]")) == (6, 12)
    assert program.size_of("CGone", borrow = False) is None


def evidence_of(tmp_path, monkeypatch, asm):
    build(tmp_path, monkeypatch, asm, b"", [function(CODE, "f", len(asm.code))])
    return [(e.addr, e.source, e.type, e.note) for e in ge.Scanner(ge.Program("dst.exe")).scan_all()]


@pytest.mark.parametrize("write", ["b101", "66b90100", "b501"], ids = ["cl", "cx", "ch"])
def test_a_write_to_part_of_a_register_ends_what_it_held(tmp_path, monkeypatch, write):
    kept = evidence_of(tmp_path / "kept", monkeypatch, Asm().load_ecx(BSS).deref_ecx().ret())
    assert (BSS, "pointer", "pointer", "dereferenced") in kept
    changed = evidence_of(tmp_path / "changed", monkeypatch, Asm().load_ecx(BSS).raw(write).deref_ecx().ret())
    assert changed == [(BSS, "access", None, "read")]


def test_a_global_called_through_a_register_is_a_function_pointer(tmp_path, monkeypatch):
    found = evidence_of(tmp_path, monkeypatch, Asm().load_eax(BSS).call_eax().call_eax().ret())
    assert found == [(BSS, "access", None, "read"), (BSS, "pointer", "code*", "called through")]
