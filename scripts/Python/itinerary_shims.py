#!/usr/bin/env python3
"""The decompilation's shim enhancements, as the recreation itinerary lists them.

The decompilation gates each place it departs from the shipped game behind a
NOCTURNE_AUTHENTIC_* flag, and shims/config/shim_config_authentic.h opens with a
table of every flag, its default, its kind and what turning it off does. The
enhancements, fixes and additions are moving to the recreation, so each flag of
a kind the recreation carries is listed with how far it has got:

  pending       a `deferred:` or `unverified:` item names it: part of it is still to come
  carried       otherwise, a recreation comment names the flag outside any item
  not carried   otherwise, a `dropped:` item names it, saying why
  not started   nothing in the recreation names it

A flag gates every behaviour its doc comment lists, so naming it where one of them is carried
doesn't carry the rest: each one not yet carried is a `deferred:` item naming the flag.

A `host` flag stands in for Win32 and DirectDraw, and a `binary` flag picks the
binary to present as; the recreation has neither, so those kinds aren't listed.
The recreation's tests are not read.

A keep's hooks are where a shim changes a function: an `#if` naming a flag, or a
call to a `nocturne_*` shim function whose header says which flag gates it. A
ported function must name the flag of each of its keep's hooks in the comment
above its address line, as carried or in an item; the itinerary marks one that
doesn't, since a hook a port skipped silently is lost once the function counts
as done.
"""

import os
import re
from dataclasses import dataclass, field

# The kinds the recreation has nothing of.
NOT_CARRIED_KINDS = {"host", "binary"}
ROW = re.compile(r"^// \| `(NOCTURNE_AUTHENTIC_\w+)` \| [^|]* \| (\w+) \| (.*) \|$")
FLAG = re.compile(r"\bNOCTURNE_AUTHENTIC_\w+")
ITEM = re.compile(r"^[ \t]*// (deferred|unverified|dropped): ")
CONTINUED = re.compile(r"^[ \t]*//  +\S")
SKIPPED_DIRS = {"tests"}
GATED = re.compile(r"Gated by `?(NOCTURNE_AUTHENTIC_\w+)")
SHIM_CALL = re.compile(r"\b(nocturne_\w+)\s*\(")
KEEP_ADDRESS = re.compile(r"FUN_([0-9a-f]{8})\.keep\.")
ADDRESS = re.compile(r"^[ \t]*// nocedit 0x([0-9a-f]{8})$")
BUILD_ADDRESS = re.compile(r"^[ \t]*// bw[123] 0x[0-9a-f]{8}$")
COMMENT = re.compile(r"^[ \t]*//")
# How a hook the keep gates with #if, calling no shim, is listed.
GATE_ONLY = "#if"

CARRIED = "x"
PENDING = "~"
DROPPED = "-"
NOT_STARTED = " "


@dataclass
class Flag:
    name: str
    kind: str
    description: str
    # Where the recreation names it, by how: relative path to the mark it gives there.
    places: dict = field(default_factory = dict)

    @property
    def mark(self):
        """Pending while any item still defers part of it, however much is carried; else carried
        where named, even if part is dropped; else dropped; else not started."""
        marks = set(self.places.values())
        for mark in (PENDING, CARRIED, DROPPED):
            if mark in marks:
                return mark
        return NOT_STARTED


def read_flags(config_path):
    """The table's flags of the kinds the recreation carries, in the table's order."""
    with open(config_path, encoding = "utf-8") as f:
        rows = [ROW.match(line.rstrip("\n")) for line in f]
    return [Flag(m.group(1), m.group(2), m.group(3)) for m in rows
            if m and m.group(2) not in NOT_CARRIED_KINDS]


def marks_in(lines):
    """Each flag a source file names, with how: in an item's text, by the item's kind; else
    carried. As for a flag's mark, pending outranks carried, and carried dropped."""
    found = {}
    item = None
    rank = {DROPPED: 0, CARRIED: 1, PENDING: 2}
    for line in lines:
        started = ITEM.match(line)
        if started:
            item = DROPPED if started.group(1) == "dropped" else PENDING
        elif not (item and CONTINUED.match(line)):
            item = None
        mark = item or CARRIED
        for name in FLAG.findall(line):
            if name not in found or rank[mark] > rank[found[name]]:
                found[name] = mark
    return found


def scan(flags, recreation):
    """Fills in where the recreation names each flag."""
    by_name = {flag.name: flag for flag in flags}
    for path, text in walk_sources(recreation, (".cpp", ".h"), SKIPPED_DIRS):
        for flag_name, mark in marks_in(text.splitlines()).items():
            if flag_name in by_name:
                by_name[flag_name].places[os.path.relpath(path, recreation)] = mark
    return flags


def walk_sources(root, suffixes, skipped = ()):
    """Each file under root with one of the suffixes, in a stable order, and its text."""
    for directory, dirs, names in os.walk(root):
        dirs[:] = sorted(d for d in dirs if d not in skipped)
        for name in sorted(names):
            if name.endswith(suffixes):
                path = os.path.join(directory, name)
                with open(path, encoding = "utf-8", errors = "replace") as f:
                    yield path, f.read()


def shim_call_flags(shims_root):
    """Each shim function, by the flags its header says gate it."""
    found = {}
    for _, text in walk_sources(shims_root, (".h",)):
        gated = set(GATED.findall(text))
        for name in SHIM_CALL.findall(text):
            found.setdefault(name, set()).update(gated)
    return found


def keep_hooks(source_root, call_flags, flag_names):
    """Each keep's hooks, by address: the flags of flag_names its #if lines name or its shim calls
    are gated by, each with the calls it is reached through, or GATE_ONLY."""
    hooks = {}
    for path, text in walk_sources(source_root, (".c", ".cpp")):
        match = KEEP_ADDRESS.search(os.path.basename(path))
        if not match:
            continue
        found = {}
        for flag in set(FLAG.findall(text)) & flag_names:
            found.setdefault(flag, set()).add(GATE_ONLY)
        for call in SHIM_CALL.findall(text):
            for flag in call_flags.get(call, set()) & flag_names:
                found.setdefault(flag, set()).add(call)
        if found:
            hooks[match.group(1)] = {flag: sorted(calls) for flag, calls in found.items()}
    return hooks


def comment_blocks(recreation):
    """The comment above each nocedit address line in the recreation, by address, and where the
    line is, as path:line from recreation. Address lines stacked together, the originals one
    function stands for, share the comment above them."""
    blocks = {}
    places = {}
    for path, text in walk_sources(recreation, (".cpp", ".h"), SKIPPED_DIRS):
        block = []
        stacked = False
        for number, line in enumerate(text.splitlines(), 1):
            address = ADDRESS.match(line)
            if address:
                blocks[address.group(1)] = blocks.get(address.group(1), "") + " ".join(block)
                places[address.group(1)] = "%s:%d" % (os.path.relpath(path, recreation), number)
                stacked = True
            elif COMMENT.match(line) and not BUILD_ADDRESS.match(line):
                if stacked:
                    block, stacked = [], False
                block.append(line)
            elif not COMMENT.match(line):
                block, stacked = [], False
    return blocks, places


def unaccounted_hooks(hooks, blocks, addrs):
    """Of the addresses, each one's hooks whose flag its comment doesn't name."""
    found = {}
    for addr in sorted(addrs & set(hooks)):
        said = blocks.get(addr, "")
        missing = [(flag, calls) for flag, calls in sorted(hooks[addr].items())
                   if flag not in said]
        if missing:
            found[addr] = missing
    return found


def render(flags):
    """The itinerary's section: the counts, then each flag with where it is named."""
    counts = {mark: sum(1 for flag in flags if flag.mark == mark)
              for mark in (CARRIED, PENDING, DROPPED, NOT_STARTED)}
    lines = [
        "", "## Decompilation shim enhancements", "",
        "Each `NOCTURNE_AUTHENTIC_*` flag in the decompilation's",
        "`shims/config/shim_config_authentic.h` of a kind the recreation carries, in the table's",
        "order. `[~]` while a `deferred:` or `unverified:` item names the flag, for part of what",
        "it gates still to come; otherwise `[x]` when a recreation comment names it where it is",
        "carried, `[-]` when a `dropped:` item says why it isn't, and `[ ]` when nothing names it.",
        "`host` and `binary` flags are left out: the recreation has no Win32, DirectDraw or",
        "second binary.", "",
        "| Flags | Carried | Pending | Not carried | Not started |",
        "|---|---|---|---|---|",
        "| %d | %d | %d | %d | %d |" % (len(flags), counts[CARRIED], counts[PENDING],
                                       counts[DROPPED], counts[NOT_STARTED]),
        "",
    ]
    for flag in flags:
        lines.append("- [%s] `%s` (%s): %s" % (flag.mark, flag.name, flag.kind, flag.description))
        lines += ["  - [%s] `%s`" % (mark, path) for path, mark in sorted(flag.places.items())]
    return lines
