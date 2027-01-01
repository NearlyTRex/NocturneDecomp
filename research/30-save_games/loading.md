# Loading a save

`CGame::loadGame(save_filename, load_mode)`:

| Build | Address |
|---|---|
| nocedit | `0x004e12b0` |
| retail | `0x004a4170` |
| bw1 | `0x004d6990` |
| bw2 | `0x004bbf70` |
| bw3 | `0x004bdfb0` |

The callers:

| Caller | Name passed | Mode |
|---|---|---|
| main menu's Load | null, so the player picks one | 1 |
| `showChapterSelect`, for a reload a session asked for | the save asked for | 1 |
| nocedit's actor import | | 0 |

Mode 1 plays the save. Mode 0 reads it without playing it, and keeps the assets.

## Order

1. Remove `save\$$SAVE$$.TMP`, and set the game's loading flag (`is_loading`). The BW builds
   also clear the field notes.
2. With no name, ask for one: a file dialog over `save\*.noc` (bw3 `*.sav`), opened on the save
   last loaded or written if it is one. Cancelling ends the load.
3. Clear the events' game flags (`CEventList::resetGameFlags`), and show the loading screen for
   9 frames with a random picture.
4. Open the file. Note whether it is the save last loaded or written: if it is, the loaded
   models and textures are kept. If it isn't, it becomes the current save file.
5. Decompress it if it has a magic ([container.md](container.md)).
6. Read the version. A file too old ends this pass ([sections.md](sections.md#1-header)).
7. Read the mission ([actors.md](actors.md)). This replaces the mission there was, its actors and
   its gore.
8. Read the heroes, finding each by name among the actors just read.
9. **`CDemonMission::startMission`**:
   - It sets every actor up and resets the events.
   - It loads the set the first hero is in, and loads the mission's script. The script is not
     checked, because the game is loading.
   - It runs the script's `initSection`.
   - If it fails, the load ends.
10. Read the events and the script. These overwrite what `initSection` just did, so the saved
    state wins over the mission's opening.
11. Read the old gore block (version 4), the fire (7), the light state (6), the stats (8), the
    set state (9) and the field notes (10). Each is read only from the version shown.
12. bw3: raise the `JustLoadedGame` event with `CEventList::executeCommands`
    (`0x004be805`). This happens before the mission runs, on every load.
13. Close the file. In mode 0, return here.
14. `CDemonMission::run`: load the hero's set again (already loaded, so nothing reloads), build
    the set's actor lists, and play the session.
    - The light states read in step 11 are applied as the session starts.
15. If the session asked for a save in its place (quick load, or Load game from the pause or
    Game Over menu), go back to step 3 with that save. Otherwise the editor's font is put back,
    the loading flag cleared, and the temporary file removed.

Every build follows this order. The BW builds clear the field notes again in step 15. bw2
clears the screen in step 3.

## What a save does not hold

These start fresh on a load:

- **Effects.** Every fire effect but the craters: smoke, sparks, fireballs, explosions,
  thrown objects, trails, shells. Also the blood particles and footprints.
- **Sound.** The sound effects playing. Nocturne also loses the music's position; bw3 keeps
  the piece's name.
- **Cameras.** The camera shown, which the director chooses again for the script's focus.
- **Iris.** The iris fade, which a session opening on one draws as it starts.
- **Display.** Everything the inventory and status displays show.

## Defects in the original

| Defect | Effect | Builds |
|---|---|---|
| A save too old, given by name, goes round again for the same file | the message shows forever, for a quick save from before version 3 | all |
| A hero not found closes the file and shows an error, but the loop goes on | the next reads are from a closed file | all |
| More than four heroes | `g_HeroActors` is written past its end | all |
| A set with no cameras | two lines left unread, then a fatal error in the field notes | bw1, bw3 |
| The music name is read at every version | an older save's next word is taken as the music | bw3 |
| An empty event, flag or counter name | written as an empty line that can't be read back | all |
| A script changed since the save | warns and goes on, with the saved line numbers now pointing into a different script | all |

## The recreation

`recreation/core/game/game_load.cpp`, `game_save.cpp` and `savefile.*`.

| Section | Read | Written |
|---|---|---|
| container | both magics and plain text, decompressed in memory | `EFD\0` and the stream, from memory; no temporary file |
| header | versions 3 and up, the CInventory check | version 9 |
| mission | all of it, the gore passed over record by record | all of it, an empty gore |
| heroes | names to heroes; a fifth, or one missing, ends the load | the local hero first, index 0 |
| events | the version and every list; the lists themselves are passed over until the events keep them | version 5, every list empty |
| script | every field, the CRC checked | version 6 |
| gore (old) | passed over | |
| fire | passed over | `1`, then 20 unused craters |
| light state | read, and applied as the next session starts | the set's lights |
| stats | read | written |
| set state | versions 1–3 | version 3 |
| field notes | passed over | not yet |
| `Automap`, `Walks` and `Cameras` | read | the first two; the set state has the cameras' |

That is the engine's own text. The file it goes in, and comes from, is the recreation's format or
an original game's ([docs/formats/save.md](../../docs/formats/save.md)).

Every defect in the table above is fixed:
- A save too old ends the load, or with no name asks again.
- A missing hero or a fifth ends the load.

The recreation also clears the loading flag however the load ends. The original's error boxes
while opening or decompressing return with it still set, which is harmless there: chapter
select clears it before any mission starts.

The `deferred:` tags at `CGame::loadGame` list what is still to come: the game flags, the light
filters (`LIGHT_FILTER_LOAD`), the gore and fire resets, the automap, the field notes, and bw3's
layout.
