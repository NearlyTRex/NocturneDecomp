"""Find functions whose entry point is wrong, for fix_function_boundaries.py, whose
docstring describes each kind of finding. Nothing here changes the program."""

from collections.abc import Set
from typing import Any, NamedTuple

from alignment_nop import is_alignment_nop
from program_bytes import decode, pseudo_disassembler, step

MAX_CHAIN = 64     # safety bound on prologue-chain walk-back
MAX_NOP_RUN = 8    # safety bound on leading alignment-padding NOP run
MAX_SWEEP = 64     # safety bound on the ENTRY_MISALIGNED anchor->entry sweep
MAX_OVERSHOOT = 32 # how far past the entry that sweep may continue

# An ENTRY_EARLY/ENTRY_MISALIGNED correction whose preceding code falls into it is
# a branch target inside that code's function: reported, never applied. Deleting B
# and letting validate_function_ranges --fix re-absorb the bytes is the repair.
JOIN_NOTE = "; the code before falls into it, so it is a branch target inside that function"


class Scan(NamedTuple):
    """What the detectors read of a program."""
    program: Any
    listing: Any
    functions: Any
    pseudo: Any
    vtable_targets: Set

    @classmethod
    def of(cls, program, vtable_targets: Set = frozenset()):
        return cls(program, program.getListing(), program.getFunctionManager(),
                   pseudo_disassembler(program), vtable_targets)


def external_reference_count(program, addr, exclude_body=None):
    """Count incoming references to `addr` of ANY type, ignoring `exclude_body`.

    Returns (count, kinds_dict).

    Counting only CALL references here was a serious bug: a C++ *virtual* method
    is never CALLed directly, it is reached through a vtable slot, which Ghidra
    records as a **DATA** reference. Filtering to isCall() therefore reported
    every vtable-only method as "no external callers" - and 11 one-byte empty
    virtual overrides (`CWeapon_onFired` had 12 DATA refs) were absorbed into
    their neighbours, blanking their vtable entries to raw addresses.

    Any reference from outside A means B is a real function. A genuine SPLIT
    fragment is reachable *only* by flow from inside A (e.g. a shared `return 0`
    tail entered by a JZ, as in checkNameHash_FUN_0040c700).
    """
    n = 0
    kinds = {}
    it = program.getReferenceManager().getReferencesTo(addr)
    while it.hasNext():
        ref = it.next()
        if exclude_body is not None and exclude_body.contains(ref.getFromAddress()):
            continue
        t = str(ref.getReferenceType())
        kinds[t] = kinds.get(t, 0) + 1
        n += 1
    return n, kinds


def reference_count(program, addr):
    n = 0
    it = program.getReferenceManager().getReferencesTo(addr)
    while it.hasNext():
        it.next()
        n += 1
        if n > 64:
            break
    return n


def fall_through_offset(instr):
    ft = instr.getFallThrough()
    return None if ft is None else ft.getOffset()


def byte_before(addr):
    """The address one byte before `addr`, or None at the bottom of the space."""
    return None if addr.getOffset() == 0 else addr.subtract(1)


def falls_into(listing, addr):
    """True if the last non-padding instruction before `addr` falls through into it.

    A function entry follows a RET or JMP, then alignment padding. When the code
    before the padding falls through instead (a `Jcc` closing a loop, a `PUSH`, a
    `CALL`), `addr` is a branch target inside that code's function, which Watcom
    also aligns to 16 bytes, and not an entry at all. Undefined or data bytes
    before `addr` answer False: nothing is known to flow in.
    """
    cur = addr
    for _ in range(MAX_CHAIN):
        prev = byte_before(cur)
        ins = None if prev is None else listing.getInstructionContaining(prev)
        if ins is None:
            return False
        if not is_alignment_nop(ins):
            return fall_through_offset(ins) == cur.getOffset()
        cur = ins.getAddress()
    return False


def detect_entry_early(scan, func):
    """ENTRY_EARLY: entry sits in alignment padding ahead of the real code.

    Returns (correct_addr, refs_to_correct, joins) or None; `joins` is True when
    the code before the padding falls into the corrected entry (see falls_into).
    """
    entry = func.getEntryPoint()
    if (entry.getOffset() & 0xf) == 0:
        return None  # already aligned -> entry is where the linker put it

    body = func.getBody()
    cur = entry
    nops = 0
    while nops < MAX_NOP_RUN:
        ins = scan.listing.getInstructionAt(cur)
        if ins is None:
            return None  # data/undefined inside the body -> not our shape
        if not is_alignment_nop(ins):
            break
        cur = ins.getAddress().add(ins.getLength())
        nops += 1
    if nops == 0:
        return None  # entry is real code, just unaligned (tail-merged helper etc.)
    if (cur.getOffset() & 0xf) != 0:
        return None  # NOP run doesn't land on an alignment boundary
    if not body.contains(cur):
        return None  # the whole function is padding? leave it alone

    # A real entry gets called; alignment padding does not. Any incoming
    # reference to `entry` means this is a genuine (if unaligned) entry point.
    if reference_count(scan.program, entry) > 0:
        return None
    return cur, reference_count(scan.program, cur), falls_into(scan.listing, cur)


def _sweep_anchor(scan, entry):
    """Where a sweep up to `entry` can start: the byte after the function before it.

    None when there is none, the two overlap, or it is too far to trust.
    """
    # Neither FunctionManager nor Listing exposes getFunctionBefore here; walk
    # the backward function iterator instead and take the first entry below `entry`.
    prev = next((f for f in scan.functions.getFunctions(entry, False)
                 if f.getEntryPoint().getOffset() < entry.getOffset()), None)
    if prev is None or prev.isExternal():
        return None
    anchor = step(prev.getBody().getMaxAddress(), 1)
    # At or past the entry the bodies overlap; a different pathology
    if anchor is None or not 0 < entry.getOffset() - anchor.getOffset() <= MAX_SWEEP:
        return None
    return anchor


def _sweep(pseudo, anchor, limit):
    """(address, instruction) from the anchor to `limit`; None if any byte does not decode."""
    starts, cur = [], anchor
    while cur.getOffset() <= limit and len(starts) < MAX_CHAIN:
        ins = decode(pseudo, cur)
        if ins is None:
            return None      # undecodable -> data, not our shape
        starts.append((cur, ins))
        cur = cur.add(ins.getLength())
    return starts


def _aligned_start(starts, entry):
    """(index of the true start, direction) for an entry inside one of the swept instructions, or None.

    Watcom aligns function entries to 16 bytes, so the true start is a
    16-aligned, non-padding instruction start. Anchoring on alignment (rather
    than on "the instruction containing the entry") matters because the entry
    can sit inside ANY instruction of the function, not just the first: at
    00460c26 it bisects the *second* instruction, and the containing
    instruction 00460c24 is a valid boundary but still not the entry.
    """
    # The instruction containing `entry` is the last start below it; the anchor is one.
    idx = max(i for i, (a, _) in enumerate(starts) if a.getOffset() < entry.getOffset())
    if is_alignment_nop(starts[idx][1]):
        # Entry fell inside alignment padding -> real code starts after the run.
        after = next((i for i in range(idx, len(starts)) if not is_alignment_nop(starts[i][1])), None)
        if after is None or (starts[after][0].getOffset() & 0xf) != 0:
            return None      # padding runs past the sweep, or ends off a boundary
        return after, "forward"
    # Entry fell inside the body -> walk back to the aligned start.
    before = next((i for i in range(idx, -1, -1)
                   if (starts[i][0].getOffset() & 0xf) == 0 and not is_alignment_nop(starts[i][1])), None)
    return None if before is None else (before, "back")


def _sweep_joins(listing, starts, pos):
    """True when the code before the swept instruction at `pos` falls through its padding into it."""
    while pos > 0 and is_alignment_nop(starts[pos - 1][1]):
        pos -= 1
    if pos > 0:
        return fall_through_offset(starts[pos - 1][1]) == starts[pos][0].getOffset()
    return falls_into(listing, starts[0][0])


def detect_entry_misaligned(scan, func):
    """ENTRY_MISALIGNED: the entry is not on a real instruction boundary.

    ENTRY_EARLY can only see an entry sitting exactly ON the first byte of a
    padding NOP, because it asks Ghidra what instruction is AT the entry and
    tests it with is_alignment_nop. When the entry is phase-shifted INTO the middle
    of an instruction, that question returns garbage that happens to decode --
    `0040e1cc` is the second byte of `8D 52 00` (`LEA EDX,[EDX]`) and comes back
    as `PUSH EDX`, which is not NOP-like, so the run length is 0 and the
    detector bails. ENTRY_LATE/SPLIT are equally blind: they need *defined* code
    before the entry, and OVERLAP needs a preceding function flowing into an
    undefined gap. A phase-shifted entry after a clean `RET` matches none of
    them.

    The signal none of them use is boundary agreement. Sweep forward from a
    trusted anchor (the byte after the previous function's body, which is a
    boundary by construction) and collect real instruction starts. If the entry
    is not among them, it is mid-instruction and therefore wrong.

    The correction runs in BOTH directions, which is why this cannot be folded
    into ENTRY_EARLY:
      * entry inside padding  -> true start is past the padding run
        (`0040e1cc` -> `0040e1d0`, 4 bytes LATER)
      * entry inside the real first instruction -> true start is that
        instruction (`0040e2e1` -> `0040e2e0`, 1 byte EARLIER)

    A 16-aligned start found by walking back can still be a branch target inside
    the code before it (bw2 004ebc2a -> 004ebc20 follows a PUSH), so the result
    says whether the preceding instruction falls into it.

    Returns (correct_addr, refs_to_correct, direction, joins) or None.
    """
    entry = func.getEntryPoint()
    if (entry.getOffset() & 0xf) == 0:
        return None          # aligned entries are where the linker put them
    anchor = _sweep_anchor(scan, entry)
    if anchor is None:
        return None
    # Sweep PAST the entry -- when the entry sits inside padding the real start
    # is *after* it, so a sweep bounded at `entry` would never collect the target.
    starts = _sweep(scan.pseudo, anchor, entry.getOffset() + MAX_OVERSHOOT)
    if starts is None or any(a.getOffset() == entry.getOffset() for a, _ in starts):
        return None          # entry IS a boundary -> not this bug
    start = _aligned_start(starts, entry)
    # A real entry gets called (or sits in a vtable); padding and
    # mid-instruction addresses do not.
    if start is None or reference_count(scan.program, entry) > 0:
        return None
    pos, direction = start
    correct = starts[pos][0]
    return correct, reference_count(scan.program, correct), direction, _sweep_joins(scan.listing, starts, pos)


def detect_overlap(scan, func):
    """OVERLAP: phase-shifted / misaligned hallucinated function.

    B's entry sits after a run of UNDEFINED bytes that a *preceding* function V
    flows into - i.e. B was defined mid-instruction inside V's real, still-
    undisassembled tail (V ends, a few undefined bytes remain, then B starts on a
    byte that is partway through V's next real instruction). x86 self-resync means
    B's body then rejoins V's genuine tail (often sharing its `ret`).

    Neither ENTRY_LATE/SPLIT/ENTRY_EARLY can see this: those need the bytes before
    the entry to be DEFINED code (owned or orphan) or NOP padding. Here they are
    undefined, so detect()'s `pinstr is None` arm would otherwise treat it as a
    clean boundary. It only surfaces as V's HIGH FLOW_UNDEFINED tail in
    validate_function_ranges.

    Signature (all required): an undefined gap immediately before B; the function V
    whose last instruction ends just before the gap FALLS THROUGH into the gap (V is
    fragmented - its real tail was stolen); B has ZERO incoming references; B is not
    a vtable slot. A real function after a gap gets referenced and its predecessor
    ends in ret/jmp - neither holds here.

    Returns dict(victim, gap_start) or None. The action is a DELETE of B (then the
    victim's tail is rebuilt by validate_function_ranges --fix).
    """
    entry = func.getEntryPoint()
    # walk back through contiguous undefined bytes to the start of the gap;
    # detect() only asks when no instruction holds the byte before `entry`
    g_start = entry
    for _ in range(MAX_CHAIN):
        pb = byte_before(g_start)
        if pb is None or scan.listing.getDefinedDataContaining(pb) is not None:
            return None  # ran into defined data before finding a function tail
        if scan.listing.getInstructionContaining(pb) is not None:
            break
        g_start = pb

    vlast = scan.listing.getInstructionContaining(byte_before(g_start))
    if vlast is None:
        return None
    victim = scan.functions.getFunctionContaining(vlast.getAddress())
    if victim is None or victim.getEntryPoint().getOffset() == entry.getOffset():
        return None
    if fall_through_offset(vlast) != g_start.getOffset():
        return None  # V ends in ret/jmp-away -> gap is padding, B is legit-after-pad
    if entry.getOffset() in scan.vtable_targets:
        return None  # vtable slot -> real virtual method
    if reference_count(scan.program, entry) > 0:
        return None  # referenced -> real function, not a hallucination
    return {"victim": victim, "gap_start": g_start}


def _finding(kind, func, correct, **extra):
    return {"kind": kind, "entry": func.getEntryPoint(), "correct": correct, "other": None,
            "name": func.getName(), "func": func, **extra}


def _misaligned_finding(scan, func):
    found = detect_entry_misaligned(scan, func)
    if found is None:
        return None
    correct, nrefs, direction, joins = found
    return _finding("ENTRY_MISALIGNED", func, correct, joins=joins,
                    note="entry is mid-instruction; true start lies %s (%d ref(s) "
                         "to corrected entry)%s" % (direction, nrefs, JOIN_NOTE if joins else ""))


def _early_finding(scan, func):
    found = detect_entry_early(scan, func)
    if found is None:
        return None
    correct, nrefs, joins = found
    return _finding("ENTRY_EARLY", func, correct, joins=joins,
                    note="%d ref(s) to corrected entry%s" % (nrefs, JOIN_NOTE if joins else ""))


def _overlap_finding(scan, func):
    found = detect_overlap(scan, func)
    if found is None:
        return None
    victim = found["victim"]
    return _finding("OVERLAP", func, victim.getEntryPoint(), other=victim,
                    note="0-ref entry inside %s's tail (it flows into undefined "
                         "%s); delete B, then validate --fix rebuilds the victim"
                         % (victim.getName(), found["gap_start"]))


def _split_finding(scan, func, owner):
    """A finding for a function `owner` falls through into, unless it is a function of its own."""
    entry = func.getEntryPoint()
    if owner.getEntryPoint().getOffset() == entry.getOffset():
        return None  # same function (shouldn't happen before entry)
    if entry.getOffset() in scan.vtable_targets:
        # B occupies a vtable slot -> it is a virtual method, however
        # small. Absorbing it blanks that slot to a raw address.
        return None
    nrefs, _kinds = external_reference_count(scan.program, entry, owner.getBody())
    if nrefs:
        # Anything referencing B from outside A - a CALL, or a DATA ref
        # from a vtable/function-pointer table - means B is a real
        # function and A merely runs into it (usually because A's body
        # ends in alignment padding). Absorbing B would destroy it.
        return None
    spans = owner.getBody().getMaxAddress().getOffset() > entry.getOffset()
    return _finding("SPLIT", func, owner.getEntryPoint(), other=owner, spans=spans,
                    note="no external refs; A %s" % (
                        "fragmented around B" if spans else "fallthrough only"))


def _chain_start(scan, entry):
    """Where the run of orphaned instructions that falls through into `entry` begins."""
    cur = entry
    for _ in range(MAX_CHAIN):
        prev = byte_before(cur)
        ins = None if prev is None else scan.listing.getInstructionContaining(prev)
        if ins is None or is_alignment_nop(ins):
            break  # padding/data/undefined -> true start reached, do not absorb it
        if scan.functions.getFunctionContaining(ins.getAddress()) is not None:
            break  # ran into another function -> stop
        if fall_through_offset(ins) != cur.getOffset():
            break  # this orphan doesn't flow into the chain -> stop
        cur = ins.getAddress()
    return cur


def _flow_finding(scan, func):
    """What the bytes just before the entry say: OVERLAP, SPLIT, ENTRY_LATE or nothing."""
    entry = func.getEntryPoint()
    prev = byte_before(entry)
    if prev is None:
        return None
    before = scan.listing.getInstructionContaining(prev)
    if before is None:
        # Data / undefined / padding before entry - usually a clean boundary.
        # But an UNDEFINED gap that a preceding function flows into means B was
        # defined mid-instruction inside that function's stolen tail (OVERLAP).
        return _overlap_finding(scan, func)
    # the instruction just before must fall through *into* this entry
    if fall_through_offset(before) != entry.getOffset():
        return None  # prev ends in ret/jmp/noreturn -> boundary is legit
    owner = scan.functions.getFunctionContaining(before.getAddress())
    if owner is not None:
        return _split_finding(scan, func, owner)
    if is_alignment_nop(before):
        # Alignment padding, not an orphaned prologue. It falls through into
        # the entry so it looks identical to a too-late entry, but padding
        # before an entry is a legitimate boundary. Without this check
        # ENTRY_EARLY and ENTRY_LATE ping-pong forever: moving an entry past
        # its padding orphans the NOPs, which ENTRY_LATE then "fixes" by
        # moving it back in. Only applies to the orphan path - for SPLIT the
        # predecessor is owned by another function, and trailing padding
        # inside that owner's body is normal (see checkNameHash_FUN_0040c700,
        # whose `LEA EAX,[EAX]` pad precedes its own split-off `return 0` tail).
        return None
    return _finding("ENTRY_LATE", func, _chain_start(scan, entry))


def detect(program, vtable_targets: Set = frozenset()):
    """Return list of findings: dicts with kind/entry/correct/other/name."""
    scan = Scan.of(program, vtable_targets)
    findings = [_misaligned_finding(scan, func) or _early_finding(scan, func) or _flow_finding(scan, func)
                for func in scan.functions.getFunctions(True)
                if not func.isThunk() and not func.isExternal()]
    return [finding for finding in findings if finding is not None]
