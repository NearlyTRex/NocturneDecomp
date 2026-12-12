# Saved games

The saved-game format of the Nocturne engine in all five builds: nocedit, retail nocturne, bw1,
blairwitch2 and bw3. It covers the file and its compression, every section and the version that
brings it, the mission block with every actor's fields, how a load uses it all, and how the
recreation adds to it.

| Page | Contents |
|---|---|
| [container.md](container.md) | The file: plain text or `EFD\0` and LZW, the compression in full, the temporary file, property comments, file names |
| [sections.md](sections.md) | Every section in file order: writer and reader per build, its lines, its own version and the save version that gates it |
| [actors.md](actors.md) | The mission block: layout, actor framing, value formats, class versions, actor references, inventories, gore |
| [actor_fields.md](actor_fields.md) | Generated: every actor class's fields, in each build, with the class version that gates each |
| [versions.md](versions.md) | What each save version added, each section's versions, and what reads between games |
| [loading.md](loading.md) | The order a load runs in, what a save doesn't hold, the original's defects, and the recreation's status |
| [extensions.md](extensions.md) | How the recreation reads every game's layout and adds labelled blocks such as `Automap`, for any game |

The recreation's part of the format, as it reads and writes it, is
[docs/formats/save.md](../../docs/formats/save.md).

## Key facts

- **A save is the mission file and the game's state, as text.** It holds the whole mission with
  every actor's fields, then the heroes, the events, the script, the craters, the lights, the
  stats and the cameras. The BW builds add the field notes.
- **Only nocedit writes saves uncompressed.** Its compress flag is cleared before it can be
  used. Retail and the BW builds write `EFD\0` and an LZW stream of the text. Every build reads
  `EFD\0`, `LZW` and plain text.
- **One version for the file**, tested only as a minimum:
  - nocedit and retail write 9, bw1 and bw2 write 10, and bw3 writes 12.
  - No build writes 11, and none tests anything above 10.
- **bw3's changes aren't versioned.** Its five-number stats line, its music name and the area
  on its gore records are read whatever the version, so bw3 misreads every other build's saves
  and they misread its.
- **BW's maps are in the field notes.** bw1 and bw3 save each map's reveal mask (a byte per
  cell) and its annotations. bw2 doesn't, and reveals its maps whole.
- **Retail and BW leave the property comments out**, and so does the recreation. nocedit's
  saves have them. Every reader skips them.
- **Nothing is read past the last section** in any build. Blocks after it leave every shipped
  game able to load the save. The decompilation's `Automap` is one, unframed. The recreation
  frames each block between `//-- BEGIN <Label> <lines>` and `//-- END <Label>`, so any game
  skips a block it doesn't know.

## Tools

- `scripts/Python/dump_save.py` decompresses a save, lists its sections with their versions, and
  reports where a file departs from these pages.
- `scripts/Python/report_save_fields.py` writes [actor_fields.md](actor_fields.md) from each
  build's `archive` functions.

## Open

- Which code stores an actor pointer of `0xff000000` or above, the value `saveActor` writes as
  hex.
- Which builds wrote save versions 3 to 8. That the gore moved into the mission at save version
  5 is inferred from the tests, not seen.
- The script call stack's room. Nothing checks the count on either side.
