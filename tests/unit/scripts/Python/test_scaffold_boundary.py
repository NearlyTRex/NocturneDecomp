# Third-party imports
import pytest

# Local imports
import scaffold_boundary as sb
from scaffold_world import fn


@pytest.mark.parametrize("function, destination", [
    # A whole unit, a whole class, one method, one free function
    (fn("1", "a/unit.cpp", "any"), "unit adapter"),
    (fn("2", "b/other.cpp", "any", cls = "COwned"), "class adapter"),
    (fn("3", "b/other.cpp", "open", cls = "CFile"), "method adapter"),
    (fn("4", "b/other.cpp", "start"), "function adapter"),
    (fn("5", "b/other.cpp", "shut", cls = "CFile"), None),
    # A method does not answer for a free function of its name
    (fn("6", "b/other.cpp", "start", cls = "CFile"), None),
])
def test_a_function_goes_where_its_unit_class_or_own_entry_says(monkeypatch, function, destination):
    monkeypatch.setattr(sb, "PLATFORM_BOUNDARY", {
        "a/unit.cpp": "unit adapter", "COwned": "class adapter",
        "b/other.cpp:CFile::open": "method adapter", "b/other.cpp:start": "function adapter"})
    assert sb.boundary_destination(function) == destination
