"""Function records, listings and report files, the way the pseudocode reports read and write them."""

# Imports
import json
import os


# A suspect the reports count as clean
SAFE = {"type": "decompiler_intrinsic", "match": "ROUND", "text": "ROUND(x)", "line": 3}


def suspect(stype = "register_param", match = "in_ECX", line = 5, text = "x = in_ECX;"):
    return {"type": stype, "match": match, "line": line, "text": text}


def fn(name, vfile = "core/a.cpp", suspects = (), address = "00401000", signature = None, lines = 10, score = 1, **extra):
    """A function record the way load_function_data hands it to the reports."""
    suspects = list(suspects)
    data = {"function": {"name": name, "address": address, "convention": "__cdecl",
                         "signature": signature if signature is not None else f"void __cdecl {name}(void)"},
            "_virtual_file": vfile, "suspects": suspects,
            "complexity": {"suspect_count": len(suspects), "pseudocode_lines": lines, "complexity_score": score,
                           "suspect_types": sorted(set(s["type"] for s in suspects if "type" in s))}}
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


def write_tree(root, files, data_types = None):
    """An exported program at root/exe: files maps paths under pseudocode/src to text or JSON."""
    src = root / "exe" / "pseudocode" / "src"
    src.mkdir(parents = True)
    for rel, content in files.items():
        path = src / rel
        path.parent.mkdir(parents = True, exist_ok = True)
        path.write_text(content if isinstance(content, str) else json.dumps(content))
    if data_types is not None:
        (root / "exe" / "data_types").mkdir()
        (root / "exe" / "data_types" / "data_types.json").write_text(json.dumps(data_types))
    return str(src)


def function(name, *globals_):
    """A function JSON referencing (name, addr, type) globals."""
    return {"function": {"name": name}, "globals": [{"name": n, "addr": a, "type": t} for n, a, t in globals_]}


def asm_line(instruction, *refs, addr = "00401000"):
    return f"    {instruction:<34} ; {addr} | {' | '.join(refs)}\n"


def report_lines(folder, name):
    return report(folder, name).split("\n")


def section(lines, title):
    """The lines of a report section, from its title to the next rule's title."""
    start = next(i for i, line in enumerate(lines) if line.startswith(title))
    end = next((i for i in range(start + 2, len(lines)) if lines[i].startswith("-" * 80)), len(lines))
    return lines[start + 2:end]
