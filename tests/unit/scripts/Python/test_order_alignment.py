# Third-party imports
import pytest

# Local imports
from fake_sibling_image import shape
import order_alignment


@pytest.mark.parametrize("a, b, verdict", [
    (None, shape("s"), "unshaped"), (shape("s"), shape("s"), "identical"),
    (shape("s", "r"), shape("t", "r"), "same_mnemonics"), (shape("s", "r", 20), shape("t", "q", 24), "similar_size"),
    (shape("s", "r", 20), shape("t", "q", 40), "size_mismatch")])
def test_two_bodies_agree_by_how_much_of_their_shape_they_share(a, b, verdict):
    assert order_alignment.shape_agreement(a, b) == verdict


def test_longest_increasing_subsequence_indices():
    assert order_alignment.longest_increasing([]) == []
    assert order_alignment.longest_increasing([5, 1, 6, 2, 7, 3, 8]) == [1, 3, 5, 6]


def test_a_bracket_aligns_when_most_of_its_measurable_pairs_agree():
    assert order_alignment.bracket_aligns({}, {}, ["1"], ["2"])
    assert not order_alignment.bracket_aligns({}, {}, ["1", "3"], ["2", "4"])
    good = {"1": shape("s"), "3": shape("t", "t", 10)}
    assert order_alignment.bracket_aligns(good, {"2": shape("s"), "4": shape("u", "u", 60)}, ["1", "3"], ["2", "4"])
    assert not order_alignment.bracket_aligns({"1": shape("s", "s", 10)}, {"2": shape("t", "t", 60)}, ["1", "3"], ["2", "4"])
