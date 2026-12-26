# Imports
import types

# Third-party imports
import pytest

# Local imports
import scaffold_declarations as sd
from scaffold_world import builtin, param, ref


def declarations(module = "core"):
    model = types.SimpleNamespace(types = {"HANDLE_T": {"kind": "typedef", "target": builtin("int", ptr = 1)},
                                           "BROKEN_T": {"kind": "typedef"}})
    scaffold = types.SimpleNamespace(model = model, type_home = {"CActor": "core/actor.cpp", "SVec": "engine/vec.cpp"},
                                     funcdef_alias = {"Callback_t": ("CActor::Callback", "core/actor/actor.h")})
    return sd.Declarations(scaffold, module)


@pytest.mark.parametrize("type_ref, spelled", [
    (builtin("int"), "int"),
    (builtin("dword", ptr = 1), "std::uint32_t *"),
    (builtin("char", ptr = 1, array = [4]), "char **"),
    (ref("system", "uint"), "std::uint32_t"),
    (ref("system", "_FILE", ptr = 1), "std::FILE *"),
    (ref("system", "LPVOID", ptr = 1), "void **"),
    (ref("typedef", "HANDLE_T", ptr = 1), "int **"),
    (ref("class", "CActor"), "CActor"),
    (ref("struct", "SVec", ptr = 1), "engine::SVec *"),
    (ref("funcdef", "Callback_t", ptr = 1), "CActor::Callback *"),
])
def test_each_kind_of_type_is_spelled_portably(type_ref, spelled):
    decls = declarations()
    assert decls.type_ref(type_ref) == spelled


def test_spelling_records_the_includes_and_modules_it_needs():
    decls = declarations()
    for type_ref in (builtin("dword"), ref("system", "_FILE"), ref("struct", "SVec"), ref("funcdef", "Callback_t")):
        decls.type_ref(type_ref)
    assert decls.system_includes == {"<cstdint>", "<cstdio>"}
    assert decls.fwd_modules == {"engine"} and decls.headers == {"core/actor/actor.h"}


@pytest.mark.parametrize("type_ref, message", [
    (builtin("float10"), "builtin float10"),
    (ref("system", "HWND", header = "windef"), "platform type HWND (windef.h)"),
    (ref("system", "HDC"), "platform type HDC (?.h)"),
    (ref("typedef", "BROKEN_T"), "typedef BROKEN_T"),
    (ref("class", "CNowhere"), "CNowhere has no home"),
    (ref("funcdef", "Other_t"), "funcdef Other_t"),
    (ref("pointer", "x"), "pointer type x"),
])
def test_a_type_with_no_portable_spelling_is_unmappable(type_ref, message):
    with pytest.raises(sd.Unmappable, match = message.replace("(", r"\(").replace(")", r"\)").replace("?", r"\?")):
        declarations().type_ref(type_ref)


def test_parameters_get_legal_unique_names():
    decls = declarations()
    params = [param("new", builtin("int")), param("x", builtin("char", ptr = 1)), param("x", builtin("int"))]
    assert decls.parameters(params, variadic = True) == ["int new_", "char *x", "int x_", "..."]
    assert decls.parameters([], variadic = False) == []
    assert decls.types_only(params) == ["int", "char *", "int"]
