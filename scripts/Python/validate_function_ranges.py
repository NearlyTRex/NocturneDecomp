#!/usr/bin/env python3
"""
validate_function_ranges.py

Detect "fragmented" function definitions - functions whose body does NOT cover
all the code that belongs to them, usually because auto-analysis stopped
disassembling partway through (a branch/fall-through lands on bytes that were
never turned into instructions). This is the class of problem that had to be
fixed by hand in nocedit.exe: a function that visibly continues, but whose tail
(or an interior block) is left as raw undefined bytes.

Signals (per function, thunks/externals skipped):
  FLOW_UNDEFINED - an instruction inside the function jumps / falls through to
                   an executable address that is NOT a defined instruction. The
                   function flows into un-disassembled bytes -> fragmented. (HIGH)
  FLOW_ORPHAN    - flows into disassembled code that belongs to NO function. The
                   code exists but the body never absorbed it. (MEDIUM)
  BODY_HOLE      - undefined bytes strictly inside [entry .. bodyMax] that aren't
                   claimed by another function. An interior gap in the body. (MEDIUM)
  ENTRY_UNDEFINED - the entry itself was never disassembled, so the body is a
                   byte or two of raw data and nothing else here can see it. (HIGH)
  FALLTHROUGH_INTO_FUNCTION - a non-call instruction falls through into another
                   function's entry. Code does not fall into a function, so that
                   function is this one's continuation: an entry split in two. (HIGH)
  PADDING_FUNCTION - the whole body is alignment padding (`mov ecx,ecx`,
                   `lea edx,[edx+0]`): a phantom defined on the run before a real
                   entry, which nothing calls. (HIGH)
  SWITCH_UNRESOLVED - a `jmp [reg*4 + table]` with no flows: auto-analysis never
                   recovered the switch, so its cases belong to no function and the
                   table is exported as data pointing at bare LAB_ code. (HIGH)

Inter-function jumps (tail calls, shared code) are NOT flagged - a target that
lands inside a *different* function is legitimate. A fall-through is not a jump.

Report-first. Pass --fix to repair: disassemble the missing targets (and an
undisassembled entry) following flow, then recompute each affected function's
body with CreateFunctionCmd.fixupFunctionBody (which preserves the function's
name and signature - it does not delete/recreate). That recompute also absorbs
FLOW_ORPHAN code. --fix iterates until no new fragments appear (bounded by
--max-passes) since fixing one tail can reveal the next.

SWITCH_UNRESOLVED is fixed the way Ghidra's Decompiler Switch Analysis does it:
the decompiler recovers the table, and DecompilerSwitchAnalysisCmd adds the
COMPUTED_JUMP references, the caseD_/switchdataD_ labels and the body fixup.

PADDING_FUNCTION is reported, not fixed; the report prints the delete_function.py
command, which still refuses one that something references.

FALLTHROUGH_INTO_FUNCTION is reported, not fixed: the repair deletes the second
function and moves its name (it often holds the real one) to the first entry,
which is a naming decision. The report prints the delete_function.py command.
Review each first: Watcom shares a tail between functions, so a branch's
`xor eax,eax; ret` path can run into a tiny function with that exact body
(CCurtain_renderTransparent into getCollisionType); an empty virtual can be a
`ret` byte inside another function (bw3's CWater_process in calculateVisibleTiles);
and the CRT has functions with several entries. None of these is a split.

Usage:
    python3 -u validate_function_ranges.py <project_dir> <project_name> <program_name> \\
        [--out FILE] [--fix] [--max-passes N]

Examples:
    python3 -u validate_function_ranges.py ./projects NocturneEdit nocturne.exe
    python3 -u validate_function_ranges.py ./projects NocturneEdit nocturne.exe --fix

@author NearlyTRex
@category Annotations
"""

import re
import argparse

# A body that ends in padding "falls into" the next entry without being split from it
from alignment_nop import is_alignment_nop
from ghidra_session import run_on_program, save, transaction

SEVERITY_ORDER = ["MEDIUM", "HIGH"]

# `dword ptr [EDI*0x4 + 0x4c51bc]`: a dword table indexed by a register. An indirect
# jump of any other form (`jmp eax`, `jmp [eax + 0x10]`) is a tail call, not a switch.
_JUMP_TABLE_RE = re.compile(r"\[\w+\s*\*\s*(?:0x)?4\s*\+\s*(0x[0-9a-fA-F]+)\]")

# Seconds the decompiler gets per function when recovering a switch
DECOMPILE_TIMEOUT = 60


def unresolved_jump_table(instr):
    """The table address of a switch jump analysis never resolved, else None."""
    ft = instr.getFlowType()
    if not (ft.isJump() and ft.isComputed()) or instr.getFlows():
        return None
    if instr.getNumOperands() < 1:
        return None
    m = _JUMP_TABLE_RE.search(instr.getDefaultOperandRepresentation(0))
    return int(m.group(1), 16) if m else None


def get_executable_set(program):
    from ghidra.program.model.address import AddressSet
    exec_set = AddressSet()
    for block in program.getMemory().getBlocks():
        if block.isExecute() and block.isInitialized():
            exec_set.add(block.getStart(), block.getEnd())
    return exec_set


def is_undefined(program, addr):
    """True if addr is not inside any defined instruction or defined data."""
    listing = program.getListing()
    if listing.getInstructionContaining(addr) is not None:
        return False
    from ghidra.program.model.listing import Data
    cu = listing.getCodeUnitContaining(addr)
    if cu is None:
        return True
    if isinstance(cu, Data):
        return not cu.isDefined()
    return False



def scan_function(program, func, exec_set, fm):
    """Return a list of fragmentation findings for one function."""
    listing = program.getListing()
    body = func.getBody()
    entry = func.getEntryPoint()
    findings = []
    seen_targets = set()

    if listing.getInstructionAt(entry) is None and is_undefined(program, entry):
        findings.append({
            "kind": "ENTRY_UNDEFINED", "severity": "HIGH",
            "from": entry, "target": entry,
            "note": "entry never disassembled",
        })

    instructions = list(listing.getInstructions(body, True))
    if instructions and all(is_alignment_nop(i) for i in instructions):
        findings.append({
            "kind": "PADDING_FUNCTION", "severity": "HIGH",
            "from": entry, "target": entry,
            "note": "body is only alignment padding (%d instruction(s))" % len(instructions),
        })

    for instr in instructions:
        table = unresolved_jump_table(instr)
        if table is not None:
            findings.append({
                "kind": "SWITCH_UNRESOLVED", "severity": "HIGH",
                "from": instr.getAddress(), "target": instr.getAddress(),
                "note": "jump table at %08x never recovered" % table,
            })
        fallthrough = instr.getFallThrough()
        if fallthrough is not None and not instr.getFlowType().isCall() \
                and not is_alignment_nop(instr):
            into = fm.getFunctionAt(fallthrough)
            if into is not None and into.getEntryPoint() != entry:
                findings.append({
                    "kind": "FALLTHROUGH_INTO_FUNCTION", "severity": "HIGH",
                    "from": instr.getAddress(), "target": fallthrough,
                    "note": "%s falls into %s" % (instr.getMnemonicString(), into.getName()),
                    "into": into,
                })
        ft = instr.getFlowType()
        # non-call control-flow targets: jump targets + fall-through
        targets = []
        if ft.isJump():
            for t in instr.getFlows():
                targets.append(t)
        if fallthrough is not None:
            targets.append(fallthrough)

        for t in targets:
            if t is None or not exec_set.contains(t):
                continue
            key = t.getOffset()
            if key in seen_targets:
                continue

            at = listing.getInstructionAt(t)
            if at is None:
                # only real if the bytes are undefined (not defined data)
                if is_undefined(program, t):
                    seen_targets.add(key)
                    findings.append({
                        "kind": "FLOW_UNDEFINED", "severity": "HIGH",
                        "from": instr.getAddress(), "target": t,
                        "note": "%s -> undefined" % instr.getMnemonicString(),
                    })
            else:
                owner = fm.getFunctionContaining(t)
                if owner is None:
                    seen_targets.add(key)
                    findings.append({
                        "kind": "FLOW_ORPHAN", "severity": "MEDIUM",
                        "from": instr.getAddress(), "target": t,
                        "note": "%s -> orphan code" % instr.getMnemonicString(),
                    })
                # owner is another function -> legit inter-function jump; owner
                # is this function -> normal. Neither is flagged.

    # interior body holes: [entry..bodyMax] minus body, undefined & unclaimed
    from ghidra.program.model.address import AddressSet
    body_max = body.getMaxAddress()
    if body_max is not None and body_max.compareTo(entry) > 0:
        span = AddressSet(entry, body_max)
        gaps = span.subtract(body)
        for rng in gaps.getAddressRanges():
            a = rng.getMinAddress()
            if is_undefined(program, a) and fm.getFunctionContaining(a) is None:
                findings.append({
                    "kind": "BODY_HOLE", "severity": "MEDIUM",
                    "from": entry, "target": a,
                    "note": "interior gap %s-%s" % (rng.getMinAddress(),
                                                    rng.getMaxAddress()),
                })

    return findings


def scan_all(program, exec_set, fm, log):
    results = []  # (func, findings)
    funcs = [f for f in fm.getFunctions(True)
             if not f.isThunk() and not f.isExternal()]
    total = len(funcs)
    log("Scanning %d functions for fragmentation..." % total)
    for i, func in enumerate(funcs):
        if i and i % 1000 == 0:
            log("  ...%d/%d" % (i, total))
        findings = scan_function(program, func, exec_set, fm)
        if findings:
            results.append((func, findings))
    return results


# ---------------------------------------------------------------------------
# Fix
# ---------------------------------------------------------------------------

def _first_defined_unit(program, start, span):
    """First defined instruction/data code unit overlapping [start, start+span).

    Used to find what obstructs disassembling the instruction at `start`: an x86
    instruction is at most 15 bytes, so a span of 16 covers the first instruction's
    footprint. Returns the CodeUnit or None if the whole window is undefined.
    """
    listing = program.getListing()
    for i in range(span):
        a = start.add(i)
        insn = listing.getInstructionContaining(a)
        if insn is not None:
            return insn
        d = listing.getDefinedDataContaining(a)
        if d is not None:
            return d
    return None


def _clear_orphan_run(program, start, cap=512):
    """Clear the contiguous run of ORPHAN (no owning function) defined code units
    starting at/after `start`, tolerating undefined bytes in between, and stopping
    at the first function-owned unit (never clears code that belongs to a function)
    or after `cap` bytes. Returns (n_cleared, clear_min, clear_max) or (0, None, None).
    """
    from ghidra.program.model.listing import Data
    listing = program.getListing()
    fm = program.getFunctionManager()
    a = start
    end_off = start.getOffset() + cap
    clear_max = None
    n = 0
    while a is not None and a.getOffset() < end_off:
        cu = listing.getCodeUnitAt(a)
        if cu is None:
            a = a.add(1)
            continue
        insn = listing.getInstructionAt(a)
        defined = (insn is not None) or (isinstance(cu, Data) and cu.isDefined())
        if defined:
            if fm.getFunctionContaining(a) is not None:
                break  # belongs to a function - stop, do not clear it
            clear_max = cu.getMaxAddress()
            n += 1
        a = cu.getMaxAddress().add(1)
    if clear_max is None:
        return (0, None, None)
    listing.clearCodeUnits(start, clear_max, False)
    return (n, start, clear_max)


def switch_recoverer(program, monitor):
    """(recover, dispose): recover(func) runs Ghidra's switch analysis on one function.

    The decompiler is set up exactly as the Decompiler Switch Analysis analyzer sets
    it up, then DecompilerSwitchAnalysisCmd writes what it recovered back into the
    listing. Returns whether the command reported success.
    """
    from ghidra.app.decompiler import DecompInterface
    from ghidra.app.cmd.function import DecompilerSwitchAnalysisCmd
    from ghidra.app.plugin.core.analysis import SwitchAnalysisDecompileConfigurer
    ifc = DecompInterface()
    SwitchAnalysisDecompileConfigurer(program).configure(ifc)
    ifc.openProgram(program)

    def recover(func):
        results = ifc.decompileFunction(func, DECOMPILE_TIMEOUT, monitor)
        if results is None or results.getHighFunction() is None:
            return False
        return bool(DecompilerSwitchAnalysisCmd(results).applyTo(program, monitor))

    return recover, ifc.dispose


def disassemble_target(program, func, target, monitor):
    """Disassemble a target of `func`, clearing stale units in its way.

    Returns (whether there is code there now, the function in the way or None)."""
    from ghidra.app.cmd.disassemble import DisassembleCommand
    listing = program.getListing()
    DisassembleCommand(target, None, True).applyTo(program, monitor)
    if listing.getInstructionAt(target) is not None:
        return True, None
    # blocked - diagnose the obstruction in target's first-instruction window
    blk = _first_defined_unit(program, target, 16)
    if blk is None:
        return False, None  # undefined but still won't disassemble; leave for the report
    owner = program.getFunctionManager().getFunctionContaining(blk.getMinAddress())
    if owner is not None and owner.getEntryPoint() != func.getEntryPoint():
        # misaligned/overlapping function -> delete_function, not here
        return False, {
            "victim": func.getEntryPoint(), "victim_name": func.getName(),
            "target": target,
            "blocker_entry": owner.getEntryPoint(),
            "blocker_name": owner.getName(),
        }
    # orphan (or self) obstruction -> clear the stale run and retry
    n, cmin, cmax = _clear_orphan_run(program, target)
    if not n:
        return False, None
    DisassembleCommand(target, None, True).applyTo(program, monitor)
    if listing.getInstructionAt(target) is None:
        return False, None
    print("    cleared %d stale orphan unit(s) [%s-%s] blocking %s, "
          "re-disassembled" % (n, cmin, cmax, target))
    return True, None


def fixup_function(program, func, findings, monitor, fix_holes, recover_switch=None):
    """Disassemble missing targets following flow, then recompute the body.

    BODY_HOLE gaps are skipped unless fix_holes is set: interior holes are usually
    alignment padding (they end on 8/16-byte boundaries), and disassembling padding
    would create garbage instructions.

    When a FLOW_UNDEFINED target won't disassemble because conflicting code occupies
    its first-instruction bytes (DisassembleCommand returns True but creates nothing -
    status "Disassembler requires a start which is an undefined code unit"), the
    obstruction is diagnosed:
      * an ORPHAN stale mis-disassembly (owned by no function) is cleared and the
        target re-disassembled;
      * an overlapping FUNCTION (a misaligned/hallucinated function whose entry sits
        inside this function's real tail) is NOT touched - it is returned as a blocker
        so the caller can point the user at delete_function.py.

    A SWITCH_UNRESOLVED finding is handed to `recover_switch` (see switch_recoverer),
    once per function however many switches it holds: one decompile covers them all.
    It counts as progress only if a jump it named now has flows.

    Returns (progressed, blockers): progressed is True if any real disassembly/body
    change happened; blockers is a list of dicts describing function-blocked tails.
    """
    from ghidra.app.cmd.function import CreateFunctionCmd
    listing = program.getListing()

    kinds = ("FLOW_UNDEFINED", "ENTRY_UNDEFINED", "BODY_HOLE") if fix_holes \
        else ("FLOW_UNDEFINED", "ENTRY_UNDEFINED")
    progressed = False
    blockers = []
    switches = [f["from"] for f in findings if f["kind"] == "SWITCH_UNRESOLVED"]
    if switches and recover_switch is not None:
        recover_switch(func)
        progressed = any(listing.getInstructionAt(a).getFlows() for a in switches)
    for f in findings:
        if f["kind"] not in kinds:
            continue
        t = f["target"]
        if listing.getInstructionAt(t) is not None:
            continue
        disassembled, blocker = disassemble_target(program, func, t, monitor)
        progressed = progressed or disassembled
        if blocker is not None:
            blockers.append(blocker)

    # recompute body preserving the function's name/signature
    ok = bool(CreateFunctionCmd.fixupFunctionBody(program, func, monitor))
    return (progressed or ok, blockers)


# ---------------------------------------------------------------------------
# Report
# ---------------------------------------------------------------------------

def write_report(path, program_name, results, fixed):
    def sev_rank(findings):
        return max(SEVERITY_ORDER.index(f["severity"]) for f in findings)

    results_sorted = sorted(
        results, key=lambda r: (-sev_rank(r[1]), r[0].getEntryPoint().getOffset()))

    n_high = sum(1 for _, fs in results if any(f["severity"] == "HIGH" for f in fs))
    n_med = len(results) - n_high

    lines = []
    lines.append("Fragmented Function Report")
    lines.append("=" * 60)
    lines.append("Program: %s" % program_name)
    lines.append("Fragmented functions: %d" % len(results))
    lines.append("  with HIGH (undefined flow or entry, or split entry): %d" % n_high)
    lines.append("  MEDIUM only (orphan code / interior gap): %d" % n_med)
    lines.append("Mode: %s" % ("FIXED" if fixed else "report only"))
    lines.append("")
    for func, findings in results_sorted:
        worst = "HIGH" if any(f["severity"] == "HIGH" for f in findings) else "MEDIUM"
        lines.append("%-10s  %-6s  %s  (%d issue%s)" % (
            func.getEntryPoint(), worst, func.getName(),
            len(findings), "" if len(findings) == 1 else "s"))
        for f in findings[:8]:
            lines.append("      %-14s from %-10s -> %-10s  %s" % (
                f["kind"], f["from"], f["target"], f["note"]))
        if len(findings) > 8:
            lines.append("      ... +%d more" % (len(findings) - 8))
    text = "\n".join(lines) + "\n"
    with open(path, "w", encoding="utf-8") as fh:
        fh.write(text)
    print(text[:4000])
    if len(text) > 4000:
        print("... (report truncated in console; full report on disk)")
    print("Report written to: %s" % path)


# ---------------------------------------------------------------------------
# Core
# ---------------------------------------------------------------------------

def _repair_pass(program, results, monitor, fix_holes, recover):
    """Repair each function once: (whether anything changed, the blocked tails by where they are)."""
    changed, blocked = False, {}
    for func, findings in results:
        progress, blockers = fixup_function(program, func, findings, monitor, fix_holes, recover)
        changed = changed or progress
        blocked.update({(b["victim"].getOffset(), b["blocker_entry"].getOffset()): b for b in blockers})
    return changed, blocked


def _repair(program, results, max_passes, fix_holes, log):
    """Repair the fragmented functions, scanning again after each pass.

    Returns:
        (the findings that remain, the blocked tails, whether anything changed)
    """
    from ghidra.util.task import ConsoleTaskMonitor
    monitor = ConsoleTaskMonitor()
    changed, all_blockers = False, {}
    # The decompiler is only started when there is a switch to recover, and is
    # always disposed: a leaked one keeps a native process alive past the run.
    recover, dispose = None, None
    if any(f["kind"] == "SWITCH_UNRESOLVED" for _, fs in results for f in fs):
        recover, dispose = switch_recoverer(program, monitor)
    try:
        for p in range(1, max_passes + 1):
            log("Fix pass %d: repairing %d functions..." % (p, len(results)))
            with transaction(program, "Fix fragmented functions (pass %d)" % p):
                pass_changed, blocked = _repair_pass(program, results, monitor, fix_holes, recover)
            changed = changed or pass_changed
            all_blockers.update(blocked)
            # re-scan to see what remains
            results = scan_all(program, get_executable_set(program), program.getFunctionManager(), log)
            log("  after pass %d: %d fragmented remain" % (p, len(results)))
            if not results:
                break
    finally:
        if dispose is not None:
            dispose()
    return results, list(all_blockers.values()), changed


def _log_blockers(blockers, program_name, log):
    if not blockers:
        return
    log("")
    log("!! %d fragmented tail(s) BLOCKED by an overlapping function - likely a"
        % len(blockers))
    log("   misaligned/hallucinated function whose entry sits inside a real")
    log("   function's tail. Not auto-fixable here (would need a delete):")
    for b in sorted(blockers, key=lambda x: x["victim"].getOffset()):
        log("   %s %-40s tail@%s blocked by %s @ %s" % (
            b["victim"], b["victim_name"], b["target"],
            b["blocker_name"], b["blocker_entry"]))
    log("   -> verify each is bogus, then:")
    log("      delete_function.py <ABS>/projects <project> %s %s --apply --undefine" % (
        program_name, " ".join("--addr %s" % a for a in sorted({str(b["blocker_entry"]) for b in blockers}))))
    log("      then re-run validate_function_ranges.py ... --fix")


def _log_splits(results, program_name, log):
    splits = sorted({(f["into"].getEntryPoint().getOffset(), str(f["into"].getEntryPoint()),
                      f["into"].getName(), str(func.getEntryPoint()), func.getName())
                     for func, findings in results for f in findings
                     if f["kind"] == "FALLTHROUGH_INTO_FUNCTION"})
    if not splits:
        return
    log("")
    log("!! %d function(s) are the continuation of the function before them (an"
        % len(splits))
    log("   entry split in two). Delete the continuation, keep the better name on")
    log("   the first entry (its _FUN_ suffix must be that entry), then --fix:")
    for _off, into_addr, into_name, head_addr, head_name in splits:
        log("   %s %-40s continues %s %s" % (into_addr, into_name, head_addr, head_name))
    log("      delete_function.py <ABS>/projects <project> %s %s --apply --force" % (
        program_name, " ".join("--addr %s" % s[1] for s in splits)))


def _log_padding(results, program_name, log):
    padding = sorted({(func.getEntryPoint().getOffset(), str(func.getEntryPoint()), func.getName())
                      for func, findings in results for f in findings
                      if f["kind"] == "PADDING_FUNCTION"})
    if not padding:
        return
    log("")
    log("!! %d function(s) are only alignment padding. Delete them:" % len(padding))
    for _off, addr, name in padding:
        log("   %s %s" % (addr, name))
    log("      delete_function.py <ABS>/projects <project> %s %s --apply" % (
        program_name, " ".join("--addr %s" % p[1] for p in padding)))


def run(program, out_path, do_fix, max_passes, fix_holes):
    log = print
    results = scan_all(program, get_executable_set(program), program.getFunctionManager(), log)
    log("Found %d fragmented functions." % len(results))

    changed = False
    if do_fix and results:
        results, blockers, changed = _repair(program, results, max_passes, fix_holes, log)
        _log_blockers(blockers, program.getName(), log)
    _log_splits(results, program.getName(), log)
    _log_padding(results, program.getName(), log)

    write_report(out_path, program.getName(), results, do_fix)
    return changed


def run_and_save(program, args, out_path):
    """Report, and with --fix repair and save."""
    if run(program, out_path, args.fix, args.max_passes, args.fix_holes) and args.fix:
        save(program)


def main():
    parser = argparse.ArgumentParser(
        description="Detect (and optionally fix) fragmented function definitions.")
    parser.add_argument("project_path")
    parser.add_argument("project_name")
    parser.add_argument("program_name", nargs="?", default="nocturne.exe")
    parser.add_argument("--out", default=None)
    parser.add_argument("--fix", action="store_true",
                        help="Disassemble missing code (FLOW_UNDEFINED, ENTRY_UNDEFINED), "
                             "recover switches (SWITCH_UNRESOLVED) and recompute bodies, "
                             "which also absorbs FLOW_ORPHAN code, then save")
    parser.add_argument("--fix-holes", action="store_true",
                        help="Also disassemble interior BODY_HOLE gaps (usually alignment padding - off by default)")
    parser.add_argument("--max-passes", type=int, default=4)
    args = parser.parse_args()

    out_path = args.out or ("%s_fragmented_functions.txt" % args.program_name)

    run_on_program(args.project_path, args.project_name, args.program_name,
                   lambda program: run_and_save(program, args, out_path))


if __name__ == "__main__":
    main()
