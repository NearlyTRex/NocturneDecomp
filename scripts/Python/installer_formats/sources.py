"""What an installer is read from: folders (a copied or mounted disc) and disc images, looked
up by '/'-separated path ignoring case, as Windows matched them."""

import os
import posixpath

from installer_formats.iso9660 import IsoImage


class Folder:
    def __init__(self, root):
        self.root = root
        self.entries = {}
        for parent, _, files in os.walk(root):
            for name in files:
                full = os.path.join(parent, name)
                self.entries[os.path.relpath(full, root).replace(os.sep, "/")] = full

    def open(self, path):
        return open(self.entries[path], "rb")

    def size(self, path):
        return os.path.getsize(self.entries[path])


class Image(IsoImage):
    def __init__(self, path):
        # The image stays open for as long as its files are read
        self.handle = open(path, "rb")
        try:
            super().__init__(self.handle)
        except Exception:
            self.handle.close()
            raise


def open_source(path):
    return Folder(path) if os.path.isdir(path) else Image(path)


class DiscSet:
    """The discs of one release, searched in the order given."""

    def __init__(self, sources):
        self.sources = sources

    def find(self, path):
        """The (source, path) of a file, matched ignoring case, or None."""
        wanted = path.lower()
        for source in self.sources:
            for candidate in source.entries:
                if candidate.lower() == wanted:
                    return source, candidate
        return None

    def open(self, path):
        found = self.find(path)
        return None if found is None else found[0].open(found[1])

    def open_beside(self, folder, name):
        """A file in folder on any disc, or failing that at the top of any disc, where a later
        disc of a set keeps its cabinets."""
        return self.open(posixpath.join(folder, name)) or self.open(name)

    def paths(self):
        return [(source, path) for source in self.sources for path in source.entries]
