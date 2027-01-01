# Imports
import os
import random
import runpy
import sys

# Third-party imports
import pytest

# Local imports
from repo_paths import SCRIPTS_DIR
import dump_save


def compress(data):
    """data as CLZWCompress(0x8000, 8) writes it: codes most significant bit first, each without
    the leading bits the highest code so far has clear, packed least significant bit first."""
    entries = {bytes([value]): value for value in range(256)}
    count, width = 256, 8
    bits = []

    def write(code):
        highest, matching = count - 1, True
        for shift in range(width - 1, -1, -1):
            bit = 1 << shift
            if matching and not highest & bit:
                continue
            sent = 1 if code & bit else 0
            bits.append(sent)
            matching = matching and sent == 1

    current, previous, previous_first = b"", None, None
    for value in data:
        extended = current + bytes([value])
        if current and extended in entries:
            current = extended
            continue
        if not current:
            current = bytes([value])
            previous_first = current
            continue
        write(entries[current])
        if previous is not None:
            if count >= dump_save.DICTIONARY_SIZE:
                entries = {bytes([v]): v for v in range(256)}
                count, width = 256, 8
                previous = None
            else:
                if count & (count - 1) == 0:
                    width += 1
                entries[previous + previous_first] = count
                count += 1
                previous = current
        else:
            previous = current
        current = bytes([value])
        previous_first = current
    if current:
        write(entries[current])
    packed = bytearray()
    for start in range(0, len(bits), 8):
        packed.append(sum(bit << index for index, bit in enumerate(bits[start:start + 8])))
    return bytes(packed)


def test_the_codec_gives_back_what_was_compressed():
    text = b"// .NOC file version\r\n9\r\nabababababababab the end\r\n" * 20
    assert dump_save.decompress(compress(text)) == text


def test_a_full_dictionary_starts_again():
    generator = random.Random(7)
    data = bytes(generator.randrange(256) for _ in range(120000))
    assert dump_save.decompress(compress(data)) == data


@pytest.mark.parametrize("data, text", [
    (b"EFD\0" + compress(b"a\r\nb\r\n"), "a\nb\n"),
    (b"LZW\0" + compress(b"a\r\n"), "a\n"),
    (b"NSAV" + compress(b"a\n"), "a\n"),
    (b"plain\r\n", "plain\n"),
    (b"EF", "EF"),
])
def test_either_magic_is_decompressed_and_anything_else_read_as_it_is(data, text):
    assert dump_save.read_text(data) == text


def actor(name, body=("\t1",)):
    return [f'{{ CTest "{name}"', *body, f'}} CTest "{name}"']


def mission(version=7, actors=("A",), carried=0, pools=1, splats=1, bw3_gore=False):
    lines = ["// mission version, actor version", f"{version},4", "// Root name of mission",
             "town", "// setList", "1", "town.set"]
    if version >= 3:
        lines += ["// actorTypeList", "1", "CTest 3"]
    lines += ["// actor count", str(len(actors))]
    if version >= 6:
        lines += ["// inventory actor count", str(carried)]
    lines += ["// actor name list"] + [f'CTest "{name}"' for name in actors]
    lines += [f'CItem "item{index}"' for index in range(carried)]
    lines += ["// actor data list"]
    for name in actors:
        lines += actor(name, ("\t{ // Inventory", '\t\t{ CItem "x"', '\t\t} CItem "x"', "\t}"))
    if version < 4:
        lines += ["0", "0"]
    if version >= 7:
        first = "1,2,3,4" if bw3_gore else "1,2,3"
        lines += ["--- Gore ---", str(pools)] + [first, "0,1", "2,0.5,1,2,3"] * pools
        lines += [str(splats)] + [first, "0,1,0", "0,0,0", "1,1,2,3,0,0,1"] * splats
    return lines


def save(version=9, mission_version=7, events=5, script=6, set_state=1, notes=2, cameras=1,
         maps=1, automap=None, tail=()):
    lines = [f"// .{'SAV' if version == 12 else 'NOC'} file version", str(version)]
    lines += mission(mission_version)
    lines += ["// Hero count, local hero index, hero list", "1, 0", "A"]
    lines += ["// CEventList version", str(events)]
    for comment in ["// eventCount, list", "// currentEventCount, list",
                    "// persistentEventCount, list", "// timerCount", "// counterCount",
                    "// actorVarCount", "// gameFlagCount, list"][:2 + events]:
        lines += [comment, "1", "entry"]
    lines += ["// CScript version", str(script)]
    for since, comment in dump_save.SCRIPT_FIELDS:
        if script >= since:
            lines += [comment, "0"]
    if script >= 4:
        lines += ["// callStack count, list", "1", "7"]
    if script >= 6:
        lines += ["// CRC", "123"]
    if version == 4:
        lines += ["--- Gore ---", "0", "0"]
    if version >= 7:
        lines += ["Fire state", "1"] + ["0,0,0,0"] * (20 * 9)
    if version >= 6:
        lines += ["Light state", "2", "1", "0"]
    if version >= 8:
        lines += ["Game stats", "1,2,3,4,5" if version == 12 else "1,2,3,4"]
        if version == 12:
            lines += ["music"]
    if version >= 9:
        lines += ["// Set state version", str(set_state), "// Camera count, enabled list",
                  str(cameras)] + ["1"] * cameras
        if set_state >= 2:
            lines += ["// Camera ambient light"] + ["0.5"] * cameras
        if set_state >= 3:
            lines += ["// Camera groups"] + ["0"] * cameras
    if version >= 10:
        lines += ["//-- BEGIN FIELD NOTES ---", "// field notes file version", str(notes),
                  "// filename", '"notes.txt"', '// entry count, list("name", type)', "1",
                  '"map", 6']
        if notes >= 2:
            lines += ["// map coverage count", str(maps)]
            for _ in range(maps):
                lines += ["// map entry name, xSize, ySize", "map, 2, 2",
                          "\t// map coverage data", "\t\t0000", "\t\t00FF",
                          "\t// map annotation count, list", "\t1", "\t\tlabel"]
        lines += ["//-- END FIELD NOTES ---"]
    if automap:
        lines += ["Automap", "town.geo"] + automap
    return "\n".join(lines + list(tail)) + "\n"


def names(sections):
    return [entry[0] for entry in sections]


def test_a_nocturne_save_is_its_sections_in_order():
    sections = dump_save.parse(save(automap=["2,1,2,0", "1 2 1"]))
    assert names(sections) == ["header", "mission", "heroes", "events", "script", "fire",
                               "light state", "game stats", "set state", "Automap"]
    assert sections[0][3] == ".NOC file version: 9"
    assert sections[1][3] == "'town', version 7, 1 actors, 0 carried, gore: 1 pools, 1 splats"
    assert sections[-1][3] == "grid 2x1x2, 3 runs over 4 cubes, complete 0"


def test_a_bw3_save_has_its_stats_music_and_notes():
    sections = dump_save.parse(save(version=12, set_state=3, notes=2, maps=2))
    assert names(sections)[-3:] == ["game stats", "set state", "field notes"]
    assert sections[-3][3] == "5 numbers and a music name"
    assert sections[-2][3] == "version 3, 1 cameras"
    assert sections[-1][3] == "version 2, 1 entries, 2 maps"


def test_version_one_field_notes_have_no_maps():
    sections = dump_save.parse(save(version=10, notes=1))
    assert sections[-1][3] == "version 1, 1 entries, 0 maps"


def test_a_set_with_no_cameras_still_has_its_comment_lines():
    sections = dump_save.parse(save(set_state=3, cameras=0))
    assert sections[-1][3] == "version 3, 0 cameras"


@pytest.mark.parametrize("version, sections_after_script", [
    (3, []), (4, ["gore (old)"]), (6, ["light state"]), (7, ["fire", "light state"]),
    (8, ["fire", "light state", "game stats"]),
])
def test_each_version_has_the_sections_it_added(version, sections_after_script):
    assert names(dump_save.parse(save(version=version)))[5:] == sections_after_script


def test_older_events_and_script_have_fewer_parts():
    sections = dump_save.parse(save(events=1, script=1))
    assert sections[3][3] == "version 1, counts [1, 1, 1]"
    assert sections[4][3] == "version 1"


@pytest.mark.parametrize("mission_version, summary", [
    (2, "'town', version 2, 1 actors, 0 carried"),
    (5, "'town', version 5, 1 actors, 0 carried"),
])
def test_older_missions_lack_the_parts_they_predate(mission_version, summary):
    assert dump_save.parse(save(mission_version=mission_version))[1][3] == summary


# The mission is read to its end, the carried items' names and bw3's longer gore lines included,
# so the departure is at the heroes that should follow it.
def test_carried_items_and_bw3_gore_are_read_past():
    text = "\n".join(["// .NOC file version", "9", *mission(carried=2, bw3_gore=True)]) + "\n"
    with pytest.raises(dump_save.SaveFormatError, match="Hero count"):
        dump_save.parse(text)


def test_lines_nothing_reads_are_their_own_section():
    sections = dump_save.parse(save(tail=["stray", "lines"]))
    assert sections[-1][0] == "unread"
    assert sections[-1][3] == "2 lines no section reads"


@pytest.mark.parametrize("text, message", [
    ("CInventory 1", "line 1: a save from before version 3"),
    ("// .NOC file version\n2\n", "line 2: version 2 is too old to load"),
    ("// .NOC file version\nnine\n", "line 2: the save version is not a number: 'nine'"),
    ("// .NOC file version\n9\n", "line 3: the text ends where '// mission version"),
    ("// .NOC file version\n9\n// something else\n", "expected '// mission version"),
])
def test_a_departure_names_its_line(text, message):
    with pytest.raises(dump_save.SaveFormatError, match=message):
        dump_save.parse(text)


def test_an_actor_must_start_with_its_tag():
    text = save().replace('{ CTest "A"', 'CTest "A"', 1)
    with pytest.raises(dump_save.SaveFormatError, match="expected an actor's start line"):
        dump_save.parse(text)


def test_the_recreations_framed_blocks_follow_the_last_section():
    text = save(tail=["//-- BEGIN Automap 3", "town.geo", "2,1,2,1", "4",
                      "//-- END Automap", "//-- BEGIN Notes 2", "a", "b", "//-- END Notes"])
    sections = dump_save.parse(text)
    assert names(sections)[-2:] == ["Automap", "Notes"]
    assert sections[-2][3] == "grid 2x1x2, 1 runs over 4 cubes, complete 1"
    assert sections[-1][3] == "2 lines, a block this doesn't read"


def test_walks_and_cameras_are_a_line_each():
    text = save(tail=["//-- BEGIN Walks 2", '"Hans","Way 1","(none)",1,3,30,-1,0',
                      '"Colonel","(none)","Door",2,-1,1e+30,2.5,1', "//-- END Walks",
                      "//-- BEGIN Cameras 3", "0.25,0", "1,3", "1e-05,-1", "//-- END Cameras"])
    sections = dump_save.parse(text)
    assert names(sections)[-2:] == ["Walks", "Cameras"]
    assert sections[-2][3] == "2 walks"
    assert sections[-1][3] == "3 cameras"


@pytest.mark.parametrize("tail, message", [
    (["//-- BEGIN Notes"], "a block's BEGIN line is malformed"),
    (["//-- BEGIN Notes 1", "a", "//-- END Other"], "expected '//-- END Notes'"),
    (["//-- BEGIN Automap 4", "town.geo", "2,1,2,1", "4", "//-- END Automap"],
     "Automap has 3 lines, its BEGIN line says 4"),
    (["//-- BEGIN Walks 1", '"Hans","Way"', "//-- END Walks"], "not one of the walks"),
    (["//-- BEGIN Cameras 1", "bright", "//-- END Cameras"], "not one of the cameras"),
    (["//-- BEGIN Cameras 2", "1,1"], "Cameras has 1 lines, its BEGIN line says 2"),
])
def test_a_damaged_block_is_a_departure(tail, message):
    with pytest.raises(dump_save.SaveFormatError, match=message):
        dump_save.parse(save(tail=tail))


def test_automap_runs_must_cover_the_grid():
    with pytest.raises(dump_save.SaveFormatError, match="the runs cover 3 cubes of 4"):
        dump_save.parse(save(automap=["2,1,2,0", "1 2"]))


def recreation_save(extra=(), tail=()):
    """A save in the recreation's format; extra goes before its end, tail after it."""
    block = mission()
    lines = ["nsav 1", "section save 1 2", 'game = "nocturne"', 'writer = "a \\"test\\", 1"',
             f"section mission 1 {len(block)}", *block, "section heroes 1 2", "local = 0",
             'hero = "A"', "section events 1 3", 'event = "one"', 'event = "two"',
             'timer = 2.5, "three"', "section script 1 0", *extra, "end", *tail]
    return "\n".join(lines) + "\n"


def test_a_recreation_save_is_its_named_sections():
    sections = dump_save.parse(recreation_save(["section weather 2 1", "rain = 1e-05,true"]))
    assert names(sections) == ["header", "save", "mission", "heroes", "events", "script", "weather"]
    assert sections[0][3] == "the recreation's format, version 1"
    assert sections[2][3].startswith("version 1, 'town', version 7, 1 actors")
    assert sections[4][3] == "version 1, event x2, timer"
    assert sections[5][3] == "version 1, empty"
    assert sections[6][3] == "version 2, rain"


def test_lines_after_a_recreation_saves_end_are_unread():
    assert dump_save.parse(recreation_save(tail=["stray"]))[-1][3] == "1 lines no section reads"


@pytest.mark.parametrize("old, new, message", [
    ("nsav 1", "nsav 2", "format version '2' is not one this reads"),
    ("nsav 1", "nsav x", "format version 'x' is not one this reads"),
    ("section heroes", "heroes", "expected a section, found 'heroes 1 2'"),
    ("section heroes", "section save", "the section 'save' is there twice"),
    ("section script 1 0\n", "", "missing sections: script"),
    ("\nend\n", "\n", "the text ends where a section or 'end' should be"),
    ('hero = "A"', 'hero = "A', "not a field: 'hero = \"A'"),
    ('hero = "A"', 'hero = "\\A"', "not a field"),
    ("section mission 1 ", "section mission 1 1", "lines, its section says 1"),
])
def test_a_damaged_recreation_save_is_a_departure(old, new, message):
    with pytest.raises(dump_save.SaveFormatError) as departure:
        dump_save.parse(recreation_save().replace(old, new, 1))
    assert message in str(departure.value)


@pytest.fixture(name="files")
def fixture_files(tmp_path):
    good = tmp_path / "good.noc"
    good.write_bytes(b"EFD\0" + compress(save().encode("latin-1")))
    stray = tmp_path / "stray.noc"
    stray.write_text(save(tail=["stray"]))
    bad = tmp_path / "bad.noc"
    bad.write_text("CInventory\n")
    return good, stray, bad


def test_the_dump_lists_each_section(files, capsys):
    assert dump_save.main([str(files[0])]) == 0
    out = capsys.readouterr().out
    assert "header" in out and "Automap" not in out and "set state" in out


def test_text_prints_the_whole_save(files, capsys):
    assert dump_save.main(["--text", str(files[0])]) == 0
    assert capsys.readouterr().out.startswith("// .NOC file version\n9\n")


def test_check_prints_only_departures(files, capsys):
    assert dump_save.main(["--check", str(files[0])]) == 0
    assert capsys.readouterr().out == ""
    assert dump_save.main(["--check", *map(str, files)]) == 1
    out = capsys.readouterr().out
    assert "stray.noc: lines" in out and "read by no section" in out
    assert "bad.noc: line 1: a save from before version 3" in out


def test_the_dump_also_reports_departures(files, capsys):
    assert dump_save.main([str(files[1])]) == 1
    assert "unread" in capsys.readouterr().out


def test_it_runs_as_a_script(files, monkeypatch):
    monkeypatch.setattr(sys, "argv", ["dump_save.py", "--check", str(files[0])])
    with pytest.raises(SystemExit) as stopped:
        runpy.run_path(os.path.join(SCRIPTS_DIR, "dump_save.py"), run_name="__main__")
    assert stopped.value.code == 0
