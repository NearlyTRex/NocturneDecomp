# Report of the MOVSD struct copies in the assembly, and which a code cave patch can replace

import functools
import glob
import json
import os
import re
from collections import Counter
from dataclasses import dataclass
from ghidra_annotations.annotations.pseudocode.report_common import (
    heading, is_crt_or_entry, pseudocode_base, write_report
)


RE_ASM_INSN = re.compile(
    r'^\s+(\S.*?)\s*;\s*([0-9a-fA-F]+)(?:\s*\|.*)?$')
RE_ASM_COMMENT = re.compile(r'^\s*;')
RE_ASM_SECTION = re.compile(r'^section\s')
RE_MOVSD = re.compile(r'^MOVSD\s+ES:', re.IGNORECASE)
RE_REP_MOVSD = re.compile(r'^MOVSD\.REP\s+ES:', re.IGNORECASE)
# Instructions unsafe to relocate into a cave for MOVSD patches.
# Mirrors can_borrow(text, for_movsd=True) in fix_movsd_caves.py:
#   - CALL/RET: modify ESP and use relative addressing
#   - All branches/loops: use relative addressing
#   - PUSH/POP/ADD ESP/SUB ESP: allowed (MOVSD uses ESI/EDI, not ESP)
RE_UNSAFE = re.compile(
    r'^(CALL|RET|'
    r'JMP|JZ|JNZ|JE|JNE|JL|JG|JLE|JGE|JA|JB|JAE|JBE|JC|JNC|JS|JNS|'
    r'JO|JNO|JP|JNP|JCXZ|JECXZ|LOOP|LOOPE|LOOPNE)\b',
    re.IGNORECASE)
# REP MOVSD setup patterns
RE_SUB_ESP_IMM = re.compile(r'^SUB\s+ESP\s*,\s*(0x[0-9a-fA-F]+|\d+)', re.IGNORECASE)
RE_MOV_ECX_IMM = re.compile(r'^MOV\s+ECX\s*,\s*(0x[0-9a-fA-F]+|\d+)', re.IGNORECASE)
RE_MOV_EDI_ESP = re.compile(r'^MOV\s+EDI\s*,\s*ESP$', re.IGNORECASE)
RE_SHR_ECX_IMM = re.compile(r'^SHR\s+ECX\s*,\s*(0x[0-9a-fA-F]+|\d+)', re.IGNORECASE)
# Whatever else writes ECX: a REP, a LOOP, an exchange, or an instruction it is the destination of.
# Not a call: a count loaded before one is only of use when the callee keeps ECX (crt_math's c_round does)
RE_ECX_WRITTEN = re.compile(
    r'^(?:LOOP|\w+\.REP|XCHG\b.*\b(?:ECX|CX|CL|CH)\b|(?!CMP|TEST|PUSH)\w+\s+(?:ECX|CX|CL|CH)\b)', re.IGNORECASE)
# Max dword count for struct copy patches (matches fix_movsd_caves.py)
MAX_REP_DWORDS = 13
# Collect branch targets
RE_BRANCH_TGT = re.compile(
    r'^(?:JMP|JZ|JNZ|JE|JNE|JL|JG|JLE|JGE|JA|JB|JAE|JBE|JC|JNC|JS|JNS|'
    r'JO|JNO|JP|JNP)\s+(?:.*\s)?0x([0-9a-fA-F]+)', re.IGNORECASE)
# How far back a REP MOVSD's setup is looked for
REP_SETUP_INSNS = 8


@dataclass(frozen=True)
class CopySite:
    """A run of MOVSD instructions."""
    func_name: str
    addr: int
    run: int
    # The bytes a patch can use: the copy's own and those borrowed beside it
    available: int
    # 'fixable', 'no_artifacts' or 'unfixable', and why the latter
    status: str
    reason: str = ''

    @property
    def cave_size(self):
        return self.run * 6 + 15  # 2*N MOVs + esi/edi adj + borrowed + JMP


@dataclass(frozen=True)
class RepSite:
    """A MOVSD.REP instruction."""
    func_name: str
    addr: int
    # None when ECX is not known
    dwords: int | None
    # 'byval', 'dynamic', 'too_large', 'fixable' or 'no_artifacts'
    status: str


def _patched_addresses(pseudocode_src_dir):
    """The addresses code_caves.json has a MOVSD patch for."""
    base = pseudocode_base(pseudocode_src_dir)
    caves_path = os.path.join(os.path.dirname(base), 'code_caves.json') if base else ''
    if not os.path.isfile(caves_path):
        return set()
    with open(caves_path, 'r', encoding='utf-8') as f:
        caves = json.load(f).get('caves', [])
    names = [alloc.get('name', '') for cave in caves for alloc in cave.get('allocations', [])]
    return {int(m.group(1), 16) for m in (re.search(r'movsd_([0-9a-f]+)', name) for name in names) if m}


def _game_listings(pseudocode_src_dir):
    """The .asm files of the game's own functions. The path is relative to
    pseudocode/src, so a CRT unit is crt/<unit>/<function>.asm."""
    for path in sorted(glob.glob(os.path.join(pseudocode_src_dir, '**', '*.asm'), recursive=True)):
        folder = os.path.dirname(os.path.relpath(path, pseudocode_src_dir))
        if not is_crt_or_entry(folder.replace(os.sep, '/')):
            yield path


def _instructions(asm_path):
    """(address, text) of each instruction of a listing."""
    with open(asm_path, 'r', encoding='utf-8') as f:
        lines = [line for line in f if not RE_ASM_COMMENT.match(line) and not RE_ASM_SECTION.match(line)]
    return [(int(m.group(2), 16), m.group(1).strip()) for m in map(RE_ASM_INSN.match, lines) if m]


def _has_bvar_artifacts(asm_path):
    """Whether the function's pseudocode has the bVar*-N pointer arithmetic."""
    base = asm_path[:-len('.asm')]
    source = next((base + ext for ext in ('.cpp', '.c') if os.path.isfile(base + ext)), None)
    if source is None:
        return False
    with open(source, 'r', encoding='utf-8') as f:
        return bool(re.search(r'\bbVar\w*\s*\*\s*-', f.read()))


def _instruction_size(instructions, index):
    """The instruction's size from the next one's address, or 0 when unknown.

    A function with several address ranges lists them one after another, so
    the next listed instruction can be in another range: a gap is not a size.
    An x86 instruction is at most 15 bytes.
    """
    if index + 1 >= len(instructions):
        return 0
    size = instructions[index + 1][0] - instructions[index][0]
    return size if 0 < size <= 15 else 0


def _borrow(instructions, indices, size, jump_targets):
    """(the size once the instructions at the indices are borrowed until 5 bytes are reached
    or one can't be moved, how many were borrowed)."""
    borrowed = 0
    for index in indices:
        addr, text = instructions[index]
        own = _instruction_size(instructions, index)
        if size >= 5 or addr in jump_targets or RE_UNSAFE.match(text) or not own:
            break
        size += own
        borrowed += 1
    return size, borrowed


def _copy_sites(func_name, instructions, has_artifacts, patched):
    """The CopySites of a function: groups of consecutive MOVSDs."""
    jump_targets = {int(m.group(1), 16) for m in (RE_BRANCH_TGT.match(text) for _, text in instructions) if m}
    sites = []
    end = 0
    for i, (addr, _text) in enumerate(instructions):
        if i < end or not RE_MOVSD.match(instructions[i][1]):
            continue
        end = i + 1
        while end < len(instructions) and RE_MOVSD.match(instructions[end][1]) and instructions[end][0] == addr + end - i:
            end += 1
        if addr in patched:
            continue
        run = end - i
        size, _ = _borrow(instructions, range(end, len(instructions)), run, jump_targets)
        size, before = _borrow(instructions, range(i - 1, -1, -1), size, jump_targets)
        start = instructions[i - before][0]
        if size < 5:
            status, reason = 'unfixable', 'only %d bytes available (need 5)' % size
        elif any(start < target < start + size for target in jump_targets):
            status, reason = 'unfixable', 'branch target inside patch range'
        else:
            status, reason = 'fixable' if has_artifacts() else 'no_artifacts', ''
        sites.append(CopySite(func_name, addr, run, size, status, reason))
    return sites


def _ecx_after(texts):
    """What ECX holds after the instructions, None when they don't tell.

    An inlined memcpy loads the byte count and shifts it down to dwords
    (MOV ECX,0x40; ...; SHR ECX,0x2; MOVSD.REP).
    """
    value = None
    for text in texts:
        loaded, shifted = RE_MOV_ECX_IMM.match(text), RE_SHR_ECX_IMM.match(text)
        if loaded:
            value = int(loaded.group(1), 0)
        elif shifted and value is not None:
            value >>= int(shifted.group(1), 0)
        elif RE_ECX_WRITTEN.match(text):
            value = None
    return value


def _rep_status(setup, dwords, has_artifacts):
    if any(map(RE_MOV_EDI_ESP.match, setup)) and any(map(RE_SUB_ESP_IMM.match, setup)):
        return 'byval'
    if dwords is None:
        return 'dynamic'
    if dwords > MAX_REP_DWORDS:
        return 'too_large'
    return 'fixable' if has_artifacts() else 'no_artifacts'


def _rep_sites(func_name, instructions, has_artifacts, patched):
    """The RepSites of a function."""
    sites = []
    for idx, (addr, text) in enumerate(instructions):
        if RE_REP_MOVSD.match(text) and addr not in patched:
            setup = [text for _, text in instructions[max(idx - REP_SETUP_INSNS, 0):idx]]
            dwords = _ecx_after(setup)
            sites.append(RepSite(func_name, addr, dwords, _rep_status(setup, dwords, has_artifacts)))
    return sites


def _function_section(title, sites, site_line, total=lambda sites: ''):
    """The sites under a title, grouped by function, the ones with the most sites first."""
    by_func = {}
    for site in sites:
        by_func.setdefault(site.func_name, []).append(site)
    lines = heading(title, '-')[:-1]
    for func_name, own in sorted(by_func.items(), key=lambda item: len(item[1]), reverse=True):
        lines.append("  %-70s  %2d sites%s" % (func_name, len(own), total(own)))
        lines += ["    0x%08x  %s" % (site.addr, site_line(site)) for site in own]
    return lines + [""]


def _copy_sections(sites, title, detail, total=lambda sites: ''):
    """A section for each number of MOVSDs. detail gives what follows a site's copied bytes."""
    lines = []
    for run in sorted({site.run for site in sites}, reverse=True):
        own = [site for site in sites if site.run == run]
        lines += _function_section(
            title % (run, run * 4, len(own)), own,
            lambda site: "%dx MOVSD (%d bytes copy%s" % (site.run, site.run * 4, detail(site)), total)
    return lines


def _rep_line(site):
    if site.dwords is None:
        return "REP MOVSD (dynamic count)"
    return "REP MOVSD %d dwords (%d bytes)" % (site.dwords, site.dwords * 4)


def _summary_lines(copies, reps, patched):
    """The report's counts."""
    copy_status, rep_status = Counter(site.status for site in copies), Counter(site.status for site in reps)
    lines = ["SUMMARY", "-" * 50]
    if patched:
        lines += ["Already patched (cave):    %d sites (excluded from counts below)" % len(patched), ""]
    lines.append("Consecutive MOVSD groups:  %d" % len(copies))
    for run, count in sorted(Counter(site.run for site in copies).items()):
        lines.append("  %dx MOVSD (%2d bytes):   %d sites" % (run, run * 4, count))
    lines += [
        "  Fixable (cave patch):   %d" % copy_status['fixable'],
        "  No artifacts (OK):      %d" % copy_status['no_artifacts'],
        "  Unfixable:              %d" % copy_status['unfixable'],
        "  Est. cave space:        ~%d bytes" % sum(site.cave_size for site in copies if site.status == 'fixable'),
        "",
        "REP MOVSD sites:           %d" % len(reps),
        "  Fixable (struct copy):  %d" % rep_status['fixable'],
        "  No artifacts (OK):      %d" % rep_status['no_artifacts'],
        "  Too large (buffer):     %d" % rep_status['too_large'],
        "  Dynamic count:          %d" % rep_status['dynamic'],
        "  Pass-by-value:          %d" % rep_status['byval'],
    ]
    if reps:
        lines += ["", "  REP MOVSD by copy size:"]
    unknown = sum(site.dwords is None for site in reps)
    if unknown:
        lines.append("    unknown count:        %d sites" % unknown)
    for dwords, count in sorted(Counter(site.dwords for site in reps if site.dwords is not None).items()):
        lines.append("    %3d dwords (%4d bytes): %d sites" % (dwords, dwords * 4, count))
    return lines + ["", "Total MOVSD sites:         %d" % (len(copies) + len(reps)), ""]


def generate_movsd_report(pseudocode_src_dir, output_path):
    """Generate a comprehensive report of all MOVSD struct copy sites.

    Detects:
      - Consecutive MOVSD groups (1x through Nx) — inline struct copies
      - MOVSD.REP pass-by-value — stack copies for function calls
      - MOVSD.REP general — struct-to-struct copies (matrices, etc.)

    For consecutive groups, checks whether each site has enough adjacent
    borrowable instructions to fit a 5-byte JMP for a code cave patch.
    """
    patched = _patched_addresses(pseudocode_src_dir)
    copies, reps = [], []
    for asm_path in _game_listings(pseudocode_src_dir):
        func_name = os.path.basename(asm_path)[:-len('.asm')]
        instructions = _instructions(asm_path)
        # A lone instruction has nothing beside it to tell what it copies
        if len(instructions) < 2:
            continue
        # Read only when a site's status hangs on it
        has_artifacts = functools.cache(functools.partial(_has_bvar_artifacts, asm_path))
        copies += _copy_sites(func_name, instructions, has_artifacts, patched)
        reps += _rep_sites(func_name, instructions, has_artifacts, patched)

    def with_status(sites, status):
        return [site for site in sites if site.status == status]

    lines = [
        *heading("MOVSD STRUCT COPY ANALYSIS"),
        "Ghidra's decompiler cannot analyze MOVSD string copy instructions, producing",
        "garbled bVar*-8 pointer arithmetic or for-loop decompositions. These can be",
        "fixed by replacing them with explicit MOV instructions in code caves.",
        "",
        *_summary_lines(copies, reps, patched),
        *_copy_sections(with_status(copies, 'fixable'), "FIXABLE %dx MOVSD SITES (%d bytes copy, %d sites)",
                        lambda site: ", %d bytes borrowable)" % site.available,
                        lambda sites: "  ~%d bytes" % sum(site.cave_size for site in sites)),
        *_copy_sections(with_status(copies, 'no_artifacts'),
                        "NO ARTIFACTS %dx MOVSD SITES (%d bytes copy, %d sites — decompiler handles OK)", lambda site: ")"),
        *_copy_sections(with_status(copies, 'unfixable'), "UNFIXABLE %dx MOVSD SITES (%d bytes copy, %d sites)",
                        lambda site: ")  " + site.reason),
    ]
    for status, title in (("fixable", "FIXABLE REP MOVSD STRUCT COPIES"),
                          ("no_artifacts", "REP MOVSD — NO ARTIFACTS (decompiler handles OK)"),
                          ("too_large", "REP MOVSD — TOO LARGE FOR STRUCT COPY (buffer/string)"),
                          ("dynamic", "REP MOVSD — DYNAMIC COUNT (ECX not known)"),
                          ("byval", "REP MOVSD — PASS-BY-VALUE")):
        sites = with_status(reps, status)
        if sites:
            lines += _function_section("%s (%d sites)" % (title, len(sites)), sites, _rep_line)

    write_report(
        os.path.join(output_path, 'movsd_analysis.txt'), '\n'.join(lines) + '\n', "MOVSD analysis",
        " (%d consecutive [%d fixable], %d REP [%d fixable, %d no-artifact, %d too-large, %d dynamic, %d byval])" % (
            len(copies), len(with_status(copies, 'fixable')), len(reps),
            *(len(with_status(reps, status)) for status in ("fixable", "no_artifacts", "too_large", "dynamic", "byval"))))
