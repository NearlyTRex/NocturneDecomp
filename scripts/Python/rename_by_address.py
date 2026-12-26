#!/usr/bin/env python3
"""Rename labels and functions at exact addresses, from a JSON manifest.

    {
      "nocedit.exe": {
        "labels": [
          {"addr": "006623f0", "name": "g_CDemonPodDestructorCall",
           "expect": "g_CDemonPodDestructorNode"},
          {"addr": "006842f0", "name": "g_CTextureListPtr", "type": "CTextureList*"}
        ],
        "functions": [
          {"addr": "00521b60", "name": "core_moon.cpp_staticInit_FUN_00521b60"}
        ]
      }
    }

A label renames the address's primary symbol, or creates one, and `type`
applies that data type there. `expect` is the name the row was written
against: a row whose current name differs is skipped, so a stale manifest
changes nothing. A function must already exist; its name's `_FUN_<addr>`
suffix must be its own address, as the exporter requires. A new name already
used at another address is refused.

A function row may also carry its prototype:

    {"addr": "005b0340", "name": "sound_snddx.cpp_CDirectSoundDevice_setReverb_FUN_005b0340",
     "sig": {"conv": "__cdecl", "ret": "void",
             "params": [{"name": "this_ptr", "type": "CDirectSoundDevice *"},
                        {"name": "volume", "type": "float"}]}}

The prototype goes on first, all or nothing (apply_sibling_annotations'
build_signature): a type the program lacks leaves the function untouched,
name included, because a class name without its `this_ptr` aborts the next
export. A row whose name is already in place but carries a prototype is
"retype". `"varargs": true` (or false) in the sig sets or clears the
trailing `...`; left out, the function's own setting stands.

The report checks the rows against the exported annotations. --apply checks
them again against the live program, then renames the thunks that showed the
old function names (thunk_names.py).

A renamed function's .keep files follow it: each moves to the new unit's
folder and name (core_dstrender.cpp_f_FUN_x lives at core/dstrender.cpp/
f_FUN_x.keep.cpp), and every keep has the old name replaced, in its dotted
and its C identifier (core_dstrender_cpp_f_FUN_x) forms. A renamed label is
replaced in the keeps as a whole word. The pseudocode export that follows
regenerates the rest.

Usage:
    rename_by_address.py fixes.json                                # report
    rename_by_address.py fixes.json --apply --project projects NocturneEdit
"""

import argparse
import glob
import json
import os
import re
from collections import Counter

import actor_classes as ac
import function_prototypes as prototypes
import sibling_match as sm
from thunk_names import name_thunks
from ghidra_session import java_error, open_project, save, transaction

KINDS = ("labels", "functions")
SUFFIX = re.compile(r"_FUN_([0-9a-f]{8})$")
KEEP = ".keep."


def keeps_root(program):
    return os.path.join(sm.ANNOTATIONS, program, "pseudocode", "src")


def keep_place(name):
    """Function name -> (unit folder, file base): core_x.cpp_f_FUN_1 -> ("core/x.cpp", "f_FUN_1")."""
    unit = sm.split_qualified_name(name)[0]
    if not unit:
        return "", name
    folder, _, file = unit.partition("_")
    return os.path.join(folder, file), name[len(unit) + 1:]


def sync_keeps(root, renames, write=False, labels=()):
    """Move and rewrite the .keep files under `root` for [(old, new)] function names.

    `labels` are [(old, new)] label names, replaced as whole words only, so
    renaming g_Orient leaves g_OrientRight alone.

    Returns [(path, new path or None when it stays, whether its text changes)].
    """
    tokens = [t for old, new in renames for t in ((old, new), (old.replace(".", "_"), new.replace(".", "_")))]
    words = [(re.compile(r"\b%s\b" % re.escape(old)), new) for old, new in labels if old]
    places = {keep_place(old): keep_place(new) for old, new in renames}
    out = []
    for path in sorted(glob.glob(os.path.join(root, "**", "*" + KEEP + "*"), recursive=True)):
        folder, file = os.path.split(os.path.relpath(path, root))
        base, rest = file.split(KEEP, 1)
        moved = places.get((folder, base))
        target = os.path.join(root, moved[0], moved[1] + KEEP + rest) if moved else None
        with open(path, encoding="utf-8") as fh:
            text = fh.read()
        new_text = text
        for old, new in tokens:
            new_text = new_text.replace(old, new)
        for pattern, new in words:
            new_text = pattern.sub(new, new_text)
        if target is None and new_text == text:
            continue
        out.append((path, target, new_text != text))
        if write:
            dest = target or path
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            with open(dest, "w", encoding="utf-8") as fh:
                fh.write(new_text)
            if target is not None:
                os.remove(path)
    return out


def function_renames(kinds):
    return [(r["current"], r["name"]) for r in kinds["functions"] if r["status"] == "rename"]


def label_renames(kinds):
    return [(r["current"], r["name"]) for r in kinds["labels"] if r["status"] == "rename" and r["current"]]


def keep_changes(program, kinds, write=False):
    return sync_keeps(keeps_root(program), function_renames(kinds), write=write, labels=label_renames(kinds))


def sig_text(sig):
    """`void (CThing * this_ptr, float volume)`, for the report."""
    params = [("%s %s" % (p["type"], p.get("name") or "")).strip() for p in sig.get("params") or []]
    if sig.get("varargs"):
        params.append("...")
    return "%s %s(%s)" % (sig.get("ret"), sig.get("conv") or "", ", ".join(params))


def current_names(program):
    """{"labels": addr -> name, "functions": addr -> name}, from the exports."""
    labels = {}
    for s in sm.load_buckets(program, "symbols_label"):
        if s.get("addr"):
            labels.setdefault(s["addr"].lower(), s["name"])
    funcs = {r["addr"].lower(): r["name"] for r in sm.load_buckets(program, "functions") if r.get("addr")}
    return {"labels": labels, "functions": funcs}


def row_problem(kind, row, current, taken):
    """Why `row` cannot be applied, or None."""
    addr, name = row["addr"].lower(), row["name"]
    have = current[kind].get(addr)
    if kind == "functions" and have is None:
        return "no function there"
    suffix = SUFFIX.search(name)
    if suffix and suffix.group(1) != addr:
        return "suffix is not its address"
    if "expect" in row and have != row["expect"]:
        return "is %s, not %s" % (have, row["expect"])
    if taken.get(name, addr) != addr:
        return "name used at %s" % taken[name]
    return None


def plan(manifest, names_of=current_names):
    """{program: {kind: [row + status]}}, each status "rename", "same" or a problem."""
    out = {}
    for program, kinds in manifest.items():
        current = names_of(program)
        taken = {n: a for k in KINDS for a, n in current[k].items()}
        counts = Counter(r["name"] for k in KINDS for r in kinds.get(k, []))
        out[program] = {}
        for kind in KINDS:
            rows = []
            for row in kinds.get(kind, []):
                status = row_problem(kind, row, current, taken)
                if status is None and counts[row["name"]] > 1:
                    status = "name given twice in the manifest"
                if status is None:
                    in_place = current[kind].get(row["addr"].lower()) == row["name"]
                    status = ("retype" if row.get("sig") else "same") if in_place else "rename"
                rows.append(dict(row, addr=row["addr"].lower(), status=status,
                                 current=current[kind].get(row["addr"].lower())))
            out[program][kind] = rows
    return out


def print_report(planned):
    for program, kinds in planned.items():
        for kind in KINDS:
            rows = kinds[kind]
            todo = sum(1 for r in rows if r["status"] == "rename")
            retype = sum(1 for r in rows if r["status"] == "retype")
            print("%s %s: %d to rename%s, %d of %d skipped" % (
                program, kind, todo, ", %d to retype" % retype if retype else "",
                sum(1 for r in rows if r["status"] not in ("rename", "retype", "same")), len(rows)))
            for r in rows:
                if r["status"] in ("rename", "retype"):
                    print("    %s  %s -> %s%s%s" % (r["addr"], r["current"], r["name"],
                                                    "  (%s)" % r["type"] if r.get("type") else "",
                                                    "\n        %s" % sig_text(r["sig"]) if r.get("sig") else ""))
                elif r["status"] != "same":
                    print("    SKIP %s  %s: %s" % (r["addr"], r["name"], r["status"]))
        keeps = keep_changes(program, kinds)
        if keeps:
            print("%s keeps: %d moved, %d rewritten" % (
                program, sum(1 for k in keeps if k[1]), sum(1 for k in keeps if k[2])))


def _apply_label(program, row):
    """Apply a label row; returns what was done, as keys of the counts."""
    from ghidra.program.model.symbol import SourceType
    symbols = program.getSymbolTable()
    at = program.getAddressFactory().getDefaultAddressSpace().getAddress(int(row["addr"], 16))
    primary = symbols.getPrimarySymbol(at)
    live = {primary.getName() if primary is not None else None}
    if primary is not None and primary.isDynamic():
        # Ghidra's own name for the data there (DAT_, BYTE_ARRAY_...): an
        # export may list it or not, and it is covered by a label, not renamed
        primary = None
        live.add(None)
    if row["current"] not in live:
        return ["changed since export"]
    done = ["labels"]
    if row.get("type"):
        done.append("typed" if _apply_type(program, at, row["type"]) else "type not applied")
    if primary is not None:
        primary.setName(row["name"], SourceType.USER_DEFINED)
    else:
        symbols.createLabel(at, row["name"], SourceType.USER_DEFINED).setPrimary()
    return done


def _apply_type(program, at, type_name):
    """Whether the data at an address could be given the type."""
    dt = ac.resolve(program.getDataTypeManager(), type_name)
    if dt is None or not program.getMemory().contains(at, at.add(dt.getLength() - 1)):
        return False
    listing = program.getListing()
    listing.clearCodeUnits(at, at.add(dt.getLength() - 1), False)
    listing.createData(at, dt)
    return True


def _apply_function(program, row, cache):
    """Apply a function row; returns what was done, as keys of the counts.

    The status of a row that could not be applied says why: its keeps stay where they are too.
    """
    from ghidra.program.model.symbol import SourceType
    at = program.getAddressFactory().getDefaultAddressSpace().getAddress(int(row["addr"], 16))
    func = program.getFunctionManager().getFunctionAt(at)
    if func is None or func.getName() != row["current"]:
        row["status"] = "changed since export"
        return [row["status"]]
    done = []
    if row.get("sig"):
        done.append(apply_prototype(program, func, row["sig"], cache))
        if done[0] not in ("prototypes", "prototype already matches"):
            row["status"] = done[0]
            return done
    if row["status"] == "rename":
        func.setName(row["name"], SourceType.USER_DEFINED)
        done.append("functions")
    return done


def apply_to_program(program, kinds):
    """Apply the rows marked "rename"; returns what changed."""
    done = Counter()
    with transaction(program, "Rename by address"):
        for row in kinds["labels"]:
            if row["status"] == "rename":
                done.update(_apply_label(program, row))
        cache = {}
        for row in kinds["functions"]:
            if row["status"] in ("rename", "retype"):
                done.update(_apply_function(program, row, cache))
        done["thunks"] = len(name_thunks(program))
    return dict(done)


def apply_prototype(program, func, sig, cache):
    """Put `sig` on `func`; returns what happened, as a count name.

    The parameter names count here, where they do not for the sibling applier:
    a prototype whose types are right but whose names still say what the
    function was mistaken for (orient_right_x for a reverb volume) is the
    very thing a manifest row is written to correct.
    """
    named = all(p.getName() == w["name"] for p, w in zip(func.getParameters(), sig.get("params") or [])
                if w.get("name"))
    varargs = sig.get("varargs")
    if named and prototypes.prototype_matches(func, sig.get("conv"), sig) and \
            (varargs is None or func.hasVarArgs() == bool(varargs)):
        return "prototype already matches"
    built = prototypes.build_signature(program.getDataTypeManager(), func, sig, cache)
    if built is None:
        return "prototype unbuildable"
    from ghidra.program.model.listing import Function
    from ghidra.program.model.symbol import SourceType
    try:
        func.updateFunction(sig.get("conv"), built[0], built[1],
                            Function.FunctionUpdateType.DYNAMIC_STORAGE_FORMAL_PARAMS,
                            True, SourceType.USER_DEFINED)
    except java_error():
        # A refused write can leave storage half-assigned; see apply_row
        prototypes.make_readable(func)
        return "prototype rejected"
    if not prototypes.signature_readable(func):
        prototypes.make_readable(func)
        return "prototype rejected"
    if varargs is not None:
        func.setVarArgs(bool(varargs))
    return "prototypes"


def apply(planned, project_dir, project_name):
    with open_project(project_dir, project_name) as program_in:
        for program, kinds in planned.items():
            if not any(r["status"] in ("rename", "retype") for k in KINDS for r in kinds[k]):
                continue
            with program_in(program) as prog:
                done = apply_to_program(prog, kinds)
                save(prog)
                done["keeps"] = len(keep_changes(program, kinds, write=True))
                print("%s: %s" % (program, "  ".join("%s=%d" % kv for kv in sorted(done.items()))))


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("manifest")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--project", nargs=2, metavar=("DIR", "NAME"))
    args = ap.parse_args()
    if args.apply and not args.project:
        ap.error("--apply needs --project DIR NAME")
    with open(args.manifest, encoding="utf-8") as fh:
        planned = plan(json.load(fh))
    print_report(planned)
    if args.apply:
        apply(planned, *args.project)


if __name__ == "__main__":
    main()
