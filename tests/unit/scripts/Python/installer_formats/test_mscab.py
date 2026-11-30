# Imports
import io
import struct

# Third-party imports
import pytest

# Local imports
from installer_formats.errors import FormatError
from installer_formats.mscab import Cabinet
from installer_images import CAB_MSZIP, CAB_NONE, CabFolder, build_cab

LONG = bytes(range(256)) * 300


class Collected(io.BytesIO):
    """An output that keeps what was written once closed."""

    def __init__(self, written, name):
        super().__init__()
        self.written = written
        self.name = name

    def close(self):
        self.written[self.name] = self.getvalue()
        super().close()


def extract_all(data, skip = ()):
    written = {}
    cabinet = Cabinet(io.BytesIO(data))
    cabinet.extract(lambda cab_file: None if cab_file.name in skip else Collected(written, cab_file.name))
    return cabinet, written


@pytest.mark.parametrize("compression", [CAB_MSZIP, CAB_NONE])
def test_every_file_comes_out_whole_across_blocks(compression):
    files = [("F1_nocturne.ini", b"[Graphics]"), ("F2_ACT1.POD", LONG), ("F3_empty.txt", b""),
             ("F4_readme.txt", b"read me")]
    cabinet, written = extract_all(build_cab([CabFolder(files, compression, block_size = 1000)]))
    assert [(f.name, f.size, f.folder) for f in cabinet.files] == [
        (name, len(data), 0) for name, data in files]
    assert written == dict(files)


def test_files_come_out_of_each_folder_and_a_skipped_one_is_not_written():
    folders = [CabFolder([("a", b"alpha" * 100)]), CabFolder([("b", LONG), ("c", b"gamma")], CAB_NONE)]
    _, written = extract_all(build_cab(folders), skip = {"b"})
    assert written == {"a": b"alpha" * 100, "c": b"gamma"}


def test_a_folder_with_no_files_is_passed_over():
    data = bytearray(build_cab([CabFolder([("a", b"alpha")]), CabFolder([("b", b"beta")])]))
    # b's entry follows a's (16 bytes and "a\0"); its folder index is 8 bytes in. Moved into the
    # first folder, it reads that folder's first bytes, and the second folder has no files.
    files_offset, = struct.unpack_from("<I", data, 16)
    struct.pack_into("<H", data, files_offset + 18 + 8, 0)
    cabinet, written = extract_all(bytes(data))
    assert {f.folder for f in cabinet.files} == {0}
    assert written == {"a": b"alpha", "b": b"alph"}


def test_reserved_areas_are_stepped_over():
    files = [("a", b"alpha" * 50)]
    _, written = extract_all(build_cab([CabFolder(files)], reserve = (6, 2, 3)))
    assert written == dict(files)


def test_a_name_marked_utf8_is_read_as_utf8():
    cabinet, _ = extract_all(build_cab([CabFolder([("Gräfin.txt", b"x")])], names_utf8 = True))
    assert cabinet.files[0].name == "Gräfin.txt"


def test_only_a_microsoft_cabinet_is_read():
    with pytest.raises(FormatError, match = "not a Microsoft cabinet"):
        Cabinet(io.BytesIO(b"ISc(" + bytes(60)))


@pytest.mark.parametrize("flags", [0x1, 0x2])
def test_a_cabinet_of_a_set_is_refused(flags):
    with pytest.raises(FormatError, match = "one of a set"):
        Cabinet(io.BytesIO(build_cab([CabFolder([("a", b"x")])], flags = flags)))


@pytest.mark.parametrize("folder, message", [(0xFFFD, "continues into another"), (5, "folder the cabinet")])
def test_a_file_outside_the_cabinets_folders_is_refused(folder, message):
    with pytest.raises(FormatError, match = message):
        Cabinet(io.BytesIO(build_cab([CabFolder([("a", b"x")])], folder_index_override = folder)))


def test_a_name_the_cabinet_ends_inside_is_refused():
    data = build_cab([CabFolder([("name.txt", b"")], CAB_NONE)])
    files_offset, = struct.unpack_from("<I", data, 16)
    with pytest.raises(FormatError, match = "ends inside a name"):
        Cabinet(io.BytesIO(data[:files_offset + 16 + 3]))


@pytest.mark.parametrize("compression, message", [(2, "Quantum"), (3, "LZX"), (9, "unknown")])
def test_a_compression_not_read_here_is_named(compression, message):
    data = build_cab([CabFolder([("a", b"x")])], compression_override = compression)
    with pytest.raises(FormatError, match = message):
        extract_all(data)


def test_a_folder_the_cabinet_ends_inside_is_refused():
    data = build_cab([CabFolder([("a", LONG)], CAB_NONE, block_size = 1000)])
    # The last block is its 8-byte header and the 800 bytes left over; 3 of its header remain.
    with pytest.raises(FormatError, match = "ends inside a folder"):
        extract_all(data[:-805])


def test_a_folder_that_ends_before_its_files_is_refused():
    data = bytearray(build_cab([CabFolder([("a", b"alpha" * 10)], CAB_NONE)]))
    files_offset, = struct.unpack_from("<I", data, 16)
    struct.pack_into("<I", data, files_offset, 5000)
    with pytest.raises(FormatError, match = "ends before the files"):
        extract_all(bytes(data))


def test_a_block_shorter_than_its_header_says_is_refused():
    data = bytearray(build_cab([CabFolder([("a", b"alpha")], CAB_NONE)]))
    data_start = len(data) - 5 - 8
    struct.pack_into("<H", data, data_start + 6, 6)
    with pytest.raises(FormatError, match = "holds less than its header"):
        extract_all(bytes(data))


def test_an_mszip_block_without_its_signature_is_refused():
    data = bytearray(build_cab([CabFolder([("a", b"alpha" * 20)])]))
    folders_at = 36
    start, = struct.unpack_from("<I", data, folders_at)
    data[start + 8:start + 10] = b"XX"
    with pytest.raises(FormatError, match = "lacks its signature"):
        extract_all(bytes(data))


def test_an_mszip_block_that_doesnt_inflate_is_refused():
    data = bytearray(build_cab([CabFolder([("a", b"alpha" * 20)])]))
    start, = struct.unpack_from("<I", data, 36)
    data[start + 10:start + 14] = b"\xff\xff\xff\xff"
    with pytest.raises(FormatError, match = "doesn't decompress"):
        extract_all(bytes(data))
