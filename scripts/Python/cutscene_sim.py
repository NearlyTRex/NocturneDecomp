#!/usr/bin/env python3
"""Run a scripted cutscene headless over many seeds and say where its walkers stick.

Each run is the decomp playing one scene file (see shims/debug/cutscene_sim.h)
with no window and no sound, at a frame rate picked from its seed, writing a
report of every scripted walk. A run is repeatable from its seed. Every run has
a folder of its own under --out, holding its report, its walkers' trace and the
user directory it ran in, so nothing is written to the game's own folders.

Usage:
    cutscene_sim.py SCENE                      20 runs from seed 1
    cutscene_sim.py SCENE --runs 100 --jobs 4  100 runs, four at a time
    cutscene_sim.py SCENE --seeds 7 31         just these seeds
    cutscene_sim.py --summary DIR              sum up the runs already in DIR

The summary counts each outcome and lists every walker that stuck, by walker
and target, with the seeds, places and script lines. Exits 1 if any run did not
finish cleanly.
"""
import argparse
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys

import command_line

REPO_DIR = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DEFAULT_EXE = os.path.join(REPO_DIR, "build", "exe-linux-x86_64", "run.sh")
DEFAULT_DATA = os.path.join(REPO_DIR, "games", "nocturne")
DEFAULT_OUT = os.path.join(REPO_DIR, "build", "cutscene_sim")

# The outcomes, as the report's end line and the exit status name them.
OUTCOMES = ("finished", "stuck", "stalled", "error")
TIMED_OUT = "timeout"
NO_REPORT = "no-report"

# What a run must not wait on: a synchronised swap and the frame limit.
INI_OVERRIDES = {"vsync": "0", "frameLimit": "0"}
INI_SECTION = "[Graphics]"
INI_PATH = os.path.join("system", "nocturne.ini")

SEED_DIR = re.compile(r"^seed-(\d+)$")
LINE = re.compile(r"^(\d+\.\d+) (\S+) ?(.*)$")
STUCK = re.compile(
    r"^(\S+) (\S+) at (\S+) facing \S+ to \S+ distance (\S+) best (\S+) state (\d+) "
    r"planner \S+ line \"(.*)\"$"
)
NEAR = re.compile(r"^(\S+) (\S+) (\S+) at \S+$")


class RunResult:
    """One run's outcome and the stuck walkers its report names."""

    def __init__(self, seed, outcome="", fps="", stucks=None, end_time=""):
        self.seed = seed
        self.outcome = outcome
        self.fps = fps
        self.stucks = stucks if stucks is not None else []
        self.end_time = end_time


def parse_report(seed, text):
    """A run's report into a RunResult; NO_REPORT if it never reached its end line."""
    result = RunResult(seed, NO_REPORT)
    for line in text.splitlines():
        match = LINE.match(line)
        if not match:
            continue
        time, kind, rest = match.groups()
        if kind == "seed":
            words = rest.split()
            result.fps = words[words.index("fps") + 1]
        elif kind == "stuck":
            stuck = STUCK.match(rest)
            if stuck:
                walker, target, place, distance, best, state, script = stuck.groups()
                result.stucks.append(
                    {
                        "time": time,
                        "walker": walker,
                        "target": target,
                        "place": place,
                        "distance": distance,
                        "best": best,
                        "state": state,
                        "line": script,
                        "near": [],
                    }
                )
        elif kind == "near" and result.stucks:
            near = NEAR.match(rest)
            if near:
                result.stucks[-1]["near"].append(f"{near.group(2)} {near.group(3)}")
        elif kind == "end":
            result.outcome = rest.split()[0]
            result.end_time = time
    return result


def write_ini(source, destination):
    """The game's ini with the overrides set in [Graphics], added where it lacks them."""
    lines = []
    if os.path.exists(source):
        with open(source, encoding="latin-1", newline="") as file:
            lines = file.read().splitlines()
    pending = dict(INI_OVERRIDES)
    output = []
    in_graphics = False

    def flush():
        for key, value in pending.items():
            output.append(f"{key}={value}")
        pending.clear()

    for line in lines:
        stripped = line.strip()
        if stripped.startswith("["):
            if in_graphics:
                flush()
            in_graphics = stripped == INI_SECTION
        elif in_graphics and "=" in stripped:
            key = stripped.split("=", 1)[0]
            if key in INI_OVERRIDES:
                output.append(f"{key}={INI_OVERRIDES[key]}")
                pending.pop(key, None)
                continue
        output.append(line)
    if in_graphics:
        flush()
    if pending:
        output.append(INI_SECTION)
        flush()
    os.makedirs(os.path.dirname(destination), exist_ok=True)
    with open(destination, "w", encoding="latin-1", newline="") as file:
        file.write("\r\n".join(output) + "\r\n")


def run_seed(seed, args, runner=subprocess.run):
    """Play the scene once on `seed` in a fresh folder; its RunResult."""
    folder = os.path.join(args.out, f"seed-{seed}")
    shutil.rmtree(folder, ignore_errors=True)
    user = os.path.join(folder, "user")
    write_ini(os.path.join(args.data_dir, INI_PATH), os.path.join(user, INI_PATH))
    report = os.path.join(folder, "report.txt")
    env = dict(os.environ)
    env.update(
        {
            "SDL_VIDEODRIVER": "offscreen",
            "SDL_AUDIODRIVER": "dummy",
            "NOCTURNE_CUTSCENE_SIM": os.path.abspath(args.scene),
            "NOCTURNE_CUTSCENE_SIM_SEED": str(seed),
            "NOCTURNE_CUTSCENE_SIM_LOG": report,
            "NOCTURNE_CUTSCENE_SIM_TRACE": os.path.join(folder, "trace.txt"),
        }
    )
    command = [args.exe, "--data-dir", args.data_dir, "--user-dir", user]
    with open(os.path.join(folder, "output.txt"), "w", encoding="utf-8") as output:
        try:
            runner(
                command,
                cwd=folder,
                env=env,
                stdout=output,
                stderr=subprocess.STDOUT,
                timeout=args.timeout,
                check=False,
            )
        except subprocess.TimeoutExpired:
            return RunResult(seed, TIMED_OUT)
    return read_run(folder, seed)


def read_run(folder, seed):
    """The RunResult of the run in `folder`."""
    report = os.path.join(folder, "report.txt")
    if not os.path.exists(report):
        return RunResult(seed, NO_REPORT)
    with open(report, encoding="utf-8", errors="replace") as file:
        return parse_report(seed, file.read())


def summarize(results):
    """The runs summed up: each outcome's count and seeds, then every stuck walker."""
    results = sorted(results, key=lambda result: result.seed)
    lines = [f"{len(results)} runs"]
    for outcome in OUTCOMES + (TIMED_OUT, NO_REPORT):
        seeds = [result.seed for result in results if result.outcome == outcome]
        if seeds:
            lines.append(f"  {outcome:9} {len(seeds):4}  seeds {' '.join(map(str, seeds))}")
    groups = {}
    for result in results:
        for stuck in result.stucks:
            groups.setdefault((stuck["walker"], stuck["target"]), []).append((result, stuck))
    for (walker, target), entries in sorted(groups.items(), key=lambda item: -len(item[1])):
        lines.append("")
        lines.append(f"{walker} stuck walking to {target}: {len(entries)} runs")
        for result, stuck in entries:
            near = f"  near {', '.join(stuck['near'])}" if stuck["near"] else ""
            lines.append(
                f"  seed {result.seed:<5} fps {result.fps:>6} at {stuck['place']} "
                f"t {stuck['time']} distance {stuck['distance']} best {stuck['best']} "
                f"state {stuck['state']} -> {result.outcome}{near}"
            )
            lines.append(f"      waiting on: {stuck['line']}")
    return "\n".join(lines) + "\n"


def collect(out):
    """The RunResults of every run folder already in `out`."""
    results = []
    for name in sorted(os.listdir(out)):
        match = SEED_DIR.match(name)
        if match:
            results.append(read_run(os.path.join(out, name), int(match.group(1))))
    return results


def main(argv=None, runner=subprocess.run):
    parser = argparse.ArgumentParser(description=command_line.summary(__doc__))
    parser.add_argument("scene", nargs="?", help="the scene file")
    parser.add_argument("--runs", type=int, default=20)
    parser.add_argument("--first-seed", type=int, default=1)
    parser.add_argument("--seeds", type=int, nargs="+", help="these seeds instead")
    parser.add_argument("--jobs", type=int, default=1)
    parser.add_argument("--timeout", type=float, default=900.0, help="seconds a run may take")
    parser.add_argument("--exe", default=DEFAULT_EXE)
    parser.add_argument("--data-dir", default=DEFAULT_DATA)
    parser.add_argument("--out", help="where the runs go; build/cutscene_sim/<scene>")
    parser.add_argument("--summary", metavar="DIR", help="sum up the runs in DIR instead")
    args = parser.parse_args(argv)
    if args.summary:
        results = collect(args.summary)
    else:
        if not args.scene:
            parser.error("a scene file is needed")
        if not args.out:
            stem = os.path.splitext(os.path.basename(args.scene))[0]
            args.out = os.path.join(DEFAULT_OUT, stem)
        seeds = args.seeds or list(range(args.first_seed, args.first_seed + args.runs))
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            futures = [pool.submit(run_seed, seed, args, runner) for seed in seeds]
            results = []
            for future in concurrent.futures.as_completed(futures):
                result = future.result()
                print(f"seed {result.seed}: {result.outcome}", flush=True)
                results.append(result)
    text = summarize(results)
    if not args.summary:
        with open(os.path.join(args.out, "summary.txt"), "w", encoding="utf-8") as file:
            file.write(text)
    sys.stdout.write(text)
    return 0 if all(result.outcome == "finished" for result in results) else 1


if __name__ == "__main__":
    sys.exit(main())
