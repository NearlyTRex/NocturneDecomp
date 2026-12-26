# Imports
import json
import runpy
import struct
import sys

# Third-party imports
import pytest

# Local imports
from infer_globals_world import BSS, CODE, DATA, Asm, build, by_start, function, hexa, plan
import global_evidence as ge
import infer_globals as ig


# --- report, outputs, main ---------------------------------------------------------------

def test_render_and_write(tmp_path, monkeypatch):
    data = bytearray(0x40)
    struct.pack_into("<d", data, 0, 6.0)
    data[0x08:0x0d] = b"name\0"
    asm = Asm().fld64(DATA).push(DATA + 8).indexed4(BSS).load_eax(0x900000).ret()
    build(tmp_path, monkeypatch, asm, data, [function(CODE, "f", len(asm.code))],
          defined = {"applied_strings": [{"addr": hexa(DATA + 7), "len": 6, "type": "TerminatedCString"}],
                     "applied_basic_types": [{"addr": hexa(BSS + 0xc), "len": 4, "type": "int"}]})
    doc = plan()
    doc["conflicts"].append(ig.Candidate(BSS, "int", 3, 12, "low", {}, note = "x").as_json())
    text = ig.render(doc)
    assert "DEFINITIONS TO REPLACE" in text and "CONFLICTS (NOT PLACED)" in text
    assert "REFERENCES OUTSIDE EVERY BLOCK" in text and "int[3]" in text
    json_path, _ = ig.write_outputs(doc, "dst.exe", str(tmp_path / "out"))
    with open(json_path, encoding = "utf-8") as handle:
        assert json.load(handle)["program"] == "dst.exe"
    ig.write_outputs({**doc, "replaced_definitions": [], "conflicts": [], "unmapped": {}}, "dst.exe")


def test_type_sizes_and_strings_edge_cases(tmp_path, monkeypatch):
    annotations = build(tmp_path, monkeypatch, Asm().ret(), b"\x01" * 0x200, [function(CODE, "f", 1)])
    (annotations / "dst.exe" / "data_types" / "data_types.json").unlink()
    program = ge.Program("dst.exe")
    assert program.type_sizes == {} and program.size_of("CThing") is None and program.size_of("X *") == 4
    assert program.read_string(DATA) is None and program.read_string(BSS) is None
    assert program.block_of(0x300000) is None and not program.is_code(DATA)
    assert program.next_defined(BSS) is None
    inferrer = ig.Inferrer(program, [])
    assert not inferrer.looks_like_float(BSS)
    inferrer.place_string(DATA + 0x300, "high", {})       # past the data: nothing to place
    assert not inferrer.candidates
    assert ig.scalar_type([]) == "int"


def test_looks_like_float(tmp_path, monkeypatch):
    data = bytearray(0x20)
    struct.pack_into("<f", data, 0, 1.0)
    struct.pack_into("<I", data, 4, 7)
    asm = Asm().load_eax(DATA).load_eax(DATA + 4).ret()
    build(tmp_path, monkeypatch, asm, data, [function(CODE, "f", len(asm.code))])
    got = by_start(plan())
    assert (got["00402000"]["type"], got["00402004"]["type"]) == ("float", "int")


def test_main_plans_and_dry_runs(tmp_path, monkeypatch, capsys):
    asm = Asm().load_eax(BSS).ret()
    build(tmp_path, monkeypatch, asm, b"", [function(CODE, "f", len(asm.code))])
    out_dir = str(tmp_path / "out")
    assert ig.main(["--program", "dst.exe", "--out-dir", out_dir]) == 0
    assert "1 candidates" in capsys.readouterr().out
    monkeypatch.setattr(ig, "apply_plan", lambda *a: [("00403000", "int", "would define"),
                                                      ("00403004", "int", "blocked by float at 00403004")])
    assert ig.main(["--program", "dst.exe", "--out-dir", out_dir, "--project", "p"]) == 0
    out = capsys.readouterr().out
    assert "[dry-run]" in out and "blocked by float" in out
    monkeypatch.setattr(ig, "apply_plan", lambda *a: [])
    assert ig.main(["--program", "dst.exe", "--out-dir", out_dir, "--project", "p", "--apply"]) == 0
    assert "[dry-run]" not in capsys.readouterr().out


def test_runs_as_a_script(tmp_path, monkeypatch):
    build(tmp_path, monkeypatch, Asm().ret(), b"", [function(CODE, "f", 1)])
    monkeypatch.setattr(sys, "argv", ["infer_globals.py", "--program", "dst.exe", "--out-dir", str(tmp_path)])
    with pytest.raises(SystemExit) as stop:
        runpy.run_path(ig.__file__, run_name = "__main__")
    assert stop.value.code == 0
