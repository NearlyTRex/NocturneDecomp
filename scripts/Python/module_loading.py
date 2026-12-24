"""Loading a Python file as a module by its path, past the package it lies in."""

import importlib.util
import sys


def load_module(name, path, package_dir=None, register=False):
    """The file at `path`, run as the module `name`.

    `package_dir` makes it a package whose submodules are found there. With
    `register` it is in sys.modules before it runs, for a module that others
    import by name.
    """
    spec = importlib.util.spec_from_file_location(
        name, path, submodule_search_locations=[package_dir] if package_dir else None)
    if spec is None or spec.loader is None:
        raise ImportError("%s is not a Python file" % path)
    module = importlib.util.module_from_spec(spec)
    if register:
        sys.modules[name] = module
    spec.loader.exec_module(module)
    return module
