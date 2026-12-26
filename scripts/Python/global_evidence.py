"""The evidence a program gives about its undefined globals, for infer_globals.

A Scanner decodes every function body with capstone and turns each relocated
operand that lands in a data block into Evidence; pointer_tables does the same for
runs of relocated dwords in initialised data, and sibling_evidence for the
globals of a reference program the sibling mapping pairs functions with. See
infer_globals for what each kind of evidence means.
"""

import bisect
import difflib
import json
import re
import struct
from collections import Counter, defaultdict
from dataclasses import dataclass

import sibling_match as sm
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG
from program_layout import (
    is_undefined_type, load_blocks, load_defined, load_labels, load_type_sizes, parse_relocations
)
from x86_registers import whole_register

CONFIDENCE = ("high", "medium", "low")
STRING_TYPES = frozenset(("string", "TerminatedCString"))
# Parameter names that receive written bytes: what is passed there is a buffer
DEST_NAMES = frozenset(("dest", "dst", "destination", "buffer", "buf", "out", "output",
                        "out_buffer", "target"))
# ...when the parameter points at bytes: a `float *out` is a float, not a buffer
BYTE_POINTEES = frozenset((None, "char", "uchar", "byte", "undefined1"))

BUILTIN_SIZES = {
    "byte": 1, "char": 1, "uchar": 1, "bool": 1,
    "short": 2, "ushort": 2, "word": 2,
    "int": 4, "uint": 4, "long": 4, "ulong": 4, "dword": 4, "float": 4, "pointer": 4,
    "double": 8, "longlong": 8, "ulonglong": 8, "qword": 8,
    "float10": 10, "wchar_t": 2,
}
ARRAY_TYPE = re.compile(r"^(.*)\[(\d+)\]$")
FLOAT_BY_SIZE = {4: "float", 8: "double", 10: "float10"}
FINT_BY_SIZE = {2: "short", 4: "int", 8: "longlong"}
# x87 ops that move or compute on a real in memory, and their integer forms
FPU_REAL = frozenset(("fld", "fst", "fstp", "fadd", "fsub", "fsubr", "fmul", "fdiv", "fdivr",
                      "fcom", "fcomp"))
FPU_INT = frozenset(("fild", "fist", "fistp", "fiadd", "fisub", "fisubr", "fimul", "fidiv",
                     "fidivr", "ficom", "ficomp"))
FPU_WORD = frozenset(("fldcw", "fnstcw", "fstcw", "fnstsw", "fstsw"))
# Registers a call may clobber under every convention in use
CALL_CLOBBERS = ("eax", "ecx", "edx")
WRITE = 2


# --------------------------------------------------------------------------
# Program model
# --------------------------------------------------------------------------

class Program:
    """One program: its image, relocations, data blocks, definitions and prototypes."""

    def __init__(self, name, image=None):
        self.name = name
        self.image = image or sm.Image(name)
        self.relocs = parse_relocations(self.image.data, self.image.image_base, self.image.sections)
        self.blocks = load_blocks(name)
        self._block_starts = [b[0] for b in self.blocks]
        self.defined = load_defined(name)
        self._defined_starts = [d[0] for d in self.defined]
        self.labels = load_labels(name)
        self.type_sizes, self.typedef_bases = load_type_sizes(name)
        self.borrowed: Program | None = None      # a program whose types size the ones this one lacks
        self.functions = {int(f["addr"], 16): f for f in self.image.functions if "addr" in f}
        self.code = [(s.va, s.va + max(s.vsize, s.raw_size)) for s in self.image.sections if s.executable]

    def block_of(self, va):
        i = bisect.bisect_right(self._block_starts, va) - 1
        if i >= 0 and va < self.blocks[i][1]:
            return self.blocks[i]
        return None

    def is_code(self, va):
        return any(lo <= va < hi for lo, hi in self.code)

    def in_section(self, va):
        """Inside any PE section (code, imports, ...) -- mapped, just not a global."""
        return any(s.va <= va < s.va + max(s.vsize, s.raw_size) for s in self.image.sections)

    def defined_at(self, va):
        """The existing definition covering `va`, or None."""
        i = bisect.bisect_right(self._defined_starts, va) - 1
        if i >= 0 and va < self.defined[i][0] + self.defined[i][1]:
            return self.defined[i]
        return None

    def drop_defined(self, starts):
        """Forget existing definitions starting at `starts` (they will be replaced)."""
        self.defined = [d for d in self.defined if d[0] not in starts]
        self._defined_starts = [d[0] for d in self.defined]

    def next_defined(self, va):
        i = bisect.bisect_right(self._defined_starts, va)
        return self.defined[i][0] if i < len(self.defined) else None

    def read_bytes(self, va, n):
        off = self.image.va2off(va)
        if off is None:
            return None
        return self.image.data[off:off + n]

    def read_string(self, va, limit=1024):
        """The NUL-terminated printable string at `va`, or None."""
        raw = self.read_bytes(va, limit)
        if raw is None or b"\0" not in raw:
            return None
        text = raw.split(b"\0", 1)[0]
        if not text or any(c < 0x20 and c not in (9, 10, 13) or c > 0x7e for c in text):
            return None
        return text.decode("ascii")

    def size_of(self, type_name, borrow=True, depth=0):
        """Byte length of a type name ('T*' is a pointer, 'T[N]' an array, a typedef
        its base), or None if unknown. With `borrow`, a type this program lacks is
        sized by the borrowed (reference) program."""
        type_name = type_name.strip()
        if type_name.endswith("*"):
            return 4
        m = ARRAY_TYPE.match(type_name)
        if m:
            inner = self.size_of(m.group(1), borrow, depth)
            return inner * int(m.group(2)) if inner else None
        size = BUILTIN_SIZES.get(type_name) or self.type_sizes.get(type_name)
        if size:
            return size
        if type_name in self.typedef_bases and depth < 16:
            size = self.size_of(self.typedef_bases[type_name], borrow, depth + 1)
            if size:
                return size
        if borrow and self.borrowed is not None:
            return self.borrowed.size_of(type_name, False, depth)
        return None

    def is_auto_label(self, va):
        """Does `va` carry Create Data Label's automatic `g_<TYPE>_<addr>` name?

        Nobody chose that name, so the definition under it may be replaced."""
        name = self.labels.get(va)
        return bool(name) and re.match(r"^g_[A-Za-z0-9_]+_%08x$" % va, name) is not None


# --------------------------------------------------------------------------
# Evidence
# --------------------------------------------------------------------------

@dataclass(slots=True)
class Evidence:
    """One observation about the global at `addr`."""
    addr: int
    source: str
    type: str | None = None
    size: int | None = None
    scale: int | None = None
    count: int | None = None
    end: int | None = None
    # The function it was made in, and the instruction
    func: str | None = None
    at: int | None = None
    note: str | None = None
    # sibling: (reference object's start, offset the operand hit)
    ref: tuple[int, int] | None = None

    def __post_init__(self):
        if self.type in ("void*", "undefined*"):
            self.type = "pointer"


def pointee(type_name):
    """'CGame*' -> 'CGame'; None for non-pointers and void*."""
    t = type_name.replace(" ", "")
    if not t.endswith("*"):
        return None
    inner = t[:-1]
    if inner in ("void", "undefined", "") or is_undefined_type(inner):
        return None
    return inner


def access_type(mnemonic, size):
    """The value type an instruction's memory operand implies, or None."""
    if mnemonic in FPU_REAL:
        return FLOAT_BY_SIZE.get(size)
    if mnemonic in FPU_INT:
        return FINT_BY_SIZE.get(size)
    if mnemonic in FPU_WORD:
        return "ushort"
    if mnemonic.startswith("movsx"):
        return {1: "char", 2: "short"}.get(size)
    if mnemonic.startswith("movzx"):
        return {1: "uchar", 2: "ushort"}.get(size)
    return None


def stack_params(func):
    """offset -> param and reg -> param of a prototype."""
    by_offset, by_reg = {}, {}
    for p in (func.get("vars") or {}).get("params") or []:
        st = p.get("storage") or {}
        if st.get("stack"):
            by_offset[st.get("offset")] = p
        elif st.get("reg"):
            by_reg[st["reg"].lower()] = p
    return by_offset, by_reg


class Scanner:
    """Decodes every function body of a Program and collects Evidence."""

    def __init__(self, program):
        self.p = program
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)
        self.md.detail = True
        self.evidence = []
        self.unmapped = Counter()

    def data_addr(self, ins, offset, value, count=False):
        """`value` if the operand at byte `offset` is a relocated data address.

        `count` records an address outside every block; only the operand scan
        passes it, so each operand is counted once."""
        if not offset or ins.address + offset not in self.p.relocs:
            return None
        if self.p.block_of(value) is None:
            if count and not self.p.in_section(value):
                self.unmapped[value] += 1
            return None
        return value

    def add(self, *args, **kw):
        self.evidence.append(Evidence(*args, **kw))

    def scan_all(self):
        for addr in sorted(self.p.functions):
            self.scan_function(self.p.functions[addr])
        return self.evidence

    def instructions(self, func):
        for b in sorted(func.get("body") or [], key=lambda b: b["start"]):
            start, end = int(b["start"], 16), int(b["end"], 16)
            if self.p.image.in_cave(start):
                continue
            raw = self.p.read_bytes(start, end - start + 1)
            if raw:
                yield from self.md.disasm(raw, start)

    def scan_function(self, func):
        name = func.get("name")
        regs = {}       # reg -> ("load", G) | ("imm", A) | ("ret", type)
        pushes = []
        for ins in self.instructions(func):
            mem = [o for o in ins.operands if o.type == X86_OP_MEM]
            for o in mem:
                self.scan_memory(ins, o, regs, name)
            for o in ins.operands:
                if o.type == X86_OP_IMM:
                    self.scan_immediate(ins, o, mem, name)
            if ins.mnemonic == "lea":
                a = self.direct_mem(ins, mem[0])
                if a is not None:
                    self.add(a, "taken", func=name, at=ins.address, note="lea")
            self.track(ins, regs, pushes, name)

    def scan_memory(self, ins, o, regs, name):
        """Evidence from a memory operand: what its base register was loaded from, and the global it names."""
        m = ins.mnemonic
        base = ins.reg_name(o.mem.base) if o.mem.base else None
        if m != "lea" and base in regs and regs[base][0] == "load":
            self.add(regs[base][1], "pointer", type="pointer", func=name, at=ins.address, note="dereferenced")
        g = self.data_addr(ins, ins.disp_offset, o.mem.disp & 0xFFFFFFFF, count=True)
        if g is None or m == "lea":
            return
        found = {"type": access_type(m, o.size), "size": o.size, "func": name, "at": ins.address,
                 "note": "write" if o.access & WRITE else "read"}
        if o.mem.index and not o.mem.base:
            self.add(g, "indexed", scale=o.mem.scale, **found)
        elif o.mem.base:
            self.add(g, "based", **found)
        else:
            if m in ("call", "jmp"):
                found["type"] = "code*"
            self.add(g, "access", **found)
            self.store_source(ins, o, g, regs, name)

    def scan_immediate(self, ins, o, mem, name):
        """Evidence from an immediate: address-taken data, end markers and pointer stores."""
        value = o.imm & 0xFFFFFFFF
        a = self.data_addr(ins, ins.imm_offset, value, count=True)
        stored_to = self.direct_mem(ins, mem[0]) if ins.mnemonic == "mov" and mem else None
        if a is None:
            if stored_to is not None and ins.address + ins.imm_offset in self.p.relocs and self.p.is_code(value):
                self.add(stored_to, "pointer", type="code*", func=name, at=ins.address, note="stores a code address")
            return
        if ins.mnemonic == "cmp":
            self.add(a, "end", func=name, at=ins.address)
        if stored_to is not None:
            self.add(stored_to, "pointer", type=self.pointer_to(a), func=name, at=ins.address, note="stores %08x" % a)
        self.add(a, "taken", func=name, at=ins.address, note=ins.mnemonic)

    def direct_mem(self, ins, o):
        if o.mem.base or o.mem.index:
            return None
        return self.data_addr(ins, ins.disp_offset, o.mem.disp & 0xFFFFFFFF)

    def pointer_to(self, a):
        return "char*" if self.p.read_string(a) is not None else "pointer"

    def store_source(self, ins, o, g, regs, name):
        """`mov [G], reg` where reg holds a typed value: G has that type."""
        if not (ins.mnemonic == "mov" and o.access & WRITE and len(ins.operands) == 2):
            return
        src = ins.operands[1]
        if src.type != X86_OP_REG:
            return
        held = regs.get(ins.reg_name(src.reg))
        if held and held[0] == "ret":
            self.add(g, "argument", type=held[1], func=name, at=ins.address, note="stores a returned value")
        elif held and held[0] == "imm":
            self.add(g, "pointer", type=self.pointer_to(held[1]), func=name, at=ins.address,
                     note="stores %08x" % held[1])

    def operand_source(self, ins, o, regs):
        """What an operand holds, in the `regs` vocabulary, or None."""
        if o.type == X86_OP_REG:
            return regs.get(ins.reg_name(o.reg))
        if o.type == X86_OP_IMM:
            a = self.data_addr(ins, ins.imm_offset, o.imm & 0xFFFFFFFF)
            return ("imm", a) if a is not None else None
        if o.type == X86_OP_MEM and o.size == 4:
            g = self.direct_mem(ins, o)
            return ("load", g) if g is not None else None
        return None

    def track(self, ins, regs, pushes, name):
        """Advance the register/push model past `ins`."""
        m = ins.mnemonic
        if m == "push":
            pushes.append(self.operand_source(ins, ins.operands[0], regs))
            return
        if m == "call":
            self.call(ins, regs, pushes, name)
            return
        if m == "pop" and pushes:
            pushes.pop()
        new = self.loaded(ins, regs)
        for r in ins.regs_access()[1]:
            # a write to al or ax changes what eax holds
            regs.pop((whole_register(ins.reg_name(r)) or "").lower(), None)
        if new is not None:
            regs[ins.reg_name(ins.operands[0].reg)] = new
        if m in ("ret", "jmp"):
            regs.clear()
            pushes.clear()

    def loaded(self, ins, regs):
        """What `ins` loads into its register, None when that is not known."""
        if ins.mnemonic == "mov" and ins.operands[0].type == X86_OP_REG:
            return self.operand_source(ins, ins.operands[1], regs)
        if ins.mnemonic == "lea":
            a = self.direct_mem(ins, ins.operands[1])
            return ("imm", a) if a is not None else None
        return None

    def call(self, ins, regs, pushes, name):
        o = ins.operands[0]
        target = self.p.functions.get(o.imm & 0xFFFFFFFF) if o.type == X86_OP_IMM else None
        held = regs.get(ins.reg_name(o.reg)) if o.type == X86_OP_REG else None
        if held and held[0] == "load":
            self.add(held[1], "pointer", type="code*", func=name, at=ins.address, note="called through")
        if target is not None:
            self.arguments(ins, target, regs, pushes, name)
        pushes.clear()
        for r in CALL_CLOBBERS:
            regs.pop(r, None)
        if target is not None and pointee(target.get("ret") or ""):
            regs["eax"] = ("ret", target["ret"].replace(" ", ""))

    def arguments(self, ins, target, regs, pushes, name):
        """Evidence from what each parameter of `target` is given."""
        by_offset, by_reg = stack_params(target)
        sources = [(by_offset.get(4 + 4 * i), src) for i, src in enumerate(reversed(pushes))]
        sources += [(p, regs.get(r)) for r, p in by_reg.items()]
        for param, src in sources:
            if param is not None and src is not None:
                self.argument(ins, target, param, src, name)

    def argument(self, ins, target, param, src, name):
        """Evidence from a value (`src`, in the `regs` vocabulary) passed as a parameter of `target`."""
        kind, held = src
        ptype = param.get("type") or ""
        passed = "%s %s" % (target.get("name"), param.get("name"))
        if kind == "imm":
            inner = pointee(ptype)
            if inner:
                self.add(held, "argument", type=inner, func=name, at=ins.address, note=passed)
            if (param.get("name") or "").lower() in DEST_NAMES and inner in BYTE_POINTEES:
                self.add(held, "dest", func=name, at=ins.address, note=passed)
        elif kind == "load" and not is_undefined_type(ptype):
            self.add(held, "argument", type=ptype, func=name, at=ins.address, note="value of " + passed)


def table_evidence(run):
    """The evidence a run of consecutive pointers, [(address, what it points to)], gives."""
    kinds = {k for _, k in run}
    if len(run) > 1 and len(kinds) == 1 and None not in kinds:
        return [Evidence(run[0][0], "table", type=run[0][1], count=len(run), size=4)]
    return [Evidence(x, "table", type=k, count=1, size=4) for x, k in run if k]


def pointer_tables(program):
    """Runs of relocated dwords in initialised data: arrays of pointers.

    A run is a table only when every entry points at the same kind of thing
    (all strings, all code, all data). A run that mixes kinds, or a lone
    relocated dword, is a pointer field of some struct; it is reported as a
    single pointer, which the inferrer keeps only if code also uses it."""
    out = []
    by_block = defaultdict(list)
    for r in program.relocs:
        b = program.block_of(r)
        if b and b[3]:
            by_block[b[0]].append(r)
    for addrs in by_block.values():
        addrs.sort()
        run = []
        for a in addrs + [None]:
            if run and (a is None or a != run[-1][0] + 4):
                out += table_evidence(run)
                run = []
            if a is not None:
                raw = program.read_bytes(a, 4)
                run.append((a, target_kind(program, struct.unpack("<I", raw)[0])))
    return out


def target_kind(program, value):
    if program.is_code(value):
        return "code*"
    if program.block_of(value) is not None:
        return "char*" if program.read_string(value) is not None else "pointer"
    return None


# --------------------------------------------------------------------------
# Sibling alignment
# --------------------------------------------------------------------------

def body_operands(scanner, func):
    """[(mnemonic, (data addrs...))] for each instruction of `func`."""
    out = []
    for ins in scanner.instructions(func):
        addrs = []
        for o in ins.operands:
            if o.type == X86_OP_MEM:
                v = scanner.data_addr(ins, ins.disp_offset, o.mem.disp & 0xFFFFFFFF)
            elif o.type == X86_OP_IMM:
                v = scanner.data_addr(ins, ins.imm_offset, o.imm & 0xFFFFFFFF)
            else:
                v = None
            if v is not None:
                addrs.append(v)
        out.append((ins.mnemonic, tuple(addrs)))
    return out


def aligned_addresses(seq_a, seq_b):
    """(addr_a, addr_b) for every operand the two instruction lists share."""
    sm_ = difflib.SequenceMatcher(None, [m for m, _ in seq_a], [m for m, _ in seq_b], autojunk=False)
    for i, j, n in sm_.get_matching_blocks():
        for k in range(n):
            a, b = seq_a[i + k][1], seq_b[j + k][1]
            if len(a) == len(b):
                yield from zip(a, b)


class ReferenceObjects:
    """The reference program's defined, named globals, looked up by address."""

    def __init__(self, program):
        self.items = [(start, length, t, count, program.labels.get(start))
                      for start, length, t, count in program.defined]
        self.starts = [i[0] for i in self.items]

    def containing(self, va):
        i = bisect.bisect_right(self.starts, va) - 1
        if i >= 0 and va < self.items[i][0] + self.items[i][1]:
            return self.items[i]
        return None


def reference_shapes(scanner, objects):
    """reference object start -> {(offset, width, type)} of its typed direct accesses.

    Only typed ones (FPU, MOVSX/MOVZX): Watcom copies a double with two dword
    MOVs, so plain widths say nothing about the layout."""
    shapes = defaultdict(set)
    for e in scanner.scan_all():
        if e.source == "access" and e.size and e.type:
            obj = objects.containing(e.addr)
            if obj is not None:
                shapes[obj[0]].add((e.addr - obj[0], e.size, e.type))
    return shapes


def mapped_functions(mapping_path, target, reference, min_confidence):
    """(reference function, target function) for each sure pair of the mapping both programs have."""
    with open(mapping_path, encoding="utf-8") as fh:
        pairs = json.load(fh).get("pairs") or []
    for pair in pairs:
        if pair.get("ambiguous") or (pair.get("confidence") or 0) < min_confidence:
            continue
        fa = reference.functions.get(int(pair["a"], 16))
        fb = target.functions.get(int(pair["b"], 16))
        if fa is not None and fb is not None:
            yield fa, fb


def sibling_evidence(target, reference, mapping_path, min_confidence=0.9):
    """(evidence on the target's globals from aligned bodies of mapped functions,
    the reference objects' access shapes)."""
    ts, rs = Scanner(target), Scanner(reference)
    objects = ReferenceObjects(reference)
    shapes = reference_shapes(Scanner(reference), objects)
    out = []
    for fa, fb in mapped_functions(mapping_path, target, reference, min_confidence):
        for ra, tb in aligned_addresses(body_operands(rs, fa), body_operands(ts, fb)):
            obj = objects.containing(ra)
            if obj is None:
                continue
            start, length, t, count, ref_name = obj
            # an array's record already names its element (`char[256]` x10 is
            # char[10][256]); only a count-less `T[N]` spells its own count
            elem = t if count else element_type(t)
            off = ra - start
            if off and target.size_of(elem, borrow=False) not in (None, reference.size_of(elem)):
                continue
            out.append(Evidence(tb - off, "sibling", type=elem, size=length,
                                count=count, func=fb.get("name"), at=tb,
                                note=ref_name or "%s@%08x" % (t, start), ref=(start, off)))
    return out, shapes


def element_type(t):
    """'float[16]'-style or plain array element names -> element type."""
    return re.sub(r"\[\d*\]$", "", t)
