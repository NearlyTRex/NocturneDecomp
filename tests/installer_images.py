# Imports
import hashlib
import struct
import zlib
from dataclasses import dataclass, field

# Builds small installer containers in memory, laid out as the tools that made the games' discs
# lay them out: ISO 9660 images, InstallShield 5 and 6 cabinet sets, Microsoft cabinets, OLE
# compound files and Windows Installer databases. The readers in installer_formats are tested
# against these.

ISO_SECTOR = 2048
RAW_SECTOR = 2352
RAW_SYNC = b"\x00" + b"\xff" * 10 + b"\x00"
ISO_FLAG_DIRECTORY = 0x02


def _both_endian(value):
    return struct.pack("<I", value) + struct.pack(">I", value)


def iso_record(name, lba, size, flags = 0):
    """One directory record; name is the raw identifier."""
    length = 33 + len(name) + (len(name) + 1) % 2
    record = bytes([length, 0]) + _both_endian(lba) + _both_endian(size) + bytes(7) \
        + bytes([flags, 0, 0]) + struct.pack("<H", 1) + struct.pack(">H", 1) + bytes([len(name)]) + name
    return record + bytes(length - len(record))


def _descriptor(kind, root = b"", escapes = b""):
    data = bytearray(ISO_SECTOR)
    data[0] = kind
    data[1:6] = b"CD001"
    data[6] = 1
    data[88:88 + len(escapes)] = escapes
    data[156:156 + len(root)] = root
    return bytes(data)


@dataclass
class IsoLayout:
    """Where build_iso put things: each path's directory record offset, by tree."""
    image: bytes
    records: dict = field(default_factory = dict)


def build_iso(files, joliet = True, primary = True, raw_mode = None, flags = None,
              extra_descriptors = (), terminator = True, directory_padding = 0):
    """An image holding files ({path: bytes}). flags ORs extra record flags into a path's
    records; directory_padding adds that many records of padding per directory so it spills
    into a second sector."""
    flags = flags or {}
    sectors = {}
    # Past room for as many descriptors as the reader looks at
    next_lba = [64]

    def allocate(data):
        lba = next_lba[0]
        count = max(1, -(-len(data) // ISO_SECTOR))
        sectors[lba] = data + bytes(count * ISO_SECTOR - len(data))
        next_lba[0] += count
        return lba

    file_extents = {path: (allocate(data), len(data)) for path, data in files.items()}
    tree = {}
    for path in files:
        parts = path.split("/")
        for depth in range(1, len(parts)):
            tree.setdefault("/".join(parts[:depth - 1]), set()).add(("/".join(parts[:depth]), True))
        tree.setdefault("/".join(parts[:-1]), set()).add((path, False))
    tree.setdefault("", set())

    def encode(name, wide):
        return name.encode("utf-16-be") if wide else name.upper().encode("latin-1")

    def build_tree(wide):
        extents = {}
        offsets = {}

        def place(directory):
            children = sorted(tree.get(directory, ()))
            for child, is_directory in children:
                if is_directory:
                    place(child)
            records = []
            for child, is_directory in children:
                name = child.rsplit("/", 1)[-1]
                if is_directory:
                    lba, size = extents[child]
                    records.append((child, iso_record(encode(name, wide), lba, size,
                                                      ISO_FLAG_DIRECTORY | flags.get(child, 0))))
                else:
                    lba, size = file_extents[child]
                    version = name if wide or "." in name else name + "."
                    identifier = encode(version + ";1", wide)
                    records.append((child, iso_record(identifier, lba, size, flags.get(child, 0))))
            body = [(None, iso_record(b"\x00", 0, 0, ISO_FLAG_DIRECTORY)),
                    (None, iso_record(b"\x01", 0, 0, ISO_FLAG_DIRECTORY)), *records]
            data = bytearray()
            for _ in range(directory_padding):
                data += iso_record(b"\x00", 0, 0, ISO_FLAG_DIRECTORY)
            placed = {}
            for path, record in body:
                if len(data) // ISO_SECTOR != (len(data) + len(record) - 1) // ISO_SECTOR:
                    data += bytes(ISO_SECTOR - len(data) % ISO_SECTOR)
                if path is not None:
                    placed[path] = len(data)
                data += record
            size = max(1, -(-len(data) // ISO_SECTOR)) * ISO_SECTOR
            lba = allocate(bytes(data))
            extents[directory] = (lba, size)
            for path, offset in placed.items():
                offsets[path] = lba * ISO_SECTOR + offset
            return lba

        place("")
        return extents[""], offsets

    descriptors = []
    layout_offsets = {}
    if primary:
        (lba, size), offsets = build_tree(False)
        descriptors.append(_descriptor(1, iso_record(b"\x00", lba, size, ISO_FLAG_DIRECTORY)))
        layout_offsets["primary"] = offsets
    if joliet:
        (lba, size), offsets = build_tree(True)
        descriptors.append(_descriptor(2, iso_record(b"\x00", lba, size, ISO_FLAG_DIRECTORY), b"%/E"))
        layout_offsets["joliet"] = offsets
    descriptors += list(extra_descriptors)
    if terminator:
        descriptors.append(_descriptor(255))
    for index, descriptor in enumerate(descriptors):
        sectors[16 + index] = descriptor
    count = max(sectors) + len(sectors[max(sectors)]) // ISO_SECTOR
    image = bytearray(count * ISO_SECTOR)
    for lba, data in sectors.items():
        image[lba * ISO_SECTOR:lba * ISO_SECTOR + len(data)] = data
    if raw_mode is None:
        return IsoLayout(bytes(image), layout_offsets)
    raw = bytearray()
    for lba in range(count):
        header = RAW_SYNC + bytes(3) + bytes([raw_mode]) + (bytes(8) if raw_mode == 2 else b"")
        sector = header + image[lba * ISO_SECTOR:(lba + 1) * ISO_SECTOR]
        raw += sector + bytes(RAW_SECTOR - len(sector))
    return IsoLayout(bytes(raw), {})


# InstallShield

IS_VERSION = {5: 0x01005201, 6: 0x0100600C}
# The version field of the first InstallShield 5 releases, which write no MD5s
IS_EARLY_5_VERSION = 0x01000004
IS_FILE_SPLIT = 0x1
IS_FILE_OBFUSCATED = 0x2
IS_FILE_COMPRESSED = 0x4
IS_FILE_INVALID = 0x8
IS_LINK_PREVIOUS = 0x1
IS_BASE = 0x200
IS_TABLE = 0x400
IS_NO_LAST_FILE = 0x7FFFFFFF


@dataclass
class IsFile:
    name: str
    data: bytes = b""
    directory: int = 0
    compressed: bool = True
    chunk: int = 0x8000
    # The volume the file's data starts in, and where to cut it into the next one
    volume: int = 1
    split_at: int | None = None
    flags: int = 0
    link_previous: int | None = None
    md5: bytes | None = None
    name_offset_zero: bool = False
    data_offset_zero: bool = False
    stored_override: bytes | None = None


def is_stored(file):
    if file.stored_override is not None:
        return file.stored_override
    if not file.compressed:
        return file.data
    stored = bytearray()
    for start in range(0, len(file.data), file.chunk):
        compressor = zlib.compressobj(9, zlib.DEFLATED, -zlib.MAX_WBITS)
        chunk = compressor.compress(file.data[start:start + file.chunk]) + compressor.flush()
        stored += struct.pack("<H", len(chunk)) + chunk
    return bytes(stored)


def build_installshield(major, files, groups, directories = ("",), version = None,
                        header_in_volume = False, early = False):
    """A cabinet set: (header bytes, {volume number: bytes}). groups are (name, first, last);
    header_in_volume puts the header at the head of data1.cab instead of a .hdr; early lays a
    version 5 set out as the first InstallShield 5 releases did, without MD5s."""
    version = (IS_EARLY_5_VERSION if early else IS_VERSION[major]) if version is None else version
    stored = [is_stored(file) for file in files]
    volume_count = max(max(file.volume + (file.split_at is not None) for file in files), 1) if files else 1
    volume_header = struct.Struct("<10I" if major == 5 else "<4I6Q")
    volumes = {number: bytearray(20 + volume_header.size) for number in range(1, volume_count + 1)}
    fields = {number: {"first": None, "last": None, "first_part": (0, 0, 0), "last_part": (0, 0, 0)}
              for number in volumes}
    data_offsets = []
    for index, (file, data) in enumerate(zip(files, stored)):
        if file.data_offset_zero:
            data_offsets.append(0)
            continue
        # A linked file carries the offset of the data it shares, or any offset at all when it
        # links to nothing the cabinet has.
        if file.link_previous is not None:
            data_offsets.append(data_offsets[file.link_previous] if file.link_previous < index else 1)
            continue
        volume = volumes[file.volume]
        data_offsets.append(len(volume))
        parts = [(file.volume, data)] if file.split_at is None else \
            [(file.volume, data[:file.split_at]), (file.volume + 1, data[file.split_at:])]
        for position, (number, part) in enumerate(parts):
            offset = len(volumes[number])
            volumes[number] += part
            entry = fields[number]
            if entry["first"] is None:
                entry["first"] = index
            entry["last"] = index
            expanded = len(part) if not file.compressed else len(file.data)
            if position == 0 and len(parts) > 1:
                entry["last_part"] = (offset, expanded, len(part))
            if position == 1:
                entry["first_part"] = (offset, expanded, len(part))
    for number, volume in volumes.items():
        entry = fields[number]
        last_offset = entry["last_part"][0] if entry["last_part"] != (0, 0, 0) else IS_NO_LAST_FILE
        head = volume_header.pack(
            20 + volume_header.size, 0, entry["first"] or 0, entry["last"] if entry["last"] is not None else 0,
            entry["first_part"][0], entry["first_part"][1], entry["first_part"][2],
            last_offset, entry["last_part"][1], entry["last_part"][2])
        volume[:20] = struct.pack("<4sIIII", b"ISc(", version, 0, IS_BASE, 0)
        volume[20:20 + volume_header.size] = head

    # The header: descriptor at IS_BASE, the file table at IS_BASE + IS_TABLE, everything else
    # after it, every offset relative to IS_BASE
    table = bytearray(4 * len(directories) + (4 * len(files) if major == 5 else 0))
    strings = {}

    def table_string(text):
        if text not in strings:
            strings[text] = len(table)
            table.extend(text.encode("cp1252") + b"\0")
        return strings[text]

    for index, name in enumerate(directories):
        struct.pack_into("<I", table, 4 * index, table_string(name))
    name_offsets = [0 if file.name_offset_zero else table_string(file.name) for file in files]
    table_offset2 = 0
    if major == 5:
        for index, file in enumerate(files):
            struct.pack_into("<I", table, 4 * (len(directories) + index), len(table))
            flags = file.flags | (IS_FILE_COMPRESSED if file.compressed else 0) \
                | (IS_FILE_SPLIT if file.split_at is not None else 0)
            md5 = file.md5 if file.md5 is not None else hashlib.md5(file.data).digest()
            table.extend(struct.pack("<IIHII20xI", name_offsets[index], file.directory, flags,
                                     len(file.data), len(stored[index]), data_offsets[index]))
            if not early:
                table.extend(md5)
    else:
        table_offset2 = len(table)
        for index, file in enumerate(files):
            flags = file.flags | (IS_FILE_COMPRESSED if file.compressed else 0) \
                | (IS_FILE_SPLIT if file.split_at is not None else 0)
            md5 = file.md5 if file.md5 is not None else hashlib.md5(file.data).digest()
            link = file.link_previous if file.link_previous is not None else 0
            table.extend(struct.pack("<HQQQ16s16xIH12xIIBH", flags, len(file.data), len(stored[index]),
                                     data_offsets[index], md5, name_offsets[index], file.directory,
                                     link, 0, IS_LINK_PREVIOUS if file.link_previous is not None else 0,
                                     file.volume))
    rest = bytearray()
    rest_base = IS_TABLE + len(table)

    def place(blob):
        offset = rest_base + len(rest)
        rest.extend(blob)
        return offset

    range_offset = 4 + (0x48 if major == 5 else 0x12)
    group_offsets = [0] * 71
    for slot, group in enumerate(groups):
        name, first, last = group[:3]
        name_offset = place(name.encode("cp1252") + b"\0")
        descriptor = bytearray(range_offset + 8)
        struct.pack_into("<I", descriptor, 0, name_offset)
        struct.pack_into("<II", descriptor, range_offset, first, last)
        descriptor_offset = place(bytes(descriptor))
        node_offset = rest_base + len(rest)
        next_offset = group[3] if len(group) > 3 else 0
        place(struct.pack("<III", name_offset, descriptor_offset, next_offset))
        group_offsets[slot] = node_offset
    descriptor = bytearray(IS_TABLE)
    struct.pack_into("<I4xIII8xII", descriptor, 0x0c, IS_TABLE, len(table), len(table),
                     len(directories), len(files), table_offset2)
    struct.pack_into("<71I", descriptor, 0x3e, *group_offsets)
    body = bytes(descriptor) + bytes(table) + bytes(rest)
    header = bytearray(IS_BASE)
    header[:20] = struct.pack("<4sIIII", b"ISc(", version, 0, IS_BASE, len(body))
    header += body
    if header_in_volume:
        # The header's descriptor follows data1.cab's data, and the common header points at it
        first = volumes[1]
        base = len(first)
        first += body
        first[:20] = struct.pack("<4sIIII", b"ISc(", version, 0, base, len(body))
        return bytes(first), {number: bytes(volume) for number, volume in volumes.items()}
    return bytes(header), {number: bytes(volume) for number, volume in volumes.items()}


# Microsoft cabinets

CAB_NONE = 0
CAB_MSZIP = 1


@dataclass
class CabFolder:
    files: list
    compression: int = CAB_MSZIP
    block_size: int = 0x8000


def build_cab(folders, reserve = None, flags = 0, folder_index_override = None, names_utf8 = False,
              extra_blocks = 0, compression_override = None):
    """A cabinet of folders, each holding (name, bytes) files streamed through its blocks.
    reserve is (header, folder, data) reserved area sizes."""
    header_reserve = b""
    if reserve is not None:
        flags |= 0x4
        header_reserve = struct.pack("<HBB", *reserve) + bytes(reserve[0])
    folder_reserve = reserve[1] if reserve else 0
    data_reserve = reserve[2] if reserve else 0
    entries = []
    folder_blocks = []
    for index, folder in enumerate(folders):
        stream = b"".join(data for _, data in folder.files)
        offset = 0
        for name, data in folder.files:
            entries.append((name, len(data), index, offset))
            offset += len(data)
        blocks = []
        history = b""
        for start in range(0, len(stream), folder.block_size):
            block = stream[start:start + folder.block_size]
            if folder.compression == CAB_MSZIP:
                compressor = zlib.compressobj(9, zlib.DEFLATED, -zlib.MAX_WBITS, zdict = history) \
                    if history else zlib.compressobj(9, zlib.DEFLATED, -zlib.MAX_WBITS)
                packed = b"CK" + compressor.compress(block) + compressor.flush()
                history = (history + block)[-0x8000:]
            else:
                packed = block
            blocks.append(struct.pack("<IHH", 0, len(packed), len(block)) + bytes(data_reserve) + packed)
        blocks += [struct.pack("<IHH", 0, 0, 0) + bytes(data_reserve)] * extra_blocks
        folder_blocks.append(blocks)
    names = [name.encode("utf-8" if names_utf8 else "cp1252") + b"\0" for name, _, _, _ in entries]
    header_size = 36 + len(header_reserve)
    folders_size = len(folders) * (8 + folder_reserve)
    files_offset = header_size + folders_size
    files_blob = b"".join(
        struct.pack("<IIHHHH", size, offset,
                    folder_index_override if folder_index_override is not None else index,
                    0, 0, 0x80 if names_utf8 else 0) + name
        for (_, size, index, offset), name in zip(entries, names))
    data_start = files_offset + len(files_blob)
    folders_blob = b""
    position = data_start
    for index, folder in enumerate(folders):
        compression = folder.compression if compression_override is None else compression_override
        folders_blob += struct.pack("<IHH", position, len(folder_blocks[index]), compression) \
            + bytes(folder_reserve)
        position += sum(len(block) for block in folder_blocks[index])
    data = b"".join(block for blocks in folder_blocks for block in blocks)
    total = data_start + len(data)
    header = struct.pack("<4s4xI4xI4xBBHHHHH", b"MSCF", total, files_offset, 3, 1, len(folders),
                         len(entries), flags, 0, 0)
    return header + header_reserve + folders_blob + files_blob + data


# OLE compound files

CFB_SIGNATURE = bytes.fromhex("d0cf11e0a1b11ae1")
CFB_FREE = 0xFFFFFFFF
CFB_END = 0xFFFFFFFE
CFB_FAT = 0xFFFFFFFD
CFB_DIFAT = 0xFFFFFFFC


@dataclass
class CfbEntry:
    name: str
    data: bytes = b""
    kind: int = 2


def _pack_words(words):
    return b"".join(struct.pack("<I", word) for word in words)


def build_compound(entries, sector_shift = 9, mini_cutoff = 4096, header_difat_slots = 109,
                   root_child = None, siblings = None, high_size_bits = 0):
    """A compound file whose root holds entries, chained through their right siblings unless
    siblings ({index: (left, right)}) says otherwise; entry n is directory entry n + 1.
    header_difat_slots moves FAT sectors past that many into DIFAT sectors; high_size_bits is
    ORed into the high half of every stream size, which a version 3 file leaves undefined."""
    sector_size = 1 << sector_shift
    mini_size = 64
    words_per_sector = sector_size // 4

    # Small streams go in the mini stream, each a chain of mini sectors
    mini_stream = bytearray()
    mini_fat = []
    placement = []
    big_streams = []
    for entry in entries:
        if not entry.data:
            placement.append(("none", CFB_END))
        elif len(entry.data) < mini_cutoff:
            start = len(mini_stream) // mini_size
            count = -(-len(entry.data) // mini_size)
            mini_fat += [start + index + 1 for index in range(count - 1)] + [CFB_END]
            mini_stream += entry.data + bytes(count * mini_size - len(entry.data))
            placement.append(("none", start))
        else:
            placement.append(("big", len(big_streams)))
            big_streams.append(entry.data)

    # Regular sectors in order: directory, mini FAT, mini stream, big streams, FAT, DIFAT
    directory_sectors = -(-(1 + len(entries)) * 128 // sector_size)
    regions = [bytes(directory_sectors * sector_size), _pack_words(mini_fat), bytes(mini_stream),
               *big_streams]
    counts = [-(-len(region) // sector_size) for region in regions]
    starts = []
    fat = []
    for count in counts:
        starts.append(len(fat) if count else CFB_END)
        fat += [len(fat) + index + 1 for index in range(count - 1)] + ([CFB_END] if count else [])
    data_sectors = len(fat)
    fat_count = 1
    while True:
        overflow = max(0, fat_count - header_difat_slots)
        difat_count = -(-overflow // (words_per_sector - 1))
        if data_sectors + fat_count + difat_count <= fat_count * words_per_sector:
            break
        fat_count += 1
    fat_sectors = list(range(data_sectors, data_sectors + fat_count))
    difat_sectors = list(range(data_sectors + fat_count, data_sectors + fat_count + difat_count))
    fat += [CFB_FAT] * fat_count + [CFB_DIFAT] * difat_count
    fat += [CFB_FREE] * (fat_count * words_per_sector - len(fat))
    directory_start = starts[0]
    mini_fat_start = starts[1]
    mini_stream_start = starts[2]

    def directory_entry(name, kind, left, right, child, start, size):
        encoded = name.encode("utf-16-le") + b"\0\0"
        return struct.pack("<64sHBBIII36xIQ", encoded, len(encoded), kind, 1, left, right, child,
                           start, size | high_size_bits << 32)

    directory = bytearray(directory_entry(
        "Root Entry", 5, CFB_FREE, CFB_FREE,
        root_child if root_child is not None else (1 if entries else CFB_FREE),
        mini_stream_start, len(mini_stream)))
    for index, entry in enumerate(entries):
        where, number = placement[index]
        start = starts[3 + number] if where == "big" else number
        left, right = (siblings or {}).get(
            index, (CFB_FREE, index + 2 if index + 1 < len(entries) else CFB_FREE))
        directory += directory_entry(entry.name, entry.kind, left, right, CFB_FREE, start,
                                     len(entry.data))
    regions[0] = bytes(directory) + bytes(directory_sectors * sector_size - len(directory))

    header = bytearray(sector_size)
    header[:8] = CFB_SIGNATURE
    struct.pack_into("<HHHHH", header, 0x18, 0x3E, 3 if sector_shift == 9 else 4, 0xFFFE,
                     sector_shift, 6)
    struct.pack_into("<IIIIIIIII", header, 0x28, 0 if sector_shift == 9 else directory_sectors,
                     fat_count, directory_start, 0, mini_cutoff, mini_fat_start, counts[1],
                     difat_sectors[0] if difat_sectors else CFB_END, difat_count)
    slots = fat_sectors[:header_difat_slots]
    struct.pack_into("<109I", header, 0x4C, *(slots + [CFB_FREE] * (109 - len(slots))))
    difat = bytearray()
    overflow = fat_sectors[header_difat_slots:]
    for index in range(difat_count):
        words = overflow[index * (words_per_sector - 1):(index + 1) * (words_per_sector - 1)]
        words += [CFB_FREE] * (words_per_sector - 1 - len(words))
        words.append(difat_sectors[index + 1] if index + 1 < difat_count else CFB_END)
        difat += _pack_words(words)
    body = b"".join(region + bytes(count * sector_size - len(region))
                    for region, count in zip(regions, counts))
    return bytes(header) + body + _pack_words(fat) + bytes(difat)


# Windows Installer databases

MSI_STRING = 0x0D48
MSI_NULLABLE_STRING = 0x1D48
MSI_INT2 = 0x0502
MSI_NULLABLE_INT2 = 0x1502
MSI_INT4 = 0x0104
MSI_NULLABLE_INT4 = 0x1104
MSI_BINARY = 0x0900
MSI_TEMPORARY_STRING = 0x4D48
MSI_ALPHABET = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz._"


def encode_stream_name(name, table = False):
    """The name a stream is stored under: two characters of [0-9A-Za-z._] packed per code point."""
    encoded = "䡀" if table else ""
    index = 0
    while index < len(name):
        first = MSI_ALPHABET.find(name[index])
        if first < 0:
            encoded += name[index]
            index += 1
            continue
        second = MSI_ALPHABET.find(name[index + 1]) if index + 1 < len(name) else -1
        if second < 0:
            encoded += chr(0x4800 + first)
            index += 1
        else:
            encoded += chr(0x3800 + first + (second << 6))
            index += 2
    return encoded


def build_msi(tables, codepage = 1252, long_refs = False, streams = None, pool_override = None,
              data_override = None, extra_strings = ()):
    """A database: tables are {name: (schema, rows)}, schema [(column, type)] and rows tuples;
    streams are extra {name: bytes}."""
    strings = [None]
    index_of = {}

    def ref(text):
        if text is None:
            return 0
        if text not in index_of:
            index_of[text] = len(strings)
            strings.append(text)
        return index_of[text]

    for text in extra_strings:
        ref(text)
    width = 3 if long_refs else 2
    encoded = {}
    columns_rows = []
    for table_name, (schema, _) in tables.items():
        for number, (column, column_type) in enumerate(schema, 1):
            columns_rows.append((table_name, number, column, column_type))
    all_tables = {"_Columns": ([("Table", MSI_STRING), ("Number", MSI_INT2), ("Name", MSI_STRING),
                                ("Type", MSI_INT2)], columns_rows), **tables}
    for table_name, (schema, rows) in all_tables.items():
        data = bytearray()
        for column_index, (_, column_type) in enumerate(schema):
            if column_type & 0x4000:
                continue
            for row in rows:
                value = row[column_index]
                if column_type & 0x0800:
                    if column_type & ~0x1000 == 0x0900:
                        data += struct.pack("<H", 0)
                    else:
                        data += ref(value).to_bytes(width, "little")
                elif column_type & 0xFF == 4:
                    data += struct.pack("<I", 0 if value is None else value + 0x80000000)
                else:
                    data += struct.pack("<H", 0 if value is None else value + 0x8000)
        encoded[encode_stream_name(table_name, table = True)] = bytes(data)
    pool = bytearray(struct.pack("<I", codepage | (0x80000000 if long_refs else 0)))
    string_data = bytearray()
    for text in strings[1:]:
        if text == "":
            pool += struct.pack("<HH", 0, 0)
            continue
        raw = text.encode(f"cp{codepage}" if codepage else "cp1252")
        if len(raw) > 0xFFFF:
            pool += struct.pack("<HH", 0, 1) + struct.pack("<HH", len(raw) & 0xFFFF, len(raw) >> 16)
        else:
            pool += struct.pack("<HH", len(raw), 1)
        string_data += raw
    encoded[encode_stream_name("_StringPool", table = True)] = bytes(pool) if pool_override is None \
        else pool_override
    encoded[encode_stream_name("_StringData", table = True)] = bytes(string_data) \
        if data_override is None else data_override
    for name, data in (streams or {}).items():
        encoded[encode_stream_name(name)] = data
    return build_compound([CfbEntry(name, data) for name, data in encoded.items()])


MSI_DIRECTORY = [("Directory", MSI_STRING), ("Directory_Parent", MSI_NULLABLE_STRING),
                 ("DefaultDir", MSI_STRING)]
MSI_COMPONENT = [("Component", MSI_STRING), ("ComponentId", MSI_NULLABLE_STRING),
                 ("Directory_", MSI_STRING), ("Attributes", MSI_INT2),
                 ("Condition", MSI_NULLABLE_STRING), ("KeyPath", MSI_NULLABLE_STRING)]
MSI_FILE = [("File", MSI_STRING), ("Component_", MSI_STRING), ("FileName", MSI_STRING),
            ("FileSize", MSI_INT4), ("Version", MSI_NULLABLE_STRING), ("Language", MSI_NULLABLE_STRING),
            ("Attributes", MSI_NULLABLE_INT2), ("Sequence", MSI_INT2)]
MSI_MEDIA = [("DiskId", MSI_INT2), ("LastSequence", MSI_INT2), ("DiskPrompt", MSI_NULLABLE_STRING),
             ("Cabinet", MSI_NULLABLE_STRING), ("VolumeLabel", MSI_NULLABLE_STRING),
             ("Source", MSI_NULLABLE_STRING)]


def msi_install_tables(files, directories = None, media = None, components = None):
    """The four tables a package installs from. files are (key, component, name, size,
    attributes, sequence)."""
    directories = directories if directories is not None else [
        ("TARGETDIR", None, "SourceDir"),
        ("ProgramFilesFolder", "TARGETDIR", ".:PROGRA~1|program files"),
        ("Dir1", "ProgramFilesFolder", "COMPAN~1|Company"),
        ("INSTALLDIR", "Dir1", "GAME~1|The Game"),
        ("Dir2", "INSTALLDIR", "SYSTEM"),
        ("SystemFolder", "TARGETDIR", ".:System32"),
    ]
    components = components if components is not None else [
        ("Main", "{1}", "INSTALLDIR", 0, None, None),
        ("System", "{2}", "Dir2", 0, None, None),
        ("Shared", "{3}", "SystemFolder", 0, None, None),
    ]
    media = media if media is not None else [(1, 100, "1", "Data.cab", "DISK1", None)]
    return {
        "Directory": (MSI_DIRECTORY, directories),
        "Component": (MSI_COMPONENT, components),
        "File": (MSI_FILE, [(key, component, name, size, None, None, attributes, sequence)
                            for key, component, name, size, attributes, sequence in files]),
        "Media": (MSI_MEDIA, media),
    }
