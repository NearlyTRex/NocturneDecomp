# Imports
import io
import struct

# Third-party imports
import pytest

# Local imports
from installer_formats.errors import FormatError
from installer_formats.iso9660 import IsoImage, SECTOR_SIZE
from installer_images import ISO_FLAG_DIRECTORY, _descriptor, build_iso, iso_record

FILES = {"AVI/NOC1.AVI": b"movie" * 700, "Setup.ini": b"[setup]", "README": b"read me"}


def image_of(layout):
    return IsoImage(io.BytesIO(layout.image))


def read_all(image, path):
    with image.open(path) as handle:
        return handle.read()


def patch_both_endian(image, offset, value):
    image[offset:offset + 4] = struct.pack("<I", value)
    image[offset + 4:offset + 8] = struct.pack(">I", value)


def test_joliet_names_are_read_in_their_own_case():
    image = image_of(build_iso(FILES))
    assert set(image.entries) == set(FILES)
    for path, data in FILES.items():
        assert read_all(image, path) == data
        assert image.size(path) == len(data)


def test_without_joliet_the_primary_names_lose_their_version_and_dot():
    image = image_of(build_iso(FILES, joliet = False))
    assert set(image.entries) == {"AVI/NOC1.AVI", "SETUP.INI", "README"}
    assert read_all(image, "README") == b"read me"


@pytest.mark.parametrize("mode", [1, 2])
def test_a_raw_image_of_either_mode_reads_as_its_user_data(mode):
    image = image_of(build_iso(FILES, raw_mode = mode))
    assert set(image.entries) == set(FILES)
    assert read_all(image, "AVI/NOC1.AVI") == FILES["AVI/NOC1.AVI"]


def test_a_raw_sector_of_no_mode_is_not_an_image():
    raw = bytearray(build_iso(FILES, raw_mode = 1).image)
    raw[16 * 2352 + 15] = 3
    with pytest.raises(FormatError, match = "not an ISO 9660 image"):
        IsoImage(io.BytesIO(bytes(raw)))


def test_zeros_are_not_an_image():
    with pytest.raises(FormatError, match = "not an ISO 9660 image"):
        IsoImage(io.BytesIO(bytes(40 * SECTOR_SIZE)))


def test_an_image_needs_a_primary_descriptor():
    layout = build_iso(FILES, primary = False, joliet = False, extra_descriptors = [_descriptor(2)])
    with pytest.raises(FormatError, match = "no primary volume descriptor"):
        image_of(layout)


def test_descriptors_are_read_up_to_a_limit_without_a_terminator():
    root = iso_record(b"\x00", 0, 0, ISO_FLAG_DIRECTORY)
    layout = build_iso(FILES, joliet = False, terminator = False,
                       extra_descriptors = [_descriptor(1, root)] * 40)
    assert set(image_of(layout).entries) == {"AVI/NOC1.AVI", "SETUP.INI", "README"}


def test_descriptors_end_at_a_sector_that_is_none():
    layout = build_iso(FILES, joliet = False, terminator = False)
    assert "SETUP.INI" in image_of(layout).entries


def test_a_directory_past_one_sector_is_read_whole():
    image = image_of(build_iso(FILES, directory_padding = 70))
    assert set(image.entries) == set(FILES)


def test_a_hidden_file_is_left_out():
    image = image_of(build_iso(FILES, flags = {"README": 0x01}))
    assert "README" not in image.entries


def test_a_file_over_several_extents_is_refused():
    with pytest.raises(FormatError, match = "split over extents"):
        image_of(build_iso(FILES, flags = {"Setup.ini": 0x80}))


def test_a_directory_inside_itself_is_refused():
    layout = build_iso(FILES)
    image = bytearray(layout.image)
    root_lba, = struct.unpack_from("<I", image, 17 * SECTOR_SIZE + 156 + 2)
    patch_both_endian(image, layout.records["joliet"]["AVI"] + 2, root_lba)
    with pytest.raises(FormatError, match = "contains itself"):
        IsoImage(io.BytesIO(bytes(image)))


# The root is the image's last directory, so one past its end runs off the image.
def test_a_directory_past_the_image_reads_what_there_is():
    image = bytearray(build_iso(FILES).image)
    patch_both_endian(image, 17 * SECTOR_SIZE + 156 + 10, 50 * 1024 * 1024)
    assert "Setup.ini" in IsoImage(io.BytesIO(bytes(image))).entries


def test_a_file_past_the_image_is_refused_where_it_ends():
    layout = build_iso(FILES)
    image = bytearray(layout.image)
    patch_both_endian(image, layout.records["joliet"]["Setup.ini"] + 10, 50 * 1024 * 1024)
    opened = IsoImage(io.BytesIO(bytes(image)))
    with pytest.raises(FormatError, match = "ends inside a file"):
        read_all(opened, "Setup.ini")


def test_a_file_can_be_read_from_anywhere_in_it():
    image = image_of(build_iso(FILES))
    raw = image.open("AVI/NOC1.AVI").raw
    assert raw.readable() and raw.seekable()
    assert raw.seek(-5, io.SEEK_END) == len(FILES["AVI/NOC1.AVI"]) - 5
    assert raw.read(10) == b"movie"
    assert raw.read(10) == b""
    assert raw.seek(-100, io.SEEK_SET) == 0
    assert raw.seek(2045, io.SEEK_CUR) == 2045
    assert raw.tell() == 2045
    # A raw read stops at its sector's end.
    assert raw.read(10) == FILES["AVI/NOC1.AVI"][2045:2048]
