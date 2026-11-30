"""OLE compound files, the container a Windows Installer database is: the streams of the root
storage, by name."""

import io
import struct

from installer_formats.errors import FormatError

SIGNATURE = bytes.fromhex("d0cf11e0a1b11ae1")
# Sector and mini sector shifts, directory and FAT sector counts, the first directory sector,
# the mini stream cutoff, the mini FAT and DIFAT chains
HEADER = struct.Struct("<30xHH6xIII4xIIIII")
HEADER_SIZE = 512
HEADER_DIFAT_OFFSET = 0x4C
HEADER_DIFAT_COUNT = 109
# Sector numbers that end a chain or mark a sector as unused or holding the FAT itself
MAX_SECTOR = 0xFFFFFFFA
END_OF_CHAIN = 0xFFFFFFFE
NO_STREAM = 0xFFFFFFFF
DIRECTORY_ENTRY_SIZE = 128
# Name, name length, type, colour, left and right siblings, child, start sector, size
DIRECTORY_ENTRY = struct.Struct("<64sHBBIII36xIQ")
TYPE_STREAM = 2
TYPE_ROOT = 5


class _ChainFile(io.RawIOBase):
    """A stream's bytes, laid over the sectors of its chain."""

    def __init__(self, read_sector, sector_size, chain, size):
        super().__init__()
        self.read_sector = read_sector
        self.sector_size = sector_size
        self.chain = chain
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
        index, offset = divmod(self.position, self.sector_size)
        data = self.read_sector(self.chain[index])[offset:offset + wanted]
        buffer[:len(data)] = data
        self.position += len(data)
        return len(data)


class CompoundFile:
    """The root storage's streams of an OLE compound file."""

    def __init__(self, handle):
        self.handle = handle
        head = handle.read(HEADER_SIZE)
        if len(head) < HEADER_SIZE or not head.startswith(SIGNATURE):
            raise FormatError("not an OLE compound file")
        (sector_shift, mini_shift, _, _, first_directory, self.mini_cutoff, first_mini_fat,
         _, first_difat, difat_count) = HEADER.unpack_from(head)
        self.sector_size = 1 << sector_shift
        self.mini_size = 1 << mini_shift
        self.fat = self._read_fat(head, first_difat, difat_count)
        directory = self._read_chain(first_directory)
        entries = [DIRECTORY_ENTRY.unpack_from(directory, offset)
                   for offset in range(0, len(directory) - DIRECTORY_ENTRY_SIZE + 1, DIRECTORY_ENTRY_SIZE)]
        if not entries or entries[0][2] != TYPE_ROOT:
            raise FormatError("the compound file has no root storage")
        root = entries[0]
        self.mini_fat = self._words(self._read_chain(first_mini_fat))
        self.mini_stream = _ChainFile(self._sector, self.sector_size, self._chain(root[7]),
                                      self._size(root[8]))
        self.streams = self._root_streams(entries, root[6])

    def _size(self, size):
        # A version 3 file (512-byte sectors) leaves the high half of a stream's size undefined
        return size & 0xFFFFFFFF if self.sector_size == HEADER_SIZE else size

    @staticmethod
    def _words(data):
        return struct.unpack(f"<{len(data) // 4}I", data[:len(data) // 4 * 4])

    def _sector(self, number):
        self.handle.seek((number + 1) * self.sector_size)
        data = self.handle.read(self.sector_size)
        if len(data) < self.sector_size:
            raise FormatError("the compound file ends inside a sector")
        return data

    def _read_fat(self, head, first_difat, difat_count):
        fat_sectors = list(self._words(head[HEADER_DIFAT_OFFSET:HEADER_DIFAT_OFFSET + 4 * HEADER_DIFAT_COUNT]))
        sector = first_difat
        for _ in range(difat_count):
            if sector >= MAX_SECTOR:
                break
            words = self._words(self._sector(sector))
            fat_sectors += words[:-1]
            sector = words[-1]
        fat = []
        for number in fat_sectors:
            if number < MAX_SECTOR:
                fat += self._words(self._sector(number))
        return fat

    def _chain(self, start, table = None):
        table = self.fat if table is None else table
        chain = []
        sector = start
        while sector < MAX_SECTOR:
            if sector >= len(table) or len(chain) > len(table):
                raise FormatError("a chain in the compound file is broken")
            chain.append(sector)
            sector = table[sector]
        if sector != END_OF_CHAIN:
            raise FormatError("a chain in the compound file is broken")
        return chain

    def _read_chain(self, start):
        return b"".join(self._sector(number) for number in self._chain(start))

    def _root_streams(self, entries, child):
        streams = {}
        stack, seen = [child], set()
        while stack:
            index = stack.pop()
            if index == NO_STREAM:
                continue
            if index in seen or index >= len(entries):
                raise FormatError("the compound file's directory is broken")
            seen.add(index)
            name, name_length, kind, _, left, right, _, start, size = entries[index]
            stack += [left, right]
            if kind == TYPE_STREAM:
                streams[name[:max(name_length - 2, 0)].decode("utf-16-le")] = (start, self._size(size))
        return streams

    def open(self, name):
        """A stream of the root storage, as a seekable binary handle."""
        start, size = self.streams[name]
        if size < self.mini_cutoff:
            def read_mini(number):
                self.mini_stream.seek(number * self.mini_size)
                return self.mini_stream.read(self.mini_size)
            return io.BufferedReader(_ChainFile(read_mini, self.mini_size,
                                                self._chain(start, self.mini_fat) if size else [], size))
        return io.BufferedReader(_ChainFile(self._sector, self.sector_size, self._chain(start), size))
