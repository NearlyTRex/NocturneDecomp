"""Keep what is known of a function while it is removed and created again: its signature,
comments and local variables, and the name it leaves behind."""

import re

from ghidra_session import java_error


def snapshot_function(program, func):
    """Capture everything a remove+rebuild would otherwise destroy.

    Returns a dict of detached copies (safe to use after removeFunction).
    """
    from ghidra.program.model.listing import (
        ParameterImpl, ReturnParameterImpl, LocalVariableImpl)

    snap = {
        "name": func.getName(),
        "namespace": func.getParentNamespace(),
        "convention": func.getCallingConventionName(),
        "noreturn": func.hasNoReturn(),
        "custom_storage": func.hasCustomVariableStorage(),
        "varargs": func.hasVarArgs(),
        "comment": func.getComment(),
        "repeatable_comment": func.getRepeatableComment(),
        "ret": None, "params": [], "locals": [], "capture_errors": [],
    }
    try:
        ret = func.getReturn()
        snap["ret"] = ReturnParameterImpl(
            ret.getDataType(), ret.getVariableStorage(), program)
    except java_error() as e:
        snap["capture_errors"].append("return: %s" % e)
    for p in func.getParameters():
        try:
            snap["params"].append(ParameterImpl(
                p.getName(), p.getDataType(), p.getVariableStorage(), program))
        except java_error() as e:
            snap["capture_errors"].append("param %s: %s" % (p.getName(), e))
    for v in func.getLocalVariables():
        try:
            snap["locals"].append(LocalVariableImpl(
                v.getName(), v.getFirstUseOffset(), v.getDataType(),
                v.getVariableStorage(), program))
        except java_error() as e:
            snap["capture_errors"].append("local %s: %s" % (v.getName(), e))
    return snap

_NAME_ADDR_SUFFIX = re.compile(r'^(.*_FUN_)([0-9a-fA-F]{6,16})$')

_DEFAULT_FUN_NAME = re.compile(r'^FUN_[0-9a-fA-F]+$')


def retarget_name(name, entry):
    """Rewrite a trailing _FUN_<hex> suffix to match `entry`.

    The project's naming convention embeds the entry address, so a boundary fix
    that moves the entry must move the suffix too - otherwise the exporter (which
    takes the address from the *name*, not the entry) emits a file whose name
    disagrees with its own `// Address:` line.

    Returns (name, changed).
    """
    m = _NAME_ADDR_SUFFIX.match(name)
    if not m:
        return name, False
    old_hex = m.group(2)
    new_hex = "%0*x" % (len(old_hex), entry.getOffset())
    if new_hex.lower() == old_hex.lower():
        return name, False
    return m.group(1) + new_hex, True


def restore_function(nf, snap):
    """Re-apply a snapshot onto a freshly-rebuilt function.

    Returns (problems, renamed_to_or_None).
    """
    from ghidra.program.model.listing import Function
    from ghidra.program.model.symbol import SourceType
    from java.util import ArrayList

    problems = list(snap.get("capture_errors", []))
    if nf is None:
        return problems + ["function was not recreated"], None

    try:
        if snap["namespace"] is not None:
            nf.setParentNamespace(snap["namespace"])
    except java_error() as e:
        problems.append("namespace: %s" % e)

    renamed_to = None
    try:
        if _DEFAULT_FUN_NAME.match(snap["name"]):
            # Ghidra's own default name; it already re-derived one at the new
            # entry. Restoring the stale address-name would be actively wrong.
            pass
        else:
            new_name, changed = retarget_name(snap["name"], nf.getEntryPoint())
            nf.setName(new_name, SourceType.USER_DEFINED)
            if changed:
                renamed_to = new_name
    except java_error() as e:
        problems.append("name: %s" % e)

    try:
        plist = ArrayList()
        for p in snap["params"]:
            plist.add(p)
        update_type = (Function.FunctionUpdateType.CUSTOM_STORAGE
                       if snap["custom_storage"]
                       else Function.FunctionUpdateType.DYNAMIC_STORAGE_FORMAL_PARAMS)
        nf.updateFunction(snap["convention"], snap["ret"], plist,
                          update_type, True, SourceType.USER_DEFINED)
    except java_error() as e:
        problems.append("signature: %s" % e)

    for flag, setter in (("varargs", "setVarArgs"), ("noreturn", "setNoReturn")):
        try:
            if snap[flag]:
                getattr(nf, setter)(True)
        except java_error() as e:
            problems.append("%s: %s" % (flag, e))

    for lv in snap["locals"]:
        try:
            nf.addLocalVariable(lv, SourceType.USER_DEFINED)
        except java_error() as e:
            problems.append("local %s: %s" % (lv.getName(), e))

    for key, setter in (("comment", "setComment"),
                        ("repeatable_comment", "setRepeatableComment")):
        try:
            if snap[key]:
                getattr(nf, setter)(snap[key])
        except java_error() as e:
            problems.append("%s: %s" % (key, e))

    return problems, renamed_to


def clear_vacated_symbol(program, addr, old_name):
    """Delete the label `removeFunction()` leaves behind at a vacated entry.

    Ghidra demotes a removed function's symbol to a plain global label rather
    than deleting it, so a boundary fix would otherwise leave a phantom symbol
    named for the old address sitting in (usually) alignment padding - it shows
    up in exported symbols_label buckets marked importable.

    Matches by exact name so genuine `LAB_*` / jump-target labels at the same
    address are untouched. Returns the number of symbols deleted.
    """
    from ghidra.program.model.symbol import SymbolType

    deleted = 0
    try:
        for sym in program.getSymbolTable().getSymbols(addr):
            if sym.getName() != old_name:
                continue
            if sym.getSymbolType() == SymbolType.FUNCTION:
                continue  # a live function still owns this - leave it alone
            if sym.delete():
                deleted += 1
    except java_error() as e:
        print("      WARN: could not clear stale symbol at %s: %s" % (addr, e))
    return deleted
