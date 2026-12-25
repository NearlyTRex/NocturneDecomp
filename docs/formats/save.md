# The saved game format

A saved game in `save\`, as the C++ recreation reads and writes it:

| | Code |
|---|---|
| Load | `CGame::loadGame`, `readSave`, `readSaveHeroes` and `readSaveState` (`recreation/core/game/game_load.cpp`) |
| Save | `CGame::saveGame` (`game_save.cpp`) |
| Container | `savefile.*` |
| Each section | its class's `saveState` and `loadState`, or `save` and `load` |

The format of every game's saves, in every build, and what each field means, is in
[research/30-save_games/](../../research/30-save_games/README.md). This page is the recreation's
part of it.

## Conventions

- **File.** `save\<name>.noc`: four bytes of magic, then LZW-compressed text.
  - `EFD\0` is written.
  - `EFD\0` and `LZW` are read.
  - A file with neither is read as plain text.
  - The compression is in [container.md](../../research/30-save_games/container.md#the-compression).
- **Text.** CR LF and LF both end a line. Values are parsed with scanf-style formats, as in the
  [set format](set.md#conventions). The newline at the end of each format skips any run of
  whitespace before the next read.
- **Comment lines** before each value are read and thrown away. Actor properties are written
  as their bare values, as retail's and BW's saves have them. An actor reference keeps its
  `// <property>` comment, as the original's `saveActor` always wrote it. Everything after a
  value on its line is skipped when it is read, so nocedit's commented saves read the same.
- **Versions.** The second line is the save's version. The recreation writes 9, and reads 3 and
  up. A save under 3, or one whose first line starts `CInventory`, is too old to load.

## Sections

In file order:

| # | Section | Written | Read from version | Recreation |
|---|---|---|---|---|
| 1 | header: comment, version | 9 | | |
| 2 | mission: the mission file, its actors, the gore | mission 7, actor format 4 | | read and written |
| 3 | heroes: count, local index, names | the local hero first | | a name that isn't a hero, or a fifth, ends the load |
| 4 | events | version 5 | | the lists passed over; written empty |
| 5 | script | version 6 | | read; CRC checked |
| 6 | gore (old) | | exactly 4 | read in the mission's gore's place |
| 7 | fire: `Fire state`, `1`, 20 craters | | 7 | passed over; 20 unused craters written |
| 8 | light state: count, a 0 or 1 each | | 6 | applied as the next session starts |
| 9 | game stats: `%f,%f,%d,%d` | | 8 | read |
| 10 | set state | version 3 | 9 | versions 1–3 read |

The layouts are in [sections.md](../../research/30-save_games/sections.md), and the mission
block in [actors.md](../../research/30-save_games/actors.md).

## Not yet read

| Block | From | Arrives with |
|---|---|---|
| field notes (version 10) | Blair Witch saves | the field notes' port |
| bw3's stats and music name (version 12) | BW3 saves | BW3's save layout |
| `Automap` after the last section | the decompilation's saves | the automap's port |

Until then:
- A save holding the field notes or `Automap` loads with that state empty. Both come last, so
  nothing after them is misread.
- A BW3 save doesn't load. Its stats line has five numbers and a music name. The recreation's
  four-number read stops at the third, a float. The music-name line is then left for the set
  state, which takes it as its version and fails. BW3's actor classes, which aren't ported yet,
  stop it earlier still.

## Recreation additions

Two: [`Automap`](../../research/30-save_games/extensions.md#automap), what the automap has shown,
and [`Walks`](../../research/30-save_games/extensions.md#walks), where scripts have sent
characters. Each block the recreation adds goes after the last section, framed:

```
//-- BEGIN <Label> <lines>
<the block's own lines>
//-- END <Label>
```

| Part | Rule |
|---|---|
| label | one word of letters, digits and underscores, unique to its feature |
| line count | the lines between the two markers |
| end line | names the same label |
| order | blocks are read in file order |
| unknown label | the block is skipped by its count |
| missing or wrong end line | that block and every one after it are passed over, their features starting empty |
| save version | never changed for a block; a block's own format carries its own version on its first line |

No shipped build reads past its last section, so every shipped game still loads a save with
blocks. The decompilation's unframed `Automap` block is read where it writes it, first after the
last section. The reasons are in
[extensions.md](../../research/30-save_games/extensions.md).
