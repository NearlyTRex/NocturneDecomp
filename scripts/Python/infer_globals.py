#!/usr/bin/env python3
"""Infer the globals a program has not defined yet: where each starts, its type, and
whether it is an array and how long.

Reads the PE bytes and the exported annotations; no Ghidra unless --apply.

Every absolute address in code carries a base relocation, so the .reloc table says
exactly which operands are addresses -- immediates that merely look like one (a
size, a colour) are never mistaken for globals, and an address loaded with
`MOV reg,imm32`, which Ghidra makes no reference for, is still seen. Each function
body is decoded with capstone and every relocated operand that lands in a data
block (initialised data, .bss, or the RUNTIME_HEAP block that holds the rest of
.bss) becomes evidence:

  access      `[G]` read or written with an operand size: FPU loads and stores say
              float/double, FILD/FIST say a sized integer, MOVSX/MOVZX the sign
  indexed     `[reg*scale + G]`: an array at G with elements of `scale` bytes
  based       `[reg + G]`: an aggregate at G reached through a computed offset
  pointer     a value loaded from G that is then dereferenced, called through, or
              stored there from a relocated address (a code target is a function
              pointer)
  argument    G (or a value loaded from G) handed to a function whose prototype
              types that parameter: `char *` makes the bytes at G a string, `CGame *`
              makes G a CGame. A pointer a call returned and that is stored to G
              types G the same way.
  end marker  `CMP reg, G+N`: a pointer walk over an array that ends at G+N
  table       consecutive relocated dwords inside initialised data: an array of
              string, function or data pointers
  sibling     --reference: functions the sibling mapping pairs with the reference
              program are aligned instruction by instruction, and each address the
              target uses is matched to the reference's defined global at the same
              operand. The reference's type and element count carry over. A type
              the target lacks is sized from the reference, so a plan made right
              after importing the type is correct before the next export; --apply
              reports "type not in the program" for one never imported.

Evidence is merged into candidate objects, strongest source first, and an object
only claims bytes no stronger object or existing definition holds. An array runs
from its base over every later address that reads like one of its elements, and
stops at the next address that does not -- or at an end marker, which is exact.

Output: annotations/<program>/reports/inferred_globals.{txt,json}. Each candidate
has its range, type, element count, confidence, the evidence behind it and an
automatic name `g_<type>_<address>` (strings keep Ghidra's own `s_` label).

    python3 scripts/Python/infer_globals.py --program bw1.exe --reference nocedit.exe
    python3 scripts/Python/infer_globals.py --program bw1.exe --reference nocedit.exe \\
        --project projects --project-name NocturneEdit --apply [--min-confidence high]

--apply defines the data and labels in the Ghidra program. It only replaces
undefined data; a defined type goes only when the plan lists it as replaced and
the matching flag is given: --replace-strings for an auto-created string,
--replace-auto for a global whose label is still the automatic `g_<TYPE>_<addr>`
that a high-confidence reference object covers (a folded ±N piece of it, or the
object itself mis-sized). Snapshot the project first.

#@author NearlyTRex
#@category Annotations
"""

import argparse
import bisect
import json
import os
import re
import struct
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field

import sibling_match as sm
import command_line
from apply_globals import apply_plan, shape_of
from global_evidence import (
    ARRAY_TYPE, BUILTIN_SIZES, CONFIDENCE, STRING_TYPES, Program, Scanner, pointer_tables, sibling_evidence
)

PLAIN_BY_SIZE = {1: "byte", 2: "short", 4: "int", 8: "qword"}


# --------------------------------------------------------------------------
# Inference
# --------------------------------------------------------------------------

@dataclass(eq=False)
class Candidate:
    """A global to define: what it is, and how sure the evidence makes it."""
    start: int
    type: str
    # Elements, for an array
    count: int | None
    size: int
    confidence: str
    # How many observations each kind of evidence gave
    sources: dict
    note: str | None = None
    bounded: str | None = field(default=None, init=False)
    # A string's text, for its label
    text: str | None = field(default=None, init=False)

    @property
    def end(self):
        return self.start + self.size

    def name(self, text=None):
        """The label --apply will create: Create or Replace String's (Shift+L)
        `s_<text>_<address>` for a string, Create Data Label's (Shift+K)
        `g_<TYPE>_<address>` for the rest. --apply creates it with those tools'
        own code; this is the preview."""
        if self.type == "string":
            return c_identifier("s_%s_%08x" % (string_label_text(text or ""), self.start))
        return c_identifier("g_%s_%08x" % (label_type_name(self.type, self.count), self.start))

    def as_json(self, existing_name=None):
        return {"start": "%08x" % self.start, "end": "%08x" % (self.end - 1), "size": self.size,
                "type": self.type, "count": self.count, "bounded": self.bounded,
                "confidence": self.confidence, "sources": self.sources,
                "name": existing_name or self.name(self.text), "keeps_name": bool(existing_name),
                "note": self.note}


# Mirrors of ghidra_annotations.util.string's normalize_string_name and
# sanitize_c_identifier, which cannot be imported without Ghidra; the tests hold
# them equal to the originals.
CPP_KEYWORDS = frozenset((
    "this", "class", "struct", "union", "enum", "virtual", "public", "private", "protected", "friend",
    "operator", "new", "delete", "template", "typename", "namespace", "using", "try", "catch", "throw",
    "const", "volatile", "mutable", "static", "extern", "register", "auto", "inline", "explicit",
    "export", "true", "false", "nullptr", "bool", "char", "short", "int", "long", "float", "double",
    "void", "signed", "unsigned", "wchar_t", "char16_t", "char32_t", "if", "else", "switch", "case",
    "default", "for", "while", "do", "break", "continue", "return", "goto", "sizeof", "alignof",
    "decltype", "typeid", "static_cast", "dynamic_cast", "const_cast", "reinterpret_cast", "and",
    "and_eq", "bitand", "bitor", "compl", "not", "not_eq", "or", "or_eq", "xor", "xor_eq", "asm",
    "constexpr", "noexcept", "static_assert", "thread_local"))


def string_label_text(text, max_length=24):
    """normalize_string_name: the `<text>` part of a string's `s_<text>_<address>`."""
    text = re.sub(r"_+", "_", re.sub(r"[^0-9a-zA-Z]", "_", text)).strip("_") or "anon"
    if text[0].isdigit():
        text = "s_" + text
    return text[:max_length]


def c_identifier(name):
    """sanitize_c_identifier: a legal C/C++ identifier."""
    s = re.sub(r"[^a-zA-Z0-9_]", "_", name)
    lead = len(s) - len(s.lstrip("_"))
    s = (s[:lead] + re.sub(r"_+", "_", s[lead:])).rstrip("_")
    if not s:
        return "unnamed"
    if s[0].isdigit():
        s = "_" + s
    return "_" + s if s in CPP_KEYWORDS else s


def label_type_name(type_name, count):
    """ghidra_annotations.util.label.get_data_label_type_name for a candidate type.

    Built-ins are uppercased, every pointer level adds `_PTR` (a pointer with no
    target is just `PTR`) and an array adds `_ARRAY`."""
    suffixes = ["ARRAY"] if count else []
    t = type_name
    m = ARRAY_TYPE.match(t)
    while m:
        suffixes.insert(0, "ARRAY")
        t = m.group(1)
        m = ARRAY_TYPE.match(t)
    if t in ("pointer", "code*"):
        # nothing left to peel: label.py joins the suffixes as collected, outermost first
        return "_".join(suffixes + ["PTR"])
    while t.endswith("*"):
        suffixes.insert(0, "PTR")
        t = t[:-1]
    base = re.sub(r"_+", "_", re.sub(r"[^0-9a-zA-Z]", "_", t)).strip("_")
    if t in BUILTIN_SIZES:
        base = base.upper()
    return "_".join([base] + suffixes)[:40]


def vote_type(evs):
    """The most common non-None type among evidence, or None."""
    c = Counter(e.type for e in evs if e.type)
    return c.most_common(1)[0][0] if c else None


def scalar_type(evs):
    """Type of a directly accessed scalar from its accesses."""
    typed = vote_type(evs)
    if typed:
        return typed
    sizes = Counter(e.size for e in evs if e.size)
    size = sizes.most_common(1)[0][0] if sizes else 4
    return PLAIN_BY_SIZE.get(size, "int")


class Inferrer:
    """Merges evidence into non-overlapping candidates."""

    def __init__(self, program, evidence, max_array=0x100000, ref_shapes=None):
        self.p = program
        self.ref_shapes = ref_shapes or {}
        self.by_addr = defaultdict(list)
        for e in evidence:
            self.by_addr[e.addr].append(e)
        self.sorted_keys = sorted(self.by_addr)
        self.max_array = max_array
        self.placed = []          # sorted [(start, end)]
        self.candidates = []
        self.conflicts = []
        self.already_defined = 0
        self.folded = 0
        self.sibling_keys = sorted(a for a, evs in self.by_addr.items() if any(e.source == "sibling" for e in evs))

    def foreign_object_inside(self, start, end, refs):
        """A reference object other than `refs` mapped to start inside (start, end)?

        The reference's objects are disjoint there, so one landing inside this
        object means this build laid them out differently (bw1 has 7 graphics
        menu buffers where nocedit has 9, and the tables after them sit 512
        bytes earlier): the reference's extent does not hold here."""
        i = bisect.bisect_right(self.sibling_keys, start)
        while i < len(self.sibling_keys) and self.sibling_keys[i] < end:
            if any(e.source == "sibling" and e.ref and e.ref[0] not in refs
                   for e in self.by_addr[self.sibling_keys[i]]):
                return True
            i += 1
        return False

    # occupancy ----------------------------------------------------------
    def blocker(self, start, end):
        """Why [start, end) cannot be defined, or None if it can."""
        if self.p.block_of(start) is None or self.p.block_of(end - 1) != self.p.block_of(start):
            return "crosses a block boundary"
        nd = self.p.next_defined(start)
        if nd is not None and nd < end:
            d = self.p.defined_at(nd)
            return "existing %s at %08x" % (d[2], d[0])
        i = bisect.bisect_right(self.placed, (start, float("inf")))
        if i < len(self.placed) and self.placed[i][0] < end:
            return "candidate at %08x" % self.placed[i][0]
        return None

    def wrong_extent(self, cand, defined):
        """Did an earlier run define this reference object with another size?"""
        start, size = defined[:2]
        return (start == cand.start and size != cand.size and self.p.is_auto_label(start)
                and cand.confidence == "high" and (cand.note or "").startswith("reference:"))

    def place(self, cand):
        d = self.p.defined_at(cand.start)
        if d is not None:
            if self.wrong_extent(cand, d):
                cand.note += "; blocked by existing %s at %08x" % (d[2], d[0])
                self.conflicts.append(cand)
            else:
                self.already_defined += 1
            return False
        i = bisect.bisect_right(self.placed, (cand.start, float("inf")))
        if i and self.placed[i - 1][1] > cand.start:
            return False          # inside an object a stronger source placed
        why = "empty" if cand.size <= 0 else self.blocker(cand.start, cand.end)
        if why:
            cand.note = "%s; blocked by %s" % (cand.note, why) if cand.note else "blocked by " + why
            self.conflicts.append(cand)
            return False
        bisect.insort(self.placed, (cand.start, cand.end))
        self.candidates.append(cand)
        return True

    def next_start(self, after):
        """The next address with evidence of its own beginning, after `after`."""
        keys = self.sorted_keys
        i = bisect.bisect_right(keys, after)
        return keys[i] if i < len(keys) else None

    # passes -------------------------------------------------------------
    def run(self):
        self.place_siblings()
        self.place_strings()
        self.place_tables()
        self.place_arguments()
        self.place_arrays()
        self.place_scalars()
        self.candidates.sort(key=lambda c: c.start)
        return self.candidates

    def sources(self, evs):
        return dict(Counter(e.source for e in evs))

    def place_siblings(self):
        for addr in self.sorted_keys:
            evs = [e for e in self.by_addr[addr] if e.source == "sibling"]
            if not evs:
                continue
            votes = Counter((e.type, e.count, e.size) for e in evs)
            (t, count, ref_size), n = votes.most_common(1)[0]
            sources = self.sources(self.by_addr[addr])
            if t in STRING_TYPES:
                self.place_string(addr, "high", sources)
                continue
            total = self.reference_size(addr, t, count, ref_size)
            if total is None:
                continue
            distrust = self.reference_distrust(addr, total, evs)
            if distrust:
                self.conflicts.append(Candidate(addr, t, count, total, "low", sources, note=distrust))
                continue
            note = "reference: %s" % Counter(e.note for e in evs).most_common(1)[0][0]
            if self.p.size_of(t, borrow=False) is None:
                note += " (type %s only in the reference)" % t
            self.place(Candidate(addr, t, count, total, "high" if n == len(evs) else "medium", sources, note=note))

    def reference_size(self, addr, t, count, ref_size):
        """The bytes a reference object's type takes here, or None when it does not carry over."""
        own = {e.type for e in self.by_addr[addr] if e.source == "access" and e.type}
        if own and t not in own:
            return None          # this build changed the type; its own code decides
        size = self.p.size_of(t)
        if size is None or (not count and ref_size and ref_size != size):
            return None
        return size * count if count else size

    def reference_distrust(self, addr, total, evs):
        """Why the reference object that `evs` map to `addr` cannot be taken as it is, or None."""
        if self.layout_changed(addr, total, evs):
            return "this build's accesses do not fit the reference layout"
        if self.foreign_object_inside(addr, addr + total, {e.ref[0] for e in evs if e.ref}):
            return "another reference object maps inside it"
        if len(evs) == 1 and evs[0].ref and evs[0].ref[1]:
            # one operand that landed inside the reference object: if this build
            # resized the type, start - offset is not where the object starts
            return "one reference operand, inside the object"
        return None

    def written(self, start, end):
        """Does code write anywhere in [start, end), or hand `start` to a destination?"""
        if any(e.source == "dest" for e in self.by_addr.get(start, ())):
            return True
        i = bisect.bisect_left(self.sorted_keys, start)
        while i < len(self.sorted_keys) and self.sorted_keys[i] < end:
            if any(e.note == "write" for e in self.by_addr[self.sorted_keys[i]]):
                return True
            i += 1
        return False

    def buffer_end(self, start, min_end):
        """Where a char buffer at `start` stops: the next address with evidence of
        its own, a definition, or the block end -- never before `min_end`."""
        block = self.p.block_of(start)
        limits = [block[1]]
        nd = self.p.next_defined(start)
        if nd is not None:
            limits.append(nd)
        i = bisect.bisect_left(self.sorted_keys, min_end)
        if i < len(self.sorted_keys):
            limits.append(self.sorted_keys[i])
        return max(min(limits), min_end)

    def place_char_array(self, addr, min_size, sources, note):
        end = self.buffer_end(addr, addr + min_size)
        cand = Candidate(addr, "char", end - addr, end - addr, "high" if min_size > 1 else "medium",
                         sources, note=note)
        cand.bounded = "next global"
        self.place(cand)

    def accesses_within(self, addr, size):
        """(offset, width, type) of each typed access to the object's bytes."""
        lo, hi = (bisect.bisect_left(self.sorted_keys, a) for a in (addr, addr + size))
        for k in self.sorted_keys[lo:hi]:
            for e in self.by_addr[k]:
                if e.source == "access" and e.size and e.type:
                    yield k - addr, e.size, e.type

    def layout_changed(self, addr, size, evs):
        """Does this build touch the object's bytes in a way the reference never does?

        nocedit's `double g_Cached3DDistanceFactor` is not one in bw1, whose code
        multiplies by a float at +4. A typed access the reference simply never
        makes is fine; one that overlaps a reference typed access with another
        offset, width or type means the layout changed."""
        allowed = set()
        for e in evs:
            allowed |= self.ref_shapes.get(e.ref[0] if e.ref else None, set())
        if not allowed:
            return False
        return any(own not in allowed and any(o < own[0] + own[1] and own[0] < o + w for o, w, _ in allowed)
                   for own in self.accesses_within(addr, size))

    def place_strings(self):
        for addr in self.sorted_keys:
            evs = self.by_addr[addr]
            text = self.p.read_string(addr)
            if text is None:
                # an uninitialised buffer handed to a function that writes into it
                block = self.p.block_of(addr)
                if block and not block[3] and any(e.source == "dest" for e in evs):
                    self.place_char_array(addr, 1, self.sources(evs), "written buffer")
                continue
            if self.written(addr, addr + len(text) + 1):
                # an initialised buffer, not a literal: code writes into it
                self.place_char_array(addr, len(text) + 1, self.sources(evs),
                                      "initialised buffer %r" % text[:30])
                continue
            confidence = self.literal_confidence(evs, text)
            if confidence:
                self.place_string(addr, confidence, self.sources(evs))

    @staticmethod
    def literal_confidence(evs, text):
        """How sure the evidence makes it that `text` is a string literal; None when it is not one."""
        if any(e.source in ("access", "indexed", "based") and e.size and e.size > 1 for e in evs):
            return None
        if any(e.source == "argument" and e.type == "char" for e in evs):
            return "high"
        return "medium" if len(text) >= 3 and any(e.source == "taken" for e in evs) else None

    def place_string(self, addr, confidence, sources):
        """A string at `addr`, or at the start of the string `addr` is the tail of.

        Watcom merges a literal into the end of a longer one that ends the same
        way, so code can point into the middle of a string; that string starts
        after the previous NUL."""
        start = addr
        while True:
            prev = self.p.read_bytes(start - 1, 1)
            if not prev or not (0x20 <= prev[0] <= 0x7e or prev[0] in (9, 10, 13)):
                break
            start -= 1
        # Printable bytes before `addr` are only a longer string if something
        # points at its start; otherwise they are another constant's bytes.
        if start != addr and not any(e.source in ("taken", "table", "argument")
                                     for e in self.by_addr.get(start, ())):
            start = addr
        text = self.p.read_string(start)
        if text is None:
            return
        note = repr(text[:40]) + ("" if start == addr else " (tail at %08x)" % addr)
        cand = Candidate(start, "string", None, len(text) + 1, confidence, sources, note=note)
        cand.text = text
        self.place(cand)

    def place_tables(self):
        for addr in self.sorted_keys:
            evs = [e for e in self.by_addr[addr] if e.source == "table"]
            if not evs:
                continue
            e = evs[0]
            used = any(x.source != "table" for x in self.by_addr[addr])
            if e.count == 1 and not used:
                continue          # a pointer field of a struct nothing names yet
            count = e.count if e.count > 1 else None
            self.place(Candidate(addr, e.type, count, 4 * e.count, "high" if count else "medium",
                                 self.sources(self.by_addr[addr]), note="relocated pointers"))
            if e.type == "char*":
                for k in range(e.count):
                    raw = self.p.read_bytes(addr + 4 * k, 4)
                    self.place_string(struct.unpack("<I", raw)[0], "high", {"table": 1})

    def place_arguments(self):
        for addr in self.sorted_keys:
            evs = [e for e in self.by_addr[addr] if e.source == "argument" and e.type != "char"]
            if not evs:
                continue
            known = [e for e in evs if self.p.size_of(e.type) is not None]
            if not known:
                self.conflicts.append(Candidate(addr, evs[0].type, None, 0, "low", self.sources(evs),
                                                note="type %s not in the program" % evs[0].type))
                continue
            t = scalar_type(known)
            size = self.p.size_of(t)
            unanimous = all(e.type == t for e in evs)
            self.place(Candidate(addr, t, None, size, "high" if unanimous else "medium",
                                 self.sources(self.by_addr[addr]), note=evs[0].note))

    def element_of(self, base):
        """(element type, element size) for an indexed base, from its accesses."""
        evs = [e for e in self.by_addr[base] if e.source in ("indexed", "access", "based")]
        scales = Counter(e.scale for e in evs if e.source == "indexed" and e.scale in (2, 4, 8))
        sizes = Counter(e.size for e in evs if e.size)
        size = scales.most_common(1)[0][0] if scales else (sizes.most_common(1)[0][0] if sizes else 1)
        t = vote_type([e for e in evs if e.size == size])
        if t is None and sizes and size not in sizes:
            # stride wider than every access: an array of small structs
            return None, size
        return t or PLAIN_BY_SIZE.get(size, "byte"), size

    def array_bases(self):
        """One base per array, with the folded-offset displacements dropped.

        `arr[i-1]` and `arr[i+1]` compile to `[reg*s + arr-s]` and `[reg*s + arr+s]`,
        so one array shows up as displacements a few elements apart. Within such a
        cluster the array starts at the one that is also used without an index
        (address taken, read directly, typed by a reference) -- else at the one
        indexed most often."""
        indexed = [(a, Counter(e.scale for e in self.by_addr[a] if e.source == "indexed"))
                   for a in self.sorted_keys if any(e.source == "indexed" for e in self.by_addr[a])]
        bases, group = [], []
        for a, scales in [*indexed, (None, None)]:
            scale = scales.most_common(1)[0][0] if scales else 0
            if group and (a is None or scale != group[-1][2] or a - group[-1][0] > 2 * scale):
                anchored = [g for g in group if any(e.source not in ("indexed", "end")
                                                    for e in self.by_addr[g[0]])]
                pick = min(anchored)[0] if anchored else max(group, key=lambda g: sum(g[1].values()))[0]
                bases.append(pick)
                self.folded += len(group) - 1
                group = []
            if a is not None:
                group.append((a, scales, scale))
        return bases

    def place_arrays(self):
        for base in self.array_bases():
            evs = self.by_addr[base]
            t, elem = self.element_of(base)
            if t is None:
                self.conflicts.append(Candidate(base, "struct%d" % elem, None, elem, "low",
                                                self.sources(evs),
                                                note="array of %d-byte structs; element type unknown" % elem))
                continue
            end = self.array_end(base, t, elem)
            if end is None:
                continue
            stop, how = end
            count = (stop - base) // elem
            if count < 1:
                continue
            cand = Candidate(base, t, count, count * elem, "high" if how == "end marker" else "medium",
                             self.sources(evs), note="extent from %s" % how)
            cand.bounded = how
            self.place(cand)

    def array_end(self, base, t, elem):
        """(end, how) of the array at `base`: an end marker, or the first address
        after it that does not read like one of its elements."""
        # an end marker counts only in a function that indexes this array
        users = {e.func for e in self.by_addr[base] if e.source == "indexed"}
        markers = [k for k in self.sorted_keys[bisect.bisect_right(self.sorted_keys, base):][:4096]
                   if any(e.source == "end" and e.func in users for e in self.by_addr[k])]
        for m in markers:
            if (m - base) % elem == 0 and m - base <= self.max_array:
                return m, "end marker"
        block = self.p.block_of(base)
        limit = min(x for x in (block[1], self.p.next_defined(base), base + self.max_array) if x)
        last = base
        nxt = self.next_start(base)
        while nxt is not None and nxt < limit:
            evs = self.by_addr[nxt]
            fits = ((nxt - base) % elem == 0
                    and all(e.source in ("access", "indexed") and (e.size in (None, elem))
                            and (e.type in (None, t)) for e in evs))
            if not fits:
                return nxt, "next global"
            last = nxt
            nxt = self.next_start(nxt)
        if limit != base + self.max_array:
            return limit, "block or definition"
        return last + elem, "last access (lower bound)"

    def looks_like_float(self, addr):
        """An initialised dword whose bits read as a round float and an absurd int.

        Constants copied with integer MOVs carry no type in the instruction;
        their stored value still does (0x3f800000 is 1.0, not 1065353216)."""
        raw = self.p.read_bytes(addr, 4)
        if raw is None or len(raw) < 4:
            return False
        bits = struct.unpack("<I", raw)[0]
        value = struct.unpack("<f", raw)[0]
        return (bits & 0x7fffffff) >= 0x30000000 and bits & 0xfff == 0 and 1e-6 <= abs(value) <= 1e7

    def place_scalars(self):
        for addr in self.sorted_keys:
            evs = [e for e in self.by_addr[addr] if e.source in ("access", "pointer", "argument")]
            if not evs:
                continue
            t = scalar_type(evs)
            if t == "int" and not any(e.type for e in evs) and self.looks_like_float(addr):
                t = "float"
            size = self.p.size_of(t) or 4
            typed = any(e.type for e in evs)
            conf = "medium" if typed or len(evs) > 1 else "low"
            self.place(Candidate(addr, t, None, size, conf, self.sources(self.by_addr[addr])))


def check_no_overlaps(program, candidates):
    """Raise if two candidates share a byte or one overlaps a kept definition.

    Ghidra refuses data over defined data, so an overlapping plan could not be
    applied as written; this is the guarantee, not a hope."""
    last = None
    for c in sorted(candidates, key=lambda c: c.start):
        if last is not None and c.start < last.end:
            raise ValueError("candidates overlap: %08x and %08x" % (last.start, c.start))
        nd = program.next_defined(c.start)
        if program.defined_at(c.start) is not None or (nd is not None and nd < c.end):
            raise ValueError("candidate %08x overlaps an existing definition" % c.start)
        last = c


def definitions_over(program, c):
    """The existing definitions in a candidate's bytes."""
    hits = []
    a = program.next_defined(c.start)
    while a is not None and a < c.end:
        hits.append(program.defined_at(a))
        a = program.next_defined(a)
    d = program.defined_at(c.start)
    if d is not None:
        hits.append(d)
    return hits


def contradicted_definitions(program, conflicts):
    """start -> (type, size) of definitions nobody chose that a candidate overrules.

    Auto-analysis defines a string wherever it finds printable bytes, so it
    swallows the last byte of a constant (`@` is 0x40, the top byte of many
    doubles) or takes the name field of an initialised struct for a literal; a
    high-confidence candidate over unnamed strings replaces them. It also starts
    a string a few bytes late; a string candidate replaces an unnamed string that
    lies inside it. And a high-confidence reference object replaces what an
    earlier run defined under automatic `g_<TYPE>_<addr>` labels inside it: a
    folded ±N piece, or the object itself with the wrong extent."""
    def inside(h, c):
        return h[0] >= c.start and h[0] + h[1] <= c.end

    def unnamed_string(h):
        return h[2] in STRING_TYPES and h[0] not in program.labels

    def auto_piece(h, c):
        # a piece that starts inside the object, even an array an earlier run
        # sized to the next global and so ran past the object's end
        return program.is_auto_label(h[0]) and (inside(h, c) or h[0] > c.start)

    out = {}
    for c in conflicts:
        hits = definitions_over(program, c)
        if not hits:
            continue

        high = c.confidence == "high"
        reference = (c.note or "").startswith("reference:")
        if all(unnamed_string(h) and (high or (c.type == "string" and inside(h, c)))
               or high and reference and auto_piece(h, c) for h in hits):
            for h in hits:
                out[h[0]] = (h[2], h[1])
    return out


def early_strings(program, by_addr, reach=4):
    """start -> (type, size) of auto-created strings that begin too early.

    When the bytes before a literal end in something printable (the top byte of
    a float or double is often `@`, `?` or `A`), auto-analysis starts the string
    there. Code then points 1-3 bytes into it and never at its start."""
    out = {}
    pointed = ("taken", "argument", "sibling", "table", "dest")
    for start, length, t, _ in program.defined:
        if t not in STRING_TYPES or start in program.labels:
            continue
        if any(e.source in pointed for e in by_addr.get(start, ())):
            continue
        if any(any(e.source in pointed for e in by_addr.get(start + k, ()))
               for k in range(1, min(reach, length))):
            out[start] = (t, length)
    return out


# --------------------------------------------------------------------------
# Report
# --------------------------------------------------------------------------

def plan(program_name, reference_name=None, mapping_path=None, image=None, reference_image=None):
    target = Program(program_name, image)
    scanner = Scanner(target)
    evidence = scanner.scan_all() + pointer_tables(target)
    shapes = {}
    if reference_name:
        mapping_path = mapping_path or os.path.join(
            sm.ANNOTATIONS, program_name, "reports", "sibling_mapping_from_%s.json" % reference_name.split(".")[0])
        reference = Program(reference_name, reference_image)
        target.borrowed = reference
        sibling, shapes = sibling_evidence(target, reference, mapping_path)
        evidence += sibling
    inferrer = Inferrer(target, evidence, ref_shapes=shapes)
    candidates = inferrer.run()
    replaced = contradicted_definitions(target, inferrer.conflicts)
    replaced.update(early_strings(target, inferrer.by_addr))
    replaced_rows = [{"start": "%08x" % a, "type": t, "size": n, "label": target.labels.get(a)}
                     for a, (t, n) in sorted(replaced.items())]
    if replaced:
        target.drop_defined(set(replaced))
        for a in replaced:
            target.labels.pop(a, None)    # its automatic label goes with it
        inferrer = Inferrer(target, evidence, ref_shapes=shapes)
        candidates = inferrer.run()
    check_no_overlaps(target, candidates)
    return {
        "replaced_definitions": replaced_rows,
        "program": program_name,
        "reference": reference_name,
        "candidates": [c.as_json(target.labels.get(c.start)) for c in candidates],
        "conflicts": [c.as_json() for c in inferrer.conflicts],
        "already_defined": inferrer.already_defined,
        "unmapped": {"%08x" % a: n for a, n in sorted(scanner.unmapped.items())},
        "evidence": dict(Counter(e.source for e in evidence)),
    }


def render(doc):
    cands = doc["candidates"]
    lines = ["INFERRED GLOBALS: %s%s" % (doc["program"],
                                         " (reference %s)" % doc["reference"] if doc["reference"] else ""),
             "=" * 80, "",
             "evidence: " + ", ".join("%s %d" % kv for kv in sorted(doc["evidence"].items())),
             "candidates: %d (%s)" % (len(cands), ", ".join(
                 "%s %d" % (c, sum(1 for x in cands if x["confidence"] == c)) for c in CONFIDENCE)),
             "  arrays: %d, strings: %d, pointers: %d" % (
                 sum(1 for x in cands if x["count"]), sum(1 for x in cands if x["type"] == "string"),
                 sum(1 for x in cands if x["type"].endswith("*") or x["type"] == "pointer")),
             "already defined (skipped): %d" % doc["already_defined"],
             "auto-created strings a candidate replaces: %d (applied only with --replace-strings)"
             % sum(1 for r in doc["replaced_definitions"] if r["type"] in STRING_TYPES),
             "auto-labelled globals a reference object replaces: %d (applied only with --replace-auto)"
             % sum(1 for r in doc["replaced_definitions"] if r["type"] not in STRING_TYPES),
             "conflicts (not placed): %d" % len(doc["conflicts"]),
             "references outside every block: %d addresses" % len(doc["unmapped"]), ""]
    by_type = Counter(x["type"] for x in cands)
    lines += ["BY TYPE", "-" * 80] + ["  %-40s %6d" % kv for kv in by_type.most_common(40)] + [""]
    lines += ["CANDIDATES", "-" * 80]
    for x in cands:
        lines.append("%s-%s %-28s %-6s %-44s %s%s" % (
            x["start"], x["end"], shape_of(x)[:28], x["confidence"], x["name"],
            ",".join("%s:%d" % kv for kv in sorted(x["sources"].items())),
            "  " + x["note"] if x["note"] else ""))
    if doc["replaced_definitions"]:
        lines += ["", "DEFINITIONS TO REPLACE", "-" * 80]
        lines += ["  %s  %s, %d bytes%s" % (r["start"], r["type"], r["size"],
                                            "  " + r["label"] if r.get("label") else "")
                  for r in doc["replaced_definitions"]]
    if doc["conflicts"]:
        lines += ["", "CONFLICTS (NOT PLACED)", "-" * 80]
        for x in doc["conflicts"]:
            lines.append("  %s %-28s %-6s %s" % (x["start"], shape_of(x)[:28], x["confidence"], x["note"]))
    if doc["unmapped"]:
        lines += ["", "REFERENCES OUTSIDE EVERY BLOCK", "-" * 80]
        lines += ["  %s  x%d" % kv for kv in list(doc["unmapped"].items())[:200]]
    return "\n".join(lines) + "\n"


def write_outputs(doc, program_name, out_dir=None):
    out_dir = out_dir or os.path.join(sm.ANNOTATIONS, program_name, "reports")
    os.makedirs(out_dir, exist_ok=True)
    jpath = os.path.join(out_dir, "inferred_globals.json")
    tpath = os.path.join(out_dir, "inferred_globals.txt")
    with open(jpath, "w", encoding="utf-8") as fh:
        json.dump(doc, fh, indent=1)
    with open(tpath, "w", encoding="utf-8") as fh:
        fh.write(render(doc))
    return jpath, tpath


def main(argv=None):
    ap = argparse.ArgumentParser(description=command_line.summary(__doc__, "\n\n"))
    ap.add_argument("--program", required=True)
    ap.add_argument("--reference", help="program whose defined globals carry over through the "
                                        "sibling mapping (e.g. nocedit.exe)")
    ap.add_argument("--mapping", help="sibling mapping JSON (default: the program's "
                                      "reports/sibling_mapping_from_<reference>.json)")
    ap.add_argument("--out-dir")
    ap.add_argument("--project")
    ap.add_argument("--project-name", default="NocturneEdit")
    ap.add_argument("--min-confidence", choices=CONFIDENCE, default="medium")
    ap.add_argument("--replace-strings", action="store_true",
                    help="clear the auto-created strings the plan lists as wrong before defining")
    ap.add_argument("--replace-auto", action="store_true",
                    help="clear the auto-labelled globals the plan lists as replaced by a reference object")
    ap.add_argument("--apply", action="store_true",
                    help="write to the program (default: a dry run that checks every row live)")
    args = ap.parse_args(argv)

    doc = plan(args.program, args.reference, args.mapping)
    _jpath, tpath = write_outputs(doc, args.program, args.out_dir)
    print("%s: %d candidates, %d conflicts -> %s" % (args.program, len(doc["candidates"]),
                                                    len(doc["conflicts"]), tpath))
    if args.project:
        replace = [kind for kind, wanted in (("strings", args.replace_strings), ("auto", args.replace_auto)) if wanted]
        rows = apply_plan((args.project, args.project_name, args.program), doc, args.min_confidence,
                          args.apply, replace)
        path = os.path.join(os.path.dirname(tpath), "inferred_globals_apply.txt")
        with open(path, "w", encoding="utf-8") as fh:
            fh.writelines("%s %-32s %s\n" % row for row in rows)
        outcomes = Counter(re.sub(r" at \S+$", "", r[2]) for r in rows)
        for k, v in sorted(outcomes.items()):
            print("  %-50s %d" % (k, v))
        print("rows -> %s%s" % (path, "" if args.apply else "\n[dry-run] nothing written; re-run with --apply"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
