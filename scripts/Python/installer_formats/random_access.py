"""A read-only file laid over pieces of another one."""

import abc
import io


class RandomAccessFile(io.RawIOBase):
    """`size` bytes, each read answered by the piece its position falls in."""

    def __init__(self, size):
        super().__init__()
        self.size = size
        self.position = 0

    @abc.abstractmethod
    def read_at(self, position, wanted) -> bytes:
        """From 1 to `wanted` bytes from `position`, fewer at the end of a piece."""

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
        data = self.read_at(self.position, wanted)
        buffer[:len(data)] = data
        self.position += len(data)
        return len(data)
