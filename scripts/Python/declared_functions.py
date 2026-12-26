"""What the recreation's headers need to know of a function or class to declare it."""

import collections
import json
import re
from dataclasses import dataclass


def void_pointer_count(f):
    return sum(1 for p in f.get("params", [])
               if p["type"]["name"] == "void" and p["type"].get("ptr", 0) > 0)


def is_trivial(f):
    """No calls and at most `MOV EAX,[ESP+4]; RET`: the body only returns `this`."""
    return not f.get("calls") and f.get("instructions", 3) <= 2


def is_copy_assignment(f):
    """An `assign` from its own class that calls nothing: a member-wise operator=."""
    params = f.get("params", [])
    return (re.match(r"^assign\d*$", f["method"]) is not None and not f.get("calls")
            and len(params) == 1 and params[0]["type"]["name"] == f.get("cls"))


def parameter_key(f):
    refs = [p["type"] for p in f.get("params", [])]
    return json.dumps(refs, sort_keys=True) + str(bool(f.get("variadic")))


def signature_key(f):
    return json.dumps(f["ret"], sort_keys=True) + parameter_key(f)


def pointer_join(spelled):
    return spelled if spelled.endswith("*") else spelled + " "


@dataclass(frozen=True)
class DeclaredClass:
    """A class as its header declares it, for the test that checks the header."""
    name: str
    parent: str | None
    # The parent as this header spells it
    base_spelled: str | None
    is_poly: bool
    abstract: bool
    ctors: list
    # The public methods
    members: list
    # Method name -> how many the class declares or brings in under it
    overloads: collections.Counter
