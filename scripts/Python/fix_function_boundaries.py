#!/usr/bin/env python3
"""
fix_function_boundaries.py

Detect (and optionally fix) functions whose ENTRY POINT is wrong - the class of
error that shows up after a define pass (find_missing_functions.py, manual work)
when a function was started a few bytes too late, leaving its real prologue
orphaned, or when one real function got split into two.

This is complementary to validate_function_ranges.py: that tool fixes a function
whose *body* doesn't cover all its code (tail/interior left undisassembled). This
tool fixes a function whose *start* is wrong - orphaned bytes that PRECEDE the
entry, which the body-coverage scan can't see.

Five detected classes (thunks/externals skipped):

  ENTRY_LATE  - the instruction ending immediately before a function's entry is
                orphaned (belongs to no function) and falls through into the
                entry. Walking that fall-through chain back to a boundary
                (padding / data / another function) gives the true start. The
                function was defined too late; recreate it at the true start.
                (e.g. a `sub esp,N` / `mov eax,[esp+x]` prologue left orphaned.)

  SPLIT       - the instruction before a function's entry belongs to a DIFFERENT
                function A and falls through into this entry B. A real function
                doesn't fall through into another's entry, so A+B are one
                function that got split. Remove B and re-absorb it into A.

  ENTRY_EARLY - the entry sits in the inter-function ALIGNMENT PADDING before the
                real code: the function begins with a run of multi-byte NOPs
                (`NOP`, `LEA EAX,[EAX]`, `MOV ECX,ECX`, `XCHG AX,AX`), the entry
                is not 16-aligned, and skipping the NOP run lands exactly on a
                16-aligned address inside the body. The function was defined too
                early and swallowed the preceding padding; recreate it at the
                aligned address. Neither ENTRY_LATE nor SPLIT can see this: the
                padding belongs to *this* function and nothing falls into it.
                Gated on there being no incoming references to the padding entry
                (a real entry gets called; padding does not).

  ENTRY_MISALIGNED
              - the entry is not on a real instruction boundary at all: it sits
                INSIDE an instruction, so every question asked *at* the entry
                returns a phase-shifted decode. This is why ENTRY_EARLY misses
                it -- that class asks what instruction is at the entry and tests
                it with is_alignment_nop, but an entry bisecting `8D 52 00`
                (`LEA EDX,[EDX]`) comes back as `PUSH EDX`, not a NOP, so its
                run length is 0 and it bails. ENTRY_LATE/SPLIT need *defined*
                code before the entry and OVERLAP needs a preceding function
                flowing into an undefined gap, so a shifted entry sitting after
                a clean RET matches none of them.
                Detected by sweeping instruction starts from a trusted anchor
                (the byte after the previous function's body) and checking
                whether the entry is among them. The correction runs in BOTH
                directions, which is why it is not a special case of
                ENTRY_EARLY: an entry inside padding moves FORWARD past the NOP
                run (0040e1cc -> 0040e1d0), while an entry inside the real first
                instruction moves BACK to it (0040e2e1 -> 0040e2e0).
                Gated on zero incoming refs to the bogus entry.

  OVERLAP     - a phase-shifted / misaligned HALLUCINATION: the entry sits after a
                run of UNDEFINED bytes that a preceding function V flows into, i.e.
                B was defined mid-instruction inside V's real (still-undisassembled)
                tail; B then x86-resyncs into V's genuine tail (often sharing its
                `ret`). Predecessor bytes are undefined (not defined code, not NOP
                padding), so ENTRY_LATE/SPLIT/ENTRY_EARLY are all blind to it - it
                otherwise only shows up as V's HIGH FLOW_UNDEFINED tail in
                validate_function_ranges. Gated on B having ZERO incoming refs and
                not being a vtable slot. The fix is a DELETE of B (+ undefine its
                body); the victim's tail is then rebuilt by validate --fix. Because
                DELETE is destructive and unlike the boundary moves, OVERLAP is
                always detected/reported but only acted on with --kind OVERLAP.

The ENTRY_* / SPLIT fixes remove the mis-defined function(s) and rebuild via flow
analysis. By default the function's NAME, SIGNATURE (return type, parameter
names/types/storage), calling convention, no-return flag, namespace, comments and
local variables are snapshotted before removal and re-applied afterwards - pass
--no-preserve to get the old lossy behaviour (rebuild resets everything but the
name). Anything that fails to restore is reported loudly.

Safety rails:
  * `removeFunction()` demotes the old function symbol to a plain global label
    rather than deleting it, which would strand a phantom symbol named for the
    old address in alignment padding (visible in exported symbols_label buckets,
    marked importable). `clear_vacated_symbol()` deletes it, matching by exact
    name and address so genuine LAB_*/jump-target labels survive.
  * Functions whose body overlaps a CODE_CAVE range (annotations/<prog>/code_caves.json)
    or contains a byte-patch address (byte_patches.json) are SKIPPED by default -
    rebuilding flow across relocated/patched code can produce garbage bodies.
    Override with --allow-patched.
  * --exclude REGEX (repeatable) drops findings by function name, e.g.
    --exclude '^crt_' to leave the CRT alone.
  * SPLIT is only reported when B has NO references from outside A, of any type,
    AND B does not occupy a vtable slot. Both checks matter and neither is
    redundant:
      - Reference check counts every RefType, not just calls. A C++ virtual
        method is reached through a vtable, which Ghidra records as a **DATA**
        reference, so a calls-only filter reports it as uncalled.
      - Vtable veto reads annotations/<prog>/vtables/*.json off disk, so it holds
        even if the reference data is incomplete.
    A genuine SPLIT fragment is reachable ONLY by flow from inside A - e.g. the
    shared `return 0` tail of checkNameHash_FUN_0040c700, entered by a JZ.
  * --split-strong-only restricts SPLIT to cases where A's body is *fragmented
    around* B. **This is a filter, NOT a safety gate.** It once shipped as
    "near-proof of a real split" and that was wrong in the worst way: a small
    virtual method sitting between two chunks of a neighbour produces exactly
    this shape, so the flag actively SELECTED FOR the vtable-absorption bug. It
    is only meaningful once the reference + vtable checks above have run.

  * An ENTRY_EARLY or ENTRY_MISALIGNED correction is never applied when the last
    non-padding instruction before it falls through into it (a loop-closing `Jcc`,
    a `PUSH`, a `CALL`): Watcom aligns branch targets inside a function as well as
    entries, so that address is a join inside the previous function. The bogus
    entry is reported and skipped; deleting it and letting validate_function_ranges
    --fix re-absorb the bytes is the repair.

Prefer fixing bodies (validate_function_ranges) before trusting fallthrough-only
SPLITs at all - if A's real body ends in a RET before B, the fall-through that
the detector keys on is itself an artifact of A's truncated body.

Report-first. Pass --apply to mutate + save. Manual overrides via
--fix WRONG=CORRECT (repeatable) bypass detection for a specific entry.

Usage:
    python3 -u fix_function_boundaries.py <project_dir> <project_name> [program] \\
        [--apply] [--only-fun] [--exclude REGEX] [--allow-patched] [--no-preserve] \\
        [--kind ENTRY_LATE,SPLIT,ENTRY_EARLY] [--fix 1000a177=1000a170 ...] [--out FILE]

Examples:
    python3 -u fix_function_boundaries.py $PWD/projects NocturneEdit tridx7.dll
    python3 -u fix_function_boundaries.py $PWD/projects NocturneEdit nocedit.exe --exclude '^crt_'
    python3 -u fix_function_boundaries.py $PWD/projects NocturneEdit nocedit.exe \\
        --kind ENTRY_EARLY --exclude '^crt_' --apply
    python3 -u fix_function_boundaries.py $PWD/projects NocturneEdit nocturne.exe --apply --only-fun

@author NearlyTRex
@category Annotations
"""

import os
import re
import json
import argparse
from collections.abc import Collection
from dataclasses import dataclass

from boundary_detect import byte_before, detect
from ghidra_session import java_error, reported_transaction, run_on_program, save
from function_snapshot import clear_vacated_symbol, restore_function, snapshot_function

# OVERLAP is always detected/reported but is NOT in the default apply set: its
# action is a DELETE (of a bogus function), which is a different, destructive
# operation from the boundary moves - require an explicit --kind OVERLAP to act.
DEFAULT_KINDS = ("ENTRY_LATE", "SPLIT", "ENTRY_EARLY", "ENTRY_MISALIGNED")
ALL_KINDS = ("ENTRY_LATE", "SPLIT", "ENTRY_EARLY", "ENTRY_MISALIGNED", "OVERLAP")

# For a finding whose preceding code falls into the corrected entry
JOIN_SKIP = "joins the previous function (delete it, then validate_function_ranges --fix)"


def load_vtable_targets(program_name):
    """Every function address that appears in an exported vtable slot.

    Independent second line of defence against absorbing a virtual method: read
    `annotations/<prog>/vtables/*.json` (field `func_addr`) straight off disk.
    Belt-and-braces with the reference check above - if either says B is a vtable
    entry, B is a real function.
    """
    script_dir = os.path.dirname(os.path.abspath(__file__))
    repo_root = os.path.abspath(os.path.join(script_dir, "..", ".."))
    vt_dir = os.path.join(repo_root, "annotations", program_name, "vtables")
    targets = set()
    if not os.path.isdir(vt_dir):
        print("WARN: no vtables/ export at %s - vtable veto unavailable!" % vt_dir)
        return targets
    for fn in sorted(os.listdir(vt_dir)):
        if not fn.endswith(".json"):
            continue
        with open(os.path.join(vt_dir, fn), encoding="utf-8") as fh:
            blob = fh.read()
        for m in re.finditer(r'"func_addr"\s*:\s*"([0-9a-fA-F]+)"', blob):
            targets.add(int(m.group(1), 16))
    return targets


def parse_manual(program, fix_args):
    """--fix WRONG=CORRECT -> synthetic ENTRY_LATE/SPLIT findings."""
    fm = program.getFunctionManager()
    space = program.getAddressFactory().getDefaultAddressSpace()
    out = []
    for spec in fix_args or []:
        wrong_s, _, correct_s = spec.partition("=")
        wrong = space.getAddress(int(wrong_s, 16))
        correct = space.getAddress(int(correct_s, 16))
        func = fm.getFunctionAt(wrong)
        other = fm.getFunctionAt(correct)
        kind = "SPLIT" if (other is not None and correct.getOffset() != wrong.getOffset()) else "ENTRY_LATE"
        out.append({
            "kind": kind + "(manual)", "entry": wrong, "correct": correct,
            "other": other if kind == "SPLIT" else None,
            "name": func.getName() if func else "<none>", "func": func,
        })
    return out


def load_guard_ranges(program_name):
    """Cave ranges + byte-patch addresses that make a rebuild unsafe.

    Returns (cave_ranges, patch_addrs) as plain ints. Missing files -> empty;
    one that cannot be read is an error, since going on without it would
    rebuild over a patch.
    """
    script_dir = os.path.dirname(os.path.abspath(__file__))
    repo_root = os.path.abspath(os.path.join(script_dir, "..", ".."))
    cave_ranges, patch_addrs = [], []

    caves_json = os.path.join(repo_root, "annotations", program_name, "code_caves.json")
    if os.path.isfile(caves_json):
        with open(caves_json, encoding="utf-8") as fh:
            for cave in json.load(fh).get("caves", []):
                start = int(str(cave["start"]), 16)
                cave_ranges.append((start, start + int(cave.get("total_size", 0))))

    patches_json = os.path.join(script_dir, "byte_patches.json")
    if os.path.isfile(patches_json):
        with open(patches_json, encoding="utf-8") as fh:
            for group in json.load(fh).get("groups", []):
                for patch in group.get("patches", []):
                    patch_addrs.append(int(str(patch["address"]), 16))

    return cave_ranges, patch_addrs


def _body_is_patched(func, cave_ranges, patch_addrs):
    """Reason string if this function's body touches a cave / byte patch, else None."""
    if func is None:
        return None
    for rng in func.getBody().getAddressRanges():
        lo = rng.getMinAddress().getOffset()
        hi = rng.getMaxAddress().getOffset()
        for cs, ce in cave_ranges:
            if lo <= ce and cs <= hi:
                return "code cave @%06x" % cs
        for pa in patch_addrs:
            if lo <= pa <= hi:
                return "byte patch @%06x" % pa
    return None


@dataclass(frozen=True)
class SkipRules:
    """Which findings to leave alone, as the command line sets it."""
    kinds: Collection[str] = DEFAULT_KINDS
    # Only functions still named FUN_*
    only_fun: bool = False
    # Patterns of function names
    excludes: Collection[str] = ()
    # Do not leave out the functions a patch or code cave touches
    allow_patched: bool = False
    # Of the splits, only those with the function fragmented around the other
    split_strong_only: bool = False


def _skip_reason(finding, rules, patterns):
    """Why the rules leave a finding out, None when they do not."""
    if finding["kind"].split("(")[0] not in rules.kinds:
        return "--kind"
    if finding.get("joins"):
        return JOIN_SKIP
    if rules.split_strong_only and finding["kind"].startswith("SPLIT") and not finding.get("spans"):
        return "--split-strong-only (A not fragmented around B)"
    if rules.only_fun and not finding["name"].startswith("FUN_"):
        return "--only-fun"
    return next(("--exclude /%s/" % rx.pattern for rx in patterns if rx.search(finding["name"])), None)


def annotate_skips(findings, rules, cave_ranges, patch_addrs):
    """Set f['skip'] to a reason string (or None) for every finding."""
    patterns = [re.compile(rx) for rx in rules.excludes]
    for f in findings:
        f["skip"] = _skip_reason(f, rules, patterns)
        if f["skip"] is None and not rules.allow_patched:
            patched = _body_is_patched(f.get("func"), cave_ranges, patch_addrs)
            if patched is None and f.get("other") is not None:
                patched = _body_is_patched(f["other"], cave_ranges, patch_addrs)
            if patched:
                f["skip"] = "patched (%s)" % patched
    return findings


def report(findings):
    actionable = [f for f in findings if not f.get("skip")]
    print("\n=== boundary findings: %d (%d actionable, %d skipped) ===" % (
        len(findings), len(actionable), len(findings) - len(actionable)))
    for f in findings:
        aligned = "" if (f["correct"].getOffset() & 0xf) else " [16-aligned]"
        named = "" if f["name"].startswith("FUN_") else "  <<NAMED: %s>>" % f["name"]
        note = "  {%s}" % f["note"] if f.get("note") else ""
        skip = "  (skipped: %s)" % f["skip"] if f.get("skip") else ""
        print("  %-18s entry %s -> %s%s%s%s%s" % (
            f["kind"], f["entry"], f["correct"], aligned, named, note, skip))
    return findings


def _body_span(func):
    return "body[%s-%s]" % ((func.getEntryPoint(), func.getBody().getMaxAddress()) if func else ("?", "?"))


class _Repairs:
    """The repairs made in one transaction, and what they leave to report."""

    def __init__(self, program, preserve):
        from ghidra.util.task import ConsoleTaskMonitor
        self.program = program
        self.preserve = preserve
        self.monitor = ConsoleTaskMonitor()
        self.functions = program.getFunctionManager()
        self.listing = program.getListing()
        self.changed = False
        self.lossy = []
        self.stale_cleared = 0

    def make(self, f):
        if f["kind"] == "OVERLAP":
            self._delete_overlap(f)
        elif f["kind"].startswith("SPLIT"):
            self._absorb_split(f)
        else:  # ENTRY_LATE / ENTRY_EARLY / ENTRY_MISALIGNED - same rebuild, different direction
            self._move_entry(f)

    def _function(self, f):
        return f.get("func") or self.functions.getFunctionAt(f["entry"])

    def _clear_vacated(self, f):
        self.stale_cleared += clear_vacated_symbol(self.program, f["entry"], f["name"])

    def _delete_overlap(self, f):
        """Delete the misaligned hallucination + undefine its (partly-garbage,
        partly-victim-tail) body. The victim's tail is then rebuilt by
        validate_function_ranges --fix (it disassembles the freed bytes and
        re-absorbs them). We do not rebuild here to avoid duplicating that
        tool's flow-disassembly logic."""
        func = self._function(f)
        if func is None:
            return
        body_ranges = [(r.getMinAddress(), r.getMaxAddress())
                       for r in func.getBody().getAddressRanges()]
        if self.functions.removeFunction(func.getEntryPoint()):
            self._clear_vacated(f)
            for lo, hi in body_ranges:
                self.listing.clearCodeUnits(lo, hi, False)
            self.changed = True
            print("  OVERLAP  deleted %s (%s) + undefined body; run "
                  "validate_function_ranges --fix to rebuild victim %s" % (
                      f["entry"], f["name"], f["correct"]))

    def _split_owner(self, f):
        """The function that now holds the code before a split, or None.

        Not the one the finding names: when A runs into B and B into C, B is
        already part of A by the time C is absorbed, and an entry moved earlier
        in the run left another function in its place.
        """
        for address in (f["correct"], byte_before(f["entry"])):
            owner = None if address is None else self.functions.getFunctionContaining(address)
            if owner is not None and owner.getEntryPoint().getOffset() != f["entry"].getOffset():
                return owner
        return None

    def _absorb_split(self, f):
        """Remove B and let A's body take its code. A keeps its own signature, so
        only B's annotations are at risk and they describe a non-function."""
        from ghidra.app.cmd.function import CreateFunctionCmd
        owner = self._split_owner(f)
        if owner is None:
            print("  !! SPLIT  %s: no function holds %s any more; left as it is" % (f["entry"], f["correct"]))
            return
        func = self._function(f)
        if func is not None:
            self.functions.removeFunction(func.getEntryPoint())
        CreateFunctionCmd.fixupFunctionBody(self.program, owner, self.monitor)
        self._clear_vacated(f)
        self.changed = True
        print("  SPLIT  removed %s, re-absorbed into %s -> %s" % (
            f["entry"], owner.getEntryPoint(),
            _body_span(self.functions.getFunctionAt(owner.getEntryPoint()))))

    def _move_entry(self, f):
        correct = f["correct"]
        func = self._function(f)
        snap = snapshot_function(self.program, func) if self.preserve and func is not None else None
        if func is not None:
            old_body = func.getBody()
            self.functions.removeFunction(func.getEntryPoint())
            self._undefine(f, old_body)
        nf = self._create(correct)
        if nf is None:
            # Never leave the address bare: say so loudly rather than
            # reporting a move that silently deleted a function.
            print("  !! %s -> %s produced NO function; the address is now "
                  "undefined and needs a manual create"
                  % (f["entry"], correct))
        # Address-scoped to the vacated entry, so this cannot touch the
        # rebuilt function regardless of when it runs relative to the
        # rename in restore_function below.
        if f["entry"].getOffset() != correct.getOffset():
            self._clear_vacated(f)
        self.changed = True
        print("  %-11s %s -> %s%s  %s" % (
            f["kind"], f["entry"], correct, self._restore(f, nf, snap), _body_span(nf)))

    def _undefine(self, f, old_body):
        """Undefine a removed function's instructions.

        removeFunction drops the FUNCTION but leaves its INSTRUCTIONS. For a
        wrong entry those instructions are decoded at the wrong phase, so the
        corrected entry can land in the middle of one -- e.g. at 00417ff0,
        inside a stale `ADD byte ptr [EBX+..],CL` spanning 00417fed-00417ff2.
        Ghidra refuses to create an overlapping instruction, so
        DisassembleCommand is a no-op, CreateFunctionCmd finds nothing, and the
        function is silently never recreated -- leaving the address with NO
        function, which is worse than the wrong one we started from. This is the
        same step a manual delete-and-recreate needs, widened to cover a
        correction that moved backwards.
        """
        try:
            lo = min(old_body.getMinAddress(), f["correct"], key=lambda address: address.getOffset())
            self.listing.clearCodeUnits(lo, old_body.getMaxAddress(), False)
        except java_error() as e:
            print("  WARN: could not clear stale code units at %s: %s"
                  % (f["entry"], e))

    def _create(self, entry):
        from ghidra.app.cmd.disassemble import DisassembleCommand
        from ghidra.app.cmd.function import CreateFunctionCmd
        if self.listing.getInstructionAt(entry) is None:
            DisassembleCommand(entry, None, True).applyTo(self.program, self.monitor)
        CreateFunctionCmd(entry).applyTo(self.program, self.monitor)
        return self.functions.getFunctionAt(entry)

    def _restore(self, f, nf, snap):
        """Give the rebuilt function back what is known of it. Returns a note of what was."""
        from ghidra.program.model.symbol import SourceType
        name = f["name"]
        if snap is not None:
            problems, renamed_to = restore_function(nf, snap)
            if problems:
                self.lossy.append((f["entry"], name, problems))
            return "  (restored: name+signature%s%s)" % (
                ", renamed -> %s" % renamed_to if renamed_to else "",
                ", %d issue(s)" % len(problems) if problems else "")
        if nf is None or name.startswith("FUN_"):
            return ""
        nf.setName(name, SourceType.USER_DEFINED)
        return "  (name restored: %s)" % name


def apply(program, findings, preserve):
    repairs = _Repairs(program, preserve)
    with reported_transaction(program, "Fix function boundaries") as tx:
        for f in findings:
            if not f.get("skip"):
                repairs.make(f)

    if repairs.stale_cleared:
        print("\ncleared %d stale symbol(s) left at vacated entry addresses" % repairs.stale_cleared)
    if repairs.lossy:
        print("\n!! %d function(s) did not restore cleanly - re-check these in Ghidra:" % len(repairs.lossy))
        for entry, name, problems in repairs.lossy:
            print("   %s %s" % (entry, name))
            for p in problems:
                print("       - %s" % p)
    return tx.ok, repairs.changed and tx.ok


def write_report(out_path, args, findings, actionable):
    lines = ["Function boundary report: %s" % args.program_name,
             "findings: %d  actionable: %d  mode: %s  preserve: %s" % (
                 len(findings), actionable,
                 "APPLY" if args.apply else "report",
                 "no" if args.no_preserve else "yes"), ""]
    lines += ["%-12s %s -> %s  %-60s %s" % (
        f["kind"], f["entry"], f["correct"], f["name"],
        ("SKIP: %s" % f["skip"]) if f.get("skip") else "") for f in findings]
    with open(out_path, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")
    print("Report written to: %s" % out_path)


def run(program, args, kinds, out_path):
    """Report, and with --apply repair and save. Returns the exit code."""
    code = 0
    if args.fix:
        findings = parse_manual(program, args.fix)
        print("Using %d manual --fix override(s)." % len(findings))
    else:
        vtable_targets = load_vtable_targets(args.program_name)
        print("Loaded %d vtable slot target(s) for the virtual-method veto"
              % len(vtable_targets))
        print("Scanning for entry-point boundary errors...")
        findings = detect(program, vtable_targets)

    cave_ranges, patch_addrs = load_guard_ranges(args.program_name)
    print("Guards: %d code-cave range(s), %d byte-patch address(es)%s" % (
        len(cave_ranges), len(patch_addrs),
        " (ignored: --allow-patched)" if args.allow_patched else ""))
    rules = SkipRules(kinds, args.only_fun, args.exclude or (), args.allow_patched, args.split_strong_only)
    annotate_skips(findings, rules, cave_ranges, patch_addrs)
    report(findings)

    actionable = [f for f in findings if not f.get("skip")]
    write_report(out_path, args, findings, len(actionable))
    if args.apply and actionable:
        print("\n[apply] %d function(s)" % len(actionable))
        ok, changed = apply(program, findings, not args.no_preserve)
        code = int(not ok)
        if changed:
            save(program)
    elif not args.apply:
        print("\n[dry-run] re-run with --apply to execute.")
    return code


def main():
    p = argparse.ArgumentParser(description="Detect/fix wrong function entry-point boundaries.")
    p.add_argument("project_path")
    p.add_argument("project_name")
    p.add_argument("program_name", nargs="?", default="nocturne.exe")
    p.add_argument("--apply", action="store_true", help="Mutate + save (default: report only)")
    p.add_argument("--only-fun", action="store_true", help="Only touch FUN_-named (unnamed) functions")
    p.add_argument("--exclude", action="append", default=[], metavar="REGEX",
                   help="Skip findings whose function name matches (repeatable), e.g. '^crt_'")
    p.add_argument("--kind", default=",".join(DEFAULT_KINDS),
                   help="Comma-separated kinds to act on (valid: %s; default: %s - "
                        "OVERLAP is detected/reported always but only DELETED when you "
                        "opt in with --kind OVERLAP)" % (
                            ",".join(ALL_KINDS), ",".join(DEFAULT_KINDS)))
    p.add_argument("--split-strong-only", action="store_true",
                   help="Only act on SPLITs where A's body is fragmented around B "
                        "(near-proof); skip fallthrough-only ones, which can be "
                        "truncated-body artifacts")
    p.add_argument("--allow-patched", action="store_true",
                   help="Do not skip functions overlapping a code cave / byte patch")
    p.add_argument("--no-preserve", action="store_true",
                   help="Do not snapshot+restore signature/locals (old lossy behaviour)")
    p.add_argument("--fix", action="append", default=[], metavar="WRONG=CORRECT",
                   help="Manual override (hex addrs), repeatable; bypasses detection for that entry")
    p.add_argument("--out", default=None)
    args = p.parse_args()

    kinds = tuple(k.strip().upper() for k in args.kind.split(",") if k.strip())
    unknown = [k for k in kinds if k not in ALL_KINDS]
    if unknown:
        p.error("unknown --kind value(s): %s (valid: %s)" % (
            ",".join(unknown), ",".join(ALL_KINDS)))

    out_path = args.out or ("%s_boundary_fixes.txt" % args.program_name)

    run_on_program(args.project_path, args.project_name, args.program_name,
                   lambda program: run(program, args, kinds, out_path))


if __name__ == "__main__":
    main()
