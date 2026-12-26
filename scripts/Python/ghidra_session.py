"""Running a script's work on a Ghidra program: open, change, save, and end the process."""

import argparse
import contextlib
import os
import subprocess
import sys
import traceback
from types import SimpleNamespace

THIS_DIR = os.path.dirname(os.path.abspath(__file__))


@contextlib.contextmanager
def transaction(program, name):
    """A transaction on `program`, rolled back when its block raises."""
    tx = program.startTransaction(name)
    ok = False
    try:
        yield
        ok = True
    finally:
        program.endTransaction(tx, ok)


@contextlib.contextmanager
def on_failure(handle):
    """Run a block whose exception goes to `handle(error)` instead of the caller.

    The one place that catches every error, for the boundaries where a failure
    must be recorded and the rest still run: a program of a batch, a function of
    an export, a script's exit code. SystemExit and Ctrl-C still pass.
    """
    try:
        yield
    except Exception as error:
        handle(error)


def print_error(error, heading = "ERROR"):
    """Print the error being handled, and its traceback."""
    print("%s: %s" % (heading, error))
    traceback.print_exc()


@contextlib.contextmanager
def reported_transaction(program, name):
    """A transaction whose error is printed, not raised, once it is rolled back.

    Yields an outcome whose `ok` is True only after the change was kept, so a
    caller can still write its report and must check `ok` before it saves.
    """
    outcome = SimpleNamespace(ok=False)
    with on_failure(lambda error: print_error(error, "ERROR during apply")):
        with transaction(program, name):
            yield outcome
        outcome.ok = True


def java_error():
    """The exceptions Ghidra throws, for `except java_error()` around a change it may refuse.

    A Python error there is a defect in the script, and is not caught.
    """
    from java.lang import Exception as JavaError
    return JavaError


def save(program):
    """Persist the program: project.save() alone silently discards its changes."""
    from ghidra.util.task import ConsoleTaskMonitor
    print("Saving program database...")
    program.getDomainFile().save(ConsoleTaskMonitor())
    print("Saved.")


def snapshot(project_path, project_name, tag):
    """Archive the project as a .gar, `tag` in its name; True when it was written."""
    cmd = [sys.executable, os.path.join(THIS_DIR, "snapshot_project.py"),
           os.path.abspath(project_path), project_name, "--tag", tag]
    print("Snapshot: %s" % " ".join(cmd))
    return subprocess.call(cmd) == 0


def snapshot_or_exit(project_path, project_name, tag):
    """A snapshot, or the end of the process: nothing may change a project that has none."""
    if not snapshot(project_path, project_name, tag):
        print("Snapshot failed - refusing to mutate.", flush=True)
        os._exit(1)


def exit_with(work):
    """End the process with the exit code `work()` returns (None is 0), or 1 when it raises.

    The JVM can hang a normal exit, so this is os._exit, which skips the flush
    that a redirected report needs.
    """
    code = 1
    with on_failure(print_error):
        code = work() or 0
    sys.stdout.flush()
    sys.stderr.flush()
    os._exit(code)


def start_pyghidra():
    """The pyghidra module, with its JVM up and this folder importable."""
    try:
        import pyghidra
    except ImportError as e:
        raise RuntimeError("pyghidra is not installed (use your Ghidra's pyghidra)") from e
    print("Starting PyGhidra...")
    pyghidra.start()
    # pyghidra drops the working directory from sys.path, which is this folder when a
    # script is run from it; ghidra_annotations is imported from here later.
    if THIS_DIR not in sys.path:
        sys.path.insert(0, THIS_DIR)
    return pyghidra


@contextlib.contextmanager
def open_project(project_path, project_name):
    """A Ghidra project, closed however the block ends, so a crash leaves no lock behind.

    Yields a function that opens one of its programs: `with program_in("nocturne.exe") as program`.
    """
    pyghidra = start_pyghidra()
    project_dir = os.path.abspath(project_path)
    with contextlib.closing(pyghidra.open_project(project_dir, project_name)) as project:
        def program_in(program_name):
            print("Opening %s/%s :: %s" % (project_dir, project_name, program_name))
            return pyghidra.program_context(project, "/" + program_name)

        yield program_in


@contextlib.contextmanager
def open_program(project_path, project_name, program_name):
    """One program of a Ghidra project; both are closed however the block ends."""
    with open_project(project_path, project_name) as program_in, program_in(program_name) as program:
        yield program


def run_on_program(project_path, project_name, program_name, work):
    """End the process with the exit code of `work(program)`, on a program of a Ghidra project."""
    def session():
        with open_program(project_path, project_name, program_name) as program:
            return work(program)

    exit_with(session)


def analyse_and_apply(description, show, analyse, print_report, apply_to_program):
    """The command line of a script that works out a report offline and applies it on request.

    `analyse(program, sibling)` -> report, `apply_to_program(program, report)` -> {what: count}.
    """
    ap = argparse.ArgumentParser(description=description,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("program")
    ap.add_argument("--sibling", default="nocedit.exe")
    ap.add_argument("--show", type=int, default=show)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--project", nargs=2, metavar=("DIR", "NAME"))
    args = ap.parse_args()
    if args.apply and not args.project:
        ap.error("--apply needs --project DIR NAME")
    report = analyse(args.program, args.sibling)
    print_report(report, args.show)
    if args.apply:
        project_dir, project_name = args.project
        with open_program(project_dir, project_name, args.program) as program:
            done = apply_to_program(program, report)
            print("  " + "  ".join("%s=%d" % kv for kv in sorted(done.items())))
            save(program)
