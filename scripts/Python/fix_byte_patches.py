#!/usr/bin/env python3
"""
fix_byte_patches.py

Generic byte patcher for Ghidra programs. Reads patch definitions from a JSON
file (byte_patches.json) and applies them with safety checks (original byte
verification), dry-run mode, and before/after decompilation testing.

Patches are organized into named groups. You can apply all patches or filter
by group name.

Usage:
    # Dry run - show what would be patched
    python3 fix_byte_patches.py <project_dir> <project_name> <program_name>

    # Apply all patches
    python3 fix_byte_patches.py <project_dir> <project_name> <program_name> --apply

    # Apply only a specific group
    python3 fix_byte_patches.py <project_dir> <project_name> <program_name> --apply --group partial_register_returns

    # Test mode - decompile before/after to verify improvement
    python3 fix_byte_patches.py <project_dir> <project_name> <program_name> --test

    # Test a single group
    python3 fix_byte_patches.py <project_dir> <project_name> <program_name> --test --group split_double_reads

    # List available groups
    python3 fix_byte_patches.py <project_dir> <project_name> <program_name> --list-groups

--apply is all or nothing: if any patch's original bytes do not match, the
transaction is rolled back and the tool exits 1, so a cave is never left
half-wired (a redirect JMP applied, its cave not). It takes a .gar snapshot
first unless --no-snapshot.
"""

import argparse
import difflib
import json
import os
import re
import struct
import subprocess
import sys
import traceback

THIS_DIR = os.path.dirname(os.path.abspath(__file__))


def group_applies_to(group, program_name):
    """Is this group meant for the program we were pointed at?

    A group may carry a "program" key to pin it to one binary; the addresses in
    a patch are only meaningful for the binary they were measured in, and
    nocedit/nocturne/tridx7 share this file. Groups without the key are legacy
    nocedit.exe patches and stay unfiltered, so existing behaviour is unchanged.
    """
    want = group.get('program')
    return want is None or program_name is None or want == program_name


def load_patches(json_path, group_filter=None, program_name=None):
    """Load patch definitions from JSON file.

    Returns a flat list of patch dicts, each with 'group' field added.
    """
    with open(json_path, 'r', encoding='utf-8') as f:
        data = json.load(f)

    patches = []
    for group in data['groups']:
        group_name = group['name']
        if group_filter and group_name != group_filter:
            continue
        if not group_applies_to(group, program_name):
            continue
        for patch in group['patches']:
            p = {
                'group': group_name,
                'name': patch['name'],
                'address': int(patch['address'], 16),
                'original': bytes.fromhex(patch['original']),
                'patched': bytes.fromhex(patch['patched']),
                'description': patch['description'],
            }
            if len(p['original']) != len(p['patched']):
                raise ValueError("Patch '%s': original and patched must be same length (%d vs %d)" % (
                    p['name'], len(p['original']), len(p['patched'])))
            patches.append(p)
    return patches


def load_cave_comments(json_path):
    """Load cave comment updates from the patches JSON.

    Returns list of {'address': int, 'comment': str} dicts.
    """
    with open(json_path, 'r', encoding='utf-8') as f:
        data = json.load(f)
    return [
        {'address': int(c['address'], 16), 'comment': c['comment']}
        for c in data.get('cave_comments', [])
    ]


def load_clear_thunks(json_path, group_filter=None, program_name=None):
    """Load thunk-clearing addresses from patch groups.

    Returns list of address ints for functions whose thunk status should be
    removed after byte patching (e.g. JMP thunks converted to CALL+RET).
    """
    with open(json_path, 'r', encoding='utf-8') as f:
        data = json.load(f)
    addrs = []
    for group in data['groups']:
        if group_filter and group['name'] != group_filter:
            continue
        if not group_applies_to(group, program_name):
            continue
        for addr_str in group.get('clear_thunks', []):
            addrs.append(int(addr_str, 16))
    return addrs


def load_function_body_extensions(json_path):
    """Load function body extensions from the patches JSON.

    When cave code is placed outside a function's address range, the cave
    range needs to be added to the function's body so Ghidra's decompiler
    follows the JMP and the .asm/.pcode exporters include the cave code.

    Returns list of {'function': int, 'cave_start': int, 'cave_size': int}.
    """
    with open(json_path, 'r', encoding='utf-8') as f:
        data = json.load(f)
    return [
        {
            'function': int(e['function'], 16),
            'cave_start': int(e['cave_start'], 16),
            'cave_size': e['cave_size'],
        }
        for e in data.get('function_body_extensions', [])
    ]


def list_groups(json_path):
    """Print available patch groups."""
    with open(json_path, 'r', encoding='utf-8') as f:
        data = json.load(f)

    for group in data['groups']:
        count = len(group['patches'])
        print("  %-35s %-13s %2d patch(es)  %s" % (
            group['name'], group.get('program', 'any'), count,
            group.get('description', '')))


def get_bytes(program, addr_int, length):
    """Read raw bytes from the program."""
    mem = program.getMemory()
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress(addr_int)
    buf = bytearray(length)
    for i in range(length):
        buf[i] = mem.getByte(addr.add(i)) & 0xFF
    return bytes(buf)


def write_bytes(program, addr_int, data):
    """Write raw bytes to the program."""
    mem = program.getMemory()
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress(addr_int)
    for i, b in enumerate(data):
        mem.setByte(addr.add(i), b & 0xFF if b < 128 else b - 256)


def clear_and_disassemble(program, addr_int, length):
    """Clear existing instructions and re-disassemble after patching."""
    from ghidra.program.model.address import AddressSet
    from ghidra.app.cmd.disassemble import DisassembleCommand
    from ghidra.util.task import TaskMonitor

    space = program.getAddressFactory().getDefaultAddressSpace()
    addr = space.getAddress(addr_int)
    end_addr = addr.add(length - 1)

    listing = program.getListing()
    listing.clearCodeUnits(addr, end_addr, False)

    addr_set = AddressSet(addr, end_addr)
    cmd = DisassembleCommand(addr, addr_set, True)
    cmd.applyTo(program, TaskMonitor.DUMMY)


def _diagnose_mismatch(addr, original, current):
    """Produce a human-readable diagnosis for a byte mismatch."""
    # Check if the site has a JMP (E9) at the start — likely a previous cave patch
    if len(current) >= 5 and current[0] == 0xe9:
        jmp_rel = struct.unpack_from('<i', current, 1)[0]
        jmp_target = addr + 5 + jmp_rel
        return "already patched (different cave) — site has JMP to 0x%x" % jmp_target

    # Check if all bytes are 0xCC (INT3) — expected cave area, still empty
    if all(b == 0xcc for b in current):
        return "cave area is empty (all 0xCC) — expected original code"

    # Check if the area contains non-INT3 code where we expected an empty cave
    if all(b == 0xcc for b in original):
        # We expected an empty cave but found code
        non_cc = next((i for i, b in enumerate(current) if b != 0xcc), 0)
        return ("cave area occupied at offset %d (0x%x) — "
                "another patch or function already uses this space" % (
                    non_cc, addr + non_cc))

    # Check if it's partially patched (starts with original but diverges);
    # current differs from original somewhere, so a first difference exists
    match_len = next(i for i, (o, c) in enumerate(zip(original, current)) if o != c)
    if match_len > 0:
        return ("partial mismatch at 0x%x — first %d bytes match, "
                "diverges at offset %d" % (addr, match_len, match_len))

    # Generic mismatch
    return ("byte mismatch at 0x%x (expected %s, got %s)" % (
        addr,
        ' '.join('%02x' % b for b in original[:20]),
        ' '.join('%02x' % b for b in current[:20]),
    ))


def apply_patch(program, patch, dry_run=True):
    """Apply a single patch. Returns (success, message)."""
    addr = patch['address']
    original = patch['original']
    patched = patch['patched']

    current = get_bytes(program, addr, len(original))
    if current == patched:
        return True, "already patched"
    if current != original:
        return False, _diagnose_mismatch(addr, original, current)

    if not dry_run:
        # clear_and_disassemble clears the code units again before re-decoding;
        # the bytes must be free of them before they are written, too
        space = program.getAddressFactory().getDefaultAddressSpace()
        ghidra_addr = space.getAddress(addr)
        program.getListing().clearCodeUnits(ghidra_addr, ghidra_addr.add(len(patched) - 1), False)
        write_bytes(program, addr, patched)
        clear_and_disassemble(program, addr, len(patched))

    return True, "patched" if not dry_run else "would patch"


def decompile_function_at(program, addr_int, timeout=60):
    """Decompile the function containing the given address."""
    from ghidra.app.decompiler import DecompInterface
    from ghidra.util.task import ConsoleTaskMonitor

    space = program.getAddressFactory().getDefaultAddressSpace()
    addr = space.getAddress(addr_int)
    func = program.getFunctionManager().getFunctionContaining(addr)
    if func is None:
        return "// No function at 0x%x\n" % addr_int

    interface = DecompInterface()
    interface.openProgram(program)
    try:
        res = interface.decompileFunction(func, timeout, ConsoleTaskMonitor())
        if not res.decompileCompleted():
            return "// Decompilation failed or timed out\n"
        decomp = res.getDecompiledFunction()
        if decomp is None:
            return "// No decompiled output\n"
        return decomp.getC()
    finally:
        interface.dispose()


def count_artifacts(code):
    """Count decompiler artifacts."""
    artifacts = {
        'undefined': len(re.findall(r'undefined\d*', code)),
        'CONCAT': len(re.findall(r'CONCAT\d+', code)),
        'extraout_': len(re.findall(r'extraout_\w+', code)),
        'unaff_': len(re.findall(r'unaff_\w+', code)),
        'in_stack_': len(re.findall(r'in_stack_\w+', code)),
        'BITCAST': len(re.findall(r'__BITCAST_\w+', code)),
        'SUB_': len(re.findall(r'SUB\d+\(', code)),
        'bVar_mul': len(re.findall(r'\bbVar\d+\s*\*\s*-', code)),
    }
    artifacts['total'] = sum(artifacts.values())
    return artifacts


def run_test_mode(prog, patches, clear_thunks=None, body_extensions=None):
    """Test mode: apply ALL patches in one transaction, then decompile each affected function.

    The body extensions go in too, or the decompiler would not follow a patched
    site's JMP into its cave and the AFTER code would leave the cave out.
    """
    from collections import OrderedDict
    fm = prog.getFunctionManager()
    space = prog.getAddressFactory().getDefaultAddressSpace()

    # Find all unique functions affected by patches (for before/after comparison)
    # Skip patches that target non-function areas (e.g. code caves) — they're
    # infrastructure for patches that DO target functions
    func_addrs = OrderedDict()  # func_entry_offset -> (func, [patches])
    non_func_patches = []

    for patch in patches:
        addr = space.getAddress(patch['address'])
        func = fm.getFunctionContaining(addr)
        if func:
            func_name = func.getName()
            # Skip CRT library functions — cave code placed adjacent to them
            # can cause Ghidra to absorb the cave bytes into the CRT function,
            # producing garbage decompilation that isn't relevant to game code
            if func_name.startswith('crt_'):
                non_func_patches.append(patch)
                continue
            key = func.getEntryPoint().getOffset()
            if key not in func_addrs:
                func_addrs[key] = (func, [])
            func_addrs[key][1].append(patch)
        else:
            non_func_patches.append(patch)

    # Print all patches
    print("=" * 70)
    for p in patches:
        print("  Patch: %s (0x%x)" % (p['name'], p['address']))
        print("    %s" % p['description'])
    print("=" * 70)

    # Decompile all affected functions BEFORE
    before_data = OrderedDict()
    for func_offset, (func, _) in func_addrs.items():
        before_code = decompile_function_at(prog, func_offset)
        before_arts = count_artifacts(before_code)
        before_data[func_offset] = (func.getName(), before_code, before_arts)

    # Apply ALL patches in one transaction
    tx_id = prog.startTransaction("Test all patches")
    try:
        all_ok = True
        for p in patches:
            ok, msg = apply_patch(prog, p, dry_run=False)
            if not ok:
                print("  SKIP %s: %s" % (p['name'], msg))
                all_ok = False

        if body_extensions:
            apply_function_body_extensions(prog, body_extensions)

        # Clear thunk status on patched functions
        if clear_thunks:
            apply_clear_thunks(prog, clear_thunks)

        # Decompile all affected functions AFTER
        after_data = OrderedDict()
        for func_offset, (func, _) in func_addrs.items():
            if all_ok:
                after_code = decompile_function_at(prog, func_offset)
                after_arts = count_artifacts(after_code)
            else:
                after_code = before_data[func_offset][1]
                after_arts = before_data[func_offset][2]
            after_data[func_offset] = (func.getName(), after_code, after_arts)
    finally:
        prog.endTransaction(tx_id, False)

    # Show results per function
    for func_offset in func_addrs:
        func_name, before_code, before_arts = before_data[func_offset]
        _, after_code, after_arts = after_data[func_offset]

        print()
        print("=" * 70)
        print("Function: %s" % func_name)
        func_patches = func_addrs[func_offset][1]
        for p in func_patches:
            print("  Patch: %s (0x%x)" % (p['name'], p['address']))
        print("=" * 70)

        print("\nArtifacts BEFORE: undefined=%d CONCAT=%d BITCAST=%d SUB=%d extraout=%d bVar_mul=%d (total=%d)" % (
            before_arts['undefined'], before_arts['CONCAT'],
            before_arts['BITCAST'], before_arts['SUB_'],
            before_arts['extraout_'], before_arts['bVar_mul'], before_arts['total']))
        print("Artifacts AFTER:  undefined=%d CONCAT=%d BITCAST=%d SUB=%d extraout=%d bVar_mul=%d (total=%d)" % (
            after_arts['undefined'], after_arts['CONCAT'],
            after_arts['BITCAST'], after_arts['SUB_'],
            after_arts['extraout_'], after_arts['bVar_mul'], after_arts['total']))

        delta = after_arts['total'] - before_arts['total']
        if delta < 0:
            print("Result: IMPROVED (-%d artifacts)" % abs(delta))
        elif delta > 0:
            print("Result: WORSE (+%d artifacts)" % delta)
        else:
            print("Result: NO CHANGE")

        diff = list(difflib.unified_diff(
            before_code.splitlines(keepends=True),
            after_code.splitlines(keepends=True),
            fromfile="before", tofile="after", n=3,
        ))
        if diff:
            print("\nDiff:")
            for line in diff:
                sys.stdout.write("  " + line)
            if not diff[-1].endswith('\n'):
                print()
        else:
            print("\nNo difference in decompiled output.")
        print()


def apply_cave_comments(prog, cave_comments):
    """Update cave plate comments in the Ghidra program."""
    from ghidra.program.model.listing import CodeUnit
    listing = prog.getListing()
    space = prog.getAddressFactory().getDefaultAddressSpace()

    for cc in cave_comments:
        addr = space.getAddress(cc['address'])
        cu = listing.getCodeUnitAt(addr)
        if cu is None:
            cu = listing.getCodeUnitContaining(addr)
        if cu is not None:
            cu.setComment(CodeUnit.PLATE_COMMENT, cc['comment'])
            print("  Updated cave comment at 0x%x: %s" % (cc['address'], cc['comment']))
        else:
            print("  WARNING: No code unit at 0x%x for cave comment" % cc['address'])


def apply_clear_thunks(prog, thunk_addrs):
    """Clear thunk status on functions that have been patched to real functions."""
    fm = prog.getFunctionManager()
    space = prog.getAddressFactory().getDefaultAddressSpace()

    for addr_int in thunk_addrs:
        addr = space.getAddress(addr_int)
        func = fm.getFunctionAt(addr)
        if func is None:
            print("  WARNING: No function at 0x%x for thunk clearing" % addr_int)
            continue
        if func.isThunk():
            func.setThunkedFunction(None)
            print("  Cleared thunk status on %s at 0x%x" % (func.getName(), addr_int))
        else:
            print("  %s at 0x%x is not a thunk, skipping" % (func.getName(), addr_int))


def apply_function_body_extensions(prog, extensions):
    """Add cave address ranges to function bodies.

    This tells Ghidra that the cave code is part of the function, so the
    decompiler follows JMPs into caves and the .asm/.pcode exporters
    include the cave code in the function's output.
    """
    from ghidra.program.model.address import AddressSet
    fm = prog.getFunctionManager()
    space = prog.getAddressFactory().getDefaultAddressSpace()

    for ext in extensions:
        func_addr = space.getAddress(ext['function'])
        func = fm.getFunctionAt(func_addr)
        if func is None:
            func = fm.getFunctionContaining(func_addr)
        if func is None:
            print("  WARNING: No function at 0x%x for body extension" % ext['function'])
            continue

        cave_start = space.getAddress(ext['cave_start'])
        cave_end = cave_start.add(ext['cave_size'] - 1)

        # Check if already part of the function body
        if func.getBody().contains(cave_start):
            print("  Cave 0x%x already in %s body, skipping" % (
                ext['cave_start'], func.getName()))
            continue

        new_range = AddressSet(cave_start, cave_end)
        func.setBody(func.getBody().union(new_range))
        print("  Extended %s body: added 0x%x-0x%x (%d bytes)" % (
            func.getName(), ext['cave_start'],
            ext['cave_start'] + ext['cave_size'] - 1, ext['cave_size']))


def check_or_patch(prog, patches, dry_run):
    """Verify (and unless dry_run, write) each patch. -> number that did not match."""
    failed = 0
    current_group = None
    for patch in patches:
        if patch['group'] != current_group:
            current_group = patch['group']
            print("\n[%s]" % current_group)
        print("  %s (0x%x):" % (patch['name'], patch['address']), end=" ")
        ok, msg = apply_patch(prog, patch, dry_run=dry_run)
        print(msg)
        if not ok:
            failed += 1
    return failed


def run_apply_or_dry(prog, patches, dry_run, cave_comments=None,
                     body_extensions=None, clear_thunks=None):
    """Apply or dry-run all patches. -> exit code: 1 when any patch did not match."""
    if dry_run:
        failed = check_or_patch(prog, patches, dry_run=True)
        print("\n(Dry run - no changes made. Use --apply to patch.)")
        if failed:
            print("%d patch(es) do not match the program." % failed)
        return 1 if failed else 0

    tx_id = prog.startTransaction("Apply byte patches")
    failed = 1
    try:
        failed = check_or_patch(prog, patches, dry_run=False)
        if not failed:
            if cave_comments:
                apply_cave_comments(prog, cave_comments)
            # Extend function bodies to include cave ranges
            if body_extensions:
                apply_function_body_extensions(prog, body_extensions)
            # Clear thunk status on patched functions
            if clear_thunks:
                apply_clear_thunks(prog, clear_thunks)
    finally:
        prog.endTransaction(tx_id, not failed)

    if failed:
        print("\n%d patch(es) do not match the program - rolled back, nothing saved." % failed)
        return 1
    from ghidra.util.task import ConsoleTaskMonitor
    prog.getDomainFile().save(ConsoleTaskMonitor())
    print("\nChanges saved.")
    return 0


def snapshot(args):
    cmd = [sys.executable, os.path.join(THIS_DIR, "snapshot_project.py"),
           os.path.abspath(args.project_path), args.project_name, "--tag", "pre-byte-patches"]
    print("Snapshot: %s" % " ".join(cmd))
    return subprocess.call(cmd) == 0


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Generic byte patcher for Ghidra programs",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument("project_path", help="Path to Ghidra project directory")
    parser.add_argument("project_name", help="Ghidra project name")
    parser.add_argument("program_name", help="Program name within the project")
    parser.add_argument("--apply", action="store_true",
                        help="Apply patches (default is dry-run)")
    parser.add_argument("--test", action="store_true",
                        help="Test mode: decompile before/after to show diff")
    parser.add_argument("--group", type=str, default=None,
                        help="Only process patches in this group")
    parser.add_argument("--list-groups", action="store_true",
                        help="List available patch groups and exit")
    parser.add_argument("--patches-file", type=str, default=None,
                        help="Path to byte_patches.json (default: alongside this script)")
    parser.add_argument("--no-snapshot", action="store_true",
                        help="--apply without a .gar snapshot first")

    args = parser.parse_args(argv)

    json_path = args.patches_file or os.path.join(THIS_DIR, 'byte_patches.json')
    if not os.path.exists(json_path):
        print("ERROR: Patches file not found: %s" % json_path)
        sys.exit(1)

    if args.list_groups:
        print("Available patch groups:")
        list_groups(json_path)
        sys.exit(0)

    patches = load_patches(json_path, group_filter=args.group,
                           program_name=args.program_name)
    if not patches:
        print("No patches found%s." % (" for group '%s'" % args.group if args.group else ""))
        sys.exit(1)

    apply = args.apply and not args.test
    if apply and not args.no_snapshot and not snapshot(args):
        print("Snapshot failed - refusing to mutate.", flush=True)
        sys.exit(1)

    import pyghidra
    print("Starting PyGhidra...")
    pyghidra.start()

    project_path = os.path.abspath(args.project_path)

    print("Opening project: %s/%s" % (project_path, args.project_name))
    print("Opening program: %s" % args.program_name)
    if args.test:
        print("TEST MODE - patches will be applied and rolled back")
    elif not args.apply:
        print("DRY RUN MODE - no changes will be made")
    if args.group:
        print("Group filter: %s" % args.group)
    print("=" * 70)
    print("%d patch(es) loaded\n" % len(patches))

    cave_comments = load_cave_comments(json_path)
    body_extensions = load_function_body_extensions(json_path)
    clear_thunks = load_clear_thunks(json_path, group_filter=args.group,
                                     program_name=args.program_name)

    exit_code = 1
    project = pyghidra.open_project(project_path, args.project_name)
    try:
        with pyghidra.program_context(project, "/" + args.program_name) as prog:
            if args.test:
                run_test_mode(prog, patches, clear_thunks=clear_thunks,
                              body_extensions=body_extensions)
                exit_code = 0
            else:
                exit_code = run_apply_or_dry(prog, patches, dry_run=not apply,
                                             cave_comments=cave_comments,
                                             body_extensions=body_extensions,
                                             clear_thunks=clear_thunks)
    except Exception as e:
        print("ERROR: %s" % e)
        traceback.print_exc()
    finally:
        project.close()

    sys.stdout.flush()
    sys.stderr.flush()
    os._exit(exit_code)


if __name__ == "__main__":
    main()
