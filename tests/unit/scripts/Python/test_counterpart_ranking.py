# Imports
from collections import Counter

# Third-party imports
import pytest

# Local imports
from sibling_gap_images import BODY, rank_images, sides
import counterpart_ranking
import sibling_match


@pytest.fixture(autouse = True)
def fake_shapes(monkeypatch):
    monkeypatch.setattr(sibling_match, "shapes_for", lambda image, min_bytes = 8: image.shapes)


def test_overlaps_are_none_when_there_is_nothing_to_compare():
    assert counterpart_ranking.dice(Counter(), Counter()) is None
    assert counterpart_ranking.dice(Counter("aab"), Counter("abb")) == pytest.approx(4 / 6)
    assert counterpart_ranking.ngrams(("a", "b")) == Counter({("a",): 1, ("b",): 1})
    assert counterpart_ranking.ngrams(BODY) == Counter({BODY[0:3]: 1, BODY[1:4]: 1, BODY[2:5]: 1})
    assert counterpart_ranking.link_overlap(["x"], ["q"], {}, set()) is None
    assert counterpart_ranking.link_overlap(["x", "y"], ["X", "Z"], {"x": "X", "y": "Y"}, {"X", "Z"}) == 0.5
    assert counterpart_ranking.score({}) == 0.0 and counterpart_ranking.score({"body": 1.0, "size": 0.0}) == 0.75


def test_each_leftover_ranks_its_candidates_best_first():
    a, b = rank_images()
    ctx = counterpart_ranking.RankContext(sides(a, b, a2b = {"000000a0": "000000b0"}, b2a = {"000000b0": "000000a0"}))
    assert ctx.features("00000001", "00000008") == {"size": 1.0, "body": 1.0, "consts": 1.0, "calls": 1.0}
    assert ctx.features("00000002", "0000000a") == {"callers": 0.0, "strings": 0.0}
    ranked = counterpart_ranking.rank(ctx, ["00000001", "00000002"], ["00000008", "00000009", "0000000a"])
    four, five = ranked[0], ranked[1]
    assert [c["b"] for c in four["candidates"]] == ["00000008", "00000009", "0000000a"]
    assert four["mutual"] and four["margin"] > 0.5 and five["candidates"][0]["b"] == "00000009"
    assert five["mutual"] and five["candidates"][0]["features"]["strings"] == 1.0


def test_a_tie_or_a_lone_candidate_is_never_a_mutual_best():
    a, b = rank_images()
    ctx = counterpart_ranking.RankContext(sides(a, b, a2b = {}, b2a = {}))
    tied = counterpart_ranking.rank(ctx, ["00000001"], ["0000000a", "00000009"])
    assert not tied[0]["mutual"] or tied[0]["margin"] > 0
    nothing = counterpart_ranking.rank(ctx, ["00000002"], ["0000000a"])
    assert nothing[0]["margin"] == 0.0 and not nothing[0]["mutual"]
    shared = counterpart_ranking.rank(ctx, ["00000001", "00000002"], ["00000008"])
    assert shared[0]["mutual"] and not shared[1]["mutual"]
