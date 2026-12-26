# Third-party imports
import pytest

# Local imports
import scaffold_class as sc
from scaffold_world import body, fn, render, slot, vtable


def test_members_named_after_a_keyword_are_reported_and_not_declared(world, tmp_path):
    # `virtual void delete();` does not compile
    model = world([{"name": "CA", "kind": "class"}],
                  [fn("a0", "core/a.cpp", "delete", cls = "CA", receiver = True),
                   fn("a1", "core/a.cpp", "new", cls = "CA", receiver = True, callers = ["b0"]),
                   fn("a2", "core/a.cpp", "go", cls = "CA", receiver = True, callers = ["b0"]),
                   fn("b0", "core/b.cpp", "run")],
                  [vtable("00010000", "CA", slot(0, "a0"))])
    scaffold, files = render(model, tmp_path)
    assert body(files["core/a/a.h"]) == ["class CA {", "public:", "    virtual ~CA();", "    void go();", "};"]
    assert scaffold.report["name is a C++ keyword (rename in Ghidra)"] == ["CA_delete_FUN_a0", "CA_new_FUN_a1"]


def test_a_parent_the_scaffold_does_not_declare_is_reported(world, tmp_path):
    model = world([{"name": "CA", "kind": "class", "parent": "CGhost"}],
                  [fn("a1", "core/a.cpp", "go", cls = "CA", receiver = True, callers = ["b1"]),
                   fn("b1", "core/b.cpp", "use")])
    scaffold, files = render(model, tmp_path / "out")
    assert scaffold.report["parent outside the scaffold"] == ["CA : CGhost"]
    assert body(files["core/a/a.h"]) == ["class CA {", "public:", "    void go();", "};"]


@pytest.mark.parametrize("name, is_ctor, is_dtor", [
    ("ctor", True, False), ("ctor2", True, False), ("dtor", False, True), ("dtor3", False, True),
    ("ctorHelper", False, False), ("arrdtor", False, False),
])
def test_ghidra_numbers_the_constructors_and_destructors(name, is_ctor, is_dtor):
    assert (sc.is_constructor(name), sc.is_destructor(name)) == (is_ctor, is_dtor)
