#!/usr/bin/env python3
"""
find_hidden_functions.py

Find functions that Ghidra's auto-analysis missed, using the PE base relocation
table as ground truth.

Complements find_missing_functions.py rather than replacing it. That tool's tiers
(CALL_TARGET / GAP_AFTER_PADDING / PROLOGUE_SCAN) all require *undefined bytes at a
recognizable prologue*, so they go quiet while real code is still hidden. This tool
asks a different question: where did the linker record an absolute address fixup?

A relocation site is a fact recorded by the linker, not a heuristic. Every 32-bit
absolute operand in the image has one, which cuts two ways:

  RELOC_CODE_PTR  - a reloc site in a DATA block whose value lands in executable
                    space with no function defined there. The dword is a code
                    pointer: a vtable slot, a callback table entry, a dispatch
                    table. The target is a function entry.

  RELOC_CODE_IMM  - a reloc site inside a DEFINED function whose value lands in
                    executable space with no function there: a function passed by
                    address, as every actor's staticInit passes its factory to
                    registerActorClass. Scored as a code pointer.

  RELOC_CODE_RGN  - a reloc site inside executable bytes that belong to NO defined
                    function. The loader patches an absolute operand there, so
                    those bytes are provably code (an instruction with an absolute
                    operand -- `push offset s_some_file_kfm`, `mov eax, g_Global`),
                    not data and not padding. The enclosing region is an
                    undiscovered function body.

The second tier is also how you find what references an orphaned string: if a
string's only referencing reloc sits in a region no function covers, that region is
the hidden function using it. See the STRING/DATA EVIDENCE section of the report.

Because a reloc proves "code" but not "function entry", every candidate is still
scored against boundary evidence (preceded by padding/RET), incoming CALL refs, and
PseudoDisassembler validation, which disassembles WITHOUT mutating the program.

Report-first by design: a run only writes a report. Pass --apply to disassemble +
create functions for candidates at or above --min-confidence.

QA gate: after any --apply, run validate_function_ranges.py and
fix_function_boundaries.py -- creating a function at a region start can produce a
fragmented body or an entry-too-late split that those tools detect and repair.

Usage:
    python3 -u find_hidden_functions.py <project_dir> <project_name> <program_name> \\
        [--out FILE] [--apply] [--min-confidence LEVEL] [--tier TIER]

Examples:
    # Report only (default): writes nocturne.exe_hidden_functions.txt
    python3 -u find_hidden_functions.py ./projects NocturneEdit nocturne.exe

    # Define the high-precision code-pointer targets only:
    python3 -u find_hidden_functions.py ./projects NocturneEdit nocturne.exe \\
        --apply --tier RELOC_CODE_PTR

    # Define every VERY_HIGH/HIGH candidate from both tiers:
    python3 -u find_hidden_functions.py ./projects NocturneEdit nocturne.exe --apply

@author NearlyTRex
@category Annotations
"""

import sys
import argparse
import bisect
from collections import Counter, defaultdict

from program_bytes import decode, pseudo_disassembler, read_byte, read_dword, read_short, step
from ghidra_session import reported_transaction, run_on_program, save

CONFIDENCE_ORDER = ["LOW", "MEDIUM", "HIGH", "VERY_HIGH"]
CONF_RANK = {c: i for i, c in enumerate(CONFIDENCE_ORDER)}

TIER_PTR = "RELOC_CODE_PTR"
TIER_RGN = "RELOC_CODE_RGN"
TIER_IMM = "RELOC_CODE_IMM"
TIERS = [TIER_PTR, TIER_RGN, TIER_IMM]

# IMAGE_REL_BASED_HIGHLOW -- the only 32-bit-absolute fixup type that matters here.
# Type 0 (ABSOLUTE) is block padding and carries no address.
RELOC_HIGHLOW = 3

PADDING_BYTES = {0x90, 0xCC}          # NOP, INT3
RET_BYTES = {0xC3, 0xC2, 0xCB, 0xCA}  # ret / ret imm16 / retf

# Watcom aligns functions with multi-byte no-ops, not just 0x90/0xCC. Missing these
# leaves a region starting several bytes before the real entry (`lea eax,[eax]` is
# padding, not the first instruction). Longest first so the scan takes the full run.
MULTIBYTE_NOPS = [
    [0x0F, 0x1F, 0x80, 0x00, 0x00, 0x00, 0x00],
    [0x66, 0x0F, 0x1F, 0x44, 0x00, 0x00],
    [0x8D, 0xA4, 0x24, 0x00, 0x00, 0x00, 0x00],  # lea esp,[esp+0]
    [0x8D, 0x80, 0x00, 0x00, 0x00, 0x00],        # lea eax,[eax+0]
    [0x8D, 0x89, 0x00, 0x00, 0x00, 0x00],        # lea ecx,[ecx+0]
    [0x8D, 0x92, 0x00, 0x00, 0x00, 0x00],        # lea edx,[edx+0]
    [0x8D, 0x9B, 0x00, 0x00, 0x00, 0x00],        # lea ebx,[ebx+0]
    [0x8D, 0xB6, 0x00, 0x00, 0x00, 0x00],        # lea esi,[esi+0]
    [0x8D, 0xBF, 0x00, 0x00, 0x00, 0x00],        # lea edi,[edi+0]
    [0x0F, 0x1F, 0x44, 0x00, 0x00],
    [0x0F, 0x1F, 0x40, 0x00],
    [0x8D, 0x64, 0x24, 0x00],                    # lea esp,[esp+0]
    [0x0F, 0x1F, 0x00],
    [0x8D, 0x40, 0x00],                          # lea eax,[eax+0]
    [0x8D, 0x49, 0x00],                          # lea ecx,[ecx+0]
    [0x8D, 0x52, 0x00],                          # lea edx,[edx+0]
    [0x8D, 0x5B, 0x00],                          # lea ebx,[ebx+0]
    [0x8D, 0x76, 0x00],                          # lea esi,[esi+0]
    [0x8D, 0x7F, 0x00],                          # lea edi,[edi+0]
    [0x66, 0x90],
]


def _self_move_nops():
    """Every `mov r,r` and `lea r,[r+0]` encoding, and `cs:` before a `mov r,r`.

    Watcom pads with these too (`8b c9` mov ecx,ecx; `8d 54 22 00` lea edx,[edx+0]).
    A table listing a few left the rest to start a region two to four bytes before
    the real entry, and the function defined there kept only the padding.
    """
    out = []
    for r in range(8):
        reg = r << 3
        if r != 4:
            out.append([0x8D, 0x80 | reg | r, 0, 0, 0, 0])      # lea r,[r+disp32 0]
            out.append([0x8D, 0x40 | reg | r, 0])               # lea r,[r+disp8 0]
        out.append([0x8D, 0x84 | reg, 0x20 | r, 0, 0, 0, 0])    # lea r,[r*1+disp32 0], SIB form
        out.append([0x8D, 0x44 | reg, 0x20 | r, 0])             # lea r,[r*1+disp8 0], SIB form
        for opcode in (0x8B, 0x89):
            out.append([0x2E, opcode, 0xC0 | reg | r])          # cs: mov r,r
            out.append([opcode, 0xC0 | reg | r])                # mov r,r
    return out


MULTIBYTE_NOPS = sorted({tuple(p) for p in MULTIBYTE_NOPS + _self_move_nops()}, key=lambda p: (-len(p), p))
MULTIBYTE_NOPS = [list(p) for p in MULTIBYTE_NOPS]

# How many pieces of evidence to print per candidate row.
MAX_EVIDENCE = 4


# ---------------------------------------------------------------------------
# Program helpers (read-only)
# ---------------------------------------------------------------------------

def get_executable_set(program):
    from ghidra.program.model.address import AddressSet
    exec_set = AddressSet()
    for block in program.getMemory().getBlocks():
        if block.isExecute() and block.isInitialized():
            exec_set.add(block.getStart(), block.getEnd())
    return exec_set


def valid_subroutine(pseudo, addr):
    """PseudoDisassembler's opinion. Permissive on x86 -- corroborating evidence
    only, never the sole basis for a confidence above MEDIUM."""
    return bool(pseudo.isValidSubroutine(addr, True))


def padding_length(program, addr):
    """Length of the padding item at addr, or 0. Covers single-byte NOP/INT3 and
    the multi-byte no-ops Watcom uses for function alignment."""
    b = read_byte(program, addr)
    if b is None:
        return 0
    if b in PADDING_BYTES:
        return 1
    for pattern in MULTIBYTE_NOPS:
        for i, want in enumerate(pattern):
            got = read_byte(program, addr.add(i))
            if got is None or got != want:
                break
        else:
            return len(pattern)
    return 0


def after_multibyte_nop(program, addr, exec_set):
    """Whether a multi-byte no-op ends right before addr."""
    for pattern in MULTIBYTE_NOPS:
        cand = step(addr, -len(pattern))
        if cand is None or not exec_set.contains(cand):
            continue
        if padding_length(program, cand) == len(pattern):
            return True
    return False


def boundary_kind(program, addr, exec_set):
    """Classify what precedes addr: 'PADDING' (alignment padding or a return, i.e.
    a real function boundary), 'START' (block edge), or 'OTHER'.

    A single 0xCC/0xC3 byte is weak evidence -- it is just as likely to be an
    operand byte of the preceding instruction. Require either a multi-byte padding
    item ending exactly at addr, a run of two padding bytes, or a padding byte at an
    aligned entry.
    """
    prev = step(addr, -1)
    if prev is None or not exec_set.contains(prev):
        return "START"
    pb = read_byte(program, prev)
    if pb is None:
        return "START"

    if after_multibyte_nop(program, addr, exec_set):
        return "PADDING"

    if pb in PADDING_BYTES or pb in RET_BYTES:
        before = step(addr, -2)
        pb2 = None if before is None else read_byte(program, before)
        # One 0x90/0xCC byte is not evidence on its own -- it is just as often the
        # last byte of a preceding instruction's immediate (`mov ecx, 0x..CC`).
        # Require a second padding byte, or an entry on a 16-byte alignment
        # boundary, which is where Watcom actually starts functions.
        if pb2 in PADDING_BYTES or (addr.getOffset() % 16) == 0:
            return "PADDING"
    return "OTHER"


def has_call_reference(program, addr):
    """True if some instruction CALLs this address."""
    return any(ref.getReferenceType().isCall() for ref in program.getReferenceManager().getReferencesTo(addr))


def describe_target(program, addr):
    """Best available name for a reloc's target -- a symbol, or the containing
    data's symbol plus offset. This is what surfaces the referenced strings."""
    symbol_table = program.getSymbolTable()
    sym = symbol_table.getPrimarySymbol(addr)
    if sym is not None:
        return str(sym.getName())
    data = program.getListing().getDataContaining(addr)
    if data is not None and data.isDefined():
        base = data.getMinAddress()
        bsym = symbol_table.getPrimarySymbol(base)
        delta = addr.getOffset() - base.getOffset()
        if bsym is not None:
            return "%s+%d" % (str(bsym.getName()), delta) if delta else str(bsym.getName())
    return str(addr)


# ---------------------------------------------------------------------------
# Relocation table
# ---------------------------------------------------------------------------

def collect_reloc_sites_api(program):
    """Sites via Ghidra's own RelocationTable, which is empty for some imports."""
    sites = []
    it = program.getRelocationTable().getRelocations()
    while it.hasNext():
        reloc = it.next()
        if int(reloc.getType()) == RELOC_HIGHLOW:
            sites.append(reloc.getAddress())
    return sites


def reloc_block_sites(program, block, page, size):
    """The addresses the HIGHLOW entries of one relocation block give, `page` being its first."""
    sites = []
    for i in range((size - 8) // 2):
        entry = read_short(program, block.add(8 + i * 2))
        if entry is not None and (entry >> 12) == RELOC_HIGHLOW:
            sites.append(page.add(entry & 0xFFF))
    return sites


def collect_reloc_sites_manual(program):
    """Fallback: parse the .reloc block directly.

    Base relocation blocks are [page RVA:u32][block size:u32] followed by
    (size-8)/2 u16 entries of (type << 12 | offset-within-page).
    """
    memory = program.getMemory()
    space = program.getAddressFactory().getDefaultAddressSpace()
    block = next((b for b in memory.getBlocks() if b.getName() == ".reloc"), None)
    if block is None:
        return []

    image_base = program.getImageBase().getOffset()
    sites = []
    pos = block.getStart().getOffset()
    end = pos + block.getSize()
    while pos + 8 <= end:
        header = space.getAddress(pos)
        page_rva = read_dword(program, header)
        block_size = read_dword(program, header.add(4))
        if page_rva is None or block_size is None:
            break
        # A malformed/terminating block ends the walk rather than desyncing it.
        if block_size < 8 or block_size > 0x10000 or pos + block_size > end:
            break
        sites += reloc_block_sites(program, header, space.getAddress(image_base + page_rva), block_size)
        pos += block_size
    return sites


def collect_reloc_sites(program):
    sites = collect_reloc_sites_api(program)
    if sites:
        return sites, "RelocationTable API"
    return collect_reloc_sites_manual(program), ".reloc block parse"


# ---------------------------------------------------------------------------
# Non-function code regions
# ---------------------------------------------------------------------------

def build_nonfunction_regions(program, exec_set):
    """Maximal runs of executable bytes that no function covers and that are not
    alignment padding. Returns a list of (start_addr, end_addr_inclusive) sorted by
    address -- the units a RELOC_CODE_RGN candidate is attributed to."""
    from ghidra.program.model.address import AddressSet

    body = AddressSet()
    for func in program.getFunctionManager().getFunctions(True):
        body.add(func.getBody())
    outside = exec_set.subtract(body)

    regions = []
    for rng in outside.getAddressRanges():
        addr = rng.getMinAddress()
        last = rng.getMaxAddress()
        start = None
        while addr is not None and addr.compareTo(last) <= 0:
            pad = padding_length(program, addr)
            if pad:
                if start is not None:
                    regions.append((start, addr.subtract(1)))
                    start = None
                addr = step(addr, pad)
                continue
            if read_byte(program, addr) is None:
                break
            if start is None:
                start = addr
            addr = step(addr, 1)
        if start is not None:
            regions.append((start, last))
    regions.sort(key=lambda r: r[0].getOffset())
    return regions


def find_region(regions, starts, offset):
    """Region containing offset, or None."""
    i = bisect.bisect_right(starts, offset) - 1
    if i < 0:
        return None
    start, end = regions[i]
    if start.getOffset() <= offset <= end.getOffset():
        return regions[i]
    return None


# ---------------------------------------------------------------------------
# Discovery
# ---------------------------------------------------------------------------

def classify_sites(program, sites, exec_set, regions, starts):
    """Split reloc sites into the tiers.

    Returns (ptr_hits, rgn_hits, imm_hits, stats) where ptr_hits maps a code-pointer
    target offset to the data sites holding it, rgn_hits maps a region start offset to
    the (site, target, whether the target is code) found inside it, and imm_hits maps
    a target offset to the operands inside known functions that hold it.
    """
    space = program.getAddressFactory().getDefaultAddressSpace()
    fm = program.getFunctionManager()
    stats = Counter()
    ptr_hits, rgn_hits, imm_hits = defaultdict(list), defaultdict(list), defaultdict(list)

    for site in sites:
        block = program.getMemory().getBlock(site)
        if block is None:
            stats["site/no-block"] += 1
            continue
        value = read_dword(program, site)
        if value is None:
            stats["site/unreadable"] += 1
            continue
        target = space.getAddress(value) if value else None
        to_code = target is not None and exec_set.contains(target)
        # The offset of code that has no function yet
        new_code = target.getOffset() if target is not None and to_code and fm.getFunctionAt(target) is None else None

        if not block.isExecute():
            stats[_data_site_kind(to_code, new_code)] += 1
            if new_code is not None:
                ptr_hits[new_code].append(site)
        elif fm.getFunctionContaining(site) is not None:
            # An absolute operand inside a known function that points at
            # code with no function: a callback or factory passed by address
            # (`push offset factoryFuncColonel`). Anything inside a known
            # body -- a function's own jump table -- scores LOW and is never
            # defined (score_pointer).
            stats["site/exec-in-function-to-code" if new_code is not None else "site/exec-in-function"] += 1
            if new_code is not None:
                imm_hits[new_code].append(site)
        else:
            region = find_region(regions, starts, site.getOffset())
            stats[_orphan_site_kind(region, to_code)] += 1
            if region is not None:
                rgn_hits[region[0].getOffset()].append((site, target, to_code))

    return ptr_hits, rgn_hits, imm_hits, stats


def _data_site_kind(to_code, new_code):
    if not to_code:
        return "site/data-to-data"
    return "site/data-to-code" if new_code is not None else "site/data-to-known-function"


def _orphan_site_kind(region, to_code):
    """Where the fixup POINTS decides what the fixup IS. A value landing
    back in executable space is a jump-table entry -- data embedded in
    code, whose "region" starts at the table, not at a function. A value
    landing in data is an instruction operand (`push offset s_...`,
    `mov eax, g_Global`), which proves the bytes are real code."""
    if region is None:
        return "site/exec-other"
    return "site/exec-orphan-jumptable" if to_code else "site/exec-orphan-operand"


def score_pointer(program, pseudo, exec_set, target):
    """Confidence for a code-pointer target. Returns (confidence, reason, inside)."""
    fm = program.getFunctionManager()
    inside = fm.getFunctionContaining(target)
    if inside is not None:
        # A code pointer into the middle of a known function is a label or
        # jump-table entry, not a new entry point. Report it, never define it.
        return "LOW", "inside %s" % inside.getName(), inside

    valid = valid_subroutine(pseudo, target)
    after_padding = boundary_kind(program, target, exec_set) in ("PADDING", "START")
    aligned = (target.getOffset() % 16) == 0

    reasons = []
    if after_padding:
        reasons.append("after padding")
    if aligned:
        reasons.append("16-byte aligned")
    if valid:
        reasons.append("pseudo-valid")
    if has_call_reference(program, target):
        reasons.append("has CALL ref")

    if after_padding or aligned:
        conf = "VERY_HIGH" if valid else "MEDIUM"
    else:
        conf = "HIGH" if valid else "LOW"
    return conf, ", ".join(reasons) or "code pointer only", None


def relocs_align_with_decode(pseudo, start, end_offset, reloc_offsets):
    """Decode forward from `start` and check the linker's fixups agree.

    A 4-byte absolute operand can never begin at an instruction's first byte (that
    byte is the opcode), and it must lie wholly inside the instruction. So if every
    reloc site in the region lands strictly inside a decoded instruction, `start`
    is a correct instruction boundary; if any lands on an instruction start or
    straddles one, the decode is out of phase and `start` is not the entry.

    Returns (aligned, decoded_instruction_count).
    """
    pending = set(reloc_offsets)
    addr = start
    decoded = 0
    while pending and decoded < 8192 and addr is not None and addr.getOffset() <= end_offset:
        instr = decode(pseudo, addr)
        if instr is None:
            return False, decoded
        length = instr.getLength()
        if length <= 0:
            return False, decoded
        base = addr.getOffset()
        for off in list(pending):
            if base <= off < base + length:
                # On the opcode byte, or running past the instruction end: the
                # decode is out of phase with the linker's own record.
                if off == base or off + 4 > base + length:
                    return False, decoded
                pending.discard(off)
        decoded += 1
        addr = step(addr, length)
    return (len(pending) == 0), decoded


def region_confidence(called, aligned, boundary, valid):
    if called and aligned and valid:
        conf = "VERY_HIGH"
    elif aligned and boundary in ("PADDING", "START") and valid:
        conf = "HIGH"
    elif aligned and valid:
        conf = "MEDIUM"
    else:
        conf = "LOW"
    return conf


def score_region(program, pseudo, exec_set, start, relocs, aligned=None):
    """Confidence that a non-function code region's start is a function entry.

    relocs is (n_operand, n_jumptable), the relocs in the region by kind:

    n_operand   - relocs in the region whose value points at data (instruction
                  operands -> the bytes are provably code)
    n_jumptable - relocs whose value points back into code (jump-table entries ->
                  the bytes are probably an embedded table, not instructions)
    """
    n_operand, n_jumptable = relocs
    if n_operand == 0:
        # Nothing but code->code fixups: this is a jump table, and its start is a
        # table entry rather than a function entry. Report it, never define it.
        return "LOW", "jump table (%d code-target reloc(s), no operand reloc)" % n_jumptable

    valid = valid_subroutine(pseudo, start)
    boundary = boundary_kind(program, start, exec_set)
    called = has_call_reference(program, start)

    reasons = ["%d operand reloc(s)" % n_operand]
    if n_jumptable:
        reasons.append("%d jump-table reloc(s)" % n_jumptable)
    if aligned is False:
        # The linker says there is an absolute operand at a byte our decode does
        # not treat as one. Whatever this region is, `start` is not its entry.
        reasons.append("RELOC MISALIGNED - start is not an instruction boundary")
        return "LOW", ", ".join(reasons)
    if aligned:
        reasons.append("reloc-aligned decode")
    if called:
        reasons.append("has CALL ref")
    if boundary in ("PADDING", "START"):
        reasons.append("after padding")
    if valid:
        reasons.append("pseudo-valid")
    if boundary == "OTHER":
        reasons.append("mid-flow start")

    conf = region_confidence(called, aligned, boundary, valid)
    return conf, ", ".join(reasons)


def discover(program):
    """Returns (rows, stats, source_desc)."""
    exec_set = get_executable_set(program)
    pseudo = pseudo_disassembler(program)
    space = program.getAddressFactory().getDefaultAddressSpace()

    sites, source = collect_reloc_sites(program)
    print("  relocation sites: %d (via %s)" % (len(sites), source))
    if not sites:
        return [], Counter(), source

    print("  building non-function code regions...")
    regions = build_nonfunction_regions(program, exec_set)
    starts = [r[0].getOffset() for r in regions]
    print("  non-function code regions: %d" % len(regions))

    print("  classifying reloc sites...")
    ptr_hits, rgn_hits, imm_hits, stats = classify_sites(program, sites, exec_set, regions, starts)

    rows = []

    for tier, hits in ((TIER_PTR, ptr_hits), (TIER_IMM, imm_hits)):
        print("  scoring %d %s target(s)..." % (len(hits), tier))
        for target_off, sources in hits.items():
            target = space.getAddress(target_off)
            conf, reason, inside = score_pointer(program, pseudo, exec_set, target)
            rows.append({
                "addr": target,
                "tier": tier,
                "confidence": conf,
                "reason": reason,
                "inside": inside.getName() if inside is not None else None,
                "evidence": ["<- %s" % describe_target(program, s) for s in sources],
                "n_evidence": len(sources),
                "size": None,
            })

    print("  scoring %d code region(s)..." % len(rgn_hits))
    region_by_start = {r[0].getOffset(): r for r in regions}
    for start_off, hits in rgn_hits.items():
        start, end = region_by_start[start_off]
        n_jumptable = sum(1 for _s, _t, to_code in hits if to_code)
        n_operand = len(hits) - n_jumptable
        aligned = None
        if n_operand:
            aligned, _decoded = relocs_align_with_decode(
                pseudo, start, end.getOffset(),
                [s.getOffset() for s, _t, to_code in hits if not to_code])
        conf, reason = score_region(program, pseudo, exec_set, start,
                                    (n_operand, n_jumptable), aligned)
        # Only data-space targets are listed as evidence: those name what the
        # hidden code actually uses (strings, globals). Code-space targets are
        # jump-table destinations and say nothing about the region's purpose.
        evidence = []
        seen = set()
        for _site, target, to_code in hits:
            if target is None or to_code:
                continue
            name = describe_target(program, target)
            if name in seen:
                continue
            seen.add(name)
            evidence.append("-> %s" % name)
        rows.append({
            "addr": start,
            "tier": TIER_RGN,
            "confidence": conf,
            "reason": reason,
            "inside": None,
            "evidence": evidence,
            "n_evidence": len(hits),
            "size": end.getOffset() - start.getOffset() + 1,
        })

    return rows, stats, source


# ---------------------------------------------------------------------------
# Apply (mutates -- only under --apply)
# ---------------------------------------------------------------------------

def define_function(program, addr, monitor):
    from ghidra.app.cmd.disassemble import DisassembleCommand
    from ghidra.app.cmd.function import CreateFunctionCmd

    if program.getListing().getInstructionAt(addr) is None:
        # restrictedSet MUST be None so followFlow disassembles the whole function
        # rather than capping the body at the entry instruction.
        DisassembleCommand(addr, None, True).applyTo(program, monitor)
    return bool(CreateFunctionCmd(addr).applyTo(program, monitor))


def apply_row(program, addr, monitor):
    """What became of defining a function at `addr`: created, FAILED, already there or absorbed."""
    fm = program.getFunctionManager()
    if fm.getFunctionAt(addr) is not None:
        return "already"
    # An earlier row's followFlow disassembly may have swallowed this
    # address into a body it created; do not split it here.
    if fm.getFunctionContaining(addr) is not None:
        return "absorbed"
    return "created" if define_function(program, addr, monitor) else "FAILED"


def apply_rows(program, rows, min_conf, tiers):
    """Define the confident rows in one transaction. Returns (ok, created, failed, tried);
    ok is False when an error rolled it back, and nothing was created."""
    from ghidra.util.task import ConsoleTaskMonitor
    monitor = ConsoleTaskMonitor()
    threshold = CONF_RANK[min_conf]

    todo = [r for r in rows
            if r["tier"] in tiers
            and CONF_RANK[r["confidence"]] >= threshold
            and r["inside"] is None]
    todo.sort(key=lambda r: r["addr"].getOffset())

    results = Counter()
    with reported_transaction(program, "Define reloc-discovered functions") as tx:
        for i, row in enumerate(todo, 1):
            row["result"] = apply_row(program, row["addr"], monitor)
            results[row["result"]] += 1
            if i % 100 == 0:
                print("  ... %d/%d (created %d, failed %d)" % (
                    i, len(todo), results["created"], results["FAILED"]))
                sys.stdout.flush()

    if not tx.ok:
        for row in todo:
            row["result"] = "undone"
        return False, 0, 0, len(todo)
    return True, results["created"], results["FAILED"], len(todo)


# ---------------------------------------------------------------------------
# Report
# ---------------------------------------------------------------------------

def tier_summary(rows):
    """A line for each tier that has rows: how many, and how many of each confidence."""
    lines = []
    for tier in TIERS:
        counts = Counter(r["confidence"] for r in rows if r["tier"] == tier)
        if counts:
            lines.append("  %-16s %4d   %s" % (tier, sum(counts.values()), "  ".join(
                "%s=%d" % (c, counts[c]) for c in reversed(CONFIDENCE_ORDER) if counts[c])))
    return lines


def candidate_lines(row):
    """The report's lines on one candidate and the first of its evidence."""
    size = ("%5d b" % row["size"]) if row["size"] else "       "
    lines = ["%s  %-10s %s  n=%-3d %-9s %s" % (
        row["addr"], row["confidence"], size, row["n_evidence"],
        row.get("result") or "", row["reason"])]
    lines += ["        %s" % ev for ev in row["evidence"][:MAX_EVIDENCE]]
    extra = len(row["evidence"]) - MAX_EVIDENCE
    if extra > 0:
        lines.append("        ... %d more" % extra)
    return lines


def symbol_lines(rows):
    """Reverse index: which data/string symbols are referenced from code that no
    function covers. Each entry names a hidden function's job."""
    refs = defaultdict(list)
    for row in rows:
        if row["tier"] != TIER_RGN:
            continue
        for ev in row["evidence"]:
            refs[ev[3:]].append(row["addr"])
    lines = []
    for name in sorted(refs, key=lambda n: (-len(refs[n]), n)):
        addrs = refs[name]
        shown = ", ".join(str(a) for a in addrs[:6])
        more = "" if len(addrs) <= 6 else " ... +%d" % (len(addrs) - 6)
        lines.append("  %-48s %2d region(s): %s%s" % (name, len(addrs), shown, more))
    return lines


def write_report(path, program_name, rows, stats, source, mode="report only"):
    lines = ["Hidden Function Candidates (reloc-guided)"]
    lines.append("=" * 72)
    lines.append("Program: %s" % program_name)
    lines.append("Relocation source: %s" % source)
    lines.append("Mode: %s" % mode)
    lines.append("Total candidates: %d" % len(rows))
    lines += tier_summary(rows)
    lines.append("")
    lines.append("Reloc site classification:")
    for key, val in stats.most_common():
        lines.append("  %-28s %d" % (key, val))
    lines.append("")

    for tier in TIERS:
        sub = [r for r in rows if r["tier"] == tier]
        if not sub:
            continue
        sub.sort(key=lambda r: (-CONF_RANK[r["confidence"]], r["addr"].getOffset()))
        lines.append("=" * 72)
        lines.append("== %s (%d) ==" % (tier, len(sub)))
        lines.append("")
        for row in sub:
            lines += candidate_lines(row)
        lines.append("")

    lines.append("=" * 72)
    lines.append("== STRING/DATA EVIDENCE ==")
    lines.append("Symbols referenced from reloc sites inside non-function code.")
    lines.append("A symbol here is used by code Ghidra never turned into a function.")
    lines.append("")
    lines += symbol_lines(rows)
    lines.append("")

    with open(path, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def run(program, args, tiers, out_path):
    """Report, and with --apply define and save. Returns the exit code."""
    code = 0
    print("Discovering...")
    rows, stats, source = discover(program)

    print("\n=== plan (%d candidates) ===" % len(rows))
    print("\n".join(tier_summary(rows)))

    mode = "report only"
    if args.apply:
        mode = "APPLIED (>= %s, tiers %s)" % (args.min_confidence, ",".join(tiers))
        print("\n[apply] tiers=%s min-confidence=%s" % (",".join(tiers),
                                                       args.min_confidence))
        ok, created, failed, n = apply_rows(program, rows, args.min_confidence, tiers)
        code = int(not ok)
        print("Defined %d/%d function(s), %d failed." % (created, n, failed))
        if created:
            save(program)
            print("NEXT: run validate_function_ranges.py and "
                  "fix_function_boundaries.py as a QA gate.")

    write_report(out_path, args.program_name, rows, stats, source, mode)
    print("Report written to: %s" % out_path)
    if not args.apply:
        print("[dry-run] re-run with --apply to define them.")
    return code


def main():
    parser = argparse.ArgumentParser(
        description="Find hidden functions via the PE base relocation table.")
    parser.add_argument("project_path")
    parser.add_argument("project_name")
    parser.add_argument("program_name", nargs="?", default="nocturne.exe")
    parser.add_argument("--out", default=None)
    parser.add_argument("--apply", action="store_true",
                        help="Disassemble + create functions (default: report only)")
    parser.add_argument("--min-confidence", default="HIGH", choices=CONFIDENCE_ORDER,
                        help="Lowest confidence to define under --apply (default HIGH)")
    parser.add_argument("--tier", action="append", choices=TIERS, default=None,
                        help="Restrict --apply to a tier (repeatable; default both)")
    args = parser.parse_args()

    tiers = args.tier or list(TIERS)
    out_path = args.out or ("%s_hidden_functions.txt" % args.program_name)

    run_on_program(args.project_path, args.project_name, args.program_name,
                   lambda program: run(program, args, tiers, out_path))


if __name__ == "__main__":
    main()
