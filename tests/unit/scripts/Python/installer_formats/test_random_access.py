# Imports
import io

# Third-party imports
import pytest

# Local imports
from installer_formats.random_access import RandomAccessFile

CONTENT = bytes(range(10))


class Pieces(RandomAccessFile):
    """CONTENT, in pieces of four bytes."""

    def read_at(self, position, wanted):
        return CONTENT[position:min(position + wanted, position // 4 * 4 + 4)]


def test_a_read_goes_on_across_the_pieces():
    assert Pieces(len(CONTENT)).read() == CONTENT
    assert io.BufferedReader(Pieces(len(CONTENT))).read(6) == CONTENT[:6]


def test_nothing_is_read_past_the_size():
    handle = Pieces(3)
    assert handle.read() == CONTENT[:3] and handle.read(1) == b""


@pytest.mark.parametrize("offset, whence, position", [
    (5, io.SEEK_SET, 5), (2, io.SEEK_CUR, 3), (-4, io.SEEK_END, 6), (-9, io.SEEK_CUR, 0),
])
def test_seeking(offset, whence, position):
    handle = Pieces(len(CONTENT))
    handle.seek(1)
    assert handle.seekable() and handle.seek(offset, whence) == handle.tell() == position
    assert handle.read(1) == CONTENT[position:position + 1]
