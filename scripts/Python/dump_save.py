#!/usr/bin/env python3
"""Decompress a Nocturne or Blair Witch saved game and show its sections.

A save is the text CGame::saveGame writes, LZW-compressed behind a four-byte
magic ("EFD\\0"; "LZW" is read too, and a save with neither is plain text).
The sections are split as each one's writer lays it out, gated by the save's
version as CGame::loadGame gates them. See research/30-save_games/.

Usage:
    dump_save.py FILE [...]            each section, its lines and a summary
    dump_save.py --text FILE           the whole decompressed text
    dump_save.py --check FILE [...]    only where a file departs from the layout
"""
import argparse
import re
import sys

import command_line

# The compressed saves' magic, and the older one loadGame still reads; the
# stream starts after the fourth byte either way.
MAGIC = b"EFD\0"
OLD_MAGIC = b"LZW"
MAGIC_SIZE = 4
# CLZWCompress(0x8000, 8): the dictionary's size, and the bits of a value.
DICTIONARY_SIZE = 0x8000
VALUE_BITS = 8

# The fire's craters, and the lines each one takes.
CRATER_COUNT = 20
CRATER_LINES = 9
# The lines of each blood pool and splat.
POOL_LINES = 3
SPLAT_LINES = 4
# The only save version bw3 writes, whose stats line is longer.
BW3_VERSION = 12
FIELD_NOTES_BEGIN = "//-- BEGIN FIELD NOTES"
FIELD_NOTES_END = "//-- END FIELD NOTES"
# The recreation's blocks after the last section: "//-- BEGIN <Label> <lines>", that many lines,
# then "//-- END <Label>".
BLOCK_BEGIN = "//-- BEGIN "
BLOCK_END = "//-- END "
BLOCK_HEADER = re.compile(r"//-- BEGIN (\w+) (\d+)")
NUMBER = re.compile(r"\s*-?\d+")


class _BitReader:
    """Bits taken least significant first from each byte, as extractBitsFromBuffer takes them."""

    def __init__(self, data):
        self._data = data
        self._position = 0

    def bit(self):
        """The next bit, or None once the data is used up."""
        byte, offset = divmod(self._position, 8)
        if byte >= len(self._data):
            return None
        self._position += 1
        return (self._data[byte] >> offset) & 1


def decompress(stream):
    """The values of every whole code in an LZW stream, as CLZWDecompress::process decodes them.

    A code is sent most significant bit first, with its leading bits left out
    for as long as the highest code so far has them clear, so no code can be
    past it. The dictionary starts again, sending nothing, once it is full, and
    the first code after that adds no entry.
    """
    single = 1 << VALUE_BITS
    reader = _BitReader(stream)
    entries = [bytes([value]) for value in range(single)]
    width = VALUE_BITS
    previous = None
    output = bytearray()
    while True:
        code = _read_code(reader, len(entries) - 1, width)
        if code is None:
            return bytes(output)
        value = entries[code]
        output += value
        if previous is not None:
            if len(entries) >= DICTIONARY_SIZE:
                entries = entries[:single]
                width = VALUE_BITS
                previous = None
                continue
            if len(entries) & (len(entries) - 1) == 0:
                width += 1
            entries.append(entries[previous] + value[:1])
        previous = code


def _read_code(reader, highest, width):
    code = 0
    matching = True
    bit = 1 << (width - 1)
    while bit:
        if matching and not highest & bit:
            bit >>= 1
            continue
        sent = reader.bit()
        if sent is None:
            return None
        if sent:
            code |= bit
        else:
            matching = False
        bit >>= 1
    return code


def read_text(data):
    """A save's text: decompressed after either magic, as written otherwise, in text mode."""
    if len(data) >= MAGIC_SIZE and (data[:MAGIC_SIZE] == MAGIC or data[:3] == OLD_MAGIC):
        data = decompress(data[MAGIC_SIZE:])
    return data.decode("latin-1").replace("\r\n", "\n")


class SaveFormatError(Exception):
    """The text departs from the layout; the line is 1-based."""

    def __init__(self, line, message):
        super().__init__(f"line {line}: {message}")
        self.line = line


class _Lines:
    """The text's lines, read one at a time as the loader reads them."""

    def __init__(self, text):
        self.lines = text.split("\n")
        if self.lines and self.lines[-1] == "":
            self.lines.pop()
        self.position = 0

    def at_end(self):
        return self.position >= len(self.lines)

    def peek(self):
        """The next line; the caller checks at_end first."""
        return self.lines[self.position]

    def take(self, what):
        if self.at_end():
            raise SaveFormatError(self.position + 1, f"the text ends where {what} should be")
        self.position += 1
        return self.lines[self.position - 1]

    def comment(self, expected):
        """A comment line, which must start as the writer writes it."""
        line = self.take(f"'{expected}'")
        if not line.strip().startswith(expected):
            raise SaveFormatError(self.position, f"expected '{expected}', found '{line.strip()}'")

    def number(self, what):
        line = self.take(what)
        match = NUMBER.match(line)
        if match is None:
            raise SaveFormatError(self.position, f"{what} is not a number: '{line.strip()}'")
        return int(match.group())

    def numbers(self, what):
        """A line of comma-separated numbers, however many."""
        line = self.take(what)
        return [field.strip() for field in line.strip().split(",")]

    def skip(self, count, what):
        for _ in range(count):
            self.take(what)


def parse(text):
    """The save's sections in file order: (name, first line, last line, summary).

    Raises SaveFormatError where the text departs from the layout; lines left
    after the last section the version admits are a section of their own.
    """
    lines = _Lines(text)
    sections = []

    def section(name, reader):
        first = lines.position + 1
        summary = reader()
        sections.append((name, first, lines.position, summary))

    version = 0

    def header():
        nonlocal version
        first = lines.take("the version comment")
        if first.lower().startswith("cinventory"):
            raise SaveFormatError(1, "a save from before version 3")
        version = lines.number("the save version")
        if version < 3:
            raise SaveFormatError(2, f"version {version} is too old to load")
        return f"{first.strip()[3:]}: {version}"

    section("header", header)
    section("mission", lambda: _mission(lines))
    section("heroes", lambda: _heroes(lines))
    section("events", lambda: _events(lines))
    section("script", lambda: _script(lines))
    if version == 4:
        section("gore (old)", lambda: _gore(lines))
    if version >= 7:
        section("fire", lambda: _fire(lines))
    if version >= 6:
        section("light state", lambda: _light_state(lines))
    if version >= 8:
        section("game stats", lambda: _stats(lines, version))
    if version >= 9:
        section("set state", lambda: _set_state(lines))
    if version >= 10:
        section("field notes", lambda: _field_notes(lines))
    if not lines.at_end() and lines.peek() == "Automap":
        section("Automap", lambda: _automap(lines))
    while not lines.at_end() and lines.peek().startswith(BLOCK_BEGIN):
        first = lines.position + 1
        label, summary = _framed_block(lines)
        sections.append((label, first, lines.position, summary))
    if not lines.at_end():
        first = lines.position + 1
        left = len(lines.lines) - lines.position
        lines.position = len(lines.lines)
        sections.append(("unread", first, lines.position, f"{left} lines no section reads"))
    return sections


def _mission(lines):
    lines.comment("// mission version, actor version")
    mission_version = int(lines.numbers("the mission version")[0])
    lines.comment("// Root name of mission")
    name = lines.take("the mission name").strip()
    lines.comment("// setList")
    lines.skip(lines.number("the set count"), "a set name")
    if mission_version >= 3:
        lines.comment("// actorTypeList")
        lines.skip(lines.number("the class count"), "a class and its version")
    lines.comment("// actor count")
    actors = lines.number("the actor count")
    carried = 0
    if mission_version >= 6:
        lines.comment("// inventory actor count")
        carried = lines.number("the carried item count")
    lines.comment("// actor name list")
    lines.skip(actors + carried, "an actor's class and name")
    lines.comment("// actor data list")
    for _ in range(actors):
        _actor(lines)
    if mission_version < 4:
        lines.skip(2, "a line where the gore is")
    gore = ""
    if mission_version >= 7:
        gore = ", " + _gore(lines)
    return f"'{name}', version {mission_version}, {actors} actors, {carried} carried{gore}"


def _actor(lines):
    start = lines.take("an actor's start line")
    if not start.startswith("{ "):
        raise SaveFormatError(lines.position, f"expected an actor's start line, found '{start}'")
    end = "} " + start[2:]
    while lines.take(f"'{end}'") != end:
        pass


def _gore(lines):
    lines.comment("--- Gore ---")
    pools = lines.number("the blood pool count")
    lines.skip(pools * POOL_LINES, "a blood pool")
    splats = lines.number("the blood splat count")
    lines.skip(splats * SPLAT_LINES, "a blood splat")
    return f"gore: {pools} pools, {splats} splats"


def _heroes(lines):
    lines.comment("// Hero count, local hero index, hero list")
    count, local = (int(field) for field in lines.numbers("the hero count and local index")[:2])
    lines.skip(count, "a hero's name")
    return f"{count} heroes, local {local}"


def _list(lines, comment):
    lines.comment(comment)
    count = lines.number(f"the count after '{comment}'")
    lines.skip(count, "an entry")
    return count


def _events(lines):
    lines.comment("// CEventList version")
    version = lines.number("the events' version")
    # The first three lists are in every version; each version from 2 adds one more.
    later = ["// timerCount", "// counterCount", "// actorVarCount", "// gameFlagCount"]
    lists = ["// eventCount", "// currentEventCount", "// persistentEventCount"]
    lists += later[:version - 1]
    counts = [_list(lines, comment) for comment in lists]
    return f"version {version}, counts {counts}"


SCRIPT_FIELDS = [
    (1, "// gGame->letterboxMode"), (2, "// gGame->allowDamageFlag"),
    (3, "// gGame->allowEnemyAttackFlag"), (1, "// letterBoxBlackT"), (1, "// nextCmd"),
    (1, "// currentMessage"), (1, "// cmdTimer"), (1, "// dialogWavTime"),
    (1, "// whoIsSpeaking"), (1, "// focusActor"), (5, "// focusActorLocked"),
]


def _script(lines):
    lines.comment("// CScript version")
    version = lines.number("the script's version")
    for since, comment in SCRIPT_FIELDS:
        if version >= since:
            lines.comment(comment)
            lines.take(comment)
    if version >= 4:
        _list(lines, "// callStack count")
    if version >= 6:
        lines.comment("// CRC")
        lines.take("the CRC")
    return f"version {version}"


def _fire(lines):
    lines.comment("Fire state")
    lines.take("the fire's '1'")
    lines.skip(CRATER_COUNT * CRATER_LINES, "a crater")
    return f"{CRATER_COUNT} craters"


def _light_state(lines):
    lines.comment("Light state")
    count = lines.number("the master light count")
    lines.skip(count, "a light's state")
    return f"{count} master lights"


def _stats(lines, version):
    lines.comment("Game stats")
    fields = lines.numbers("the stats")
    if version == BW3_VERSION:
        lines.take("bw3's music name")
        return f"{len(fields)} numbers and a music name"
    return f"{len(fields)} numbers"


def _set_state(lines):
    lines.comment("// Set state version")
    version = lines.number("the set state's version")
    lines.comment("// Camera count, enabled list")
    count = lines.number("the camera count")
    lines.skip(count, "a camera's enabled state")
    for since, comment in ((2, "// Camera ambient light"), (3, "// Camera groups")):
        if version >= since:
            lines.comment(comment)
            lines.skip(count, "a camera's value")
    return f"version {version}, {count} cameras"


def _field_notes(lines):
    lines.comment(FIELD_NOTES_BEGIN)
    lines.comment("// field notes file version")
    version = lines.number("the field notes' version")
    lines.comment("// filename")
    lines.take("the notes file")
    entries = _list(lines, "// entry count")
    maps = 0
    if version >= 2:
        lines.comment("// map coverage count")
        maps = lines.number("the map count")
        for _ in range(maps):
            lines.comment("// map entry name")
            height = int(lines.numbers("a map's name and size")[2])
            lines.comment("// map coverage data")
            lines.skip(height, "a row of the map's coverage")
            _list(lines, "// map annotation count")
    lines.comment(FIELD_NOTES_END)
    return f"version {version}, {entries} entries, {maps} maps"


def _framed_block(lines):
    """A recreation block: its BEGIN line with its label and line count, the lines, its END."""
    header = lines.take("a block's BEGIN line")
    match = BLOCK_HEADER.fullmatch(header)
    if match is None:
        raise SaveFormatError(lines.position, f"a block's BEGIN line is malformed: '{header}'")
    label, count = match.group(1), int(match.group(2))
    start = lines.position
    if label in KNOWN_BLOCKS:
        summary = KNOWN_BLOCKS[label](lines)
        if lines.position - start != count:
            raise SaveFormatError(lines.position, f"{label} has {lines.position - start} lines, "
                                                  f"its BEGIN line says {count}")
    else:
        lines.skip(count, f"a line of the {label} block")
        summary = f"{count} lines, a block no game here reads"
    end = lines.take(f"the END line of {label}")
    if end != f"{BLOCK_END}{label}":
        raise SaveFormatError(lines.position, f"expected '{BLOCK_END}{label}', found '{end}'")
    return label, summary


def _automap(lines):
    lines.comment("Automap")
    return _automap_body(lines)


def _automap_body(lines):
    lines.take("the geometry file")
    x, y, z, complete = (int(field) for field in lines.numbers("the grid and complete flag"))
    cubes = 0
    runs = 0
    while cubes < x * y * z and not lines.at_end() and re.fullmatch(r"[\d ]+", lines.peek()):
        counts = [int(count) for count in lines.take("a line of runs").split()]
        cubes += sum(counts)
        runs += len(counts)
    if cubes != x * y * z:
        raise SaveFormatError(lines.position, f"the runs cover {cubes} cubes of {x * y * z}")
    return f"grid {x}x{y}x{z}, {runs} runs over {cubes} cubes, complete {complete}"


# The recreation's blocks whose layout this reads; any other is passed over by its count.
KNOWN_BLOCKS = {"Automap": _automap_body}


def main(argv=None):
    parser = argparse.ArgumentParser(description=command_line.summary(__doc__))
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--text", action="store_true", help="print the whole decompressed text")
    mode.add_argument("--check", action="store_true", help="only where a file departs")
    parser.add_argument("files", nargs="+")
    args = parser.parse_args(argv)
    departed = False
    for path in args.files:
        with open(path, "rb") as file:
            text = read_text(file.read())
        if args.text:
            sys.stdout.write(text)
            continue
        departed = _report(path, text, args.check) or departed
    return 1 if departed else 0


def _report(path, text, check_only):
    """Print the save's sections, or with check_only where it departs; whether it departs."""
    try:
        sections = parse(text)
    except SaveFormatError as error:
        print(f"{path}: {error}")
        return True
    unread = [entry for entry in sections if entry[0] == "unread"]
    if check_only:
        for _, first, last, _summary in unread:
            print(f"{path}: lines {first}-{last} are read by no section")
        return bool(unread)
    print(path)
    for name, first, last, summary in sections:
        print(f"  {name:12} {first:>7}-{last:<7} {summary}")
    return bool(unread)


if __name__ == "__main__":
    sys.exit(main())
