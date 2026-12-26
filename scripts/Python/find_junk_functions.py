#!/usr/bin/env python3
"""Find functions that are not real code: no-ops, padding, misaligned decodes.

Auto-analysis and boundary-repair passes both create functions that never
existed. They are cheap to leave in place and expensive to keep: each one is a
name a sibling mapping can transfer onto nothing, an entry in every coverage
count, and a false neighbour for any analysis that reasons about layout order.

Deciding what is junk needs three things at once, which is why this is not a
grep:

  the bytes      a body that decodes to nothing but no-ops, or to a single
                 instruction that swallows an address as an immediate -- the
                 signature of a decode that started at the wrong offset
  the references nothing calls it, and nothing points at it
  the mapping    the sibling build has no counterpart for it

A function failing all three is safe to delete. One that fails only the first
is usually real: `RET`-only bodies are empty virtual overrides, and a function
ending in a call to a fatal-error handler legitimately never returns.

**Not every non-terminating function is junk.** Watcom emits assert stubs that
store `__FILE__`/`__LINE__` into a fixed slot pair and then tail-call the error
handler; the trailing `lea eax,[eax]` / `nop` is alignment padding. Those are
detected and excluded rather than reported, because there are enough of them to
bury the real findings.

Nothing is modified here. Feed the addresses to delete_function.py.

Usage:
    find_junk_functions.py                          # nocturne.exe, report
    find_junk_functions.py --program nocedit.exe
    find_junk_functions.py --mapping verified.json  # also require "unmatched"
    find_junk_functions.py --addresses-only         # for delete_function.py
"""

import argparse
import json
import re
from collections import Counter, defaultdict
from typing import NamedTuple

from capstone import Cs, CS_ARCH_X86, CS_MODE_32


import sibling_match as sm  # noqa: E402

_MD = Cs(CS_ARCH_X86, CS_MODE_32)

# Any hex number in an operand, bare or inside a memory reference
_HEX_RE = re.compile(r'0x[0-9a-f]+')

# Instructions that end a flow of control. A body whose last instruction is not
# one of these either falls through or was cut short.
TERMINATORS = frozenset(("ret", "retf", "jmp", "iret", "iretd", "int3", "ud2"))

# Single-instruction bodies this small are alignment filler far more often than
# they are code.
TINY_BYTES = 8


def is_noop(ins):
    """Multi-byte NOP idioms: Watcom pads with these, not just 0x90."""
    if ins.mnemonic in ("nop", "int3"):
        return True
    ops = [o.strip() for o in ins.op_str.split(",")]
    if len(ops) != 2:
        return False
    if ins.mnemonic in ("mov", "xchg") and ops[0] == ops[1]:
        return True
    if ins.mnemonic == "lea":
        packed = ops[1].replace(" ", "")
        return packed in ("[%s]" % ops[0], "[%s+0]" % ops[0])
    return False


def decode(image, func):
    """Instructions of a function's own body, or None if unreadable.

    Cave fragments are excluded: they are annotation scaffolding attached to
    whichever function borrowed the space, not that function's code.
    """
    out = []
    for b in sorted(func.get("body") or [], key=lambda b: b["start"]):
        start, end = int(b["start"], 16), int(b["end"], 16)
        if image.in_cave(start):
            continue
        off = image.va2off(start)
        if off is None:
            return None
        out.extend(_MD.disasm(image.data[off:off + (end - start + 1)], start))
    return out


def falls_into_ret(image, ins, entries):
    """Does this function end by falling into the next function's `RET`?

    Watcom tail-merges: when a function's epilogue would be a bare `RET` and
    the next function starts with one, it simply omits its own and runs on into
    the neighbour's. The function is complete and correct despite having no
    terminator of its own, so this is not a defect and must not be reported as
    one.

    Alignment padding may sit between the two, so no-ops are stepped over
    before looking for the neighbour.
    """
    pos = ins[-1].address + ins[-1].size
    for _ in range(16):                       # bounded: padding runs are short
        nxt = entries.get(pos)
        if nxt is not None:
            first = decode(image, nxt)
            return bool(first) and first[0].mnemonic == "ret"
        off = image.va2off(pos)
        if off is None:
            return False
        stepped = next(_MD.disasm(image.data[off:off + 16], pos), None)
        if stepped is None or not is_noop(stepped):
            return False
        pos += stepped.size
    return False


def is_assert_stub(ins):
    """A `__FILE__`/`__LINE__` store followed by a call that never returns.

    Watcom's assert/fatal paths write the source file and line into a fixed
    pair of globals and then call the handler, so the function has no `RET` and
    is nonetheless entirely real. `extract_line_pins.py` recovers those same
    slots; here only the shape matters, not which slot it is.
    """
    if not any(i.mnemonic == "call" for i in ins):
        return False
    stores = [i for i in ins
              if i.mnemonic == "mov" and i.op_str.startswith("dword ptr [0x")]
    return len(stores) >= 2


def _spelled(instructions):
    return " ; ".join(("%s %s" % (i.mnemonic, i.op_str)).strip() for i in instructions)


def _junk_kind(image, ins):
    """What makes the decoded body no function, None when nothing in it does."""
    if all(i.mnemonic in ("nop", "int3") for i in ins):
        return "PADDING"
    body = [i for i in ins if i.mnemonic != "ret"]
    if body and all(is_noop(i) for i in body):
        return "NOOP"
    # One instruction, no terminator, tiny, and its operand is an address in
    # this image: the decoder almost certainly started mid-instruction.
    if len(ins) == 1 and ins[0].mnemonic not in TERMINATORS and ins[0].size <= TINY_BYTES:
        mapped = any(image.is_mapped_va(int(h, 16)) for h in _HEX_RE.findall(ins[0].op_str))
        return "MISALIGNED" if mapped else "STUB"
    return None


def _open_tail(image, ins, entries):
    """The last instructions of a body that runs off its end, None when it does not."""
    if ins[-1].mnemonic in TERMINATORS or is_assert_stub(ins) or falls_into_ret(image, ins, entries):
        return None
    # Some instruction is neither a no-op nor a RET, or it was a NOOP body,
    # so stepping back over trailing padding always stops on one.
    k = len(ins)
    while is_noop(ins[k - 1]):
        k -= 1
    return None if ins[k - 1].mnemonic in TERMINATORS else _spelled(ins[max(0, k - 2):k])


def classify(image, func, refs, entries):
    nrefs = refs.get(int(func["addr"], 16), 0)
    # An import thunk is real by definition, and the export records its body as
    # one byte, which decodes to nothing: without this nocedit's ~170 thunks,
    # which game code reaches through the IAT pointers and so never references,
    # came out EMPTY and unreferenced -- deletion candidates.
    if func.get("thunk"):
        return "THUNK", nrefs, ""

    ins = decode(image, func)
    if ins is None:
        return "UNREADABLE", nrefs, ""
    if not ins:
        return "EMPTY", nrefs, "no decodable instruction"

    kind = _junk_kind(image, ins)
    if kind:
        return kind, nrefs, _spelled(ins[:4])
    tail = _open_tail(image, ins, entries)
    return ("OK", nrefs, "") if tail is None else ("FALLS_THROUGH", nrefs, tail)


# Verdicts where the bytes alone are damning; the reference and mapping checks
# decide whether it is safe to act on.
JUNK = ("EMPTY", "PADDING", "NOOP", "MISALIGNED", "STUB", "UNREADABLE")


class Row(NamedTuple):
    """A graded function."""
    addr: str
    name: str
    refs: int
    matched: bool
    text: str

    @property
    def is_unused(self):
        """Neither referenced nor matched: safe to delete, when its body is junk."""
        return self.refs == 0 and not self.matched


def reference_counts(xrefs):
    """Address -> how many references it has."""
    refs = Counter()
    for x in xrefs:
        try:
            refs[int(x["to"], 16)] += 1
        except ValueError:
            continue                          # a stack reference, Stack[0x4]
    return refs


def matched_functions(mapping_path):
    """The target's functions a mapping pairs, none without a mapping."""
    if not mapping_path:
        return set()
    with open(mapping_path, encoding="utf-8") as fh:
        return {p["b"].lower() for p in json.load(fh).get("pairs", [])}


def grade(image, matched):
    """Verdict -> the Row of each function that has it."""
    refs = reference_counts(image.xrefs)
    entries = {int(f["addr"], 16): f for f in image.functions}
    rows = defaultdict(list)
    for f in image.functions:
        addr = f["addr"].lower()
        verdict, nrefs, text = classify(image, f, refs, entries)
        rows[verdict].append(Row(addr, f.get("name", ""), nrefs, addr in matched, text))
    return rows


def print_verdict(verdict, rows, shown):
    print("\n===== %s (%d, showing %d) =====" % (verdict, len(rows), len(shown)))
    for row in sorted(shown):
        print("  %s  refs=%-4d matched=%-5s %s" % (row.addr, row.refs, row.matched, row.name[:44]))
        if row.text:
            print("        %s" % row.text[:88])


def print_report(program, rows, safe, include_referenced):
    print("%s: %d functions" % (program, sum(map(len, rows.values()))))
    print("\nbody classification:")
    for verdict, found in sorted(rows.items(), key=lambda kv: -len(kv[1])):
        print("  %-16s %d" % (verdict, len(found)))

    for verdict in JUNK + ("FALLS_THROUGH",):
        found = rows.get(verdict, [])
        shown = [r for r in found
                 if include_referenced or verdict == "FALLS_THROUGH" or r.is_unused]
        if shown:
            print_verdict(verdict, found, shown)

    print("\n%d junk-shaped functions have no references and no sibling match."
          % len(safe))
    if safe:
        print("Those are the deletion candidates; re-run with --addresses-only "
              "to feed delete_function.py.")


def main(argv=None):
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--program", default="nocturne.exe")
    ap.add_argument("--mapping", help="mapping JSON; matched functions are spared")
    ap.add_argument("--include-referenced", action="store_true",
                    help="also report junk-shaped functions that have references")
    ap.add_argument("--addresses-only", action="store_true",
                    help="print bare addresses, for delete_function.py")
    args = ap.parse_args(argv)

    rows = grade(sm.Image(args.program), matched_functions(args.mapping))
    safe = sorted(row for verdict in JUNK for row in rows.get(verdict, []) if row.is_unused)
    if args.addresses_only:
        for row in safe:
            print(row.addr)
        return
    print_report(args.program, rows, safe, args.include_referenced)


if __name__ == "__main__":
    main()
