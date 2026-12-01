"""Windows Installer databases: the tables of an .msi, and where its File table installs each
file. The table and string pool layout follows Wine's reading of them."""

import struct
from typing import NamedTuple

from installer_formats.errors import FormatError

# Stream names pack two characters of [0-9A-Za-z._] into one code point from 0x3800, or one
# from 0x4800; a table's stream starts with 0x4840.
PACKED_PAIR = 0x3800
PACKED_SINGLE = 0x4800
TABLE_PREFIX = "䡀"
PACKED_END = 0x4840
PACKED_ALPHABET = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz._"
# The string pool opens with the codepage; its top bit means string references take 3 bytes
LONG_STRING_REFS = 0x80000000
DEFAULT_CODEPAGE = 1252
# Column type bits
TYPE_WIDTH = 0x00FF
TYPE_VALID = 0x0100
TYPE_STRING = 0x0800
TYPE_NULLABLE = 0x1000
TYPE_TEMPORARY = 0x4000
# _Columns describes itself: Table, Number, Name, Type
COLUMNS_SCHEMA = [("Table", TYPE_STRING), ("Number", 2), ("Name", TYPE_STRING), ("Type", 2)]
# A File row's Attributes bit for a file stored outside any cabinet
FILE_NONCOMPRESSED = 0x2000
# The directory the user picks in the installer, by the convention installer tools follow
INSTALL_DIRECTORY = "INSTALLDIR"


def decode_stream_name(name):
    decoded = []
    for character in name:
        code = ord(character)
        if PACKED_PAIR <= code < PACKED_END:
            if code >= PACKED_SINGLE:
                decoded.append(PACKED_ALPHABET[code - PACKED_SINGLE])
            else:
                code -= PACKED_PAIR
                decoded += [PACKED_ALPHABET[code & 0x3F], PACKED_ALPHABET[(code >> 6) & 0x3F]]
        else:
            decoded.append(character)
    return "".join(decoded)


class InstalledFile(NamedTuple):
    """A File row: its key (its name in the cabinet), its path under the install folder (None
    when it installs elsewhere, such as the system folder), and its media's cabinet."""
    key: str
    path: tuple | None
    size: int
    cabinet: str


class Database:
    """The tables of a Windows Installer database, by name, as lists of rows."""

    def __init__(self, compound):
        self.compound = compound
        self.streams = {decode_stream_name(name): name for name in compound.streams}
        self.strings, self.string_size = self._string_pool()
        self.schema = {}
        for row in sorted(self._rows("_Columns", COLUMNS_SCHEMA), key = lambda row: row["Number"]):
            self.schema.setdefault(row["Table"], []).append((row["Name"], row["Type"]))

    def _stream(self, name):
        if name not in self.streams:
            raise FormatError(f"the database has no {name.removeprefix(TABLE_PREFIX)} table")
        with self.compound.open(self.streams[name]) as handle:
            return handle.read()

    def open_stream(self, name):
        """A stream the database carries, such as a cabinet a Media row names as "#name"."""
        if name not in self.streams:
            raise FormatError(f"the database has no stream {name}")
        return self.compound.open(self.streams[name])

    def _string_pool(self):
        pool = self._stream(TABLE_PREFIX + "_StringPool")
        data = self._stream(TABLE_PREFIX + "_StringData")
        if len(pool) < 4:
            raise FormatError("the database's string pool is empty")
        header, = struct.unpack_from("<I", pool)
        codepage = header & ~LONG_STRING_REFS or DEFAULT_CODEPAGE
        try:
            "".encode(f"cp{codepage}")
        except LookupError as error:
            raise FormatError(f"the database's strings are in codepage {codepage}, "
                              "which Python has no codec for") from error
        words = struct.unpack(f"<{len(pool) // 2}H", pool[:len(pool) // 2 * 2])
        strings = [None]
        offset = 0
        index = 1
        while index < len(words) // 2:
            length, references = words[index * 2], words[index * 2 + 1]
            if length == 0 and references == 0:
                strings.append(None)
                index += 1
                continue
            if length == 0:
                # A string past 64 KiB leaves this entry empty and its length in the next
                length = (words[index * 2 + 3] << 16) | words[index * 2 + 2]
                index += 2
            else:
                index += 1
            if offset + length > len(data):
                raise FormatError("the database's string pool runs past its strings")
            strings.append(data[offset:offset + length].decode(f"cp{codepage}", errors = "replace"))
            offset += length
        return strings, 3 if header & LONG_STRING_REFS else 2

    def _width(self, column_type):
        if column_type & TYPE_STRING:
            # A binary column holds a stream's index, two bytes wide
            if column_type & ~TYPE_NULLABLE == TYPE_STRING | TYPE_VALID:
                return 2
            return self.string_size
        return 4 if column_type & TYPE_WIDTH == 4 else 2

    def _rows(self, table, schema):
        data = self._stream(TABLE_PREFIX + table)
        columns = [(name, column_type, self._width(column_type)) for name, column_type in schema
                   if not column_type & TYPE_TEMPORARY]
        row_size = sum(width for _, _, width in columns)
        count = len(data) // row_size if row_size else 0
        rows = [{} for _ in range(count)]
        offset = 0
        for name, column_type, width in columns:
            for row in rows:
                raw = int.from_bytes(data[offset:offset + width], "little")
                offset += width
                row[name] = self._value(raw, column_type, width)
        return rows

    def _value(self, raw, column_type, width):
        if not column_type & TYPE_STRING:
            # Integers are stored offset by half their range, so that 0 is null
            return raw - (1 << (8 * width - 1)) if raw else None
        if column_type & ~TYPE_NULLABLE == TYPE_STRING | TYPE_VALID:
            return None
        if raw >= len(self.strings):
            raise FormatError("a table names a string the pool doesn't have")
        return self.strings[raw]

    def table(self, name):
        if name not in self.schema:
            raise FormatError(f"the database has no {name} table")
        return self._rows(name, self.schema[name])

    def installed_files(self):
        """Every File row, with its path under INSTALLDIR (TARGETDIR when the database has no
        INSTALLDIR) and the cabinet it comes from."""
        directories = {row["Directory"]: row for row in self.table("Directory")}
        root = INSTALL_DIRECTORY if INSTALL_DIRECTORY in directories else None
        components = {row["Component"]: row["Directory_"] for row in self.table("Component")}
        media = sorted(self.table("Media"), key = lambda row: row["LastSequence"])
        files = []
        for row in self.table("File"):
            if row["Component_"] not in components:
                raise FormatError(f"file {row['File']} belongs to no component")
            folder = _directory_path(directories, components[row["Component_"]], root)
            disk = next((entry for entry in media if entry["LastSequence"] >= row["Sequence"]), None)
            cabinet = disk["Cabinet"] if disk else None
            if row["Attributes"] and row["Attributes"] & FILE_NONCOMPRESSED or not cabinet:
                raise FormatError(f"{row['File']} is stored outside a cabinet, which no installer "
                                  "here uses")
            path = None if folder is None else (*folder, _long_name(row["FileName"]))
            files.append(InstalledFile(row["File"], path, row["FileSize"], cabinet))
        return files


def _long_name(name):
    """A "SHORT~1|Long name" pair's long name, or the only one given."""
    return name.split("|")[-1]


def _directory_path(directories, key, root):
    """The directory's path under root, or under TARGETDIR when root is None; None when it
    isn't under root."""
    parts = []
    seen = set()
    while key != root:
        if key in seen or key not in directories:
            raise FormatError(f"directory {key} doesn't lead back to TARGETDIR")
        seen.add(key)
        row = directories[key]
        parent = row["Directory_Parent"]
        if parent is None or parent == key:
            if root is not None:
                return None
            break
        # DefaultDir is "target:source"; "." installs into the parent itself
        name = _long_name(row["DefaultDir"].split(":", 1)[0])
        if name != ".":
            parts.append(name)
        key = parent
    return tuple(reversed(parts))
