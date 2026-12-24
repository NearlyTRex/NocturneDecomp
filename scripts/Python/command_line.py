"""What the scripts here share as commands."""


def summary(doc, end="\n"):
    """A script's one-line description: its docstring `doc` up to `end`.

    Empty under python -OO, which strips docstrings.
    """
    return (doc or "").partition(end)[0]
