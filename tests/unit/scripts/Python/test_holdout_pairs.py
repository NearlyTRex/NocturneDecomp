# Local imports
from sibling_images import write_json
import holdout_pairs
import sibling_match

PAIRS = [{"a": f"a{i}", "b": f"b{i}", "confidence": 0.99, "evidence": ["shape_strict:h"]} for i in range(10)]
PAIRS.append({"a": "c", "b": "d", "confidence": 0.8, "evidence": ["caller:x"]})
TRUTH = {p["a"]: p["b"] for p in PAIRS[:10]}


def test_only_a_strict_match_is_exact():
    assert [holdout_pairs.is_exact(p) for p in PAIRS] == [True] * 10 + [False]


def test_hidden_pairs_are_left_out_of_the_mapping():
    held, mapping = holdout_pairs.hide({"pairs": PAIRS}, TRUTH, 0.40, seed = 1)
    assert len(held) == 4 and held <= set(TRUTH)
    assert {p["a"] for p in PAIRS if mapping.has_a(p["a"])} == {p["a"] for p in PAIRS} - held


def test_the_same_seed_hides_the_same_pairs():
    first, second = (holdout_pairs.hide({"pairs": PAIRS}, TRUTH, 0.40, seed = 7)[0] for _ in range(2))
    assert first == second


def test_load_reads_the_mapping_and_both_programs(monkeypatch, tmp_path, capsys):
    monkeypatch.setattr(sibling_match, "Image", lambda program: "image of " + program)
    path = write_json(tmp_path / "m.json", {"pairs": PAIRS})
    assert holdout_pairs.load("what it does", [path, "--to", "bw1.exe"]) == (
        {"pairs": PAIRS}, "image of nocedit.exe", "image of bw1.exe")
    assert capsys.readouterr().out == "exact (shape_strict) pairs available as ground truth: 10\n"
