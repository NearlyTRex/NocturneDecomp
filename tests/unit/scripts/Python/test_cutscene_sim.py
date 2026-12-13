# Imports
import os
import runpy
import subprocess
import sys
import types

# Third-party imports
import pytest

# Local imports
from repo_paths import SCRIPTS_DIR
import cutscene_sim

REPORT = """0.00 seed 7 fps 144.6 mission hq-act1.msn
0.01 label intro
not a report line
3.00 walk Stranger0 W distance 24.98
9.00 near Stranger0 Colonel 1.00 at 1.00,0.00,2.00
57.06 stuck Stranger0 W at 38.39,0.00,29.38 facing -2.31 to 59.08,0.03,-12.32 distance 46.55 \
best 46.55 state 3 planner - line "if (isweapondrawn($))"
57.06 near Stranger0 Colonel 1.81 at 61.31,0.00,-8.80
57.06 near garbled
58.00 stuck garbled
99.71 stuck Colonel WP at 61.61,-0.08,-17.71 facing -1.91 to 61.72,-0.08,-18.20 distance 0.50 \
best 0.14 state 1 planner 2@1.50 line "waitfor(reacheddest(Colonel))"
151.70 end stalled 2 Colonel
"""


def finished_report(seed):
    return f"0.00 seed {seed} fps 60.0 mission m.msn\n9.00 end finished 0 done\n"


def test_a_report_gives_its_outcome_and_who_stuck():
    result = cutscene_sim.parse_report(7, REPORT)
    assert (result.seed, result.outcome, result.fps, result.end_time) == (7, "stalled", "144.6",
                                                                        "151.70")
    assert [stuck["walker"] for stuck in result.stucks] == ["Stranger0", "Colonel"]
    first = result.stucks[0]
    assert first["place"] == "38.39,0.00,29.38"
    assert first["distance"] == "46.55" and first["best"] == "46.55" and first["state"] == "3"
    assert first["line"] == "if (isweapondrawn($))"
    assert first["near"] == ["Colonel 1.81"]
    assert result.stucks[1]["near"] == []


def test_a_run_that_never_ended_has_no_report():
    result = cutscene_sim.parse_report(3, "0.00 seed 3 fps 20.0 mission m.msn\n")
    assert result.outcome == cutscene_sim.NO_REPORT and result.fps == "20.0"


def test_the_ini_is_the_games_with_no_wait_on_a_swap(tmp_path):
    source = tmp_path / "in.ini"
    source.write_bytes(b"[Sound]\r\nvolume=5\r\n[Graphics]\r\nvsync=1\r\ngamePIXX=640\r\n"
                       b"[Keys]\r\nfire=1\r\n")
    destination = tmp_path / "user" / "system" / "nocturne.ini"
    cutscene_sim.write_ini(str(source), str(destination))
    assert destination.read_bytes() == (
        b"[Sound]\r\nvolume=5\r\n[Graphics]\r\nvsync=0\r\ngamePIXX=640\r\nframeLimit=0\r\n"
        b"[Keys]\r\nfire=1\r\n"
    )


def test_a_graphics_section_last_is_finished_at_the_end(tmp_path):
    source = tmp_path / "in.ini"
    source.write_bytes(b"[Graphics]\r\nframeLimit=60\r\nvsync=1\r\n")
    destination = tmp_path / "out.ini"
    cutscene_sim.write_ini(str(source), str(destination))
    assert destination.read_bytes() == b"[Graphics]\r\nframeLimit=0\r\nvsync=0\r\n"


def test_without_an_ini_one_is_made(tmp_path):
    destination = tmp_path / "out.ini"
    cutscene_sim.write_ini(str(tmp_path / "missing.ini"), str(destination))
    assert destination.read_bytes() == b"[Graphics]\r\nvsync=0\r\nframeLimit=0\r\n"


def test_an_ini_without_graphics_is_given_one(tmp_path):
    source = tmp_path / "in.ini"
    source.write_bytes(b"[Sound]\r\nvsync=1\r\n")
    destination = tmp_path / "out.ini"
    cutscene_sim.write_ini(str(source), str(destination))
    assert destination.read_bytes() == b"[Sound]\r\nvsync=1\r\n[Graphics]\r\nvsync=0\r\n" \
                                       b"frameLimit=0\r\n"


def arguments(tmp_path, **changes):
    data = tmp_path / "data"
    (data / "system").mkdir(parents=True, exist_ok=True)
    (data / "system" / "nocturne.ini").write_bytes(b"[Graphics]\r\nvsync=1\r\n")
    scene = tmp_path / "scene.txt"
    scene.write_text("mission m.msn\nend done\n")
    values = {"out": str(tmp_path / "out"), "data_dir": str(data), "exe": "/bin/game",
              "scene": str(scene), "timeout": 5.0}
    values.update(changes)
    return types.SimpleNamespace(**values)


def test_a_seed_is_played_in_a_folder_of_its_own(tmp_path):
    args = arguments(tmp_path)
    seen = {}

    def runner(command, cwd, env, stdout, stderr, timeout, check):
        seen.update(command=command, cwd=cwd, env=env, timeout=timeout, check=check)
        stdout.write("game output\n")
        with open(env["NOCTURNE_CUTSCENE_SIM_LOG"], "w", encoding="utf-8") as report:
            report.write(finished_report(4))

    os.makedirs(os.path.join(args.out, "seed-4", "stale"))
    result = cutscene_sim.run_seed(4, args, runner)
    folder = os.path.join(args.out, "seed-4")
    assert result.outcome == "finished"
    assert seen["command"] == ["/bin/game", "--data-dir", args.data_dir, "--user-dir",
                               os.path.join(folder, "user")]
    assert seen["cwd"] == folder and seen["timeout"] == 5.0 and seen["check"] is False
    env = seen["env"]
    assert env["SDL_VIDEODRIVER"] == "offscreen" and env["SDL_AUDIODRIVER"] == "dummy"
    assert env["NOCTURNE_CUTSCENE_SIM"] == os.path.abspath(args.scene)
    assert env["NOCTURNE_CUTSCENE_SIM_SEED"] == "4"
    assert env["NOCTURNE_CUTSCENE_SIM_TRACE"] == os.path.join(folder, "trace.txt")
    assert not os.path.exists(os.path.join(folder, "stale"))
    with open(os.path.join(folder, "output.txt"), encoding="utf-8") as output:
        assert output.read() == "game output\n"
    with open(os.path.join(folder, "user", "system", "nocturne.ini"), "rb") as ini:
        assert b"vsync=0" in ini.read()


def test_a_run_that_takes_too_long_is_timed_out(tmp_path):
    def runner(command, **_):
        raise subprocess.TimeoutExpired(command, 5.0)

    result = cutscene_sim.run_seed(2, arguments(tmp_path), runner)
    assert result.outcome == cutscene_sim.TIMED_OUT


def test_a_run_that_wrote_no_report_says_so(tmp_path):
    result = cutscene_sim.run_seed(2, arguments(tmp_path), lambda command, **_: None)
    assert result.outcome == cutscene_sim.NO_REPORT


def test_the_summary_counts_outcomes_and_groups_who_stuck():
    stalled = cutscene_sim.parse_report(9, REPORT)
    other = cutscene_sim.parse_report(3, REPORT.replace("end stalled", "end stuck"))
    clean = cutscene_sim.parse_report(1, finished_report(1))
    text = cutscene_sim.summarize([stalled, clean, other])
    lines = text.splitlines()
    assert lines[0] == "3 runs"
    assert lines[1] == "  finished     1  seeds 1"
    assert lines[2] == "  stuck        1  seeds 3"
    assert lines[3] == "  stalled      1  seeds 9"
    assert "Stranger0 stuck walking to W: 2 runs" in lines
    assert ("  seed 3     fps  144.6 at 38.39,0.00,29.38 t 57.06 distance 46.55 best 46.55 "
            "state 3 -> stuck  near Colonel 1.81") in lines
    assert "      waiting on: waitfor(reacheddest(Colonel))" in lines
    assert ("  seed 9     fps  144.6 at 61.61,-0.08,-17.71 t 99.71 distance 0.50 best 0.14 "
            "state 1 -> stalled") in lines


def write_run(out, name, report):
    folder = out / name
    folder.mkdir(parents=True)
    if report is not None:
        (folder / "report.txt").write_text(report)


def test_the_runs_in_a_folder_are_summed_up(tmp_path, capsys):
    write_run(tmp_path, "seed-2", finished_report(2))
    write_run(tmp_path, "seed-10", finished_report(10))
    write_run(tmp_path, "notes", None)
    assert cutscene_sim.main(["--summary", str(tmp_path)]) == 0
    out = capsys.readouterr().out
    assert out.startswith("2 runs\n  finished     2  seeds 2 10\n")
    assert not (tmp_path / "summary.txt").exists()
    write_run(tmp_path, "seed-11", None)
    assert cutscene_sim.main(["--summary", str(tmp_path)]) == 1


def test_a_scene_is_needed_to_play(capsys):
    with pytest.raises(SystemExit) as stopped:
        cutscene_sim.main([])
    assert stopped.value.code == 2
    assert "a scene file is needed" in capsys.readouterr().err


def test_seeds_are_played_and_summed_up(tmp_path, monkeypatch, capsys):
    args = arguments(tmp_path)
    monkeypatch.setattr(cutscene_sim, "DEFAULT_OUT", str(tmp_path / "runs"))
    played = []

    def runner(command, env, **_):
        played.append(env["NOCTURNE_CUTSCENE_SIM_SEED"])
        with open(env["NOCTURNE_CUTSCENE_SIM_LOG"], "w", encoding="utf-8") as report:
            report.write(finished_report(env["NOCTURNE_CUTSCENE_SIM_SEED"]))

    argv = [args.scene, "--runs", "3", "--first-seed", "5", "--jobs", "2", "--exe", args.exe,
            "--data-dir", args.data_dir]
    assert cutscene_sim.main(argv, runner) == 0
    assert sorted(played) == ["5", "6", "7"]
    summary = tmp_path / "runs" / "scene" / "summary.txt"
    assert summary.read_text().startswith("3 runs\n")
    assert "seed 6: finished" in capsys.readouterr().out

    played.clear()
    argv += ["--seeds", "31", "8", "--out", str(tmp_path / "mine")]
    assert cutscene_sim.main(argv, lambda command, **_: None) == 1
    assert (tmp_path / "mine" / "summary.txt").exists()


def test_it_runs_as_a_script(tmp_path, monkeypatch):
    write_run(tmp_path, "seed-1", finished_report(1))
    monkeypatch.setattr(sys, "argv", ["cutscene_sim.py", "--summary", str(tmp_path)])
    with pytest.raises(SystemExit) as stopped:
        runpy.run_path(os.path.join(SCRIPTS_DIR, "cutscene_sim.py"), run_name="__main__")
    assert stopped.value.code == 0
