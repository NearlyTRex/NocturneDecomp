"""Microsoft cabinets (MSCF), stored or MSZIP-compressed, as a Windows Installer package
carries its files."""

import struct
import zlib
from typing import NamedTuple

from installer_formats.errors import FormatError

SIGNATURE = b"MSCF"
# signature, total size, offset of the first file entry, version, folder and file counts,
# flags, set id and index in the set
HEADER = struct.Struct("<4s4xI4xI4xBBHHHHH")
# The sizes of the reserved areas, present when FLAG_RESERVE is set
RESERVE_SIZES = struct.Struct("<HBB")
FLAG_PREVIOUS_CABINET = 0x1
FLAG_NEXT_CABINET = 0x2
FLAG_RESERVE = 0x4
# Offset of the folder's first data block, its block count and its compression
FOLDER = struct.Struct("<IHH")
# Size, offset within its folder's data, folder, date, time, attributes
FILE_ENTRY = struct.Struct("<IIHHHH")
# The folder indices of a file continued from or into another cabinet
FIRST_CONTINUED_FOLDER = 0xFFFD
ATTRIBUTE_NAME_IS_UTF8 = 0x80
NAME_ENCODING = "cp1252"
# Checksum, compressed and uncompressed size
DATA_BLOCK = struct.Struct("<IHH")
COMPRESSION_MASK = 0x000F
COMPRESSION_NONE = 0
COMPRESSION_MSZIP = 1
COMPRESSION_NAMES = {2: "Quantum", 3: "LZX"}
# Each MSZIP block starts with "CK", and may refer back into the 32 KiB before it
MSZIP_SIGNATURE = b"CK"
MSZIP_WINDOW = 32 * 1024


class CabFile(NamedTuple):
    name: str
    size: int
    folder: int
    offset: int


def _string(handle):
    data = bytearray()
    while (byte := handle.read(1)) not in (b"", b"\0"):
        data += byte
    if not byte:
        raise FormatError("the cabinet ends inside a name")
    return bytes(data)


def _starts_by(cab_file, end):
    """Whether the file's first byte comes before end; an empty file at end counts."""
    return cab_file.offset < end or cab_file.size == 0 and cab_file.offset == end


class Cabinet:
    """A cabinet's files, and a pass that writes them out folder by folder."""

    def __init__(self, handle):
        self.handle = handle
        head = handle.read(HEADER.size)
        if len(head) < HEADER.size or not head.startswith(SIGNATURE):
            raise FormatError("not a Microsoft cabinet")
        (_, _, files_offset, _, _, folder_count, file_count, flags, _,
         _) = HEADER.unpack(head)
        if flags & (FLAG_PREVIOUS_CABINET | FLAG_NEXT_CABINET):
            raise FormatError("the cabinet is one of a set, which no installer here uses")
        folder_reserve = 0
        self.data_reserve = 0
        if flags & FLAG_RESERVE:
            header_reserve, folder_reserve, self.data_reserve = RESERVE_SIZES.unpack(
                handle.read(RESERVE_SIZES.size))
            handle.seek(header_reserve, 1)
        self.folders = []
        for _ in range(folder_count):
            start, blocks, compression = FOLDER.unpack(handle.read(FOLDER.size))
            handle.seek(folder_reserve, 1)
            self.folders.append((start, blocks, compression & COMPRESSION_MASK))
        handle.seek(files_offset)
        self.files = []
        for _ in range(file_count):
            size, offset, folder, _, _, attributes = FILE_ENTRY.unpack(handle.read(FILE_ENTRY.size))
            raw = _string(handle)
            name = raw.decode("utf-8" if attributes & ATTRIBUTE_NAME_IS_UTF8 else NAME_ENCODING,
                              errors = "replace")
            if folder >= FIRST_CONTINUED_FOLDER:
                raise FormatError(f"{name} continues into another cabinet, which no installer here uses")
            if folder >= folder_count:
                raise FormatError(f"{name} is in a folder the cabinet doesn't have")
            self.files.append(CabFile(name, size, folder, offset))

    def _blocks(self, folder):
        start, count, compression = self.folders[folder]
        if compression not in (COMPRESSION_NONE, COMPRESSION_MSZIP):
            raise FormatError(f"{COMPRESSION_NAMES.get(compression, 'unknown')} compression "
                              "isn't read here")
        self.handle.seek(start)
        history = b""
        for _ in range(count):
            head = self.handle.read(DATA_BLOCK.size)
            if len(head) < DATA_BLOCK.size:
                raise FormatError("the cabinet ends inside a folder")
            _, packed_size, size = DATA_BLOCK.unpack(head)
            self.handle.seek(self.data_reserve, 1)
            packed = self.handle.read(packed_size)
            if compression == COMPRESSION_NONE:
                data = packed
            else:
                if not packed.startswith(MSZIP_SIGNATURE):
                    raise FormatError("an MSZIP block lacks its signature")
                inflater = zlib.decompressobj(-zlib.MAX_WBITS, zdict = history)
                try:
                    data = inflater.decompress(packed[len(MSZIP_SIGNATURE):]) + inflater.flush()
                except zlib.error as error:
                    raise FormatError(f"an MSZIP block doesn't decompress: {error}") from error
                history = (history + data)[-MSZIP_WINDOW:]
            if len(data) != size:
                raise FormatError("a block holds less than its header says")
            yield data

    def extract(self, open_output):
        """Writes every file, calling open_output(cab_file) for a writable handle, or None to
        skip it. The handle is closed once the file is written."""
        for folder in range(len(self.folders)):
            members = sorted((cab_file for cab_file in self.files if cab_file.folder == folder),
                             key = lambda cab_file: cab_file.offset)
            if members:
                self._extract_folder(folder, members, open_output)

    def _extract_folder(self, folder, members, open_output):
        position = 0
        pending = list(members)
        open_files = []
        for block in self._blocks(folder):
            end = position + len(block)
            while pending and _starts_by(pending[0], end):
                cab_file = pending.pop(0)
                open_files.append([cab_file, open_output(cab_file)])
            for entry in list(open_files):
                cab_file, out = entry
                file_end = cab_file.offset + cab_file.size
                if out is not None:
                    out.write(block[max(cab_file.offset - position, 0):min(file_end, end) - position])
                if file_end <= end:
                    if out is not None:
                        out.close()
                    open_files.remove(entry)
            position = end
        if pending or open_files:
            raise FormatError(f"folder {folder} ends before the files it holds")
