"""A Windows executable's version, from its version resource (VS_VERSIONINFO): the FileVersion
its string table gives, as 1.00.47, or failing that the fixed file version's four numbers. It
reads the file's bytes, so a file still inside an installer can be asked."""

import struct

from installer_formats.errors import FormatError

DOS_SIGNATURE = b"MZ"
PE_POINTER = 0x3c
PE_SIGNATURE = b"PE\0\0"
# machine, section count, three fields nothing here reads, optional header size, flags
COFF_HEADER = struct.Struct("<HHIIIHH")
# Where the data directories start in each kind of optional header, by its magic
DIRECTORIES_AT = {0x10b: 96, 0x20b: 112}
DIRECTORY = struct.Struct("<II")
RESOURCE_DIRECTORY = 2
# name, virtual size, RVA, raw size, raw offset
SECTION_HEADER = struct.Struct("<8sIIII16x")
# A resource directory's named and numbered entry counts, after its other fields
RESOURCE_TABLE = struct.Struct("<12xHH")
RESOURCE_ENTRY = struct.Struct("<II")
RESOURCE_DATA = struct.Struct("<II")
SUBDIRECTORY = 0x80000000
RT_VERSION = 16
# A version block: its length, its value's length, and whether the value is text
BLOCK_HEADER = struct.Struct("<HHH")
TEXT_VALUE = 1
UTF16 = "utf-16-le"
FIXED_SIGNATURE = 0xFEEF04BD
# signature, structure version, file version (high and low words)
FIXED_INFO = struct.Struct("<IIII")
STRING_FILE_INFO = "StringFileInfo"
FILE_VERSION = "FileVersion"


def _align(offset):
    return (offset + 3) & ~3


def _sections(data):
    """The PE's sections as (RVA, size, raw offset) and its resource directory's RVA, or
    (None, None) when data isn't a PE."""
    if not data.startswith(DOS_SIGNATURE) or len(data) < PE_POINTER + 4:
        return None, None
    pe, = struct.unpack_from("<I", data, PE_POINTER)
    if data[pe:pe + 4] != PE_SIGNATURE:
        return None, None
    _, count, _, _, _, optional_size, _ = COFF_HEADER.unpack_from(data, pe + 4)
    optional = pe + 4 + COFF_HEADER.size
    magic, = struct.unpack_from("<H", data, optional)
    if magic not in DIRECTORIES_AT:
        raise FormatError(f"an optional header of kind {magic:#x} isn't read here")
    directories = optional + DIRECTORIES_AT[magic]
    rva_count, = struct.unpack_from("<I", data, directories - 4)
    resources = DIRECTORY.unpack_from(data, directories + DIRECTORY.size * RESOURCE_DIRECTORY)[0] \
        if rva_count > RESOURCE_DIRECTORY else 0
    table = optional + optional_size
    sections = []
    for index in range(count):
        _, virtual_size, rva, raw_size, raw = SECTION_HEADER.unpack_from(data, table + index * SECTION_HEADER.size)
        sections.append((rva, max(virtual_size, raw_size), raw))
    return sections, resources


def _offset(sections, rva):
    for start, size, raw in sections:
        if start <= rva < start + size:
            return raw + rva - start
    raise FormatError(f"RVA {rva:#x} is in no section")


def _first_leaf(data, base, table, wanted):
    """The data entry under a resource directory: the entry numbered wanted, or the first entry
    when wanted is None, followed down to its first leaf. None when there is no such entry."""
    named, numbered = RESOURCE_TABLE.unpack_from(data, base + table)
    for index in range(named + numbered):
        key, target = RESOURCE_ENTRY.unpack_from(data, base + table + RESOURCE_TABLE.size + index * RESOURCE_ENTRY.size)
        if wanted is not None and key != wanted:
            continue
        if not target & SUBDIRECTORY:
            return target
        return _first_leaf(data, base, target & ~SUBDIRECTORY, None)
    return None


def version_resource(data):
    """The bytes of the version resource, or None when the file has none or isn't a PE."""
    sections, resources = _sections(data)
    if not resources:
        return None
    base = _offset(sections, resources)
    leaf = _first_leaf(data, base, 0, RT_VERSION)
    if leaf is None:
        return None
    rva, size = RESOURCE_DATA.unpack_from(data, base + leaf)
    start = _offset(sections, rva)
    if start + size > len(data):
        raise FormatError("the version resource runs past the end of the file")
    return data[start:start + size]


def _block(data, offset):
    """One block: (key, value, where its children start, where it ends)."""
    length, value_length, kind = BLOCK_HEADER.unpack_from(data, offset)
    end = offset + length
    if length < BLOCK_HEADER.size or end > len(data):
        raise FormatError("a version block runs past its resource")
    key_end = offset + BLOCK_HEADER.size
    while data[key_end:key_end + 2] not in (b"\0\0", b""):
        key_end += 2
    key = data[offset + BLOCK_HEADER.size:key_end].decode(UTF16, errors = "replace")
    value_start = _align(key_end + 2)
    value_end = min(value_start + value_length * (2 if kind == TEXT_VALUE else 1), end)
    return key, data[value_start:value_end], _align(value_end), end


def _children(data, start, end):
    while start + BLOCK_HEADER.size <= end:
        block = _block(data, start)
        yield block
        start = _align(block[3])


def version_info(data):
    """The version resource as (fixed file version or None, {string name: value}), or None when
    the file has none."""
    resource = version_resource(data)
    if resource is None:
        return None
    try:
        _, value, children, end = _block(resource, 0)
        fixed = None
        if len(value) >= FIXED_INFO.size:
            signature, _, high, low = FIXED_INFO.unpack_from(value)
            if signature == FIXED_SIGNATURE:
                fixed = f"{high >> 16}.{high & 0xffff}.{low >> 16}.{low & 0xffff}"
        strings = {}
        for key, _, tables, table_end in _children(resource, children, end):
            if key != STRING_FILE_INFO:
                continue
            for _, _, entries, entries_end in _children(resource, tables, table_end):
                for name, text, _, _ in _children(resource, entries, entries_end):
                    strings.setdefault(name, text.decode(UTF16, errors = "replace").split("\0")[0].strip())
    except struct.error as error:
        raise FormatError("the version resource is cut short") from error
    return fixed, strings


def file_version(data):
    """The version a file gives itself: its FileVersion string, else its fixed file version, else
    None when it has neither."""
    try:
        info = version_info(data)
    except struct.error as error:
        raise FormatError("the executable's headers are cut short") from error
    if info is None:
        return None
    fixed, strings = info
    return strings.get(FILE_VERSION) or fixed
