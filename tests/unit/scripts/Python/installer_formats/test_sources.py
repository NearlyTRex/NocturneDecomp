# Third-party imports
import pytest

# Local imports
from installer_formats.errors import FormatError
from installer_formats.iso9660 import IsoImage
from installer_formats.sources import DiscSet, Folder, open_source
from installer_images import build_iso


def disc_folder(tmp_path, files):
    for path, data in files.items():
        target = tmp_path / path
        target.parent.mkdir(parents = True, exist_ok = True)
        target.write_bytes(data)
    return tmp_path


def test_a_folder_lists_its_files_by_slashed_path(tmp_path):
    folder = Folder(str(disc_folder(tmp_path, {"DATA1.HDR": b"h", "Install/data2.cab": b"cab"})))
    assert sorted(folder.entries) == ["DATA1.HDR", "Install/data2.cab"]
    with folder.open("Install/data2.cab") as handle:
        assert handle.read() == b"cab"
    assert folder.size("DATA1.HDR") == 1


def test_an_image_is_read_through_its_file(tmp_path):
    path = tmp_path / "disc.iso"
    path.write_bytes(build_iso({"Setup.ini": b"[setup]"}).image)
    image = open_source(str(path))
    assert isinstance(image, IsoImage)
    with image.open("Setup.ini") as handle:
        assert handle.read() == b"[setup]"


def test_a_file_that_isnt_an_image_is_refused_and_closed(tmp_path):
    path = tmp_path / "notes.txt"
    path.write_bytes(b"not an image" * 4000)
    with pytest.raises(FormatError, match = "not an ISO 9660 image"):
        open_source(str(path))


def test_a_folder_source_is_read_as_a_folder(tmp_path):
    source = open_source(disc_folder(tmp_path, {"Setup.ini": b"[setup]"}))
    assert source.entries == {"Setup.ini": str(tmp_path / "Setup.ini")}


def test_a_disc_set_finds_files_ignoring_case_in_the_order_given(tmp_path):
    first = Folder(str(disc_folder(tmp_path / "one", {"Install/DATA1.HDR": b"h", "setup.ini": b"one"})))
    second = Folder(str(disc_folder(tmp_path / "two", {"data2.cab": b"two", "SETUP.INI": b"two"})))
    discs = DiscSet([first, second])
    assert discs.find("install/data1.hdr") == (first, "Install/DATA1.HDR")
    assert discs.find("Setup.INI") == (first, "setup.ini")
    assert discs.find("gone.txt") is None
    assert discs.open("gone.txt") is None
    # Beside the installer first, then at the top of any disc
    with discs.open_beside("Install", "data2.CAB") as handle:
        assert handle.read() == b"two"
    with discs.open_beside("Install", "data1.hdr") as handle:
        assert handle.read() == b"h"
    assert sorted(path for _, path in discs.paths()) == ["Install/DATA1.HDR", "SETUP.INI", "data2.cab",
                                                         "setup.ini"]
