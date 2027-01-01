#!/usr/bin/env python3
"""Decompress a Nocturne or Blair Witch saved game and show its sections.

A save is text, LZW-compressed behind a four-byte magic ("EFD\\0", or "NSAV" in
the recreation's format; "LZW" is read too, and a save with none is plain text).
An original game's sections are split as each one's writer lays it out, gated by
the save's version as CGame::loadGame gates them; the recreation's are named and
counted in the text. See research/30-save_games/, whose spec pages give both.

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
RECREATION_MAGIC = b"NSAV"
MAGIC_SIZE = 4
# What the recreation's text starts with, and its format's version this reads.
RECREATION_START = "nsav "
RECREATION_VERSION = 1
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
    """A save's text: decompressed after any of the magics, as written otherwise, in text mode."""
    compressed = data[:MAGIC_SIZE] in (MAGIC, RECREATION_MAGIC) or data[:3] == OLD_MAGIC
    if len(data) >= MAGIC_SIZE and compressed:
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
        # An original game's save version, once its header is read.
        self.version = 0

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
    if text.startswith(RECREATION_START):
        return _recreation(lines)
    return _original(lines)


def _original(lines):
    """The sections of an original game's save, as parse gives them."""
    summary = _header(lines)
    sections = [("header", 1, lines.position, summary)]
    for name, oldest, newest, reader in ORIGINAL_SECTIONS:
        if oldest <= lines.version <= newest:
            first = lines.position + 1
            summary = reader(lines)
            sections.append((name, first, lines.position, summary))
    return sections + _blocks(lines) + _unread(lines)


def _header(lines):
    first = lines.take("the version comment")
    if first.lower().startswith("cinventory"):
        raise SaveFormatError(1, "a save from before version 3")
    lines.version = lines.number("the save version")
    if lines.version < OLDEST_VERSION:
        raise SaveFormatError(2, f"version {lines.version} is too old to load")
    return f"{first.strip()[3:]}: {lines.version}"


def _blocks(lines):
    """The blocks after an original game's last section, as parse gives its sections."""
    blocks = []
    if not lines.at_end() and lines.peek() == "Automap":
        first = lines.position + 1
        summary = _automap(lines)
        blocks.append(("Automap", first, lines.position, summary))
    while not lines.at_end() and lines.peek().startswith(BLOCK_BEGIN):
        first = lines.position + 1
        label, summary = _framed_block(lines)
        blocks.append((label, first, lines.position, summary))
    return blocks


def _unread(lines):
    """The lines left once every section is read, as a section of their own; none when none are."""
    if lines.at_end():
        return []
    left = len(lines.lines) - lines.position
    return [("unread", lines.position + 1, len(lines.lines), f"{left} lines no section reads")]


# The recreation's format: "section <name> <version> <lines>", that many lines, and "end" after the
# last. Every line but the mission's is a field, "<key> = <value>, <value>, ...".
SECTION_HEADER = re.compile(r"section ([a-z0-9_]+) (\d+) (\d+)")
TEXT_VALUE = r'"(?:[^"\\]|\\["\\nrt])*"'
FIELD = re.compile(rf'([a-z_]+) *= *(?:{TEXT_VALUE}|[^ ,"]+)(?: *, *(?:{TEXT_VALUE}|[^ ,"]+))* *')
NEEDED_SECTIONS = ("save", "mission", "heroes", "events", "script")


def _recreation(lines):
    """The sections of a save in the recreation's format, as parse gives them."""
    first = lines.take("the format's version")
    version = first[len(RECREATION_START):]
    if not version.isdigit() or int(version) > RECREATION_VERSION:
        raise SaveFormatError(1, f"format version '{version}' is not one this reads")
    sections = [("header", 1, 1, f"the recreation's format, version {version}")]
    while lines.take("a section or 'end'") != "end":
        header = lines.lines[lines.position - 1]
        match = SECTION_HEADER.fullmatch(header)
        if match is None:
            raise SaveFormatError(lines.position, f"expected a section, found '{header}'")
        name, count = match.group(1), int(match.group(3))
        if name in [entry[0] for entry in sections]:
            raise SaveFormatError(lines.position, f"the section '{name}' is there twice")
        start = lines.position
        if name == "mission":
            summary = _mission(lines)
            if lines.position - start != count:
                raise SaveFormatError(lines.position, f"the mission has {lines.position - start} "
                                                      f"lines, its section says {count}")
        else:
            summary = _fields(lines, count)
        sections.append((name, start, lines.position, f"version {match.group(2)}, {summary}"))
    missing = [name for name in NEEDED_SECTIONS if name not in [entry[0] for entry in sections]]
    if missing:
        raise SaveFormatError(lines.position, f"missing sections: {', '.join(missing)}")
    return sections + _unread(lines)


def _fields(lines, count):
    """A section's fields read past: each key, and how many times it is there when more than one."""
    keys = {}
    for _ in range(count):
        line = lines.take("a field")
        match = FIELD.fullmatch(line)
        if match is None:
            raise SaveFormatError(lines.position, f"not a field: '{line}'")
        keys[match.group(1)] = keys.get(match.group(1), 0) + 1
    shown = [key if times == 1 else f"{key} x{times}" for key, times in keys.items()]
    return ", ".join(shown) or "empty"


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


def _stats(lines):
    lines.comment("Game stats")
    fields = lines.numbers("the stats")
    if lines.version == BW3_VERSION:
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


# An original game's sections after its header, in file order, each with the oldest and newest save
# versions that have it.
OLDEST_VERSION = 3
NO_NEWEST = float("inf")
ORIGINAL_SECTIONS = (
    ("mission", OLDEST_VERSION, NO_NEWEST, _mission),
    ("heroes", OLDEST_VERSION, NO_NEWEST, _heroes),
    ("events", OLDEST_VERSION, NO_NEWEST, _events),
    ("script", OLDEST_VERSION, NO_NEWEST, _script),
    ("gore (old)", 4, 4, _gore),
    ("fire", 7, NO_NEWEST, _fire),
    ("light state", 6, NO_NEWEST, _light_state),
    ("game stats", 8, NO_NEWEST, _stats),
    ("set state", 9, NO_NEWEST, _set_state),
    ("field notes", 10, NO_NEWEST, _field_notes),
)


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
        summary = f"{count} lines, a block this doesn't read"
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


WALK_LINE = re.compile(r'"[^"]+","[^"]+","[^"]+",\d+(,[^,]+){3},[01]')
CAMERA_LINE = re.compile(r"[^,]+,-?\d+")


def _rows_body(pattern, noun):
    """The reader of a block that is a line of that pattern for each of what it holds."""
    def body(lines):
        count = 0
        while not lines.at_end() and not lines.peek().startswith(BLOCK_END):
            line = lines.take(f"a line of {noun}")
            if pattern.fullmatch(line) is None:
                raise SaveFormatError(lines.position, f"not one of the {noun}: '{line}'")
            count += 1
        return f"{count} {noun}"
    return body


# The recreation's and the decompilation's blocks whose layout this reads; any other is passed
# over by its count.
KNOWN_BLOCKS = {
    "Automap": _automap_body,
    "Walks": _rows_body(WALK_LINE, "walks"),
    "Cameras": _rows_body(CAMERA_LINE, "cameras"),
}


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
