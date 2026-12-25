# Third-party imports
import pytest

# Local imports
from ghidra_annotations.annotations.pseudocode import phase_timer as pt


@pytest.fixture(name = "logs")
def fixture_logs(monkeypatch):
    lines = []
    monkeypatch.setattr(pt, "log_info", lines.append)
    return lines


class Clock:
    """time.time() that advances by `step` each call."""

    def __init__(self, step = 1.0):
        self.now, self.step = 0.0, step

    def __call__(self):
        self.now += self.step
        return self.now


def test_a_phase_runs_until_the_next_one_starts(monkeypatch):
    monkeypatch.setattr(pt.time, "time", Clock())
    timer = pt.PhaseTimer()
    assert timer.get_total_time() == 0.0
    timer.start_total()
    timer.start_phase("a")
    timer.start_phase("b")
    timer.end_phase()
    timer.end_phase()
    assert timer.phases == [("a", 1.0), ("b", 1.0)]


@pytest.mark.parametrize("seconds, text", [(5, "5.00s"), (125.5, "2m 5.5s"), (3725, "1h 2m 5.0s")])
def test_a_duration_reads_in_the_largest_unit(seconds, text):
    assert pt.PhaseTimer().format_duration(seconds) == text


def test_the_summary_shows_each_phase_and_the_time_no_phase_covered(monkeypatch, logs):
    monkeypatch.setattr(pt.time, "time", Clock())
    timer = pt.PhaseTimer()
    timer.start_total()
    timer.start_phase("decompile")
    timer.end_phase()
    assert timer.log_summary() == 3.0
    assert any("decompile" in line and "33.3%" in line for line in logs)
    assert any("(overhead/untracked)" in line and "66.7%" in line for line in logs)


def test_a_summary_before_the_start_has_no_overhead(logs):
    timer = pt.PhaseTimer()
    timer.phases = [("a", 0.0)]
    assert timer.log_summary() == 0.0
    assert any("a " in line and "0.0%" in line for line in logs)
    assert not any("overhead" in line for line in logs)


def test_a_block_is_a_phase(monkeypatch):
    monkeypatch.setattr(pt.time, "time", Clock())
    timer = pt.PhaseTimer()
    with timer.phase("write"):
        pass
    assert timer.phases == [("write", 1.0)]
