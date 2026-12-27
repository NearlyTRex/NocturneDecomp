# Stand-ins for the static analysis tools, and a tree for them to read
import subprocess


class Tools:
    """Stands in for subprocess.run under the three tools.

    Each tool's entry is (returncode, output) or an exception to raise; output
    may name the analyzed file as {cpp}. `--version` answers by `available`.
    """

    def __init__(self, available = ("clang++", "cppcheck", "clang-tidy"), **outputs):
        self.available = available
        self.outputs = {"clang++": (0, ""), "cppcheck": (0, ""), "clang-tidy": (0, "")}
        self.outputs.update({k.replace("_", "-"): v for k, v in outputs.items()})
        self.calls = []

    def __call__(self, cmd, **kwargs):
        self.calls.append(cmd)
        tool = cmd[0]
        if cmd[1] == "--version":
            if tool not in self.available:
                raise FileNotFoundError(tool)
            return subprocess.CompletedProcess(cmd, 0, "", "")
        answer = self.outputs[tool]
        if isinstance(answer, BaseException):
            raise answer
        code, text = answer
        text = text.replace("{cpp}", cmd[-1] if tool != "clang-tidy" else cmd[cmd.index("--") - 1])
        if tool == "clang-tidy":
            return subprocess.CompletedProcess(cmd, code, text, "")
        return subprocess.CompletedProcess(cmd, code, "", text)


def pseudocode(tmp_path, shims = True):
    """A pseudocode dir with include/, and shims/ holding one config default."""
    (tmp_path / "include").mkdir(parents = True)
    if shims:
        (tmp_path / "shims" / "config").mkdir(parents = True)
        (tmp_path / "shims" / "config" / "a.h").write_text("#define NOCTURNE_X 1\n")
    return str(tmp_path / "include")
