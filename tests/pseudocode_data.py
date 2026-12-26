"""Function records, listings and report files, the way the pseudocode reports read and write them."""

# Imports
import os


def fn(name, vfile = "core/a.cpp", suspects = (), address = "00401000", signature = None, **extra):
    suspects = list(suspects)
    data = {"function": {"name": name, "address": address, "convention": "__cdecl",
                         "signature": signature if signature is not None else f"void __cdecl {name}(void)"},
            "_virtual_file": vfile, "suspects": suspects,
            "complexity": {"suspect_count": len(suspects), "pseudocode_lines": 10, "complexity_score": 1}}
    data.update(extra)
    return data


def report(folder, name):
    """A report the generator wrote into `folder`; `logs` comes from conftest.py."""
    return (folder / name).read_text(encoding = "utf-8")


def write(path, text = ""):
    os.makedirs(os.path.dirname(str(path)), exist_ok = True)
    with open(str(path), "w", encoding = "utf-8") as f:
        f.write(text)


def asm(*insns):
    """A listing in the exporter's format: instruction, then '; address'."""
    lines = ["; header", "section .text", ""]
    for addr, text in insns:
        lines.append(f"    {text:<36}; {addr:08x}")
        lines.append("        ;   Label: x")
    lines.append("LAB_end:")
    return "\n".join(lines) + "\n"
