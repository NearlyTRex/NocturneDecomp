# Imports
import importlib

# Local imports
from prototype_program import CBOX, CHAR, INT, Func, dtm
import ghidra_fake
import function_prototypes as prototypes

SourceType = importlib.import_module("ghidra.program.model.symbol").SourceType


def test_a_type_resolves_by_path_then_by_name_with_its_suffixes_rebuilt():
    cache = {}
    manager = dtm()
    assert prototypes.resolve_type(manager, "int", cache) is INT
    assert prototypes.resolve_type(manager, "CBox", cache) is CBOX
    pointer = prototypes.resolve_type(manager, " CBox ** ", cache)
    assert pointer.getName() == "CBox * *" and pointer.getDataType().getDataType() is CBOX
    array = prototypes.resolve_type(manager, "char [16]", cache)
    assert (array.getNumElements(), array.getDataType()) == (16, CHAR)
    assert prototypes.resolve_type(manager, "Nope", cache) is None and cache["Nope"] is None
    manager.types.clear()
    assert prototypes.resolve_type(manager, "int", cache) is INT  # from the cache
    assert prototypes.resolve_type(manager, None, cache) is None
    assert prototypes.resolve_type(manager, "  ", cache) is None


def test_a_signature_is_all_or_nothing():
    func = Func("f", 0x10)
    spec = {"ret": "int", "params": [{"name": "this_ptr", "type": "CBox *"}, {"type": "char"}]}
    ret, params = prototypes.build_signature(dtm(), func, spec, {})
    assert ret.args[0] is INT
    assert [(p.getName(), p.getDataType().getName()) for p in params] == [("this_ptr", "CBox *"),
                                                                        ("param_2", "char")]
    assert prototypes.build_signature(dtm(), func, {"ret": "Nope"}, {}) is None
    assert prototypes.build_signature(dtm(), func, {"ret": "int", "params": [{"type": "Nope"}]}, {}) is None
    assert prototypes.build_signature(dtm(), func, {"ret": "int"}, {})[1] == []


def test_a_readable_signature_enumerates_every_part():
    func = Func("f", 0x10)
    func.parameters = [ghidra_fake.Variable("p", INT)]
    func.return_type = INT
    assert prototypes.signature_readable(func)
    func.broken = True
    assert not prototypes.signature_readable(func)


def test_making_readable_strips_the_prototype_when_it_must():
    assert prototypes.make_readable(Func("f", 0x10, custom_raises = True))
    broken = Func("f", 0x10)
    broken.broken = True
    assert prototypes.make_readable(broken) and broken.updates[-1][2] == SourceType.ANALYSIS
    stuck = Func("f", 0x10, stuck = True)
    stuck.broken = True
    assert not prototypes.make_readable(stuck)
    refused = Func("f", 0x10, strip_raises = True)
    refused.broken = True
    assert not prototypes.make_readable(refused)
