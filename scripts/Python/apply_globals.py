"""Define the globals infer_globals plans in a Ghidra program.

infer_globals.py --apply runs this; see there for what a plan may replace.
"""

import logging
import re

from ghidra_annotations.util.log import setup_logging
from ghidra_session import java_error, open_program, save
from global_evidence import CONFIDENCE, STRING_TYPES
from program_layout import is_undefined_type

# element, outermost dimension, the remaining dimensions
OUTER_DIMENSION = re.compile(r"^([^\[]*)\[(\d+)\]((?:\[\d+\])*)$")


def resolve_type(name, dtm, by_name, types):
    """A Ghidra DataType for a candidate type name, or None."""
    if name == "string":
        return types["string"]
    m = OUTER_DIMENSION.match(name)
    if m:
        # C order, as Ghidra names them: int[3][15] is 3 of int[15]
        inner = resolve_type(m.group(1) + m.group(3), dtm, by_name, types)
        return types["array"](inner, int(m.group(2)), inner.getLength()) if inner is not None else None
    if name.endswith("*"):
        inner = name[:-1]
        if inner == "code":
            return types["pointer"](None, dtm)
        target = resolve_type(inner, dtm, by_name, types)
        return types["pointer"](target, dtm) if target is not None else None
    if name == "pointer":
        return types["pointer"](None, dtm)
    if name in types["builtins"]:
        return types["builtins"][name]
    return by_name.get(name)


def live_blocker(listing, addr, end, clearing, undefined, address_set):
    """The defined datum in [addr, end] that would stop createData, or None.

    Undefined data (what auto-analysis leaves at a reference) and the strings
    this run clears do not count."""
    d = listing.getDefinedDataContaining(addr)
    found = [d] if d is not None else []
    found += list(listing.getDefinedData(address_set(addr, end), True))
    lo, hi = addr.getOffset(), end.getOffset()
    for d in found:
        start = d.getMinAddress().getOffset()
        if start > hi or start + d.getLength() <= lo:
            continue
        if undefined(d.getDataType()) or start in clearing:
            continue
        return d
    return None


def clear_placeholders(listing, span):
    """Clear the data that reaches into an address range. Auto-analysis placeholders
    (undefinedN, and `undefined1 *` pointers it makes at relocations) are all that
    live_blocker let through; createData clears only the former."""
    first, last = span.getMinAddress().getOffset(), span.getMaxAddress().getOffset()
    held = [d for d in listing.getDefinedData(span, True)
            if d.getMinAddress().getOffset() <= last
            and d.getMinAddress().getOffset() + d.getLength() > first]
    for d in held:
        listing.clearCodeUnits(d.getMinAddress(), d.getMaxAddress(), False)


def shape_of(row):
    """A candidate's type as the report writes it, an array with its count."""
    return "%s[%d]" % (row["type"], row["count"]) if row["count"] else row["type"]


def ghidra_types():
    """The Ghidra types and type constructors resolve_type builds from."""
    from ghidra.program.model.data import (ArrayDataType, ByteDataType, CharDataType, DoubleDataType,
                                           Float10DataType, FloatDataType, IntegerDataType,
                                           LongLongDataType, PointerDataType, QWordDataType, ShortDataType,
                                           TerminatedStringDataType, UnsignedCharDataType,
                                           UnsignedIntegerDataType, UnsignedLongLongDataType,
                                           UnsignedShortDataType, WideCharDataType)
    builtins = {"byte": ByteDataType, "char": CharDataType, "uchar": UnsignedCharDataType,
                "short": ShortDataType, "ushort": UnsignedShortDataType, "int": IntegerDataType,
                "uint": UnsignedIntegerDataType, "float": FloatDataType, "double": DoubleDataType,
                "float10": Float10DataType, "longlong": LongLongDataType,
                "ulonglong": UnsignedLongLongDataType, "qword": QWordDataType, "wchar_t": WideCharDataType}
    return {"builtins": {name: cls.dataType for name, cls in builtins.items()},
            "string": TerminatedStringDataType.dataType, "pointer": PointerDataType, "array": ArrayDataType}


class PlanApplier:
    """Checks a plan's rows against an open program and, with `apply`, writes them."""

    def __init__(self, program, apply):
        self.program = program
        self.apply = apply
        self.types = ghidra_types()
        self.dtm = program.getDataTypeManager()
        self.by_name = {}
        for dt in self.dtm.getAllDataTypes():
            self.by_name.setdefault(dt.getName(), dt)
        self.listing = program.getListing()
        self.symbols = program.getSymbolTable()
        self.clearing = set()       # start offsets of the definitions this run clears

    def address(self, row):
        return self.program.getAddressFactory().getDefaultAddressSpace().getAddress(int(row["start"], 16))

    def unchanged(self, row, addr):
        """Is the definition at `addr` still the one the plan lists?"""
        d = self.listing.getDefinedDataAt(addr)
        if d is None or d.getLength() != row["size"]:
            return False
        if row["type"] in STRING_TYPES:
            return "string" in d.getDataType().getName().lower()
        return row.get("label") in [s.getName() for s in self.symbols.getSymbols(addr) if not s.isDynamic()]

    def replace(self, row):
        """Clear a definition the plan replaces, its old label with it, as Create or Replace String does."""
        addr = self.address(row)
        if not self.unchanged(row, addr):
            return "changed since export, left alone"
        self.clearing.add(addr.getOffset())
        if not self.apply:
            return "would clear"
        self.listing.clearCodeUnits(addr, addr.add(row["size"] - 1), False)
        is_string = row["type"] in STRING_TYPES
        for sym in list(self.symbols.getSymbols(addr)):
            if not sym.isDynamic() and (sym.getName().startswith("s_") if is_string
                                        else sym.getName() == row.get("label")):
                self.symbols.removeSymbolSpecial(sym)
        return "cleared"

    def define(self, row):
        """Define a candidate, or say what stops it."""
        from ghidra.program.model.address import AddressSet
        from ghidra.program.model.data import Undefined
        dt = resolve_type(row["type"], self.dtm, self.by_name, self.types)
        if dt is None:
            return "type not in the program"
        if row["count"]:
            dt = self.types["array"](dt, row["count"], dt.getLength())
        addr = self.address(row)
        size = dt.getLength() if row["type"] != "string" else row["size"]
        d = live_blocker(self.listing, addr, addr.add(size - 1), self.clearing,
                         lambda t: Undefined.isUndefined(t) or is_undefined_type(t.getName()), AddressSet)
        if d is not None:
            return "blocked by %s at %s" % (d.getDataType().getName(), d.getMinAddress())
        if not self.apply:
            return "would define"
        clear_placeholders(self.listing, AddressSet(addr, addr.add(size - 1)))
        return self.create(addr, dt, size)

    def create(self, addr, dt, size):
        from ghidra.program.model.data import DataUtilities
        from ghidra_annotations.util.label import create_label_for_data
        try:
            data = DataUtilities.createData(self.program, addr, dt, size, False,
                                            DataUtilities.ClearDataMode.CLEAR_ALL_UNDEFINED_CONFLICT_DATA)
        except java_error() as exc:  # anything Ghidra still refuses is reported, not fatal
            return "refused: %s" % str(exc).rsplit(":", maxsplit=1)[-1].strip()
        # Shift+L / Shift+K naming; an existing user label is kept
        labelled = create_label_for_data(self.program, data, self.program.getGlobalNamespace())
        return "defined, labelled" if labelled else "defined"

    def rows(self, doc, min_confidence, replace):
        """[(start, shape, outcome)] of the plan, the replaced definitions first."""
        out = []
        for row in doc["replaced_definitions"]:
            is_string = row["type"] in STRING_TYPES
            if ("strings" if is_string else "auto") in replace:
                out.append((row["start"], "string" if is_string else row["type"], self.replace(row)))
        rank = CONFIDENCE.index(min_confidence)
        for row in doc["candidates"]:
            sure = CONFIDENCE.index(row["confidence"]) <= rank
            out.append((row["start"], shape_of(row), self.define(row) if sure else "below --min-confidence"))
        return out


def apply_plan(target, doc, min_confidence="medium", apply=False, replace=()):
    """Check every candidate against the live program; with `apply`, define it.

    `target` is the (project folder, project name, program name). `replace` names
    the kinds of definition the plan may clear: "strings", "auto" (labelled by
    an earlier analysis).

    Returns [(start, shape, outcome)]. Without `apply` nothing is written: each
    row says what would happen -- "would define", "would clear", or the live
    datum that blocks it (the export may be older than the program)."""
    with open_program(*target) as p:
        # the label tools log through this; warnings only, not one line per label
        setup_logging(name="infer_globals", level=logging.WARNING)
        tx = p.startTransaction("infer_globals")
        ok = False
        try:
            rows = PlanApplier(p, apply).rows(doc, min_confidence, replace)
            ok = True
        finally:
            p.endTransaction(tx, ok and apply)   # a dry run always rolls back
        if apply:
            save(p)
    return rows
