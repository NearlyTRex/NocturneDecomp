"""The export the recreation's scaffold reads, in miniature, and what it renders from it."""

# Imports
import json

# Local imports
import scaffold_recreation as sr


def builtin(name, **extra):
    return {"kind": "builtin", "name": name, **extra}


def ref(kind, name, **extra):
    return {"kind": kind, "name": name, **extra}


def param(name, type_ref):
    return {"name": name, "type": type_ref}


def fn(addr, tu, method, cls = None, ret = None, params = (), **extra):
    owner = f"{cls}_" if cls else ""
    return {"addr": addr, "tu": tu, "method": method, "cls": cls, "name": f"{owner}{method}_FUN_{addr}",
            "ret": ret or builtin("void"), "params": list(params), **extra}


def vtable(addr, owner, *slots):
    return {"addr": addr, "owner": owner, "slots": [{"addr": a, "offset": o, **extra} for o, a, extra in slots]}


def slot(offset, addr, **extra):
    return (offset, addr, extra)


def model_builder(tmp_path, monkeypatch):
    """A function that writes nocedit's recreation buckets, nocturne's TUs and the verified mapping, then builds the Model."""
    annotations = tmp_path / "annotations"
    output = tmp_path / "recreation"
    output.mkdir()
    monkeypatch.setattr(sr, "ANNOTATIONS", str(annotations))
    monkeypatch.setattr(sr, "OUTPUT", str(output))

    def build(types_ = (), functions = (), vtables = (), descriptors = (), game_tus = None, unpaired = ()):
        for part, items in (("types", types_), ("functions", functions), ("vtables", vtables),
                            ("descriptors", descriptors)):
            folder = annotations / "nocedit.exe" / "recreation" / part
            folder.mkdir(parents = True, exist_ok = True)
            (folder / f"{part}_bucket_0.json").write_text(json.dumps(list(items)))
        folder = annotations / "nocturne.exe" / "recreation" / "functions"
        folder.mkdir(parents = True, exist_ok = True)
        tus = sorted({f["tu"] for f in functions}) if game_tus is None else game_tus
        (folder / "functions_bucket_0.json").write_text(json.dumps([{"tu": tu} for tu in tus]))
        reports = annotations / "nocturne.exe" / "reports"
        reports.mkdir(parents = True, exist_ok = True)
        pairs = [{"a": f["addr"]} for f in functions if f["addr"] not in unpaired]
        (reports / "sibling_verified_mapping.json").write_text(json.dumps({"pairs": pairs}))
        return sr.Model()
    return build


def render(model, root):
    scaffold = sr.Scaffold(model)
    files = {}
    scaffold.render(files.__setitem__, str(root))
    return scaffold, files


def body(text):
    """A header's declarations: the lines inside its namespace, blank lines dropped."""
    lines = [ln for ln in text.splitlines() if ln.strip()]
    return lines[lines.index(next(ln for ln in lines if ln.startswith("namespace"))) + 1:-1]
