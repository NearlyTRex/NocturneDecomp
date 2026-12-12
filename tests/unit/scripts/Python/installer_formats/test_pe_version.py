# Imports
import struct

# Third-party imports
import pytest

# Local imports
from installer_formats import pe_version
from installer_formats.errors import FormatError
from pe_helpers import (PE_OFFSET, SECTION_RVA, DataEntry, build_pe, version_block, version_resource,
                        version_text)

RT_VERSION = 16
STRINGS = {"CompanyName": "Terminal Reality Inc.", "FileVersion": "1.00.47 ", "ProductVersion": "1.00.47"}


def versioned(resource, pe32_plus = False, rva_count = 16):
    return build_pe(resources = {RT_VERSION: {1: {0x409: resource}}}, pe32_plus = pe32_plus, rva_count = rva_count)


@pytest.mark.parametrize("pe32_plus", [False, True])
def test_the_file_version_string_is_the_version(pe32_plus):
    image = versioned(version_resource((2, 0, 1, 0), STRINGS), pe32_plus)
    assert pe_version.file_version(image) == "1.00.47"
    fixed, strings = pe_version.version_info(image)
    assert fixed == "2.0.1.0"
    assert strings["CompanyName"] == "Terminal Reality Inc."


def test_without_a_file_version_string_the_fixed_version_is_the_version():
    image = versioned(version_resource((1, 0, 0, 1), {"ProductName": "podview"}))
    assert pe_version.file_version(image) == "1.0.0.1"


def test_a_resource_with_neither_gives_no_version():
    image = versioned(version_resource(strings = {"ProductName": "x"}))
    assert pe_version.version_info(image) == (None, {"ProductName": "x"})
    assert pe_version.file_version(image) is None


def test_a_fixed_version_without_its_signature_is_not_one():
    value = struct.pack("<13I", 0x12345678, 0, 1, 2, *[0] * 9)
    assert pe_version.version_info(versioned(version_block("VS_VERSION_INFO", value))) == (None, {})


@pytest.mark.parametrize("image", [b"plain text", b"MZ" + b"\0" * 100, build_pe(),
                                   build_pe(resources = {3: {1: {0x409: b"icon"}}}),
                                   versioned(version_resource((1, 0, 0, 0)), rva_count = 2)])
def test_a_file_without_a_version_resource_has_no_version(image):
    assert pe_version.version_resource(image) is None
    assert pe_version.file_version(image) is None


def test_a_version_leaf_straight_under_its_type_is_read():
    image = build_pe(resources = {RT_VERSION: version_resource(strings = {"FileVersion": "0.95RC"})})
    assert pe_version.file_version(image) == "0.95RC"


def test_entries_before_the_version_are_passed_over():
    image = build_pe(resources = {3: {1: {0x409: b"icon"}}, RT_VERSION: {1: {0x409: version_resource(
        strings = {"FileVersion": "1.00.52"})}}})
    assert pe_version.file_version(image) == "1.00.52"


def test_an_unknown_optional_header_is_refused():
    image = bytearray(build_pe())
    struct.pack_into("<H", image, PE_OFFSET + 24, 0x107)
    with pytest.raises(FormatError, match = "kind 0x107"):
        pe_version.file_version(bytes(image))


def test_a_resource_outside_every_section_is_refused():
    with pytest.raises(FormatError, match = "RVA 0x90000 is in no section"):
        pe_version.file_version(versioned(DataEntry(0x90000, 4)))


def test_a_resource_past_the_end_of_the_file_is_refused():
    with pytest.raises(FormatError, match = "runs past the end of the file"):
        pe_version.file_version(versioned(DataEntry(SECTION_RVA, 1 << 20)))


def test_a_block_longer_than_its_resource_is_refused():
    block = bytearray(version_resource(strings = STRINGS))
    struct.pack_into("<H", block, 0, len(block) + 64)
    with pytest.raises(FormatError, match = "runs past its resource"):
        pe_version.file_version(versioned(bytes(block)))


def test_a_resource_too_short_for_a_block_is_refused():
    with pytest.raises(FormatError, match = "cut short"):
        pe_version.file_version(versioned(b"\x06\x00"))


def test_headers_cut_short_are_refused():
    with pytest.raises(FormatError, match = "headers are cut short"):
        pe_version.file_version(build_pe()[:PE_OFFSET + 30])


def test_a_key_running_to_the_end_of_its_block_leaves_no_value():
    key = "VS_VERSION_INFO".encode("utf-16-le")
    block = struct.pack("<HHH", 6 + len(key), 0, 0) + key
    assert pe_version.version_info(versioned(block)) == (None, {})


def test_text_values_stop_at_their_terminator():
    entry = version_block("FileVersion", version_text("1.00.49") + version_text("junk"), text = True)
    table = version_block("040904b0", children = [entry])
    resource = version_block("VS_VERSION_INFO", children = [version_block("StringFileInfo", children = [table])])
    assert pe_version.file_version(versioned(resource)) == "1.00.49"
