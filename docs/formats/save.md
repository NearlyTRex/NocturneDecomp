# The saved game format

A saved game in `save\`, as the C++ recreation reads and writes it. The formats themselves are in
[research/30-save_games/](../../research/30-save_games/README.md): the recreation's own in
[spec-recreation.md](../../research/30-save_games/spec-recreation.md), and a page for each of the
four games'.

| | Code |
|---|---|
| Formats, and the conversions between them | `shared/savegame/`, which the decompilation builds too |
| The library's formats as the engine's text | `recreation/core/game/savefile.*` |
| Load | `CGame::loadGame` (`game_load.cpp`) |
| Save | `CGame::saveGame` (`game_save.cpp`) |
| Lists and slots | `saveslots.*` |
| Export | `saveexport.*` |
| Each section | its class's `saveState` and `loadState`, or `save` and `load` |

## Files

| File | Written | Read |
|---|---|---|
| `.nsav`, the recreation's format | every save | yes |
| `.noc`, `.sav`, an original game's | by an export only | yes, in any build's layout |

- Saving over an original game's save writes the `.nsav` beside it and leaves the original alone.
- Of two saves with one name, the lists show the one written last, or the `.nsav` of two written at
  the same time.
- The decompilation follows the same rules
  ([`SAVE_FORMAT`](../authenticity-flags.md)), so either loads the other's saves.

## The engine's text

The engine's classes still write and read a save as the original text, a section after another.
`packSave` turns that text into the recreation's format, and `unpackSave` turns a `.nsav` back:

| # | Section | Version |
|---|---|---|
| 1 | header: comment, version | 9 |
| 2 | mission: the mission file, its actors, the gore | mission 7, actor format 4 |
| 3 | heroes: count, local index, names | |
| 4 | events | 5 |
| 5 | script | 6 |
| 6 | fire: 20 craters | |
| 7 | light state | |
| 8 | game stats | |
| 9 | set state | 3 |
| 10 | the `Automap` and `Walks` [blocks](../../research/30-save_games/extensions.md#blocks-after-the-last-section) | |

An original save goes to the engine as it is, except one with field notes or BW3's stats. Those go
through the library, which leaves out what the engine doesn't read yet. A save under version 3, or
one that starts `CInventory`, is too old to load.

## Not yet kept

The format has a place for these. The engine has nothing to put there until each is ported:

| Section | From |
|---|---|
| `field_notes` | the Blair Witch games |
| `stats`' `end_seconds` and `music` | BW3 |

A save that has them loads without them.

## Exporting

The shipped games can't read a `.nsav`. Either program run with `--export-save <path>` writes one
beside it as its original game's file, then exits. It never writes over a file.

The export holds only what that game writes. The explored map, the walks scripts have characters
on and, for Nocturne and BW2, the cameras' light and groups stay in the `.nsav`.

Which game's format it takes is the save's `game`, from the manifest's
[`[features.save]`](../mod-support.md#features-how-the-games-own-features-behave).
