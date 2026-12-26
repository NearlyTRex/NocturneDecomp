# Imports
import struct

# Local imports
from infer_globals_world import BSS, CODE, Asm, build, function
from pe_helpers import SECTION_EXECUTE, build_sectioned_pe
import program_layout
import sibling_match


def test_relocations_come_from_the_section_or_the_directory(tmp_path, monkeypatch):
    asm = Asm().load_eax(BSS + 0x10).ret()
    build(tmp_path, monkeypatch, asm, b"", [function(CODE, "f", len(asm.code))])
    image = sibling_match.Image("dst.exe")
    assert program_layout.parse_relocations(image.data, image.image_base, image.sections) == {CODE + 1}
    build(tmp_path / "second", monkeypatch, asm, b"", [function(CODE, "f", len(asm.code))], name = "dir.exe",
          reloc_dir = True)
    image = sibling_match.Image("dir.exe")
    assert program_layout.parse_relocations(image.data, image.image_base, image.sections) == {CODE + 1}


def test_relocations_absent_or_truncated():
    image = build_sectioned_pe([(".text", b"\xc3" * 16, SECTION_EXECUTE)])
    image_base, sections = sibling_match.parse_pe(image)
    assert program_layout.parse_relocations(image, image_base, sections) == set()
    bad = build_sectioned_pe([(".text", b"\xc3" * 16, SECTION_EXECUTE), (".reloc", struct.pack("<II", 0, 4), 0)])
    image_base, sections = sibling_match.parse_pe(bad)
    assert program_layout.parse_relocations(bad, image_base, sections) == set()
