#!/usr/bin/env python3
"""Write the table of every actor class's saved fields, in each build.

Each class's fields are what its archive function writes and reads, through
the archive helpers in core/actor.cpp (archiveInteger, archiveFloat and the
rest), each with the property name pushed before it. Which fields a save holds
depends on the class's version, which the function tests against its version
global; a field is gated by the versions that reach its call. This walks each
function's control flow, keeping the range each version global (and the read
or write mode) can hold on each path, and gives each field the range that
reaches it.

Globals are known by address: a build's labels are not complete, and the
registerActorClass calls that give each class's latest version often push
unlabelled addresses. A class's version global is the one its registration
pushes, matched to the class by the registration's name string, or by the
label an archive function gives the address.

    report_save_fields.py [--annotations DIR] [--out FILE]

The output is research/30-save_games/actor_fields.md.
"""
import argparse
import os
import re
import sys

import command_line

BUILDS = (("nocedit", "nocedit.exe"), ("retail", "nocturne.exe"), ("bw1", "bw1.exe"),
          ("bw2", "blairwitch2.exe"), ("bw3", "bw3.exe"))
HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ANNOTATIONS = os.path.join(HERE, "..", "..", "annotations")
DEFAULT_OUT = os.path.join(HERE, "..", "..", "research", "30-save_games", "actor_fields.md")

INSTRUCTION = re.compile(r"^\s+([A-Z]+)\s*(.*?)\s*;\s*([0-9a-f]{8})(?:\s*\|\s*(.*))?$")
STRING_COMMENT = re.compile(r'^= "(.*)"$')
VERSION_GLOBAL = re.compile(r"^g_(\w+)ClassVersion$")
CLASS_INFO = re.compile(r"^g_(\w+)ClassInfo$")
MEMORY = re.compile(r"\[0x([0-9a-f]+)\]")
MODE_GLOBAL = "g_ActorReadingMode"
# CDemonActor::save and ::load set the mode: 1 reading, 2 writing.
READING, WRITING = 1, 2
HELPER = re.compile(r"core_actor\.cpp_archive(\w+)_FUN_")
BASE_ARCHIVE = re.compile(r"\w+?\.cpp_(\w+)_archive_FUN_")
INVENTORY = re.compile(r"core_inv\.cpp_CInventory_(save|load)_FUN_")
REGISTER = "core_actor.cpp_registerActorClass_FUN_"
CONDITIONS = {"JL": "lt", "JGE": "ge", "JLE": "le", "JG": "gt", "JZ": "eq", "JE": "eq",
              "JNZ": "ne", "JNE": "ne"}
OPPOSITE = {"lt": "ge", "ge": "lt", "le": "gt", "gt": "le", "eq": "ne", "ne": "eq"}
OTHER_JUMPS = {"JMP", "JA", "JB", "JAE", "JBE", "JS", "JNS"}
CLOBBERED_BY_CALL = ("EAX", "ECX", "EDX")
UNBOUNDED = (float("-inf"), float("inf"))


def parse_asm(path):
    """The instructions of a .asm: (address, mnemonic, operands, comment)."""
    instructions = []
    with open(path, encoding="utf-8", errors="replace") as file:
        for line in file:
            match = INSTRUCTION.match(line)
            if match:
                mnemonic, operands, address, comment = match.groups()
                instructions.append((int(address, 16), mnemonic, operands, comment or ""))
    return instructions


def _is_jump(mnemonic):
    return mnemonic in CONDITIONS or mnemonic in OTHER_JUMPS


def _jump_target(operands):
    match = re.fullmatch(r"0x([0-9a-f]+)", operands)
    return int(match.group(1), 16) if match else None


def _immediate(text):
    text = text.strip()
    if re.fullmatch(r"0x[0-9a-f]+", text):
        return int(text, 16)
    if re.fullmatch(r"-?\d+", text):
        return int(text)
    return None


def _leaders(instructions):
    """The addresses that start a basic block."""
    leaders = {instructions[0][0]}
    for index, (_, mnemonic, operands, _comment) in enumerate(instructions):
        if _is_jump(mnemonic) or mnemonic == "RET":
            target = _jump_target(operands)
            if target is not None:
                leaders.add(target)
            if index + 1 < len(instructions):
                leaders.add(instructions[index + 1][0])
    return leaders


def _blocks(instructions):
    """Basic blocks: {first address: (instructions, [(edge, target)])}."""
    addresses = [entry[0] for entry in instructions]
    leaders = _leaders(instructions)
    blocks = {}
    current = []
    for index, instruction in enumerate(instructions):
        current.append(instruction)
        following = addresses[index + 1] if index + 1 < len(instructions) else None
        if following is not None and following not in leaders:
            continue
        _, mnemonic, operands, _comment = instruction
        successors = []
        target = _jump_target(operands)
        if _is_jump(mnemonic) and target is not None:
            successors.append(("taken", target))
        if mnemonic not in ("JMP", "RET") and following is not None:
            successors.append(("fall", following))
        blocks[current[0][0]] = (current, successors)
        current = []
    return blocks


class _Analysis:
    """One archive function's fields and the globals it names, tracked by address."""

    def __init__(self, instructions, tracked):
        self.instructions = instructions
        self.tracked = set(tracked)
        # The label each address is given in this function, where it has one.
        self.names = {}
        self.mode = None
        for _, _mnemonic, operands, comment in instructions:
            address = MEMORY.search(operands)
            if address and comment and not comment.startswith("="):
                label = comment.split(".")[0]
                self.names[int(address.group(1), 16)] = label
                if VERSION_GLOBAL.match(label):
                    self.tracked.add(int(address.group(1), 16))
                elif label == MODE_GLOBAL:
                    self.mode = int(address.group(1), 16)
                    self.tracked.add(self.mode)

    def _variable(self, operands):
        address = MEMORY.search(operands)
        if address and int(address.group(1), 16) in self.tracked:
            return int(address.group(1), 16)
        return None

    def _default(self, variable):
        return (READING, WRITING) if variable == self.mode else UNBOUNDED

    def _narrow(self, state, variable, mnemonic, value, taken):
        """The state on one edge of a conditional jump; None where no path takes it."""
        low, high = state.get(variable, self._default(variable))
        condition = CONDITIONS[mnemonic] if taken else OPPOSITE[CONDITIONS[mnemonic]]
        if condition == "lt":
            high = min(high, value - 1)
        elif condition == "ge":
            low = max(low, value)
        elif condition == "le":
            high = min(high, value)
        elif condition == "gt":
            low = max(low, value + 1)
        elif condition == "eq":
            low, high = max(low, value), min(high, value)
        elif low == value:
            low += 1
        elif high == value:
            high -= 1
        if low > high:
            return None
        narrowed = dict(state)
        narrowed[variable] = (low, high)
        return narrowed

    def _walk(self, block, registers):
        """The block's entries, the compare its jump tests, and its registers at the end.

        A register loaded from a tracked global stands for it until something else
        is put in it. A name built with sprintf keeps its format as the description.
        """
        registers = dict(registers)
        compare = None
        description = None
        entries = []
        for _, mnemonic, operands, comment in block:
            destination = operands.split(",", 1)[0].strip()
            if mnemonic == "PUSH":
                string = STRING_COMMENT.match(comment)
                if string:
                    description = string.group(1)
            elif mnemonic == "CMP":
                left, _, right = operands.partition(",")
                variable = registers.get(left.strip()) or self._variable(left)
                value = _immediate(right)
                compare = (variable, value) if variable is not None and value is not None else None
            elif mnemonic == "CALL":
                found = _entry(operands, description)
                if found:
                    entries.append(found)
                if "sprintf" not in operands:
                    description = None
                for register in CLOBBERED_BY_CALL:
                    registers.pop(register, None)
            elif mnemonic == "MOV" and re.fullmatch(r"E[A-Z]{2}", destination):
                variable = self._variable(operands.partition(",")[2])
                if variable is None:
                    registers.pop(destination, None)
                else:
                    registers[destination] = variable
            elif mnemonic not in ("TEST", "PUSH", "CMP") and not _is_jump(mnemonic):
                registers.pop(destination, None)
        return entries, compare, registers

    def fields(self):
        """Each archived field in the order a pass runs them.

        Each is (kind, name, ranges, repeated, conditional). The compiler lays
        version-gated blocks out of line, so address order is not the order the
        fields are written in; the blocks are taken in reverse postorder, which
        follows every path's order. A field in a loop is written once a pass round
        it. A conditional field is reached only through a test of something other
        than a version or the mode, such as the actor's own state.
        """
        if not self.instructions:
            return []
        blocks = _blocks(self.instructions)
        states, found, other_tests = self._propagate(blocks)
        order, looped = _order(blocks, self.instructions[0][0])
        conditional = _controlled_by(blocks, other_tests)
        return [(kind, name, states[address][0], address in looped, address in conditional)
                for address in order if address in found
                for kind, name in found[address]]

    def _propagate(self, blocks):
        """Each reached block's state, its entries, and the blocks ending in another test."""
        start = self.instructions[0][0]
        states = {start: ({}, {})}
        pending = [start]
        found = {}
        other_tests = set()
        while pending:
            address = pending.pop()
            ranges, registers = states[address]
            block, successors = blocks[address]
            entries, compare, leaving = self._walk(block, registers)
            found[address] = entries
            mnemonic = block[-1][1]
            if mnemonic != "JMP" and _is_jump(mnemonic) and not compare:
                other_tests.add(address)
            for edge, target in successors:
                following = ranges
                if compare and mnemonic in CONDITIONS:
                    following = self._narrow(ranges, compare[0], mnemonic, compare[1],
                                             edge == "taken")
                if following is None or target not in blocks:
                    continue
                joined = _join(states.get(target), (following, leaving))
                if joined != states.get(target):
                    states[target] = joined
                    pending.append(target)
        return states, found, other_tests


def _controlled_by(blocks, tests):
    """The blocks only some outcomes of the tests reach: those between each test and the
    first block every path from it meets again (its immediate postdominator)."""
    successors_of = {address: [t for _e, t in successors if t in blocks]
                     for address, (_block, successors) in blocks.items()}
    every = set(blocks)
    postdominators = {address: ({address} if not successors_of[address] else set(every))
                      for address in blocks}
    changed = True
    while changed:
        changed = False
        for address, targets in successors_of.items():
            if not targets:
                continue
            meet = set.intersection(*(postdominators[t] for t in targets)) | {address}
            if meet != postdominators[address]:
                postdominators[address] = meet
                changed = True
    controlled = set()
    for test in tests:
        after = postdominators[test] - {test}
        pending = [t for t in successors_of[test] if t not in after]
        while pending:
            address = pending.pop()
            if address in controlled:
                continue
            controlled.add(address)
            pending += [t for t in successors_of[address] if t not in after]
    return controlled


def _order(blocks, start):
    """The blocks in reverse postorder from start, and those inside a loop."""
    postorder = []
    on_stack = set()
    back_edges = []
    visited = set()
    stack = [(start, iter(target for _edge, target in blocks[start][1]))]
    visited.add(start)
    on_stack.add(start)
    while stack:
        address, successors = stack[-1]
        target = next((t for t in successors if t in blocks), None)
        if target is None:
            stack.pop()
            on_stack.discard(address)
            postorder.append(address)
        elif target in on_stack:
            back_edges.append((address, target))
        elif target not in visited:
            visited.add(target)
            on_stack.add(target)
            stack.append((target, iter(t for _edge, t in blocks[target][1])))
    successors_of = {address: [t for _e, t in successors if t in blocks]
                     for address, (_block, successors) in blocks.items()}
    predecessors_of = {}
    for address, targets in successors_of.items():
        for target in targets:
            predecessors_of.setdefault(target, []).append(address)
    looped = set()
    for source, head in back_edges:
        # A loop's blocks lie on a path from its head to the jump back.
        looped |= _reach(head, successors_of) & _reach(source, predecessors_of)
    return list(reversed(postorder)), looped


def _reach(start, edges):
    reached = {start}
    pending = [start]
    while pending:
        for following in edges.get(pending.pop(), []):
            if following not in reached:
                reached.add(following)
                pending.append(following)
    return reached


def _join(first, second):
    """The ranges either state allows, and the registers both say hold the same global."""
    if first is None:
        return second
    ranges = {}
    for variable in first[0].keys() & second[0].keys():
        ranges[variable] = (min(first[0][variable][0], second[0][variable][0]),
                            max(first[0][variable][1], second[0][variable][1]))
    registers = {register: variable for register, variable in first[1].items()
                 if second[1].get(register) == variable}
    return ranges, registers


def _entry(operands, description):
    """What a call archives: (kind, name), or None for a call that archives nothing."""
    helper = HELPER.search(operands)
    if helper:
        return helper.group(1)[0].lower() + helper.group(1)[1:], description
    inventory = INVENTORY.search(operands)
    if inventory:
        return "inventory", inventory.group(1)
    base = BASE_ARCHIVE.search(operands)
    if base:
        return "archive", base.group(1)
    return None


def _registration(arguments):
    """(version global's address, registration) from the (operand, comment) of each of the call's arguments."""
    parent, latest, version, _factory, name, info = arguments
    title = STRING_COMMENT.match(name[1])
    label = VERSION_GLOBAL.match(version[1]) or CLASS_INFO.match(info[1])
    return _immediate(version[0]), {
        "name": title.group(1) if title else (label.group(1) if label else None),
        "latest": _immediate(latest[0]),
        "info": _immediate(info[0]),
        "parent": _immediate(parent[0]),
    }


def find_registrations(source_dir):
    """Each registerActorClass call: {version global's address: registration}.

    A registration is {"name", "latest", "info", "parent"}: the class name where the
    string pushed is labelled, the latest version, and the class info's and the
    parent's addresses.
    """
    registrations = {}
    for path in _asm_files(source_dir):
        pushes: list[tuple[str, str]] = []
        for _, mnemonic, operands, comment in parse_asm(path):
            if mnemonic == "PUSH":
                pushes.append((operands, comment))
            elif mnemonic == "CALL":
                if REGISTER in operands and len(pushes) >= 6:
                    version, registration = _registration(pushes[-6:])
                    registrations[version] = dict(registration, unit=os.path.dirname(path))
                pushes = []
    return registrations


def _asm_files(source_dir):
    for root, _dirs, files in os.walk(source_dir):
        for name in sorted(files):
            if name.endswith(".asm"):
                yield os.path.join(root, name)


def find_archives(source_dir):
    """Each class's archive function: {class: path}."""
    pattern = re.compile(r"^(\w+?)_archive_FUN_[0-9a-f]+\.asm$")
    archives = {}
    for path in _asm_files(source_dir):
        match = pattern.match(os.path.basename(path))
        if match:
            archives[match.group(1)] = path
    return archives


def collect_build(source_dir):
    """{class: {"latest", "parent", "fields"}}, each field (kind, name, gate in words)."""
    registrations = find_registrations(source_dir)
    archives = find_archives(source_dir)
    analyses = {name: _Analysis(parse_asm(path), registrations) for name, path in archives.items()}
    # Name each registration by its string, or by the label an archive gives its version, or,
    # alone unnamed in its unit, by the one class there whose archive has no registration.
    for analysis in analyses.values():
        for address, label in analysis.names.items():
            version = VERSION_GLOBAL.match(label)
            if version and address in registrations and registrations[address]["name"] is None:
                registrations[address]["name"] = version.group(1)
    named = {entry["name"] for entry in registrations.values()}
    for unit in {entry["unit"] for entry in registrations.values()}:
        unnamed = [entry for entry in registrations.values()
                   if entry["unit"] == unit and entry["name"] is None]
        classes = [name for name, path in archives.items()
                   if os.path.dirname(path) == unit and name not in named]
        if len(unnamed) == 1 and len(classes) == 1:
            unnamed[0]["name"] = classes[0]
    by_name = {entry["name"]: (address, entry) for address, entry in registrations.items()}
    by_info = {entry["info"]: entry["name"] for entry in registrations.values()}
    version_names = {address: entry["name"] for address, entry in registrations.items()}
    classes = {}
    for name, analysis in sorted(analyses.items()):
        own, registration = by_name.get(name, (None, None))
        if own is None:
            own = next((address for address, label in analysis.names.items()
                        if label == f"g_{name}ClassVersion"), None)
        fields = [(kind, field or "(unnamed)",
                   describe(state, own, analysis, version_names)
                   + (", conditional" if conditional else "") + (", repeated" if repeated else ""))
                  for kind, field, state, repeated, conditional in analysis.fields()]
        classes[name] = {
            "latest": registration["latest"] if registration else None,
            "parent": by_info.get(registration["parent"]) if registration else None,
            "fields": fields,
        }
    return classes


def describe(state, own, analysis, version_names):
    """A field's gate in words: each range that isn't unbounded."""
    parts = []
    for variable in sorted(state):
        low, high = state[variable]
        if variable == analysis.mode:
            parts.append({(READING, READING): "read only",
                          (WRITING, WRITING): "written only"}.get((low, high), ""))
            continue
        if variable == own:
            prefix = "v"
        else:
            label = analysis.names.get(variable, "")
            named = VERSION_GLOBAL.match(label)
            prefix = f"{version_names.get(variable) or (named.group(1) if named else label)} v"
        parts.append(_range(prefix, low, high))
    return ", ".join(part for part in parts if part) or "always"


def _range(prefix, low, high):
    if low == UNBOUNDED[0] and high == UNBOUNDED[1]:
        return ""
    if low == UNBOUNDED[0]:
        return f"{prefix} ≤ {high}"
    if high == UNBOUNDED[1]:
        return f"{prefix} ≥ {low}"
    if low == high:
        return f"{prefix} = {low}"
    return f"{low} ≤ {prefix} ≤ {high}"


def collect(annotations_dir, builds=BUILDS):
    """{build: {class: ...}} for every build found."""
    collected = {}
    for label, program in builds:
        source_dir = os.path.join(annotations_dir, program, "pseudocode", "src")
        if os.path.isdir(source_dir):
            collected[label] = collect_build(source_dir)
    return collected


def render(collected):
    """The page: a table per class, a row per field, a column per build."""
    labels = list(collected)
    lines = [
        "# Actor fields",
        "",
        "Generated by `scripts/Python/report_save_fields.py` from each build's `archive` "
        "functions; regenerate it rather than edit it.",
        "",
        "Each class's fields as its `archive` writes and reads them, in the order a pass runs "
        "them, with the class versions that reach each one. In a cell:",
        "",
        "- `v` is the class's own version, and another class's version is named; `always` is "
        "every version.",
        "- `read only` and `written only` are fields one direction alone passes.",
        "- `conditional` fields are reached only through some other test, often the actor's own "
        "state or a null check, so a save may hold them or not.",
        "- `repeated` fields are in a loop, written once a pass round it.",
        "- An empty cell is a field that build's class doesn't have.",
        "",
        "An `archive` row is an ancestor's fields, written at that point. `(unnamed)` is a "
        "field written with no property name, which a save holds without a comment. See "
        "[actors.md](actors.md) for the framing and the value formats.",
        "",
        "The nocedit column has been checked against saves that carry their property comments: "
        "every field each actor writes is in its table, and every field the table gives "
        "without `conditional` or `repeated` is there, in order. The other columns come from "
        "the same analysis of their own builds.",
        "",
    ]
    for class_name in sorted({name for classes in collected.values() for name in classes}):
        present = [label for label in labels if class_name in collected[label]]
        latest = ", ".join(f"{label} {collected[label][class_name]['latest']}" for label in present
                           if collected[label][class_name]["latest"] is not None)
        parent = next((collected[label][class_name]["parent"] for label in present
                       if collected[label][class_name]["parent"]), None)
        lines += [f"## {class_name}", "",
                  f"Latest version: {latest or 'not found'}."
                  + (f" Registered under `{parent}`." if parent else ""),
                  "", "| Field | Kind | " + " | ".join(labels) + " |",
                  "|---|---|" + "---|" * len(labels)]
        rows = []
        for label in present:
            seen = {}
            for kind, name, gate in collected[label][class_name]["fields"]:
                occurrence = seen.get((kind, name), 0)
                seen[(kind, name)] = occurrence + 1
                key = (kind, name, occurrence)
                row = next((row for row in rows if row[0] == key), None)
                if row is None:
                    row = (key, {})
                    rows.append(row)
                row[1][label] = gate
        for (kind, name, _occurrence), cells in rows:
            lines.append(f"| {name} | {kind} | "
                         + " | ".join(cells.get(label, "") for label in labels) + " |")
        lines.append("")
    return "\n".join(lines)


def main(argv=None):
    parser = argparse.ArgumentParser(description=command_line.summary(__doc__))
    parser.add_argument("--annotations", default=DEFAULT_ANNOTATIONS)
    parser.add_argument("--out", default=DEFAULT_OUT)
    args = parser.parse_args(argv)
    collected = collect(args.annotations)
    if not collected:
        print(f"no build found under {args.annotations}", file=sys.stderr)
        return 1
    with open(args.out, "w", encoding="utf-8", newline="\n") as file:
        file.write(render(collected))
    print(f"{args.out}: {sum(len(classes) for classes in collected.values())} class tables")
    return 0


if __name__ == "__main__":
    sys.exit(main())
