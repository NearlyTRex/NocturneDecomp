# Imports
import subprocess

# Third-party imports
import pytest

# Local imports
from analysis_tools import Tools
from ghidra_annotations.annotations.pseudocode import (
    analysis, code_cave_report, report_common, vtable_union_report
)


@pytest.fixture(name = "logs")
def fixture_analysis_logs(monkeypatch):
    """The messages the pseudocode reports log. A test file's own `logs` fixture overrides this one."""
    messages = []
    for module in (analysis, code_cave_report, report_common, vtable_union_report):
        monkeypatch.setattr(module, "log_info", messages.append)
    return messages


@pytest.fixture(name = "tools")
def fixture_tools(monkeypatch):
    """Puts a Tools in place of subprocess.run."""
    def install(*args, **kwargs):
        fake = Tools(*args, **kwargs)
        monkeypatch.setattr(subprocess, "run", fake)
        return fake
    return install
