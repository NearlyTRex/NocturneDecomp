"""What a program's image and its annotations export say of its data: the blocks that
hold globals, the fields the loader relocates, and the data, labels and types defined."""

import json
import os
import re
import struct

import sibling_match as sm

# Blocks that hold no program globals: the PE header, the import table, the
# relocations themselves and the resources.
NON_DATA_BLOCKS = frozenset(("Headers", ".idata", ".reloc", ".rsrc"))

DEFINED_KINDS = ("applied_basic_types", "applied_arrays", "applied_structs", "applied_unions",
                 "applied_enums", "applied_pointers", "applied_strings")


def relocation_table(data, image_base, sections):
    """(file offset, size) of the relocation table, or None: data directory 5, or the
    `.reloc` section when the directory is empty."""
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    opt = e_lfanew + 24
    rva, size = struct.unpack_from("<II", data, opt + 96 + 5 * 8)
    table = None
    for s in sections:
        if rva and s.raw_off and s.va <= image_base + rva < s.va + s.raw_size:
            table = (s.raw_off + image_base + rva - s.va, size)
        elif not rva and s.name == ".reloc" and s.raw_off:
            table = (s.raw_off, s.raw_size)
    return table


def parse_relocations(data, image_base, sections):
    """VAs of every 4-byte field the loader relocates (IMAGE_REL_BASED_HIGHLOW)."""
    table = relocation_table(data, image_base, sections)
    out = set()
    if table is None:
        return out
    p, size = table
    end = p + size
    while p + 8 <= end:
        page, block = struct.unpack_from("<II", data, p)
        if block < 8:
            break
        for k in range(p + 8, min(p + block, end), 2):
            entry, = struct.unpack_from("<H", data, k)
            if entry >> 12 == 3:
                out.add(image_base + page + (entry & 0xFFF))
        p += block
    return out


def parse_range(text):
    lo, hi = text.split("-")
    return int(lo, 16), int(hi, 16)


def load_blocks(program):
    """[(start, end_exclusive, name, initialized)] of the program's data blocks."""
    path = os.path.join(sm.ANNOTATIONS, program, "memory_layout", "memory_layout.json")
    with open(path, encoding="utf-8") as fh:
        overview = json.load(fh)["analysis"]["overview"]
    out = []
    for b in overview:
        if b.get("type") != "memory_block" or b["name"] in NON_DATA_BLOCKS:
            continue
        if "X" in b.get("permissions", ""):
            continue
        lo, hi = parse_range(b["range"])
        out.append((lo, hi + 1, b["name"], bool(b.get("initialized"))))
    return sorted(out)


def is_undefined_type(name):
    return name.startswith("undefined")


def load_defined(program):
    """[(start, length, type, count)] of data the program already defines.

    `undefinedN` is what auto-analysis leaves at a referenced address; it is
    not a definition and is left out, so a candidate may replace it."""
    out = []
    for kind in DEFINED_KINDS:
        for r in sm.load_buckets(program, kind):
            kind_type = r.get("type") or r.get("name") or "?"
            if "addr" not in r or is_undefined_type(kind_type):
                continue
            out.append((int(r["addr"], 16), max(int(r.get("len") or 1), 1), kind_type,
                        r.get("count")))
    return sorted(out)


def load_labels(program):
    """addr -> name of every label a person or the pipeline chose (not DAT_/s_/PTR_)."""
    out = {}
    for r in sm.load_buckets(program, "symbols_label"):
        name = r.get("name", "")
        if "addr" in r and not re.match(r"^(DAT|PTR|s|u|LAB|switchD|caseD|FLOAT|DOUBLE)_", name):
            out.setdefault(int(r["addr"], 16), name)
    return out


def load_type_sizes(program):
    """(type name -> byte length, typedef name -> base name) from the data_types export.

    Typedefs are exported without a length (`HGLOBAL` -> `HANDLE`), so they are
    sized through their base."""
    path = os.path.join(sm.ANNOTATIONS, program, "data_types", "data_types.json")
    sizes, bases = {}, {}
    try:
        with open(path, encoding="utf-8") as fh:
            doc = json.load(fh)
    except OSError:
        return sizes, bases
    for kind in ("structs", "unions", "typedefs", "enums"):
        for r in doc.get(kind) or []:
            if r.get("name") and r.get("len"):
                sizes[r["name"]] = r["len"]
            elif r.get("name") and r.get("base"):
                bases[r["name"]] = r["base"]
    return sizes, bases
