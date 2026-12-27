#!/usr/bin/env python3
"""Report locals the decompile declares and never mentions, whose stack slot the
binary demonstrably writes - a store Ghidra dropped.

Motivating case: CNetGame::sendGameSetting built the game-settings packet but
never wrote packet.random_seed, because Ghidra declared the slot (uint local_bf)
and dropped the store. The packet shipped host stack garbage, the guest adopted
it as its session seed, and the two machines loaded the mission on different
seeds. No existing detector flags that shape - partial_struct_copy (S31) and
missing_cave_copy (S20) both key on dropped struct *copies*, not dropped scalar
stores.

The evidence is exact rather than heuristic: the .pcode carries a cumulative ESP
delta per instruction, so a `MOV [ESP + disp]` store lands at frame offset
(delta + disp), which is the same coordinate system as
stack_frame.variables[].offset in the .json.

This is a REVIEW FLAG, not a mechanical rewrite - each hit is a triage between a
genuine dropped store and a store whose value nothing ever reads. Six gates keep
the list small enough to read in one sitting - roughly thirty hits over
nocedit, against about 1700 ungated. Each gate exists because of an observed
false-positive class:

  read-back through ESP        spills, which Ghidra correctly folds into a
                               register
  read-back through a LEA'd    a scratch buffer block-copied to the real
  register                     destination, where Ghidra retargeted the stores
                               and lost nothing (trisock.cpp buildSockaddrIn)
  x87 operand sizes            `FSUB float ptr [ESP+0x64]` is a read; missing
                               float/double from the operand regex made every
                               folded float scratch look like a dropped store
  FST and FIST stores          the value stays on the x87 stack and is used
                               from there; Watcom leaves such a copy of nearly
                               every temporary vector (zombie.cpp
                               canBeAttracted)
  escapes to a CALL, via a     Watcom stages by-value struct arguments with
  contiguous run bottoming     `MOV [ESP+n], reg` and Ghidra names those slots
  out on a referenced local    local_NN too (stranger.cpp ladder helpers)
  the store precedes an        a store after every escape cannot be a field of
  escape of that object        the escaped object - it is a dead spill that
                               merely abuts one (skeleton.cpp findPatchToFrame
                               keeps two unread copies of a bone translation)

Known residual false positive: a lone dead spill that merely abuts an escaping
object, written before the escape, is indistinguishable from a trailing field of
one - the head local's declared size is too small by construction, Ghidra having
split the struct being the same fact that produced the bug. Comparing the slot's
offset against the head's size does NOT separate the classes: every hit sits past
the head's end, the real ones included.

What does separate them is whether the escaping object is VARIABLE-LENGTH. A
packet builder sets `header.size` explicitly, so the callee reads far past the
head local; a `CVector3f *` / `CMatrix3x4f *` / `CBoundingBox3D *` / `char[N]`
with a separate length argument does not. Triage each hit by the callee's
parameter, not by geometry. The true positives found in nocedit so far are
`core/netgame.cpp` packet fields and the fourth vertex of a quad whose local was
typed as a triangle (font.cpp render3DCharacter).

Reads the Ghidra .cpp rather than the .keep on purpose: the dead local is a fact
about what the decompiler emitted, and a .keep that reconstructed the field no
longer declares it under that name.

Usage:  python3 scripts/Python/dropped_store_report.py <src-root> [<src-root>...]
"""
import argparse
import glob
import json
import os
import re
import sys
from collections import defaultdict

from x86_registers import GENERAL_REGISTERS, IMPLICIT_WRITES, READ_ONLY, written_register

PTR = {'byte': 1, 'word': 2, 'dword': 4, 'qword': 8, 'tbyte': 10,
       'float': 4, 'double': 8}   # x87 operands render as float/double ptr
SIZES = 'byte|word|dword|qword|tbyte|float|double'

# "@00542e79 [ESP:-200]  # MOV dword ptr [ESP + 0x9], EAX"
LINE = re.compile(r'^@([0-9a-f]+)\s+\[ESP:(-?\d+)\]\S*\s+#\s+(.*)$')
# Only real stores. CMP/TEST/PUSH also take a memory operand first but read it.
# An x87 store and SETcc have no operand after it.
STORE = re.compile(r'^(MOV|FSTP?|FISTP?|SET\w+)\s+(' + SIZES + r')\s+ptr\s+'
                   r'\[ESP(?:\s*([+-])\s*(0x[0-9a-f]+|\d+))?\]\s*(?:,|$)')
# These leave the value on the x87 stack, so the function goes on using it from
# there and the slot is a leftover copy, not a value Ghidra lost
COPIES = ('FST', 'FIST')
ESP_MEM = re.compile(r'(' + SIZES + r')\s+ptr\s+'
                     r'\[ESP(?:\s*([+-])\s*(0x[0-9a-f]+|\d+))?\]')
LEA_ESP = re.compile(r'^LEA\s+(\w+)\s*,\s*\[ESP(?:\s*([+-])\s*(0x[0-9a-f]+|\d+))?\]')
LEA_REG = re.compile(r'^LEA\s+(\w+)\s*,\s*\[(\w+)(?:\s*([+-])\s*(0x[0-9a-f]+|\d+))?\]')
REG_MEM = re.compile(r'(?:(' + SIZES + r')\s+ptr\s+)?'
                     r'\[(' + '|'.join(sorted(GENERAL_REGISTERS)) + r')(?:\s*([+-])\s*(0x[0-9a-f]+|\d+))?\]')
MOV_RR = re.compile(r'^MOV\s+(\w+)\s*,\s*(\w+)\s*$')
DECL = re.compile(r'^\s{2,4}[A-Za-z_][\w \*\[\]]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;\s*$')


def _disp(sign, val):
    if val is None:
        return 0
    n = int(val, 16) if val.startswith('0x') else int(val)
    return -n if sign == '-' else n


def unreferenced_locals(src_path):
    """Names declared in the leading decl block and never mentioned again."""
    with open(src_path, encoding='utf-8', errors='replace') as f:
        src = f.read()
    lines = src.split('\n')
    start = next((i for i, ln in enumerate(lines) if ln.strip() == '{'), None)
    if start is None:
        return set()
    body = next((i for i in range(start + 1, len(lines)) if lines[i].strip() == ''), None)
    if body is None:
        return set()
    out = set()
    for i in range(start + 1, body):
        m = DECL.match(lines[i])
        if m and len(re.findall(r'\b%s\b' % re.escape(m.group(1)), src)) == 1:
            out.add(m.group(1))
    return out


class _FrameScan:
    """What a function's instructions do to its frame, one instruction at a time."""

    def __init__(self):
        self.writes, self.reads, self.arg_escapes = [], [], []
        self.base_of = {}          # register -> frame offset it points at
        self.pending = []          # frame addresses handed to the call being set up

    def call(self, seq):
        self.arg_escapes.extend((base, seq) for base in self.pending)
        self.pending = []
        # scratch registers do not survive the call
        self.base_of = {r: b for r, b in self.base_of.items() if r in ('EBX', 'ESI', 'EDI', 'EBP')}

    def _pointer(self, asm, delta):
        """(register, frame offset) when the instruction points a register into the frame, else None."""
        lea = LEA_ESP.match(asm)
        if lea:
            return lea.group(1), delta + _disp(lea.group(2), lea.group(3))
        lea = LEA_REG.match(asm)
        if lea and lea.group(2) in self.base_of:
            return lea.group(1), self.base_of[lea.group(2)] + _disp(lea.group(3), lea.group(4))
        copy = MOV_RR.match(asm)
        if copy and copy.group(2) == 'ESP':
            return copy.group(1), delta      # MOV reg,ESP - same escape as LEA reg,[ESP]
        if copy and copy.group(2) in self.base_of:
            return copy.group(1), self.base_of[copy.group(2)]
        return None

    def _access(self, asm, delta, address, seq):
        """Record what the instruction writes and reads in the frame, directly or through a register."""
        dest = None
        store = STORE.match(asm)
        if store:
            dest = delta + _disp(store.group(3), store.group(4))
            if store.group(1) not in COPIES:
                self.writes.append((dest, PTR[store.group(2)], address, asm, seq))
        for mm in ESP_MEM.finditer(asm):
            off = delta + _disp(mm.group(2), mm.group(3))
            if off != dest:
                self.reads.append((off, PTR[mm.group(1)]))
        for mm in REG_MEM.finditer(asm):
            if mm.group(2) in self.base_of:
                off = self.base_of[mm.group(2)] + _disp(mm.group(3), mm.group(4))
                self.reads.append((off, PTR[mm.group(1) or 'dword']))

    def step(self, asm, delta, address, seq):
        """Apply one instruction at an ESP delta; seq is its place in the function."""
        mnemonic, _, operands = asm.partition(' ')
        mnemonic = mnemonic.split('.')[0]        # MOVSD.REP
        if mnemonic == 'CALL':
            self.call(seq)
            return
        pointer = self._pointer(asm, delta)
        if pointer:
            self.base_of[pointer[0]] = pointer[1]
            return
        # a frame address handed to a call, by push or via an outgoing-arg slot
        source = operands.split(',')[-1].strip()
        if source in self.base_of and (mnemonic == 'PUSH' or STORE.match(asm)):
            self.pending.append(self.base_of[source])
        # the delta is the one after the instruction, but a PUSH finds its operand
        # before it moves ESP
        self._access(asm, delta + 4 if mnemonic == 'PUSH' else delta, address, seq)
        # any other definition of a register drops the base it was holding
        written = None if mnemonic in READ_ONLY else written_register(operands)
        for register in (written, *IMPLICIT_WRITES.get(mnemonic, ())):
            if register:
                self.base_of.pop(register, None)


def scan(pcode_path):
    """(writes, reads, call_arg_escapes) in frame-offset coordinates.

    Writes and escapes carry a sequence number (position in the pcode stream,
    which is program order) so a caller can require the store to happen BEFORE
    the object is handed over. A store after every escape cannot be a dropped
    field of the escaped object - it is a dead spill that merely abuts one.
    """
    frame = _FrameScan()
    with open(pcode_path, encoding='utf-8', errors='replace') as f:
        found = [m for m in (LINE.match(line.strip()) for line in f) if m]
    for seq, m in enumerate(found):
        frame.step(m.group(3), int(m.group(2)), m.group(1), seq)
    return frame.writes, frame.reads, frame.arg_escapes


def _function_files(json_path):
    """(source path, the function's JSON), None when it has no source, no P-code or no readable JSON."""
    base = json_path[:-5]
    src = next((base + ext for ext in ('.cpp', '.c') if os.path.exists(base + ext)), None)
    if not src or not os.path.exists(base + '.pcode'):
        return None
    try:
        with open(json_path, encoding='utf-8') as f:
            return src, json.load(f)
    except (OSError, ValueError):
        return None


def _object_head(variables, i, dead):
    """Walk down through contiguous slots to the first referenced local.

    A dropped field store only matters when the bytes belong to an object
    the function hands to someone else, so the run has to bottom out on a
    named local whose address is passed to a CALL. Arg-staging slots
    (Watcom's by-value struct pushes, which Ghidra also names local_NN)
    bottom out on nothing, which is what separates them.
    """
    while i > 0:
        prev = variables[i - 1]
        if prev['offset'] + (prev.get('size') or 4) != variables[i]['offset']:
            return None                     # gap: not one object
        i -= 1
        if variables[i]['name'] not in dead:
            return variables[i]
    return None


def _dropped_writes(variable, head, scanned):
    """The writes to a dead variable that a callee sees through its object, empty without any."""
    writes, reads, escapes = scanned
    lo = variable['offset']
    hi = lo + (variable.get('size') or 4)
    touching = [w for w in writes if lo <= w[0] < hi]
    if not touching or head is None:
        return []                        # never written, or not part of one contiguous object
    if any(lo <= r[0] < hi or (r[0] < lo < r[0] + r[1]) for r in reads):
        return []                        # read back in-function: a spill or folded scratch
    first_store = min(w[4] for w in touching)
    # Handed to a callee AFTER being written
    escaped = any(off == head['offset'] and seq > first_store for off, seq in escapes)
    return touching if escaped else []


def analyse(json_path):
    files = _function_files(json_path)
    if files is None:
        return []
    src, data = files
    variables = [v for v in ((data.get('stack_frame') or {}).get('variables') or [])
                 if not v.get('is_param')]
    dead = unreferenced_locals(src)
    if not variables or not dead:
        return []

    scanned = scan(json_path[:-5] + '.pcode')
    variables.sort(key=lambda v: v['offset'])
    hits = []
    for i, v in enumerate(variables):
        head = _object_head(variables, i, dead) if v['name'] in dead else None
        dropped = _dropped_writes(v, head, scanned)
        if head is not None and dropped:
            hits.append((src, v['name'], v.get('type'), v['offset'], v.get('size') or 4,
                         [(w[2], w[3]) for w in dropped], head['name']))
    return hits


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('roots', nargs='+', metavar='src-root')
    args = ap.parse_args(argv)
    all_hits = []
    for root in args.roots:
        for json_path in sorted(glob.glob(os.path.join(root, '**', '*.json'), recursive=True)):
            all_hits.extend(analyse(json_path))

    for src, name, typ, off, size, writes, head in all_hits:
        print(src)
        print(f"    {name} ({typ}, {size}b @ {off}) in the object based at {head}; "
              f"declared, never referenced; binary writes it:")
        for addr, asm in writes[:2]:
            print(f"        {addr}  {asm}")

    print(f"\n=== {len(all_hits)} hits in {len({h[0] for h in all_hits})} functions ===")
    per_tu = defaultdict(int)
    for h in all_hits:
        per_tu[h[0].split('/')[-2]] += 1
    for tu, n in sorted(per_tu.items(), key=lambda kv: -kv[1]):
        print(f"  {n:4d}  {tu}")


if __name__ == '__main__':
    sys.exit(main())
