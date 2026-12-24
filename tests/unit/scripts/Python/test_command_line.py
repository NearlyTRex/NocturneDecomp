# Local imports
from command_line import summary


def test_a_summary_is_the_docstrings_first_line_or_paragraph():
    doc = "Find things.\nIn a program.\n\nUsage: find"
    assert summary(doc) == "Find things."
    assert summary(doc, "\n\n") == "Find things.\nIn a program."


def test_a_stripped_docstring_has_an_empty_summary():
    assert summary(None) == ""
