"""Running a script's work on a Ghidra program: open, change, save, and end the process."""

import contextlib
import os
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
def reported_transaction(program, name):
    """A transaction whose error is printed, not raised, once it is rolled back.

    Yields an outcome whose `ok` is True only after the change was kept, so a
    caller can still write its report and must check `ok` before it saves.
    """
    outcome = SimpleNamespace(ok=False)
    try:
        with transaction(program, name):
            yield outcome
        outcome.ok = True
    except Exception as e:
        print("ERROR during apply: %s" % e)
        traceback.print_exc()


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


def exit_with(work):
    """End the process with the exit code `work()` returns (None is 0), or 1 when it raises.

    The JVM can hang a normal exit, so this is os._exit, which skips the flush
    that a redirected report needs.
    """
    code = 1
    try:
        code = work() or 0
    except Exception as e:
        print("ERROR: %s" % e)
        traceback.print_exc()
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


def run_on_program(project_path, project_name, program_name, work):
    """End the process with the exit code of `work(program)`, on a program of a Ghidra project.

    The project is closed however the work ends, so a crash leaves no lock behind.
    """
    def session():
        pyghidra = start_pyghidra()
        project_dir = os.path.abspath(project_path)
        print("Opening %s/%s :: %s" % (project_dir, project_name, program_name))
        with contextlib.closing(pyghidra.open_project(project_dir, project_name)) as project, \
                pyghidra.program_context(project, "/" + program_name) as program:
            return work(program)

    exit_with(session)
