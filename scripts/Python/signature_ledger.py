"""The ledger of hand-verified function signatures: what an entry holds, and the checks on it."""

import json
import os
import re
import sys
from collections import Counter

FPU_CONV_PREFIX = "__fpu"


def needs_custom_storage(func):
    """Storage this pass must not try to derive.

    Two cases, and only two:

      * an FPU convention -- returns on the x87 stack, which Ghidra has no rule
        to allocate. Handing it DYNAMIC_STORAGE throws *after* setting the
        custom-storage flag, leaving the function with a flag and no storage;
        `getReturnType()` then raises and aborts the whole annotation export.
      * the source carries genuine custom variable storage -- somebody assigned
        it by hand because allocation by rule was wrong. transfer_custom_storage.py
        copies that across; this pass must not overwrite it.

    Deliberately NOT included: a parameter whose storage names a register.
    apply_sibling_annotations.py treats that as a red flag because it transfers
    storage verbatim, but the Watcom register-passing conventions
    (`__stack2_esi`, `__stack_esi`, `__edi_esi_ebx`, ...) put parameters in
    registers *by rule*, with `custom_storage` false. This pass copies types
    and names only and lets Ghidra allocate from the convention, which is
    exactly right for them. Treating those as dangerous excludes 102 functions
    in nocedit that transfer perfectly well -- and transfer_custom_storage.py
    will not pick them up either, because their source has no custom storage,
    so they would simply be left undone.
    """
    if str(func.get("conv") or "").startswith(FPU_CONV_PREFIX):
        return True
    if str(func.get("ret") or "").startswith("float10"):
        return True
    return bool(func.get("custom_storage"))

REQUIRED_ENTRY_KEYS = ("program", "address", "ret", "conv", "params")

# How an entry knows what it knows.
#
#   sibling   the answer already existed in the other binary and was verified
#             against this one's assembly. The name is a transfer.
#   derived   no counterpart exists -- the function is unique to this build, or
#             the sibling's version is a stub carrying no evidence. The name was
#             reasoned out from this binary's own assembly: assert strings, call
#             graph, constants. It is a proposal, not a transfer.
#
# The distinction matters because the two fail differently. A wrong transfer
# means the pairing was wrong and the whole entry is suspect. A wrong derived
# name is just a name -- the signature beside it can still be perfectly good.
# Keeping them separable lets you apply the transfers and hold the proposals.
BASES = ("sibling", "derived")

CONF_RANK: dict[str | None, int] = {"high": 3, "medium": 2, "low": 1}


def basis_of(entry):
    """Explicit `basis`, else inferred from whether a source binary is named."""
    b = entry.get("basis")
    if b:
        return b
    return "sibling" if (entry.get("source") or {}).get("program") else "derived"


def load_ledger(path):
    if not os.path.exists(path):
        sys.exit(f"ERROR: no ledger at {path}")
    with open(path, encoding="utf-8") as fh:
        data = json.load(fh)
    if data.get("schema") != 1:
        sys.exit(f"ERROR: {path}: unsupported schema {data.get('schema')!r}")
    entries = data.get("entries")
    if not isinstance(entries, list):
        sys.exit(f"ERROR: {path}: 'entries' must be a list")
    return entries


def lint_ledger(entries, path):
    """Structural checks that do not need Ghidra, so entries can be validated
    as they are written rather than at the end of a batch."""
    problems, seen = [], {}
    for i, e in enumerate(entries):
        where = f"entry[{i}]"
        if not isinstance(e, dict):
            problems.append(f"{where}: not an object")
            continue
        addr = str(e.get("address") or "")
        where = f"{where} {e.get('program')}:{addr}"
        for key in REQUIRED_ENTRY_KEYS:
            if e.get(key) is None:
                problems.append(f"{where}: missing required key {key!r}")
        if addr and not re.fullmatch(r"[0-9a-f]{6,16}", addr):
            problems.append(f"{where}: address must be lowercase hex, no 0x")
        key = (e.get("program"), addr.lower())
        if key in seen:
            problems.append(f"{where}: duplicate of entry[{seen[key]}]")
        seen[key] = i
        for j, p in enumerate(e.get("params") or []):
            if not isinstance(p, dict) or not p.get("name") or not p.get("type"):
                problems.append(f"{where}: params[{j}] needs both 'name' and 'type'")
                continue
            # Auto-parameters are Ghidra's, not the prototype's. They show up in
            # exported signature strings, but getParameters() excludes them and
            # FORMAL_PARAMS cannot set them, so an entry carrying one never
            # converges: every run reports the same diff and re-applies it.
            if p["name"] == "__return_storage_ptr__" or p["name"].startswith("__auto"):
                problems.append(f"{where}: params[{j}] is the Ghidra auto-parameter "
                                f"{p['name']!r}, not a formal parameter -- drop it")
        # The name is written verbatim, so a name copied wholesale from the
        # sibling would stamp the sibling's address onto a nocturne function --
        # silently, and in the one field that is supposed to identify it.
        nm = e.get("name") or ""
        if nm:
            m = re.search(r"_FUN_([0-9a-fA-F]+)$", nm)
            sib = str((e.get("source") or {}).get("address") or "").lower()
            if not m:
                problems.append(f"{where}: name {nm!r} has no _FUN_<address> suffix")
            elif m.group(1).lower() != addr.lower():
                hint = "  <- that is the sibling's address" if m.group(1).lower() == sib else ""
                problems.append(f"{where}: name suffix _FUN_{m.group(1)} does not match"
                                f" address {addr}{hint}")

        # Catch the storage hazard while the ledger is being written, not at
        # apply time -- by then the damage is a repair job, and it takes down
        # the annotation export with it.
        if needs_custom_storage(e):
            problems.append(
                f"{where}: {e.get('conv')} / ret {e.get('ret')} needs CUSTOM_STORAGE"
                " -- this pass writes DYNAMIC_STORAGE, which throws after setting"
                " the storage flag and leaves getReturnType() raising. Drop the"
                " entry; transfer_custom_storage.py owns storage, and a (void)"
                " float10 thunk has none to copy, so leave it unsignatured")

        src = e.get("source") or {}
        if not src.get("note"):
            problems.append(f"{where}: source.note is required -- an entry without"
                            " stated evidence is a guess wearing a ledger's clothes")
        if e.get("basis") is not None and e["basis"] not in BASES:
            problems.append(f"{where}: basis must be one of {BASES}, got {e['basis']!r}")
        basis = basis_of(e)
        conf = src.get("confidence")
        if conf is not None and conf not in CONF_RANK:
            problems.append(f"{where}: source.confidence must be one of"
                            f" {tuple(CONF_RANK)}, got {conf!r}")
        if basis == "sibling":
            # A transfer has to say what it transferred FROM, or it is really a
            # derived name wearing a transfer's clothes and cannot be re-checked.
            for k in ("program", "address", "name"):
                if not src.get(k):
                    problems.append(f"{where}: basis 'sibling' requires source.{k}")
        else:
            # Half-filled provenance is worse than none: it reads as a verified
            # transfer at a glance while nothing actually corroborates the name.
            present = [k for k in ("program", "address", "name") if src.get(k)]
            if present:
                problems.append(f"{where}: basis 'derived' must not set source."
                                f"{'/'.join(present)} -- a derived name has no"
                                " counterpart to transfer from")
            if conf is None:
                problems.append(f"{where}: basis 'derived' requires source.confidence"
                                " -- a proposed name must state how sure it is")
        exp = e.get("expect") or {}
        rng = exp.get("range")
        if rng is not None and (not isinstance(rng, list) or len(rng) != 2):
            problems.append(f"{where}: expect.range must be [start, end]")
    print(f"lint {path}: {len(entries)} entries, {len(problems)} problem(s)")
    for p in problems:
        print(f"  {p}")
    by_prog = Counter(e.get("program") for e in entries if isinstance(e, dict))
    for prog, n in sorted(by_prog.items()):
        print(f"  {prog}: {n}")
    return 1 if problems else 0


def ledger_program(entries):
    """The one program a ledger's entries are for, or exit naming the choices.

    Defaulting to nocturne.exe instead skipped every entry of a ledger written
    for another build, and reported it only as `other_program`.
    """
    programs = sorted({name for e in entries if isinstance(e, dict) and (name := e.get("program"))})
    if len(programs) == 1:
        return programs[0]
    sys.exit("ERROR: the ledger names %s; pass --to <program>"
             % (", ".join(programs) if programs else "no program"))
