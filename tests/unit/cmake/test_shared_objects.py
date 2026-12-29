# Imports
import importlib.util
import os
import runpy
import subprocess
import sys

# Third-party imports
import pytest

# Local imports
from repo_paths import REPO_ROOT

SCRIPT = os.path.join(REPO_ROOT, "cmake", "shared_objects.py")
spec = importlib.util.spec_from_file_location("shared_objects", SCRIPT)
shared_objects = importlib.util.module_from_spec(spec)
spec.loader.exec_module(shared_objects)

HEADER = "int add(int);\n#define DOUBLE(x) (x * 2)\n#define MODE TOGGLE\n#define WRAPPED (MODE)\n"


# Two builds of one module, whose compiler prints the header it is given, less
# its arguments, and then a macro for each -D
class Lane:
    def __init__(self, tmp_path):
        self.root = tmp_path
        self.header = tmp_path / "nocturne.h"
        self.header.write_text(HEADER, encoding = "utf-8")
        self.compiler = tmp_path / "compiler.py"
        self.compiler.write_text(
            "import sys\n"
            "print(open(sys.argv[-1]).read())\n"
            "for arg in sys.argv:\n"
            "    if arg.startswith('-D'): print('#define ' + arg[2:].replace('=', ' '))\n", encoding = "utf-8")
        for name in ("lists", "shared"):
            (tmp_path / name).mkdir()
        self.sources, self.objects = [], []
        self.build("shared/build.txt")
        self.build("build.txt", "define=TOGGLE=1")

    def build(self, name, *lines, compiler = None):
        text = [f"compiler={sys.executable}", f"compiler={compiler or self.compiler}", "flag=-Iinclude", "identity=18",
                *lines]
        (self.root / name).write_text("".join(f"{line}\n" for line in text), encoding = "utf-8")

    def source(self, name, text = "", object_suffix = ".o"):
        path = self.root / "src" / "core" / name
        path.parent.mkdir(parents = True, exist_ok = True)
        path.write_text(f'#include "nocturne.h"\n{text}', encoding = "utf-8")
        self.sources.append(str(path))
        if object_suffix:
            self.objects.append(f"/b/CMakeFiles/nocturne_core.dir/./src/core/{name}{object_suffix}")
        return str(path)

    # The sources left to compile and the objects to link
    def run(self, *modules):
        (self.root / "lists" / "sources_core.txt").write_text("\n".join(self.sources), encoding = "utf-8")
        (self.root / "shared" / "objects_core.txt").write_text("\n".join(self.objects), encoding = "utf-8")
        out = self.root / "own"
        assert shared_objects.main([
            "--shared", str(self.root / "shared"), "--build-info", str(self.root / "build.txt"),
            "--header", str(self.header), "--lists", str(self.root / "lists"), "--out-dir", str(out),
            *(modules or ("core",))]) == 0
        return (out / "sources_core.txt").read_text().splitlines(), (out / "objects.txt").read_text().splitlines()


@pytest.fixture
def lane(tmp_path):
    return Lane(tmp_path)


def test_a_source_no_toggle_reaches_is_linked(lane, capsys):
    lane.source("plain.cpp", "int f() { return DOUBLE(2); }")
    assert lane.run() == ([], lane.objects)
    assert capsys.readouterr().out == "1 objects shared, 0 sources to compile\n"


@pytest.mark.parametrize("text", [
    "#if TOGGLE\n#endif", "int x = MODE;", "int x = WRAPPED;", '#include "shims/other.h"', "#  include <math.h>",
], ids = ["names it", "through a macro", "through two", "another header", "a system header"])
def test_a_source_a_toggle_may_reach_is_compiled(lane, text):
    source = lane.source("toggled.cpp", text)
    lane.source("plain.cpp")
    assert lane.run() == ([source], lane.objects[1:])


def test_a_source_without_an_object_is_compiled(lane, capsys):
    source = lane.source("new.cpp", object_suffix = None)
    assert lane.run() == ([source], [])
    assert "match a source" in capsys.readouterr().err


def test_windows_objects_are_found(lane):
    lane.source("plain.cpp", object_suffix = ".obj")
    lane.objects = [path.replace("/", "\\").replace("CMakeFiles\\nocturne_core.dir\\", "CMakeFiles/nocturne_core.dir/")
                    for path in lane.objects]
    assert lane.run() == ([], lane.objects)


def test_sources_of_the_same_name_keep_their_own_objects(lane):
    lane.source("a/f.cpp")
    source = lane.source("b/f.cpp", object_suffix = None)
    assert lane.run() == ([source], ["/b/CMakeFiles/nocturne_core.dir/./src/core/a/f.cpp.o"])


def test_a_module_the_other_build_lacks_is_compiled(lane):
    source = lane.source("plain.cpp")
    (lane.root / "lists" / "sources_extra.txt").write_text(source, encoding = "utf-8")
    assert lane.run("core", "extra") == ([], lane.objects)
    assert (lane.root / "own" / "sources_extra.txt").read_text() == f"{source}\n"


@pytest.mark.parametrize("change, reason", [
    (lambda lane: lane.build("shared/build.txt", compiler = "/another/compiler.py"), "differ in compiler"),
    (lambda lane: lane.build("shared/build.txt", "flag=-O2"), "differ in flag"),
    (lambda lane: lane.build("shared/build.txt", "identity=arm64"), "differ in identity"),
    (lambda lane: (lane.root / "shared" / "build.txt").unlink(), "does not exist"),
    (lambda lane: lane.header.unlink(), "could not be preprocessed"),
    (lambda lane: lane.compiler.write_text("import sys\nprint(len(sys.argv))\n"), "does not read the same"),
], ids = ["compiler", "flags", "identity", "no build", "no header", "header depends on it"])
def test_nothing_is_shared_when_the_builds_may_disagree(lane, capsys, change, reason):
    source = lane.source("plain.cpp")
    change(lane)
    assert lane.run() == ([source], [])
    assert reason in capsys.readouterr().err


def test_runs_as_a_script(monkeypatch):
    monkeypatch.setattr(sys, "argv", [SCRIPT])
    with pytest.raises(SystemExit) as error:
        runpy.run_path(SCRIPT, run_name = "__main__")
    assert error.value.code == 2


def test_the_header_is_preprocessed_with_its_macros():
    seen = []

    def run(command, **_options):
        seen.append(command)
        return subprocess.CompletedProcess(command, 0, stdout = "a\nb\n", stderr = "")

    build = {"compiler": ["clang++"], "flag": ["-Ix"], "define": ["A=1"]}
    assert shared_objects.preprocess(build, "nocturne.h", run) == ["a", "b"]
    assert seen == [["clang++", "-Ix", "-DA=1", "-w", "-x", "c++", "-E", "-P", "-dD", "nocturne.h"]]
