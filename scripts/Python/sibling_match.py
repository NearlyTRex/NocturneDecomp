#!/usr/bin/env python3
"""Shared primitives for matching functions across sibling Watcom builds.

nocedit.exe and nocturne.exe were built by the same compiler from (mostly) the
same source tree, so a function that was not edited between the two builds
compiles to *the same instruction sequence* -- only the absolute addresses
baked into it differ, because the linker laid the two images out differently.

That makes a relocation-normalized instruction shape the strongest available
correspondence signal: it is exact, needs no inference, and is cheap. This
module provides the shape hashing plus the annotation/call-graph loading that
every cross-exe tool in this project needs.

Nothing here touches Ghidra -- it runs entirely on the raw PE plus the exported
`annotations/<program>/` JSON tree.

Consumers:
    map_sibling_functions.py    -- nocedit -> nocturne function mapping
    wall_off_crt.py             -- CRT classification + boundary detection
"""

import bisect
import glob
import hashlib
import json
import os
import re
import sys
from collections import defaultdict

try:
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
except ImportError:
    sys.exit("capstone is required: pip install capstone")

# parse_pe/Section already exist; do not duplicate the PE header walk.
from extract_line_pins import parse_pe

THIS_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(os.path.dirname(THIS_DIR))
ANNOTATIONS = os.path.join(REPO_ROOT, "annotations")
BINARIES = os.path.join(REPO_ROOT, "bin")


def find_program_exe(program):
    """The on-disk PE that Ghidra imported as `program`.

    Matched by the MD5 the metadata export recorded, not by file name: the
    project names a program however it likes (bw1.exe shipped as nocturne.exe),
    and two releases of one game can share a file name while differing in every
    address. Without an export the name is all there is to go on.
    """
    candidates = [os.path.join(REPO_ROOT, program)]
    candidates += sorted(glob.glob(os.path.join(BINARIES, "**", "*"), recursive=True))
    # Retail ships tridx6.dll and tridx7.dll byte-identical; the name breaks the tie.
    candidates = sorted((path for path in candidates if os.path.isfile(path)),
                        key=lambda path: os.path.basename(path).lower() != program.lower())
    metadata = os.path.join(ANNOTATIONS, program, "metadata", "metadata.json")
    if not os.path.exists(metadata):
        for path in candidates:
            if os.path.basename(path).lower() == program.lower():
                return path
        raise FileNotFoundError("no %s under %s" % (program, BINARIES))
    with open(metadata, encoding="utf-8") as fh:
        expected = json.load(fh).get("md5", "").lower()
    for path in candidates:
        if not path.lower().endswith((".exe", ".dll")):
            continue
        with open(path, "rb") as fh:
            if hashlib.md5(fh.read()).hexdigest() == expected:
                return path
    raise FileNotFoundError("no file under %s has %s's MD5 %s; put the copy Ghidra "
                            "imported there" % (BINARIES, program, expected))

# Ghidra's placeholder names -- a function carrying one of these is unnamed.
UNNAMED_RE = re.compile(r"^(FUN_|thunk_FUN_|LAB_|SUB_|UndefinedFunction_)")
# Trailing _FUN_<addr> that the export pipeline appends to every real name.
ADDR_SUFFIX_RE = re.compile(r"_FUN_[0-9a-fA-F]{6,8}$")
# Leading source file that the naming convention puts on every nocedit function:
# "core_box.cpp_CBoundingBox3D_expand_FUN_00420240" -> "core_box.cpp". Covers
# 6930 of nocedit's 6931 functions (only the raw `entry` point lacks one).
TU_RE = re.compile(r"^(.*?\.(?:cpp|c|cxx|asm|h))_")

# No Watcom function in either image comes close to this; it only bounds the
# backward scan in func_containing().
_MAX_FUNC_SPAN = 0x20000

# Ghidra reference types that constitute a call edge. UNCONDITIONAL_JUMP is
# included because Watcom emits tail calls (and the CRT is full of jump
# thunks); CONDITIONAL_JUMP is not, as those are intra-function branches.
CALL_XREF_TYPES = frozenset((
    "UNCONDITIONAL_CALL", "COMPUTED_CALL", "COMPUTED_CALL_TERMINATOR",
    "UNCONDITIONAL_JUMP",
))
# Reference types that constitute a data access (used for string seeding).
DATA_XREF_TYPES = frozenset(("DATA", "READ", "WRITE", "READ_WRITE"))


def is_unnamed(name):
    return bool(UNNAMED_RE.match(name or ""))


# Units that say where a function sits, not which file it came from: the CRT's
# catch-all, and the virtual units assign_virtual_units.py gives the functions
# no evidence names a file for. Never evidence, and always replaceable. A
# virtual unit's folder says what kind of guess it is -- unkclass/ named for the
# class it holds, unkafter/ for the known unit before it, unkaddr/ for its first
# address -- and every part is 8.3, as the build's own names are. `unknown`
# and `unkcore` are folders earlier runs used, still recognised so their names
# are replaced.
CRT_UNKNOWN_UNIT = "crt_unknown.c"
VIRTUAL_UNIT_DIRS = frozenset(("unkclass", "unkafter", "unkaddr", "unknown", "unkcore"))


def is_virtual_unit(unit):
    return bool(unit) and "_" in unit and unit.rsplit("_", 1)[0] in VIRTUAL_UNIT_DIRS


def is_placeholder_unit(unit):
    return bool(unit) and (unit == CRT_UNKNOWN_UNIT or is_virtual_unit(unit))


# How sure a mapping is of its pairs, surest first: (band, its least confidence)
CONFIDENCE_BANDS = (("0.95+", 0.95), ("0.90+", 0.90), ("0.80+", 0.80), ("0.60+", 0.60), ("<0.60", 0.0))


def confidence_band(confidence):
    """The name of the CONFIDENCE_BANDS band a pair's confidence is in."""
    return next((band for band, least in CONFIDENCE_BANDS if confidence >= least), CONFIDENCE_BANDS[-1][0])


def strip_addr_suffix(name):
    """core_box.cpp_CBoundingBox3D_expand_FUN_00420240 -> ..._expand"""
    return ADDR_SUFFIX_RE.sub("", name or "")


def tu_of(name):
    """Source file a function's name attributes it to, or None.

    The naming convention carries the translation unit, which is the only
    record of it that survives: Watcom emits no debug information here, so
    nothing in the PE says which object file a function came from.
    """
    m = TU_RE.match(name or "")
    return m.group(1) if m else None


def split_qualified_name(name):
    """`<tu>_<Class>_<method>_FUN_<addr>` -> (tu, core), either may be None.

    `core` is the class-and-method part, which is the only portion worth
    transferring between builds: the translation unit is a property of the
    program being annotated (nocturne's units were assigned by hand and are
    not nocedit's), and the address suffix belongs to whichever binary the
    function lives in.

    A name of `<tu>_FUN_<addr>` has a unit but no core -- the unit is known
    and the function is not yet identified. `is_unnamed()` does *not* catch
    those, because the string does not start with `FUN_`; use `core is None`
    to test whether a function still needs a name.
    """
    if not name:
        return None, None
    tu = tu_of(name)
    rest = name[len(tu) + 1:] if tu else name
    # Strip `thunk_` before the address suffix, so a bare `thunk_FUN_<addr>`
    # reduces to a placeholder rather than to the literal core "thunk".
    if rest.startswith("thunk_"):
        rest = rest[len("thunk_"):]
    rest = ADDR_SUFFIX_RE.sub("", rest)
    if not rest or UNNAMED_RE.match(rest):
        return tu, None
    return tu, rest


# --------------------------------------------------------------------------
# Annotation loading
# --------------------------------------------------------------------------

# Every program with annotations, the reference first
DEFAULT_PROGRAMS = ("nocedit.exe", "nocturne.exe", "bw1.exe", "blairwitch2.exe", "bw3.exe")


def write_report(program, name, lines):
    """Write annotations/<program>/reports/<name>; returns (path, its first line)."""
    path = os.path.join(ANNOTATIONS, program, "reports", name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")
    return path, lines[0]


def report_programs(ap, argv, write):
    """Take the programs from the command line, and tell each report's first line and path."""
    ap.add_argument("programs", nargs="*", default=list(DEFAULT_PROGRAMS))
    args = ap.parse_args(argv)
    for program in args.programs:
        path, summary = write(program, args)
        print("%s\n  -> %s" % (summary, os.path.relpath(path)))


def load_buckets(program, kind):
    """Load annotations/<program>/<kind>/*.json, which are list-valued buckets.

    Each directory also carries a `<kind>_buckets.json` sharding index
    (bucket_bits/bucket_count) that is metadata, not records -- skip it, or its
    scalar values get counted as functions.
    """
    out = []
    pattern = os.path.join(ANNOTATIONS, program, kind, "*.json")
    for path in sorted(glob.glob(pattern)):
        if os.path.basename(path).endswith("_buckets.json"):
            continue
        with open(path, encoding="utf-8") as fh:
            doc = json.load(fh)
        if isinstance(doc, list):
            out.extend(doc)
        elif isinstance(doc, dict):
            # single record, or an addr-keyed map
            out.extend([doc] if "addr" in doc else list(doc.values()))
    return [r for r in out if isinstance(r, dict)]


# --------------------------------------------------------------------------
# Image: one program's PE bytes + exported annotations
# --------------------------------------------------------------------------

class Image:
    """A binary plus everything the matcher needs to reason about it."""

    def __init__(self, program, exe_path=None, verbose=False):
        self.program = program
        self.exe_path = exe_path or find_program_exe(program)
        with open(self.exe_path, "rb") as fh:
            self.data = fh.read()
        self.image_base, self.sections = parse_pe(self.data)

        # Full mapped address span, used to decide whether an immediate is a
        # relocated address (mask it) or a genuine constant (keep it -- those
        # are highly discriminative: float bit patterns, struct sizes, magics).
        spans = [(s.va, s.va + max(s.vsize, s.raw_size))
                 for s in self.sections if s.raw_size or s.vsize]
        self.va_lo = min(a for a, _ in spans)
        self.va_hi = max(b for _, b in spans)

        self.functions = load_buckets(program, "functions")
        self.by_addr = {f["addr"].lower(): f for f in self.functions if "addr" in f}

        self._strings = None
        self._xrefs = None
        self._vtables = None
        self._callgraph = None
        self._callsites = None
        self._body_index = None
        self._addrs_sorted = None
        self._cave_ranges = None
        self.shapes = {}

        if verbose:
            print(f"[{program}] {len(self.functions)} functions, "
                  f"VA span {self.va_lo:#x}-{self.va_hi:#x}", file=sys.stderr)

    # -- raw bytes ---------------------------------------------------------

    def va2off(self, va):
        """Virtual address -> file offset, or None if not backed by raw data."""
        for s in self.sections:
            if not (s.raw_off and s.raw_size):
                continue
            if s.va <= va < s.va + max(s.vsize, s.raw_size):
                off = s.raw_off + (va - s.va)
                if s.raw_off <= off < s.raw_off + s.raw_size:
                    return off
        return None

    def is_mapped_va(self, value):
        return self.va_lo <= value < self.va_hi

    # -- lazily-derived annotation views -----------------------------------

    @property
    def strings(self):
        """VA -> string value."""
        if self._strings is None:
            self._strings = {r["addr"].lower(): r.get("value", "")
                             for r in load_buckets(self.program, "applied_strings")
                             if "addr" in r}
        return self._strings

    @property
    def xrefs(self):
        if self._xrefs is None:
            self._xrefs = load_buckets(self.program, "cross_references")
        return self._xrefs

    @property
    def vtables(self):
        if self._vtables is None:
            self._vtables = load_buckets(self.program, "vtables")
        return self._vtables

    @property
    def cave_ranges(self):
        """[(start, end)] of code caves recorded for this program.

        Caves exist only in the Ghidra database -- the .exe files on disk are
        untouched -- but a cave that has been allocated to a function is
        attached to it as an extra *body fragment*, so anything reading
        `func["body"]` sees bytes the original function never had. They must be
        excluded from any cross-build body comparison: the cave is annotation
        scaffolding for this build, not code the sibling could ever match.
        """
        if self._cave_ranges is None:
            path = os.path.join(ANNOTATIONS, self.program, "code_caves.json")
            ranges = []
            try:
                with open(path, encoding="utf-8") as fh:
                    for c in json.load(fh).get("caves", []):
                        start = int(c["start"], 16)
                        ranges.append((start, start + c.get("total_size", 0)))
            except (OSError, ValueError, KeyError):
                ranges = []
            self._cave_ranges = sorted(ranges)
        return self._cave_ranges

    def in_cave(self, va):
        i = bisect.bisect_right(self.cave_ranges, (va, float("inf"))) - 1
        return i >= 0 and self.cave_ranges[i][0] <= va < self.cave_ranges[i][1]

    # -- layout order ------------------------------------------------------

    @property
    def addrs_sorted(self):
        """Every function's entry address, ascending -- the link-time order."""
        if self._addrs_sorted is None:
            self._addrs_sorted = sorted(
                int(f["addr"], 16) for f in self.functions if "addr" in f)
        return self._addrs_sorted

    def tu_groups(self):
        """source file -> [func_addr] in ascending address order.

        The linker emits an object file's code as one contiguous run, and
        within it the compiler preserves source order, so this list is (very
        nearly) the order the functions appear in the .cpp. 216 of nocedit's
        252 units contain no function from any other unit; the exceptions are
        overwhelmingly `crt_*`, which come from libraries rather than the
        project's own objects and are laid out per-archive-member instead.
        """
        out = defaultdict(list)
        for f in self.functions:
            tu = tu_of(f.get("name"))
            if tu and "addr" in f:
                out[tu].append(f["addr"].lower())
        for addrs in out.values():
            addrs.sort(key=lambda a: int(a, 16))
        return dict(out)

    # -- address -> containing function ------------------------------------

    @property
    def body_index(self):
        """Sorted [(start, end, func_addr)] over every body range."""
        if self._body_index is None:
            spans = []
            for f in self.functions:
                addr = f.get("addr", "").lower()
                for b in f.get("body", []) or []:
                    try:
                        spans.append((int(b["start"], 16), int(b["end"], 16), addr))
                    except (KeyError, ValueError):
                        continue
            spans.sort()
            self._body_index = spans
        return self._body_index

    def func_containing(self, va):
        """Address of the function whose body covers `va`, or None.

        Body ranges are per-fragment and may nest or abut, so the rightmost
        span starting at or before `va` is not necessarily the covering one --
        walk back until no earlier span could still reach `va`.
        """
        spans = self.body_index
        i = bisect.bisect_right(spans, (va, self.va_hi, "\xff")) - 1
        while i >= 0:
            start, end, addr = spans[i]
            if start <= va <= end:
                return addr
            if start < va - _MAX_FUNC_SPAN:
                break
            i -= 1
        return None

    # -- call graph --------------------------------------------------------

    def _calls(self):
        """(caller, call site, callee) for each call and tail call between two functions."""
        for x in self.xrefs:
            if x.get("type") not in CALL_XREF_TYPES:
                continue
            try:
                src = int(x["from"], 16)
                dst = int(x["to"], 16)
            except (KeyError, ValueError):
                continue
            caller = self.func_containing(src)
            callee = self.by_addr.get(f"{dst:08x}")
            if caller and callee and caller != callee["addr"].lower():
                yield caller, src, callee["addr"].lower()

    @property
    def callgraph(self):
        """func_addr -> set(callee func_addr), from call/tail-call xrefs."""
        if self._callgraph is None:
            cg = defaultdict(set)
            for caller, _, callee in self._calls():
                cg[caller].add(callee)
            self._callgraph = dict(cg)
        return self._callgraph

    @property
    def callsites(self):
        """func_addr -> [callee_addr] in call-site (address) order.

        Order is what makes call-graph propagation strong: between sibling
        builds the *sequence* of calls a function makes is preserved even when
        the callees themselves are still unidentified, so an anchored pair
        lets every callee at the same index be paired positionally.
        """
        if self._callsites is None:
            sites = defaultdict(list)
            for caller, src, callee in self._calls():
                sites[caller].append((src, callee))
            self._callsites = {k: [c for _, c in sorted(v)] for k, v in sites.items()}
        return self._callsites

    def callers_of(self):
        """func_addr -> set(caller func_addr) (inverse call graph)."""
        inv = defaultdict(set)
        for caller, callees in self.callgraph.items():
            for c in callees:
                inv[c].add(caller)
        return dict(inv)

    def string_refs(self):
        """func_addr -> set(string value), from DATA xrefs into string data."""
        strings = self.strings
        out = defaultdict(set)
        for x in self.xrefs:
            if x.get("type") not in DATA_XREF_TYPES:
                continue
            val = strings.get(x.get("to", "").lower())
            if not val:
                continue
            try:
                caller = self.func_containing(int(x["from"], 16))
            except (KeyError, ValueError):
                continue
            if caller:
                out[caller].add(val)
        return dict(out)


# --------------------------------------------------------------------------
# Instruction-shape hashing
# --------------------------------------------------------------------------

DISASSEMBLER = Cs(CS_ARCH_X86, CS_MODE_32)
DISASSEMBLER.detail = False

_HEX_RE = re.compile(r"0x[0-9a-f]+")

# Shape tiers, strongest first. A match at a stronger tier outranks a weaker one.
TIERS = ("strict", "relaxed")


class Shape:
    """The normalized form of one function body."""
    __slots__ = ("strict", "relaxed", "consts", "nbytes", "ninsn", "mnemonics")

    def __init__(self, strict, relaxed, consts, nbytes, ninsn, mnemonics=()):
        self.strict = strict        # mnemonics + operands, addresses masked
        self.relaxed = relaxed      # mnemonic sequence only
        self.consts = consts        # non-address immediates (build-invariant)
        self.nbytes = nbytes
        self.ninsn = ninsn
        # The sequence `relaxed` hashes, kept so two bodies that differ can be
        # graded by how much -- the hashes only say whether they are equal.
        self.mnemonics = mnemonics


def compute_shape(image, func):
    """Relocation-normalized shape of `func` in `image`, or None if unreadable.

    Absolute addresses (globals, string literals, call/jump targets) are
    replaced by a placeholder because the two images are laid out differently.
    Everything else -- mnemonics, registers, structure offsets, and genuine
    constants -- is preserved, and is identical between builds for any function
    whose source did not change.
    """
    mnemonics, full, consts = [], [], []
    nbytes = 0

    ranges = []
    for b in func.get("body", []) or []:
        try:
            start, end = int(b["start"], 16), int(b["end"], 16)
        except (KeyError, ValueError):
            return None
        # Cave fragments are this build's annotation scaffolding, not the
        # function's own code. Including them compares bytes the sibling never
        # had, which reads as a body edit that did not happen; and a cave in
        # the unmapped runtime block would sink the whole function to None.
        if image.in_cave(start):
            continue
        ranges.append((start, end))
    if not ranges:
        return None

    for start, end in sorted(ranges):
        off = image.va2off(start)
        if off is None:
            return None
        n = end - start + 1
        if n <= 0:
            return None
        nbytes += n
        for ins in DISASSEMBLER.disasm(image.data[off:off + n], start):
            mnemonics.append(ins.mnemonic)

            def _mask(m):
                v = int(m.group(0), 16)
                if image.is_mapped_va(v):
                    return "@"
                consts.append(v)
                return m.group(0)

            full.append(ins.mnemonic + " " + _HEX_RE.sub(_mask, ins.op_str))

    if not full:
        return None

    return Shape(
        strict=hashlib.sha1("\n".join(full).encode()).hexdigest(),
        relaxed=hashlib.sha1("\n".join(mnemonics).encode()).hexdigest(),
        consts=tuple(sorted(consts)),
        nbytes=nbytes,
        ninsn=len(full),
        mnemonics=tuple(mnemonics),
    )


def shapes_for(image, min_bytes=8):
    """addr -> Shape for every function big enough to be discriminative.

    Tiny functions (a jump thunk, `xor eax,eax; ret`) collide by the hundreds
    and carry no evidence, so they are excluded rather than allowed to generate
    ambiguous groups.
    """
    if image.shapes.get(min_bytes) is None:
        out = {}
        for f in image.functions:
            addr = f.get("addr", "").lower()
            if not addr:
                continue
            sh = compute_shape(image, f)
            if sh is not None and sh.nbytes >= min_bytes:
                out[addr] = sh
        image.shapes[min_bytes] = out
    return image.shapes[min_bytes]


def index_by(shapes, tier):
    """hash -> [addr], for one shape tier."""
    idx = defaultdict(list)
    for addr, sh in shapes.items():
        idx[getattr(sh, tier)].append(addr)
    return idx


# --------------------------------------------------------------------------
# Slot alignment
# --------------------------------------------------------------------------

def _lcs_lengths(seq_a, seq_b):
    """[i][j]: the length of the longest common subsequence of seq_a[i:] and seq_b[j:]; None matches nothing."""
    n, m = len(seq_a), len(seq_b)
    dp = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(n - 1, -1, -1):
        row, nxt = dp[i], dp[i + 1]
        ai = seq_a[i]
        for j in range(m - 1, -1, -1):
            row[j] = (nxt[j + 1] + 1 if ai and ai == seq_b[j]
                      else max(nxt[j], row[j + 1]))
    return dp


def lcs_anchors(seq_a_mapped, seq_b):
    """Longest common subsequence over anchored slots -> [(i, j), ...].

    `seq_a_mapped[i]` is the target function that source slot `i` is already
    known to correspond to, or None. Insertions on either side become gaps
    rather than breaking the alignment, which is the whole point: the actor
    vtables differ by a contiguous block of 7 editor-only methods, so a
    same-index comparison mis-aligns everything after the block while an LCS
    simply reports a gap there.

    Shared by map_vtable_slots.py and map_sibling_functions.py's prop_vtables so
    the two cannot drift apart on the alignment itself.

    A function filling more than one slot on either side is a stub the linker
    folded (the empty `return 0` shared by a dozen methods), and it pairs with a
    single method on the other side. Anchoring on it pins whichever of its slots
    the LCS meets first and breaks the equal-sized gap around it, so it never
    anchors.
    """
    folded_a = {x for x in seq_a_mapped if x and seq_a_mapped.count(x) > 1}
    folded_b = {x for x in seq_b if x and seq_b.count(x) > 1}
    seq_a_mapped = [None if x in folded_a or x in folded_b else x
                    for x in seq_a_mapped]
    n, m = len(seq_a_mapped), len(seq_b)
    dp = _lcs_lengths(seq_a_mapped, seq_b)
    out, i, j = [], 0, 0
    while i < n and j < m:
        if seq_a_mapped[i] and seq_a_mapped[i] == seq_b[j]:
            out.append((i, j))
            i += 1
            j += 1
        elif dp[i + 1][j] >= dp[i][j + 1]:
            i += 1
        else:
            j += 1
    return out


# --------------------------------------------------------------------------
# Line pins
# --------------------------------------------------------------------------

CSPEC_PATH = os.path.join(REPO_ROOT, "spec", "Ghidra", "Processors", "x86",
                          "data", "languages", "x86watcom.cspec")

_PROTOTYPE_RE = re.compile(r'<prototype name="([^"]+)"([^>]*)>(.*?)</prototype>',
                           re.S)
_PENTRY_RE = re.compile(r"<pentry[^>]*>(.*?)</pentry>", re.S)
_REGISTER_RE = re.compile(r'<register name="([^"]+)"')


def load_conventions(path=CSPEC_PATH):
    """name -> {extrapop, arg_regs, has_stack} from the project's Watcom cspec.

    Parsed rather than hardcoded so it tracks the cspec: this project keeps ~40
    custom Watcom conventions there (`__watcallRegister` passing the first four
    arguments in EAX/EDX/EBX/ECX, the `__stackN_esi` family, the FPU-register
    ones), and duplicating that table in a script would rot the moment a
    convention is added.

    `extrapop` is how far ESP moves past the return address, so
    `extrapop - 4` is the argument bytes the *callee* pops; None means Ghidra
    infers it (caller-clean in practice).
    """
    out = {}
    try:
        with open(path, encoding="utf-8") as fh:
            text = fh.read()
    except OSError:
        return out

    for m in _PROTOTYPE_RE.finditer(text):
        name, attrs, body = m.group(1), m.group(2), m.group(3)
        ep = re.search(r'extrapop="([^"]+)"', attrs)
        extrapop = None
        if ep and ep.group(1) != "unknown":
            try:
                extrapop = int(ep.group(1))
            except ValueError:
                extrapop = None

        regs, has_stack = [], False
        inp = re.search(r"<input>(.*?)</input>", body, re.S)
        if inp:
            for p in _PENTRY_RE.finditer(inp.group(1)):
                r = _REGISTER_RE.search(p.group(1))
                if r:
                    regs.append(r.group(1))
                elif 'space="stack"' in p.group(1):
                    has_stack = True
        out[name] = {"extrapop": extrapop, "arg_regs": regs,
                     "has_stack": has_stack}
    return out


def load_pins(path):
    """Load extract_line_pins.py output -> list of {file, line, va}."""
    with open(path, encoding="utf-8") as fh:
        doc = json.load(fh)
    return doc.get("pins", [])


def pins_by_function(image, pins):
    """func_addr -> set((file, line)) for every pin landing inside a function."""
    out = defaultdict(set)
    for p in pins:
        addr = image.func_containing(p["va"])
        if addr:
            out[addr].add((p["file"], p["line"]))
    return dict(out)
