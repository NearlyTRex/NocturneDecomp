"""ISO 9660 disc images, Joliet names preferred, as 2048-byte sectors (.iso) or raw 2352-byte
ones (a .bin ripped beside its .cue)."""

import io
import struct

from installer_formats.errors import FormatError

SECTOR_SIZE = 2048
RAW_SECTOR_SIZE = 2352
# A raw sector's header: 12 sync bytes, then 3 of address and the mode
RAW_SYNC = b"\x00" + b"\xff" * 10 + b"\x00"
RAW_MODE_OFFSET = 15
# Where the user data starts in a raw Mode 1 sector, and in a Mode 2 Form 1 one past its subheader
RAW_DATA_OFFSET = {1: 16, 2: 24}
# The volume descriptors start at sector 16, after the system area
FIRST_DESCRIPTOR = 16
DESCRIPTOR_ID = b"CD001"
PRIMARY_DESCRIPTOR = 1
SUPPLEMENTARY_DESCRIPTOR = 2
TERMINATOR_DESCRIPTOR = 255
# A disc with more descriptors than this before its terminator is not a disc
MAX_DESCRIPTORS = 32
# A supplementary descriptor is Joliet when its escape sequences name UCS-2 level 1, 2 or 3
JOLIET_ESCAPES = (b"%/@", b"%/C", b"%/E")
ESCAPES_OFFSET = 88
ROOT_RECORD_OFFSET = 156
# Directory record flags
FLAG_HIDDEN = 0x01
FLAG_DIRECTORY = 0x02
FLAG_MULTI_EXTENT = 0x80
# The names a directory gives itself and its parent
SELF_NAMES = (b"\x00", b"\x01")


class _Sectors:
    """The image's user data, sector by sector, whatever the sector size on disk."""

    def __init__(self, handle, sector_size, data_offset):
        self.handle = handle
        self.sector_size = sector_size
        self.data_offset = data_offset

    def read(self, lba, offset, length):
        """Up to length bytes of user data, offset bytes into the sector at lba; short only at a
        sector boundary or the image's end."""
        length = min(length, SECTOR_SIZE - offset)
        self.handle.seek(lba * self.sector_size + self.data_offset + offset)
        return self.handle.read(length)


class _ExtentFile(io.RawIOBase):
    """One file's bytes: its extent, from its first sector to its size."""

    def __init__(self, sectors, lba, size):
        super().__init__()
        self.sectors = sectors
        self.lba = lba
        self.size = size
        self.position = 0

    def readable(self):
        return True

    def seekable(self):
        return True

    def seek(self, offset, whence = io.SEEK_SET):
        base = {io.SEEK_SET: 0, io.SEEK_CUR: self.position, io.SEEK_END: self.size}[whence]
        self.position = max(0, base + offset)
        return self.position

    def tell(self):
        return self.position

    def readinto(self, buffer):
        wanted = min(len(buffer), self.size - self.position)
        if wanted <= 0:
            return 0
        sector, offset = divmod(self.position, SECTOR_SIZE)
        data = self.sectors.read(self.lba + sector, offset, wanted)
        if not data:
            raise FormatError("the image ends inside a file")
        buffer[:len(data)] = data
        self.position += len(data)
        return len(data)


def _detect_sectors(handle):
    layouts = [(SECTOR_SIZE, 0)]
    handle.seek(FIRST_DESCRIPTOR * RAW_SECTOR_SIZE)
    header = handle.read(RAW_MODE_OFFSET + 1)
    if len(header) > RAW_MODE_OFFSET and header.startswith(RAW_SYNC) \
            and header[RAW_MODE_OFFSET] in RAW_DATA_OFFSET:
        layouts.append((RAW_SECTOR_SIZE, RAW_DATA_OFFSET[header[RAW_MODE_OFFSET]]))
    for sector_size, data_offset in layouts:
        sectors = _Sectors(handle, sector_size, data_offset)
        if sectors.read(FIRST_DESCRIPTOR, 1, len(DESCRIPTOR_ID)) == DESCRIPTOR_ID:
            return sectors
    raise FormatError("not an ISO 9660 image")


def _decode_name(raw, joliet):
    name = raw.decode("utf-16-be") if joliet else raw.decode("latin-1")
    # "NAME.EXT;1", and a file without an extension is recorded as "NAME."
    return name.split(";", 1)[0].removesuffix(".")


class IsoImage:
    """The files on a disc image by '/'-separated path, and a reader for each."""

    def __init__(self, handle):
        self.sectors = _detect_sectors(handle)
        root, joliet = self._root_record()
        self.entries = {}
        self._walk(root, "", joliet, set())

    def _root_record(self):
        primary = None
        for index in range(MAX_DESCRIPTORS):
            descriptor = self._read(FIRST_DESCRIPTOR + index, SECTOR_SIZE)
            if len(descriptor) < SECTOR_SIZE or descriptor[1:6] != DESCRIPTOR_ID:
                break
            kind = descriptor[0]
            if kind == TERMINATOR_DESCRIPTOR:
                break
            if kind == SUPPLEMENTARY_DESCRIPTOR \
                    and descriptor[ESCAPES_OFFSET:ESCAPES_OFFSET + 3] in JOLIET_ESCAPES:
                return descriptor[ROOT_RECORD_OFFSET:ROOT_RECORD_OFFSET + 34], True
            if kind == PRIMARY_DESCRIPTOR and primary is None:
                primary = descriptor[ROOT_RECORD_OFFSET:ROOT_RECORD_OFFSET + 34]
        if primary is None:
            raise FormatError("the image has no primary volume descriptor")
        return primary, False

    def _read(self, lba, length):
        data = bytearray()
        while len(data) < length:
            sector, offset = divmod(len(data), SECTOR_SIZE)
            chunk = self.sectors.read(lba + sector, offset, length - len(data))
            if not chunk:
                break
            data += chunk
        return bytes(data)

    def _walk(self, record, prefix, joliet, visited):
        lba, size = struct.unpack_from("<I4xI", record, 2)
        if lba in visited:
            raise FormatError("a directory on the image contains itself")
        visited.add(lba)
        data = self._read(lba, size)
        position = 0
        while position < len(data):
            length = data[position]
            if length == 0:
                # Records never cross a sector; the rest of this one is padding
                position = (position // SECTOR_SIZE + 1) * SECTOR_SIZE
                continue
            entry = data[position:position + length]
            position += length
            name_length = entry[32]
            raw_name = entry[33:33 + name_length]
            flags = entry[25]
            if raw_name in SELF_NAMES or flags & FLAG_HIDDEN:
                continue
            if flags & FLAG_MULTI_EXTENT:
                raise FormatError("the image has a file split over extents, which no disc here uses")
            path = prefix + _decode_name(raw_name, joliet)
            if flags & FLAG_DIRECTORY:
                self._walk(entry, path + "/", joliet, visited)
            else:
                self.entries[path] = struct.unpack_from("<I4xI", entry, 2)

    def open(self, path):
        lba, size = self.entries[path]
        return io.BufferedReader(_ExtentFile(self.sectors, lba, size))

    def size(self, path):
        return self.entries[path][1]
