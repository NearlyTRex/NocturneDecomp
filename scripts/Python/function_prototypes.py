"""Building a function's prototype from type names, and telling whether it can be read back."""

import re

from ghidra_session import java_error

_ARRAY_RE = re.compile(r"^(.*?)\s*\[(\d+)\]$")


def resolve_type(dtm, text, cache):
    """A type string from the source build -> a data type in the target's DTM.

    Types are transferred by name, so a name the target has never heard of
    resolves to nothing and the whole signature is abandoned rather than
    guessed at: a parameter silently typed `undefined4` looks like a real
    answer and is not one.

    Pointer and array suffixes are peeled off and rebuilt around the base type,
    which is what lets `CDemonActor*` transfer even when the pointer type
    itself was never created in the target.
    """
    if text is None:
        return None
    text = text.strip()
    if not text:
        return None
    if text in cache:
        return cache[text]

    from ghidra.program.model.data import ArrayDataType, PointerDataType

    rest, stars = text, 0
    while rest.endswith("*"):
        stars += 1
        rest = rest[:-1].strip()

    count = None
    m = _ARRAY_RE.match(rest)
    if m:
        rest, count = m.group(1).strip(), int(m.group(2))

    found = dtm.getDataType("/" + rest)
    if found is None:
        from java.util import ArrayList
        matches = ArrayList()
        dtm.findDataTypes(rest, matches)
        found = matches.get(0) if not matches.isEmpty() else None
    if found is None:
        cache[text] = None
        return None

    dt = found
    if count is not None:
        dt = ArrayDataType(dt, count, dt.getLength())
    for _ in range(stars):
        dt = PointerDataType(dt, dtm)
    cache[text] = dt
    return dt


def type_resolver(program):
    """resolve(text) -> data type or None, for one program; see resolve_type."""
    dtm = program.getDataTypeManager()
    cache = {}
    return lambda text: resolve_type(dtm, text, cache)


def build_signature(dtm, func, spec, cache):
    """(return type, [ParameterImpl]) for `spec`, or None if anything is unknown.

    All-or-nothing on purpose. A partially applied prototype -- correct return
    type, two of four parameters -- is harder to spot and harder to trust than
    one that was never applied.
    """
    from ghidra.program.model.listing import (ParameterImpl,
                                              ReturnParameterImpl)
    from java.util import ArrayList

    ret = resolve_type(dtm, spec.get("ret"), cache)
    if ret is None:
        return None

    # Java collections, not Python ones: updateFunction resolves against
    # java.util.List and will not accept a list literal.
    params = ArrayList()
    for i, p in enumerate(spec.get("params") or []):
        dt = resolve_type(dtm, p.get("type"), cache)
        if dt is None:
            return None
        name = p.get("name") or ("param_%d" % (i + 1))
        params.add(ParameterImpl(name, dt, func.getProgram()))
    return ReturnParameterImpl(ret, func.getProgram()), params


def signature_readable(func):
    """Can the function's own prototype still be enumerated?

    Half-assigned storage does not fail at write time -- it fails for every
    reader afterwards. Checking here keeps that blast radius to the one
    function instead of the next export.
    """
    try:
        rt = func.getReturnType()
        if rt is not None:
            rt.getName()
        for p in func.getParameters():
            p.getName()
            p.getDataType().getName()
            p.getVariableStorage()
        func.getSignature()
        return True
    except java_error():
        return False


def make_readable(func):
    """Best-effort return to a state later passes can enumerate."""
    from ghidra.program.model.symbol import SourceType
    from ghidra.program.model.listing import Function, ReturnParameterImpl
    from ghidra.program.model.data import Undefined4DataType
    from java.util import ArrayList

    def strip_prototype():
        # An un-annotated function is a known quantity; a throwing one poisons
        # every tool that walks the program.
        func.updateFunction(
            None, ReturnParameterImpl(Undefined4DataType(), func.getProgram()),
            ArrayList(), Function.FunctionUpdateType.DYNAMIC_STORAGE_FORMAL_PARAMS,
            True, SourceType.ANALYSIS)

    for repair in (lambda: func.setCustomVariableStorage(False), strip_prototype):
        try:
            repair()
        except java_error() as error:
            print("  could not repair %s: %s" % (func.getName(), error))
        if signature_readable(func):
            return True
    return False


def _undefined(data_type):
    return data_type is None or str(data_type.getName()).startswith("undefined")


def prototype_typed(func):
    """Does the function declare parameters, every one typed, and a typed return?"""
    params = list(func.getParameters())
    return bool(params) and not _undefined(func.getReturnType()) \
        and not any(_undefined(p.getDataType()) for p in params)


def _type_text(text):
    return (text or "").replace(" ", "")


def prototype_matches(func, conv, spec):
    """Does the function already carry this convention, return and parameter types?"""
    if not spec or (conv and func.getCallingConventionName() != conv):
        return False
    params = list(func.getParameters())
    want = spec.get("params") or []
    ret = func.getReturnType()
    return (len(params) == len(want)
            and ret is not None and _type_text(ret.getName()) == _type_text(spec.get("ret"))
            and all(_type_text(p.getDataType().getName()) == _type_text(w.get("type"))
                    for p, w in zip(params, want)))
