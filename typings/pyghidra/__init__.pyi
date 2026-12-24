# The part of pyghidra the scripts use, typed as pyghidra 3.2 types it
from contextlib import AbstractContextManager
from pathlib import Path

from ghidra.framework.model import Project
from ghidra.program.model.listing import Program

def start(verbose: bool = False, *, install_dir: Path | None = None) -> object: ...
def open_project(path: str | Path, name: str, create: bool = False) -> Project: ...
def program_context(project: Project, path: str | Path) -> AbstractContextManager[Program]: ...
