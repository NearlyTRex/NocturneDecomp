# Third-party imports
import pytest

# Local imports
import declared_functions as df

INT = {"name": "int"}
VOID = {"name": "void"}
VOID_POINTER = {"name": "void", "ptr": 1}
CBOX = {"name": "CBox", "ptr": 1}


def function(*types, **extra):
    return {"method": "assign", "cls": "CBox", "ret": VOID, "params": [{"name": "p", "type": t} for t in types],
            **extra}


def test_only_pointers_to_void_are_counted():
    assert df.void_pointer_count(function(VOID_POINTER, INT, VOID_POINTER, CBOX)) == 2
    assert df.void_pointer_count({}) == 0


@pytest.mark.parametrize("extra, trivial", [
    ({"instructions": 2}, True), ({"instructions": 3}, False), ({}, False), ({"instructions": 1, "calls": ["f"]}, False)])
def test_a_trivial_body_only_returns_its_argument(extra, trivial):
    assert df.is_trivial(extra) is trivial


@pytest.mark.parametrize("candidate, copies", [
    (function(CBOX), True), (function(CBOX, method = "assign2"), True), (function(CBOX, method = "assigned"), False),
    (function(CBOX, calls = ["f"]), False), (function(INT), False), (function(CBOX, CBOX), False)])
def test_a_copy_assignment_takes_its_own_class_and_calls_nothing(candidate, copies):
    assert df.is_copy_assignment(candidate) is copies


def test_overloads_differ_by_parameters_and_signatures_by_return_too():
    assert df.parameter_key(function(INT)) == df.parameter_key(function(INT, ret = INT))
    assert df.parameter_key(function(INT)) != df.parameter_key(function(INT, variadic = True))
    assert df.signature_key(function(INT)) != df.signature_key(function(INT, ret = INT))


def test_a_name_joins_a_pointer_without_a_space():
    assert df.pointer_join("CBox *") == "CBox *" and df.pointer_join("int") == "int "
