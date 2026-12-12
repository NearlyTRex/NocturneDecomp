# Imports
import io
import struct

# Third-party imports
import pytest

# Local imports
from installer_formats import iscab
from installer_formats.errors import FormatError
from installer_images import (IS_BASE, IS_FILE_INVALID, IS_FILE_OBFUSCATED, IsFile,
                              build_installshield)

DIRECTORIES = ("", "SYSTEM", "Support\\Html")
GAME = [IsFile("STARTUP.POD", b"pod data " * 5000, chunk = 0x4000),
        IsFile("RENDER.INI", b"[render]", directory = 1),
        IsFile("index.html", b"<html>", directory = 2, compressed = False)]


def cabinet(major, files, groups = None, **options):
    groups = groups if groups is not None else [("Program Files", 0, len(files) - 1)]
    header, volumes = build_installshield(major, files, groups, DIRECTORIES, **options)
    return iscab.Cabinet(header, lambda number: io.BytesIO(volumes[number]) if number in volumes else None)


def contents(cab, cab_file):
    out = io.BytesIO()
    cab.extract(cab_file, out)
    return out.getvalue()


@pytest.mark.parametrize("major", [5, 6])
def test_files_install_under_their_directories(major):
    cab = cabinet(major, GAME)
    assert cab.major == major
    assert [(f.group, f.path, f.size) for f in cab.files] == [
        ("Program Files", "STARTUP.POD", len(GAME[0].data)),
        ("Program Files", "SYSTEM/RENDER.INI", 8),
        ("Program Files", "Support/Html/index.html", 6)]
    for cab_file, game_file in zip(cab.files, GAME):
        assert contents(cab, cab_file) == game_file.data


@pytest.mark.parametrize("major", [5, 6])
@pytest.mark.parametrize("compressed", [True, False])
def test_a_file_split_over_volumes_reads_whole(major, compressed):
    data = bytes(range(256)) * 400
    files = [IsFile("first.pod", b"before", compressed = compressed),
             IsFile("split.pod", data, compressed = compressed, split_at = 3000),
             IsFile("after.pod", b"after", volume = 2, compressed = compressed)]
    cab = cabinet(major, files)
    cab.check_volumes(cab.files)
    assert [contents(cab, f) for f in cab.files] == [b"before", data, b"after"]


def test_a_volume_the_set_lacks_is_named():
    files = [IsFile("a.pod", b"a"), IsFile("b.pod", b"b", volume = 2)]
    header, volumes = build_installshield(5, files, [("Program Files", 0, 1)])
    cab = iscab.Cabinet(header, lambda number: io.BytesIO(volumes[1]) if number == 1 else None)
    with pytest.raises(FormatError, match = "data2.cab is missing"):
        cab.check_volumes(cab.files)


@pytest.mark.parametrize("volume", [b"MSCF" + bytes(80), b"ISc("])
def test_a_volume_that_isnt_installshield_is_refused(volume):
    header, _ = build_installshield(5, GAME, [("Program Files", 0, 2)], DIRECTORIES)
    cab = iscab.Cabinet(header, lambda number: io.BytesIO(volume))
    with pytest.raises(FormatError, match = "data1.cab is not an InstallShield cabinet"):
        contents(cab, cab.files[0])


def test_a_header_inside_the_first_volume_reads_as_a_header():
    header, volumes = build_installshield(6, GAME, [("Program Files", 0, 2)], DIRECTORIES,
                                          header_in_volume = True)
    assert header == volumes[1]
    cab = iscab.Cabinet(header, lambda number: io.BytesIO(volumes[number]))
    assert contents(cab, cab.files[1]) == b"[render]"


@pytest.mark.parametrize("version, major", [(0x01005201, 5), (0x0100600C, 6), (0x02000258, 6),
                                            (0x04000320, 8), (0x01003000, 3), (0x05000000, 0)])
def test_the_version_is_read_as_unshield_reads_it(version, major):
    assert iscab.major_version(version) == major


def test_an_early_version_5_cabinet_reads_without_md5s():
    header, volumes = build_installshield(5, GAME, [("Program Files", 0, 2)], DIRECTORIES, early = True)
    cab = iscab.Cabinet(header, lambda number: io.BytesIO(volumes[number]))
    assert (cab.major, cab.early) == (5, True)
    assert [f.path for f in cab.files] == ["STARTUP.POD", "SYSTEM/RENDER.INI", "Support/Html/index.html"]
    assert [contents(cab, f) for f in cab.files] == [f.data for f in GAME]


def test_a_later_release_reads_as_version_6():
    cab = cabinet(6, GAME, version = 0x04000320)
    assert cab.major == 8
    assert contents(cab, cab.files[0]) == GAME[0].data


@pytest.mark.parametrize("version, message", [(0x01003000, "version 3 cabinets"),
                                              (0x05000000, "version unknown cabinets")])
def test_an_older_or_unknown_version_is_refused(version, message):
    with pytest.raises(FormatError, match = message):
        cabinet(5, GAME, version = version)


def test_only_an_installshield_header_is_read():
    with pytest.raises(FormatError, match = "not an InstallShield cabinet"):
        iscab.Cabinet(b"MSCF" + bytes(40), lambda number: None)


def test_a_volume_without_its_header_is_sent_to_the_hdr():
    _, volumes = build_installshield(5, GAME, [("Program Files", 0, 2)], DIRECTORIES)
    with pytest.raises(FormatError, match = "header is in the .hdr"):
        iscab.Cabinet(volumes[1], lambda number: None)


def test_files_the_cabinet_marks_unusable_are_left_out():
    files = [IsFile("kept.pod", b"k"), IsFile("invalid.pod", b"i", flags = IS_FILE_INVALID),
             IsFile("unnamed.pod", b"u", name_offset_zero = True),
             IsFile("empty.pod", b"e", data_offset_zero = True)]
    assert [f.path for f in cabinet(5, files).files] == ["kept.pod"]


def test_a_file_in_a_directory_the_cabinet_lacks_is_refused():
    with pytest.raises(FormatError, match = "names a directory"):
        cabinet(5, [IsFile("lost.pod", b"x", directory = 9)])


def test_file_groups_are_read_down_their_chain_and_a_loop_ends_it():
    header, volumes = build_installshield(5, GAME, [("Program Files", 0, 1), ("Support", 2, 2)],
                                          DIRECTORIES)
    header = bytearray(header)
    first_node, = struct.unpack_from("<I", header, IS_BASE + 0x3e)
    struct.pack_into("<I", header, IS_BASE + first_node + 8, first_node)
    cab = iscab.Cabinet(bytes(header), lambda number: io.BytesIO(volumes[number]))
    assert [g[0] for g in cab.groups] == ["Program Files", "Support"]


def test_a_linked_file_reads_the_data_it_links_to():
    files = [IsFile("original.pod", b"shared bytes"), IsFile("copy.pod", b"shared bytes", link_previous = 0)]
    cab = cabinet(6, files)
    assert contents(cab, cab.files[1]) == b"shared bytes"


@pytest.mark.parametrize("target", [1, 7])
def test_a_link_to_data_the_cabinet_lacks_is_refused(target):
    files = [IsFile("a.pod", b"a"), IsFile("b.pod", b"b", link_previous = target)]
    cab = cabinet(6, files)
    with pytest.raises(FormatError, match = "links to data"):
        contents(cab, cab.files[1])


def test_an_obfuscated_file_is_refused():
    cab = cabinet(5, [IsFile("hidden.pod", b"x", flags = IS_FILE_OBFUSCATED)])
    with pytest.raises(FormatError, match = "obfuscated"):
        contents(cab, cab.files[0])


def test_a_file_that_fails_its_md5_is_refused_and_one_without_an_md5_is_not():
    cab = cabinet(5, [IsFile("bad.pod", b"x", md5 = b"\x01" * 16), IsFile("none.pod", b"y", md5 = bytes(16))])
    with pytest.raises(FormatError, match = "fails the cabinet's MD5"):
        contents(cab, cab.files[0])
    assert contents(cab, cab.files[1]) == b"y"


@pytest.mark.parametrize("stored, message", [
    (struct.pack("<H", 4) + b"\xff\xff\xff\xff", "doesn't decompress"),
    (struct.pack("<H", 0), "decompresses to the wrong size"),
])
def test_compressed_data_that_doesnt_inflate_is_refused(stored, message):
    cab = cabinet(5, [IsFile("broken.pod", b"data", stored_override = stored)])
    with pytest.raises(FormatError, match = message):
        contents(cab, cab.files[0])


def test_a_chunk_that_inflates_past_the_file_is_refused():
    cab = cabinet(5, [IsFile("long.pod", b"x" * 100, stored_override = iscab_chunk(b"y" * 200))])
    with pytest.raises(FormatError, match = "wrong size"):
        contents(cab, cab.files[0])


def iscab_chunk(data):
    from installer_images import is_stored
    return is_stored(IsFile("chunk", data))


def test_a_volume_that_ends_inside_its_file_is_refused():
    header, volumes = build_installshield(5, GAME, [("Program Files", 0, 2)], DIRECTORIES)
    cut = volumes[1][:-10]
    cab = iscab.Cabinet(header, lambda number: io.BytesIO(cut))
    with pytest.raises(FormatError, match = "ends inside file"):
        contents(cab, cab.files[2])


def test_a_split_file_a_volume_doesnt_carry_is_refused():
    files = [IsFile("split.pod", b"x" * 5000, compressed = False, split_at = 100)]
    header, volumes = build_installshield(5, files, [("Program Files", 0, 0)])
    second = bytearray(volumes[2])
    struct.pack_into("<I", second, 20 + 8, 3)  # first file index
    struct.pack_into("<I", second, 20 + 12, 3)  # last file index
    cab = iscab.Cabinet(header, lambda number: io.BytesIO(volumes[1] if number == 1 else bytes(second)))
    with pytest.raises(FormatError, match = "doesn't hold the part"):
        contents(cab, cab.files[0])


def test_an_unterminated_name_is_refused():
    with pytest.raises(FormatError, match = "runs past the header"):
        iscab._string(b"name", 0)
