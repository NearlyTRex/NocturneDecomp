# Two small builds with functions left over, for the sibling-gap tests

# Local imports
from fake_sibling_image import FakeImage, shape
import report_sibling_gaps as rsg

BODY = ("push", "mov", "call", "pop", "ret")
OTHER = ("xor", "inc", "cmp", "jne", "ret")


def sides(a, b, shapes_a = None, shapes_b = None, a2b = None, b2a = None):
    return rsg.Sides(a, b, a2b or {}, b2a or {}, shapes_a or {}, shapes_b or {})


def rank_images():
    a = FakeImage("a.exe", {"00000001": "u_x.cpp_CFoo_four_FUN_00000001", "00000002": "u_x.cpp_CFoo_five_FUN_00000002",
                            "000000a0": "u_x.cpp_CFoo_anchor_FUN_000000a0"},
                  shapes = {"00000001": shape("a1", ninsn = 5, mnemonics = BODY, consts = (7,)),
                            "00000002": shape("a2", ninsn = 5, mnemonics = OTHER)},
                  callsites = {"00000001": ["000000a0"]}, callers = {"00000002": {"000000a0"}},
                  strings = {"00000002": {"hello"}})
    b = FakeImage("b.exe", {"00000008": "u_x.cpp_FUN_00000008", "00000009": "u_x.cpp_FUN_00000009",
                            "0000000a": "u_x.cpp_FUN_0000000a", "000000b0": "u_x.cpp_CFoo_anchor_FUN_000000b0"},
                  shapes = {"00000008": shape("b8", ninsn = 5, mnemonics = BODY, consts = (7,)),
                            "00000009": shape("b9", ninsn = 10, mnemonics = OTHER)},
                  callsites = {"00000008": ["000000b0"]}, callers = {"00000009": {"000000b0"}},
                  strings = {"00000009": {"hello"}})
    return a, b
