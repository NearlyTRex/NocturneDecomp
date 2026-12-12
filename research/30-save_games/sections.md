# Sections

What a save's text holds, in file order. Each section gives its writer and reader in the five
builds, its lines as `fprintf` and `fscanf` see them, and the version tests that decide whether
it is there. The save version is the number on the file's second line. Several sections also
carry a version of their own.

Notation:
- `→` is a line read back; `%[^\n]` and the like are the reader's own formats.
- "Skip" is a line the reader passes over unread, with `fgets` or `%*[^\n]\n`.
- Field names are the Ghidra names in nocedit.

Order:

| # | Section | Gate on load | Written by |
|---|---|---|---|
| 1 | [Header](#1-header) | | all |
| 2 | [Mission](#2-mission) | | all; ends with the gore |
| 3 | [Heroes](#3-heroes) | | all |
| 4 | [Events](#4-events) | | all |
| 5 | [Script](#5-script) | | all |
| 6 | [Gore (old)](#6-gore-old) | version == 4 | nothing current |
| 7 | [Fire](#7-fire) | version >= 7 | all |
| 8 | [Light state](#8-light-state) | version >= 6 | all |
| 9 | [Game stats](#9-game-stats) | version >= 8 | all; bw3 longer |
| 10 | [Set state](#10-set-state) | version >= 9 | all; bw1, bw3 longer |
| 11 | [Field notes](#11-field-notes) | version >= 10 | bw1, bw2, bw3 |
| 12 | [Recreation blocks](#12-recreation-blocks) | label present | the decompilation and the recreation |

The load order differs from the file order in one place: `CDemonMission::startMission` runs
between the heroes and the events. See [loading.md](loading.md).

## 1. Header

```
// .NOC file version          (bw3: // .SAV file version)
9                              (bw1, bw2: 10; bw3: 12)
```

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `PUSH` of the version | `0x004e0dc8` | `0x004a3c8c` | `0x004d6521` | `0x004bbaac` | `0x004bdb11` |
| Version written | 9 | 9 | 10 | 10 | 12 |

Load:
- Reads the first line with `fgets(255)`. If it starts with `CInventory`, compared case-blind
  over 10 characters, the file is a save from before version 3, and loading stops with "Can't
  load old save game file %s.  Sorry."
- Then `"%d\n"` reads the version. A version under 3 gives the same message.
- No build has an upper bound: any version from 3 up is read, and the sections each version
  test admits are expected.
- No build writes 11, and nothing tests 11 or 12.

## 2. Mission

`CDemonMission::writeFile`, the writer a mission file in `world\` also uses. The save holds the
whole mission as it now stands: every actor, its state, and the gore. Layout, framing and
actor references are in [actors.md](actors.md).

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `writeFile` | `0x00523600` | `0x004d8720` | `0x0051ac40` | `0x004fbce0` | `0x004f6410` |
| `readMissionFile` | `0x00522eb0` | `0x004d7fe0` | `0x0051a4f0` | `0x004fb590` | `0x004f5cc0` |

Load: `readMissionFile(file, keep_assets)`. Assets are kept when the save is the one loaded last
(`g_CurrentSaveFile`, compared case-blind).

## 3. Heroes

```
// Hero count, local hero index, hero list
1, 0
Gabriella0
```

- Write: `"%d, %d\n"` gives `g_HeroCount` and the local hero's index, then `"%s\n"` gives each
  hero's actor name.
- Load:
  1. Skip the comment line.
  2. `"%d, %d\n"` reads into `g_HeroCount` and `g_LocalHeroIndex`.
  3. Each name is read with `"%[^\n]\n"` into a buffer pre-filled with `(file corrupt)`.
  4. The name is found with `findActorByName` and cast to `CHero`.
- A name that isn't a hero shows "Can't find hero %s.  Sorry." The loop goes on, and the load
  continues with a hero missing (see [loading.md](loading.md)).

Identical in all five builds.

## 4. Events

`CEventList::saveState` / `loadState`. Its own version is **5** in every build.

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `saveState` | `0x004b1380` | `0x00481330` | `0x004aa9d0` | `0x00492060` | `0x00495850` |
| `loadState` | `0x004b0fc0` | `0x00480f70` | `0x004aa610` | `0x00491ca0` | `0x00495490` |

```
// CEventList version
5
// eventCount, list
<n>                 then n × name
// currentEventCount, list
<n>                 then n × name
// persistentEventCount, list
<n>                 then n × name
// timerCount, list(duration, name)
<n>                 then n × "%f, %s"
// counterCount, list(value, name)
<n>                 then n × "%d, %s"
// actorVarCount, list(varName, actor name)
<n>                 then n × "\"%s\", \"%s\""
// gameFlagCount, list
<n>                 then n × name
```

| List | Field | Room | Load reads it from version |
|---|---|---|---|
| events | `events` | 100 | 1 |
| current events | `current_events` | 100 | 1 |
| persistent events (`flagOn`) | `persistent_events` | 100 | 1 |
| timers: seconds left, name | `timers` | 10 | 2 |
| counters: value, name | `counters` | 10 | 3 |
| actor variables: `@name`, actor | `actor_vars` | 25 | 4 |
| game flags | `game_flags` | 100 | 5 |

- Load calls `CEventList::reset` first.
- A version above 5 shows "CEventList::loadState - file version %d is newer than .EXE, which can
  only handle up to version %d" and reading goes on.
- Names are read `"%[^\n]\n"`, timers `"%f, %[^\n]\n"`, counters `"%d, %[^\n]\n"`, and actor
  variables `"\"%[^\"]\" , \"%[^\"]\"\n"`.
- No count is checked against the room on either side.
- An empty name is written as an empty line, which `%[^\n]` can't read back. Such a save
  misreads from there on.

Identical in layout in all five builds.

## 5. Script

`CScript::saveState` / `loadState`. Its own version is **6** in every build.

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `saveState` | `0x00560b50` | `0x005055f0` | `0x0054b710` | `0x0052a400` | `0x00530e00` |
| `loadState` | `0x00560820` | `0x005052c0` | `0x0054b3e0` | `0x0052a0d0` | `0x00530ad0` |

Each value has its own comment line, which load skips:

| Comment | Format | What | Load reads it from version |
|---|---|---|---|
| `// CScript version` | `%d` | 6 | |
| `// gGame->letterboxMode` | `%d` | the letterbox | 1 |
| `// gGame->allowDamageFlag` | `%d` | heroes can be hurt | 2 |
| `// gGame->allowEnemyAttackFlag` | `%d` | enemies attack | 3 |
| `// letterBoxBlackT` | `%g` | the letterbox's black (a global, `0x0310f4a0` in nocedit) | 1 |
| `// nextCmd` | `%d` | the next command's line | 1 |
| `// currentMessage` | `"%s"` | the message on screen | 1 |
| `// cmdTimer` | `%g` | the current command's timer | 1 |
| `// dialogWavTime` | `%g` | the dialogue line's time | 1 |
| `// whoIsSpeaking` | actor | who speaks | 1 |
| `// focusActor` | actor | the cameras' focus | 1 |
| `// focusActorLocked` | `%d` | the focus held | 5 |
| `// callStack count, list` | `%d`, then a `%d` each | the script's call stack | 4 |
| `// CRC` | `%u` | the script's checksum | 6 |

Actors here are `writeActorReference` / `readActorReference`:
- Each is a quoted name, or `"(none)"`.
- A name that no longer exists reads as none, with no warning.
- Unlike the actor archive's references, there is no numeric form.

The CRC is a CRC-32 seeded with 0 over every byte of every line of the script now loaded
(`CScript::computeChecksum`, nocedit `0x00560d80`). On a mismatch load warns "The script you
were using when this game was\nsaved is different from the script currently\nin use.  There
may be problems running the script." and goes on.

Other load behaviour:
- A version above 6 shows "CScript::loadState - file version is newer than .EXE" and reading
  goes on.
- The message is read as `"\"%[^\"]"` then `"\"\n"`, which reads an empty message too.

Identical in layout in all five builds.

## 6. Gore (old)

Version 4 saves alone have a gore block of their own here, read with `CGore::load` (`v == 4`,
a `JL`/`JNZ` pair at nocedit `0x004e1a45`).

| Save version | Gore on load |
|---|---|
| 3 | `CGore::reset` empties the gore |
| 4 | this block is read |
| 5 and later | neither; the gore at the end of the mission block is the save's gore |

The block is the same as the mission's gore tail ([actors.md](actors.md#gore)).

## 7. Fire

`CFireEffect::save` / `load`, read from version 7. Earlier saves call `CFireEffect::init`
instead, which empties every effect pool.

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `CFireEffect::save` | `0x004c9380` | `0x0048c850` | `0x004b73f0` | `0x0049eb00` | `0x004a40b0` |
| `CFireEffect::load` | `0x004c9300` | `0x0048c7d0` | `0x004b7370` | `0x0049ea80` | `0x004a4030` |
| `CCrater::save` | `0x004c49c0` | `0x00487e90` | `0x004b2740` | `0x00499da0` | `0x0049dd20` |
| `CCrater::load` | `0x004c4880` | `0x00487d50` | `0x004b2600` | `0x00499c60` | `0x0049dbe0` |

```
Fire state
1
```

The `1` is a literal string, not a number written with `%d`. Load reads it with `"%d\n"` and
never tests it. Then come all 20 craters, active or not, each nine lines:

| Line | Format | Fields |
|---|---|---|
| 1 | `%d,%d,%f,%f` | active, has smoke, smoke delay, smoke spawn timer |
| 2 | `%f,%f,%f` | centre |
| 3–5 | `%f,%f,%f` | the three smoke positions |
| 6–9 | `%f,%f,%f` | the four corners |

Load calls `CFireEffect::init` first, so every other effect (smoke, sparks, explosions, tosses
and the rest) starts empty. Only the craters are saved.

Identical in all five builds.

## 8. Light state

```
Light state
<n>                 the set's master light count
<on>                n × 0 or 1, each master light's state
```

Neither `saveMasterLightStates` nor `loadMasterLightStates` reads or writes the file:

- `saveGame` fills `g_MasterLightStateSaveBuffer`, `[0]` the count and `[i+1]` each light's
  state, and prints it.
- `loadGame` reads the lines into the same buffer and sets `g_HasSavedLightState`.
- `CGame::runGameSession` applies the buffer once the scene is set up, with
  `loadMasterLightStates`, and only if the count matches the set's.

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `saveMasterLightStates` | `0x00571170` | `0x0050e860` | `0x00555ce0` | `0x005349d0` | `0x0053b6a0` |
| `loadMasterLightStates` | `0x00571130` | `0x0050e820` | `0x00555ca0` | `0x00534990` | `0x0053b660` |

Read from version 6. Before that, the session starts with the fire effects initialised and the
lights as the set has them. Identical in all five builds.

## 9. Game stats

```
Game stats
<play>,<game>,<enemies>,<kills>
```

nocedit, retail, bw1, bw2: `"%f,%f,%d,%d\n"`, read from version 8.

| Field | Meaning |
|---|---|
| `total_play_time` | seconds this act has been played |
| `total_game_time` | seconds the acts before took |
| `damageable_enemy_count` | enemies dead as the last session ended |
| `total_kill_count` | enemies killed in the acts before |

bw3 writes five numbers and a word (writer `0x004bdc77` and `0x004bdc92`, reader `0x004be7a2`
and `0x004be7b8`):

```
Game stats
<play>,<game>,<end timer>,<enemies>,<kills>
<music name>
```

- The end timer (`end_timer`, float) is the countdown BW3's script sets with `setEndTimer`.
- The music name (`music_name`, `char[100]`) is the piece playing.

bw3 reads both lines in this layout whatever the save's version:

- Its version test at `0x004be762` skips the five-number line under version 8. Its target
  (`0x004be7b0`) is the `"%s\n"` read, so **the music name is read from every save, of any
  version**.
- A version 8 to 10 save from another game is read as if its four-number line had five.
- A save under version 8 has its next section's first word taken as the music name.
- An empty music name is written as an empty line. `%s` then reads `//`, the first word of
  the next line (`// Set state version`). `loadStateInfo` skips the rest of that line, so the
  file stays aligned by chance.

## 10. Set state

`CDemonSet::saveStateInfo` / `loadStateInfo`: which of the set's cameras are enabled, and in
bw1 and bw3 each camera's ambient light and group.

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `saveStateInfo` | `0x005711b0` | `0x0050e8a0` | `0x00555d20` | `0x00534a10` | `0x0053b6e0` |
| `loadStateInfo` | `0x00571230` | `0x0050e920` | `0x00555e30` | `0x00534a90` | `0x0053b7f0` |
| Version written | 1 | 1 | 3 | 1 | 3 |
| Versions read | 1 | 1 | 1–3 | 1 | 1–3 |

```
// Set state version
3
// Camera count, enabled list
<n>                 then n × 0 or 1
// Camera ambient light          (version 2 on; bw1, bw3)
<ambient>           n × %g
// Camera groups                 (version 3 on; bw1, bw3)
<group>             n × %d
```

Read from save version 9.
- nocedit, retail and bw2 write the version as the literal string `1\n`. bw1 and bw3 write it
  with `%d` (`PUSH 0x3`, bw1 `0x00555d3a`).
- A set-state version outside what the build reads is fatal: "Set saveState info is invalid
  version %d".
- A camera count that isn't the set's warns: "The set has changed since you saved you game
  last.\nThere might be problems with the virtual director." Then only the cameras the set has
  are taken.
- bw1 and bw3 read the ambient and group lists only when the count is above 0 (version >= 2 and
  count > 0, bw1 `0x00555f0f`). Their writer writes both comment lines even for a set with no
  cameras. Such a save leaves two lines unread, and in these builds the next reader is the
  field notes, which then fails ([§11](#11-field-notes)).
- A bw1 or bw3 save (set-state version 3) is fatal in nocedit, retail and bw2.

## 11. Field notes

bw1, bw2 and bw3: `CFieldNotes::saveState` / `loadState`, read from save version 10. The field
notes are BW's journal: its entries and its maps.

| | bw1 | bw2 | bw3 |
|---|---|---|---|
| `saveState` | `0x004bf1c0` | `0x004a6470` | `0x004acf00` |
| `loadState` | `0x004bebc0` | `0x004a61b0` | `0x004ac900` |
| `clear` | `0x004bdaa0` | `0x004a50b0` | `0x004ab7a0` |
| Version written | 2 | 1 | 2 |
| Versions read | 1–2 | 1 | 1–2 |

```
//-- BEGIN FIELD NOTES ------------------------------
// field notes file version
2
// filename
"<the notes file>"
// entry count, list("name", type)
<n>                 then n × "\"%s\", %d": entry name, entry kind
// map coverage count                       (version 2)
<m>
  then for each map:
// map entry name, xSize, ySize
<name>, <width>, <height>
\t// map coverage data
\t\t<width × %02X>                           one line per row: the map's reveal mask
\t// map annotation count, list
\t<k>
\t\t<annotation>                             k × the annotations shown
//-- END FIELD NOTES --------------------------------
```

**Entries.** Only entries of kind 1, 3, 4 and 6 are written. Kinds 0, 2 and 5 are passed over,
and a kind above 6 is fatal ("Invalid entry item type").
- On load each entry is found in the notes file and given the saved kind. One that doesn't
  exist warns "Ignoring saved game reference to field notes entry %s which doesn't exist in %s".
- Kind 6 is a map.

**Maps (version 2).** A map's coverage is its reveal mask, a byte per cell, written as hex
digits row by row. Its annotations are the labels shown on it.
- Load checks that the map exists, is an enabled map, and is the saved size. Each failure is
  fatal ("CFieldNotes::loadState - No such map '%s'", "... is not an enabled map", "... has
  changed size").
- It then reads the mask back with `%2X` and shows each annotation by name.

**Version 1.** There are no maps. On load every map is fully revealed
(`CAlphaBitmap::fillOpa(mask, 0xff)`).

| Build | Writes | Maps |
|---|---|---|
| bw1, bw3 | version 2 | with coverage, identical in layout (strides only differ) |
| bw2 | version 1 | no coverage; its maps are always fully revealed |

bw2 refuses version 2, so it can't read a bw1 or bw3 save's notes. bw1 and bw3 read bw2's.

Load quirks:
- An empty file name makes load skip one line and return, leaving the rest of the block unread.
  This is the last section, so nothing after it misreads.
- Annotation names are written as they are and read with `%s`, so a name with a space would
  misread.

`CFieldNotes::clear` runs when a load starts and again when it ends (on a cancel, a mission that
won't start, or once the mission's run returns), so a loaded game's notes are the save's.

## 12. Recreation blocks

The original sections end after set state (nocedit, retail) or after the field notes (BW). No
build reads past its last section, and the version test for each section is a minimum.
Blocks can therefore follow without a change of version, and every build still loads the save.

- The decompilation writes one, `Automap`, unframed, straight after the last section.
- The recreation frames each block between a `//-- BEGIN <Label> <lines>` line and a
  `//-- END <Label>` line, so a game skips a block it doesn't know.

The rules are in [extensions.md](extensions.md#framing).
