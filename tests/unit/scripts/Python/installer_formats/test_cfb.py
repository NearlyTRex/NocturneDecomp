# Imports
import io
import struct

# Third-party imports
import pytest

# Local imports
from installer_formats.cfb import CompoundFile
from installer_formats.errors import FormatError
from installer_images import CFB_FREE, CfbEntry, build_compound

SMALL = b"small stream"
BIG = bytes(range(256)) * 40


def compound(data):
    return CompoundFile(io.BytesIO(data))


def read(cfb, name):
    with cfb.open(name) as handle:
        return handle.read()


@pytest.mark.parametrize("shift", [9, 12])
def test_streams_small_and_large_read_back(shift):
    cfb = compound(build_compound([CfbEntry("small", SMALL), CfbEntry("big", BIG), CfbEntry("empty")],
                                  sector_shift = shift))
    assert set(cfb.streams) == {"small", "big", "empty"}
    assert read(cfb, "small") == SMALL
    assert read(cfb, "big") == BIG
    assert read(cfb, "empty") == b""


def test_a_version_3_size_keeps_only_its_low_half():
    cfb = compound(build_compound([CfbEntry("small", SMALL)], high_size_bits = 0xDEAD))
    assert read(cfb, "small") == SMALL


def test_a_version_4_size_is_whole():
    cfb = compound(build_compound([CfbEntry("big", BIG)], sector_shift = 12, high_size_bits = 0))
    assert cfb.streams["big"][1] == len(BIG)


def test_fat_sectors_past_the_header_are_found_through_the_difat():
    data = bytes(range(256)) * 300
    cfb = compound(build_compound([CfbEntry("big", data)], header_difat_slots = 1))
    assert read(cfb, "big") == data


def test_a_difat_count_past_its_chain_stops_at_the_chain():
    data = bytearray(build_compound([CfbEntry("big", bytes(range(256)) * 300)], header_difat_slots = 1))
    count, = struct.unpack_from("<I", data, 0x48)
    struct.pack_into("<I", data, 0x48, count + 3)
    assert read(compound(bytes(data)), "big") == bytes(range(256)) * 300


def test_storages_are_not_streams():
    cfb = compound(build_compound([CfbEntry("folder", kind = 1), CfbEntry("small", SMALL)]))
    assert set(cfb.streams) == {"small"}


def test_a_root_without_children_has_no_streams():
    assert compound(build_compound([])).streams == {}


def test_only_a_compound_file_is_read():
    with pytest.raises(FormatError, match = "not an OLE compound file"):
        compound(b"MSCF" + bytes(600))


def test_a_directory_without_its_root_is_refused():
    data = bytearray(build_compound([CfbEntry("small", SMALL)]))
    data[512 + 66] = 1
    with pytest.raises(FormatError, match = "no root storage"):
        compound(bytes(data))


@pytest.mark.parametrize("siblings", [{0: (CFB_FREE, 1)}, {0: (CFB_FREE, 99)}])
def test_a_directory_that_loops_or_points_nowhere_is_refused(siblings):
    with pytest.raises(FormatError, match = "directory is broken"):
        compound(build_compound([CfbEntry("small", SMALL)], siblings = siblings))


@pytest.mark.parametrize("next_sector", [0x00FFFFFF, CFB_FREE])
def test_a_chain_that_runs_off_its_table_or_never_ends_is_refused(next_sector):
    entries = [CfbEntry("big", BIG)]
    data = bytearray(build_compound(entries))
    fat_sector, = struct.unpack_from("<I", data, 0x4C)
    # The big stream's first sector is the fourth (directory, mini FAT, mini stream gone, so 1)
    big_start = 1
    struct.pack_into("<I", data, (fat_sector + 1) * 512 + 4 * big_start, next_sector)
    with pytest.raises(FormatError, match = "chain in the compound file is broken"):
        compound(bytes(data)).open("big").read()


def test_a_chain_that_loops_is_refused():
    data = bytearray(build_compound([CfbEntry("big", BIG)]))
    fat_sector, = struct.unpack_from("<I", data, 0x4C)
    struct.pack_into("<I", data, (fat_sector + 1) * 512 + 4 * 1, 1)
    with pytest.raises(FormatError, match = "chain in the compound file is broken"):
        compound(bytes(data)).open("big")


def test_a_file_that_ends_inside_a_sector_is_refused():
    data = build_compound([CfbEntry("big", BIG)])
    with pytest.raises(FormatError, match = "ends inside a sector"):
        compound(data[:-100])


def test_a_stream_can_be_read_from_anywhere_in_it():
    cfb = compound(build_compound([CfbEntry("big", BIG)]))
    raw = cfb.open("big").raw
    assert raw.readable() and raw.seekable()
    assert raw.seek(-4, io.SEEK_END) == len(BIG) - 4
    assert raw.read(10) == BIG[-4:]
    assert raw.read(10) == b""
    assert raw.seek(-50, io.SEEK_SET) == 0
    assert raw.seek(510, io.SEEK_CUR) == 510
    assert raw.tell() == 510
    # A raw read stops at its sector's end.
    assert raw.read(10) == BIG[510:512]
