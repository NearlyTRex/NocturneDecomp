"""InstallShield 5 and later cabinets: a header (data1.hdr, or the head of data1.cab) indexing
files whose data is spread over data1.cab, data2.cab and on, one per disc. The layout follows
unshield's reading of it."""

import hashlib
import struct
import zlib
from typing import NamedTuple

from installer_formats.errors import FormatError

SIGNATURE = b"ISc("
# signature, version, volume info, cabinet descriptor offset and size
COMMON_HEADER = struct.Struct("<4sIIII")
# The cabinet descriptor, from 0x0c: file table offset, its two sizes, the directory count,
# the file count and the offset of the version 6 descriptors within the table
CAB_DESCRIPTOR = struct.Struct("<I4xIII8xII")
CAB_DESCRIPTOR_TABLE = 0x0c
FILE_GROUP_OFFSETS = 0x3e
MAX_FILE_GROUPS = 71
# A file group's first and last file index, past its name and fields nothing here reads
FILE_GROUP_RANGE_OFFSET = {5: 4 + 0x48, 6: 4 + 0x12}
# A chain node pointing at a file group: name offset, descriptor offset, next node
OFFSET_LIST = struct.Struct("<III")
# The head of each data cabinet after the common header: where its data starts, which files
# it holds, and the parts of the files split across it and its neighbours
VOLUME_HEADER = {5: struct.Struct("<10I"), 6: struct.Struct("<4I6Q")}
# A version 5 file descriptor: name, directory, flags, sizes, data offset, MD5
FILE_DESCRIPTOR_5 = struct.Struct("<IIHII20xI16s")
# The first InstallShield 5 releases name no release in the version field, and their file
# descriptors stop at the data offset, without an MD5 (the 1999 Nocturne test demo's cabinet)
EARLY_5_FAMILY = 1
FILE_DESCRIPTOR_5_EARLY = struct.Struct("<IIHII20xI")
NO_MD5 = bytes(16)
# A version 6 file descriptor: flags, sizes, data offset, MD5, name, directory, the link to the
# file it shares data with, and the volume its data starts in
FILE_DESCRIPTOR_6 = struct.Struct("<HQQQ16s16xIH12xIIBH")
# File flags
FILE_SPLIT = 0x1
FILE_OBFUSCATED = 0x2
FILE_COMPRESSED = 0x4
FILE_INVALID = 0x8
# The file's data is the previous linked file's
LINK_PREVIOUS = 0x1
# A volume's last file offset when its last file doesn't continue past it
NO_LAST_FILE = 0x7FFFFFFF
# A compressed file is a run of raw deflate streams, each behind its length
CHUNK_LENGTH = struct.Struct("<H")
COPY_BLOCK = 1 << 20
NAME_ENCODING = "cp1252"


def major_version(version):
    """The InstallShield release a header's version field names, as unshield reads it."""
    if version >> 24 == 1:
        return (version >> 12) & 0xf
    if version >> 24 in (2, 4):
        return (version & 0xffff) // 100
    return 0


def _string(data, offset):
    end = data.find(b"\0", offset)
    if end < 0:
        raise FormatError("a cabinet name runs past the header")
    return data[offset:end].decode(NAME_ENCODING, errors = "replace")


class _Descriptor(NamedTuple):
    number: int
    name_offset: int
    directory: int
    flags: int
    expanded_size: int
    compressed_size: int
    data_offset: int
    md5: bytes
    link_previous: int
    link_flags: int
    volume: int


class _Volume(NamedTuple):
    handle: object
    data_offset: int
    unknown: int
    first_file_index: int
    last_file_index: int
    first_file_offset: int
    first_file_size_expanded: int
    first_file_size_compressed: int
    last_file_offset: int
    last_file_size_expanded: int
    last_file_size_compressed: int


class CabFile(NamedTuple):
    """A file the cabinet installs: its file group and its path under the install folder."""
    number: int
    group: str
    path: str
    size: int


class _DataReader:
    """A file's stored bytes, following it from one volume into the next."""

    def __init__(self, cabinet, descriptor):
        self.cabinet = cabinet
        self.descriptor = descriptor
        self.volume_number = max(descriptor.volume, 1)
        volume = cabinet.volume(self.volume_number)
        while descriptor.number > volume.last_file_index:
            self.volume_number += 1
            volume = cabinet.volume(self.volume_number)
        self._enter(volume)

    def _enter(self, volume):
        descriptor = self.descriptor
        compressed = descriptor.flags & FILE_COMPRESSED
        if not descriptor.flags & FILE_SPLIT:
            offset = descriptor.data_offset
            self.left = descriptor.compressed_size if compressed else descriptor.expanded_size
        elif descriptor.number == volume.last_file_index and volume.last_file_offset != NO_LAST_FILE:
            offset = volume.last_file_offset
            self.left = volume.last_file_size_compressed if compressed else volume.last_file_size_expanded
        elif descriptor.number == volume.first_file_index:
            offset = volume.first_file_offset
            self.left = volume.first_file_size_compressed if compressed else volume.first_file_size_expanded
        else:
            raise FormatError(f"volume {self.volume_number} doesn't hold the part of file "
                              f"{descriptor.number} it should")
        self.handle = volume.handle
        self.handle.seek(offset)

    def read(self, length):
        data = bytearray()
        while len(data) < length:
            if self.left == 0:
                self.volume_number += 1
                self._enter(self.cabinet.volume(self.volume_number))
                continue
            chunk = self.handle.read(min(length - len(data), self.left))
            if not chunk:
                raise FormatError(f"data{self.volume_number}.cab ends inside file "
                                  f"{self.descriptor.number}")
            data += chunk
            self.left -= len(chunk)
        return bytes(data)


class Cabinet:
    """The files a cabinet set installs, and their contents.

    header is the bytes of data1.hdr (or of a data1.cab that carries its own header);
    open_volume(n) returns a seekable binary handle on datan.cab, or None when it is missing.
    """

    def __init__(self, header, open_volume):
        signature, version, _, base, size = COMMON_HEADER.unpack_from(header)
        if signature != SIGNATURE:
            raise FormatError("not an InstallShield cabinet")
        self.major = major_version(version)
        self.early = self.major == 0 and version >> 24 == EARLY_5_FAMILY
        if self.early:
            self.major = 5
        if self.major < 5:
            raise FormatError(f"InstallShield version {self.major or 'unknown'} cabinets aren't read here")
        if size == 0:
            raise FormatError("this cabinet holds data only; its header is in the .hdr beside it")
        self.header = header
        self.base = base
        self.open_volume = open_volume
        self.volumes = {}
        (self.table, _, _, self.directory_count, self.file_count,
         self.table_offset2) = CAB_DESCRIPTOR.unpack_from(header, base + CAB_DESCRIPTOR_TABLE)
        self.table += base
        self.groups = self._file_groups()
        self.descriptors = [self._descriptor(index) for index in range(self.file_count)]
        self.files = self._files()

    def _file_groups(self):
        groups = []
        range_offset = FILE_GROUP_RANGE_OFFSET[min(self.major, 6)]
        for start in struct.unpack_from(f"<{MAX_FILE_GROUPS}I", self.header, self.base + FILE_GROUP_OFFSETS):
            node, seen = start, set()
            while node and node not in seen:
                seen.add(node)
                _, descriptor, node = OFFSET_LIST.unpack_from(self.header, self.base + node)
                name_offset, = struct.unpack_from("<I", self.header, self.base + descriptor)
                first, last = struct.unpack_from("<II", self.header, self.base + descriptor + range_offset)
                groups.append((_string(self.header, self.base + name_offset), first, last))
        return groups

    def _descriptor(self, index):
        if self.major == 5:
            entry, = struct.unpack_from("<I", self.header, self.table + 4 * (self.directory_count + index))
            if self.early:
                (name, directory, flags, expanded, compressed,
                 data_offset) = FILE_DESCRIPTOR_5_EARLY.unpack_from(self.header, self.table + entry)
                md5 = NO_MD5
            else:
                (name, directory, flags, expanded, compressed, data_offset,
                 md5) = FILE_DESCRIPTOR_5.unpack_from(self.header, self.table + entry)
            return _Descriptor(index, name, directory, flags, expanded, compressed, data_offset, md5,
                               0, 0, 0)
        (flags, expanded, compressed, data_offset, md5, name, directory, link_previous, _,
         link_flags, volume) = FILE_DESCRIPTOR_6.unpack_from(
            self.header, self.table + self.table_offset2 + index * FILE_DESCRIPTOR_6.size)
        return _Descriptor(index, name, directory, flags, expanded, compressed, data_offset, md5,
                           link_previous, link_flags, volume)

    def _files(self):
        directories = [_string(self.header, self.table + offset) for offset in struct.unpack_from(
            f"<{self.directory_count}I", self.header, self.table)]
        files = []
        for group, first, last in self.groups:
            for index in range(first, min(last, self.file_count - 1) + 1):
                descriptor = self.descriptors[index]
                if descriptor.flags & FILE_INVALID or descriptor.name_offset == 0 \
                        or descriptor.data_offset == 0:
                    continue
                if descriptor.directory >= len(directories):
                    raise FormatError(f"file {index} names a directory the cabinet doesn't have")
                name = _string(self.header, self.table + descriptor.name_offset)
                path = "/".join(part for part in (*directories[descriptor.directory].split("\\"), name) if part)
                files.append(CabFile(index, group, path, descriptor.expanded_size))
        return files

    def volume(self, number):
        if number not in self.volumes:
            handle = self.open_volume(number)
            if handle is None:
                raise FormatError(f"data{number}.cab is missing; name the disc that has it")
            structure = VOLUME_HEADER[min(self.major, 6)]
            head = handle.read(COMMON_HEADER.size + structure.size)
            if len(head) < COMMON_HEADER.size + structure.size or not head.startswith(SIGNATURE):
                raise FormatError(f"data{number}.cab is not an InstallShield cabinet")
            self.volumes[number] = _Volume(handle, *structure.unpack_from(head, COMMON_HEADER.size))
        return self.volumes[number]

    def check_volumes(self, cab_files):
        """Raises naming the first missing volume the files' data needs."""
        last = max((cab_file.number for cab_file in cab_files), default = -1)
        number = 1
        while self.volume(number).last_file_index < last:
            number += 1

    def extract(self, cab_file, out):
        """Writes the file's contents to out, checked against the MD5 the cabinet records."""
        descriptor = self.descriptors[cab_file.number]
        seen = set()
        while descriptor.link_flags & LINK_PREVIOUS:
            if descriptor.number in seen or descriptor.link_previous >= self.file_count:
                raise FormatError(f"file {cab_file.number} links to data the cabinet doesn't have")
            seen.add(descriptor.number)
            descriptor = self.descriptors[descriptor.link_previous]
        if descriptor.flags & FILE_OBFUSCATED:
            raise FormatError(f"{cab_file.path} is obfuscated, which no cabinet here uses")
        reader = _DataReader(self, descriptor)
        digest = hashlib.md5()
        left = descriptor.expanded_size
        while left > 0:
            if descriptor.flags & FILE_COMPRESSED:
                length, = CHUNK_LENGTH.unpack(reader.read(CHUNK_LENGTH.size))
                inflater = zlib.decompressobj(-zlib.MAX_WBITS)
                try:
                    data = inflater.decompress(reader.read(length)) + inflater.flush()
                except zlib.error as error:
                    raise FormatError(f"{cab_file.path} doesn't decompress: {error}") from error
                if not data or len(data) > left:
                    raise FormatError(f"{cab_file.path} decompresses to the wrong size")
            else:
                data = reader.read(min(left, COPY_BLOCK))
            out.write(data)
            digest.update(data)
            left -= len(data)
        if any(descriptor.md5) and digest.digest() != descriptor.md5:
            raise FormatError(f"{cab_file.path} fails the cabinet's MD5 check")
