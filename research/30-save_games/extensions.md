# Extending a save

How the recreation reads every game's saves, and how it adds to a save without breaking any
reader, the shipped games' included. The additions are features any game can use, Blair Witch
too: a modder who wants the automap in BW1 gets its save block with it.

## Reading every game's saves

The original sections are read as each build writes them, gated by the save's version, as
[sections.md](sections.md) gives them. Where the builds disagree:

**Layout by version.** Where only bw3's layout changed, the save's version says which applies.
bw3 alone writes 12, and nothing else writes over 10.

| Part | Version 12 | Under 12 |
|---|---|---|
| stats | five numbers, then the music name | four numbers |
| file name and header | `.sav`, `// .SAV file version` | `.noc`, `// .NOC file version` |

This also reads an older save in bw3's game correctly, which bw3 itself did not
([sections.md](sections.md#9-game-stats)).

**Gore by record.** A gore record's layout isn't versioned at all: a bw3 mission is still
mission version 7. The record's first line says which it is: three numbers in four builds, four
in bw3. A reader that counts the values on that line reads both, in a save or a mission file.

**Class versions.** An actor class's version means one layout in every game except where the
builds forked: `CCharacter`, `CHero` and `CShadow` ([actors.md](actors.md#class-versions)). Past
the fork the game's manifest names the history (`[archive]`,
[archive-histories.md](../29-blair_witch_engine_changes/archive-histories.md)). A save is read
with the manifest of the game that wrote it.

**Section versions.** The recreation reads the union of every build's section versions:
- set state 1 to 3, as bw1 and bw3 do;
- field notes 1 and 2, as bw1 and bw3 do, version 1 revealing every map as they do;
- events up to 5, script up to 6, inventory 1 and 2, mission up to 7.

**Known defects.** The reader doesn't reproduce them:
- A set state with no cameras has its two comment lines skipped all the same.
- Read at version 12 only, the music name can't take another section's first word.
- Both appear in [loading.md](loading.md#defects-in-the-original).

## Writing

A game writes its own layout, chosen by its manifest. One small table would say which:

```toml
[save]
version = 9          # Nocturne 9; BW1 and BW2 10; BW3 12
extension = "noc"    # BW3 "sav"
```

The rest follows from the version and the extension:

| Follows | From |
|---|---|
| header line | `// .<EXTENSION> file version`, in capitals |
| field notes block | version 10 and up, from the game's `CFieldNotes` |
| bw3's stats line and music name | version 12 |
| bw3's gore records | the game's gore |

The table doesn't exist yet. As the manifest rules have it, it arrives with the code that reads
it, when a Blair Witch game's saves are ported. Until then the recreation writes Nocturne's
layout at version 9.

Writing an earlier game's layout keeps its saves loadable by that game's shipped binary: a BW1
save the recreation writes loads in BW1, and a Nocturne save in retail Nocturne. Like retail
and BW, the recreation leaves the property comments out (`CActorArchive::archiveDescription`).

## Blocks after the last section

The recreation's additions to a save go after the last original section:

| Game | Last original section |
|---|---|
| nocedit, retail | set state |
| BW1, BW2, BW3 | field notes |

They are safe there, and a save needs no new version for them:
- **No build reads past its last section.** Each section is read against counts it has already
  read. Its version test is a minimum, never a maximum.
- **A shipped game stops before the blocks** and loads the save as if they weren't there.
- **Nothing in the original sections changes**, so the field notes, the stats and the rest
  read the same either way.

### Framing

Every block the recreation writes starts and ends with a line of its own:

```
//-- BEGIN <Label> <lines>
<the block's own lines>
//-- END <Label>
```

- **The label** is one word of letters, digits and underscores, matched exactly, and no two
  features share one.
- **The line count** is the number of lines between the two marker lines.
- **The end line** names the label again.

**Reading:**
- Blocks are read in the order they come, until the file ends.
- A block whose label the game knows is read by its feature's reader, which must read exactly
  the count.
- A label the game doesn't know is skipped by its count. A game without a feature still loads a
  save from a game with it, and writes no block of its own for it.
- A block whose end line is missing, or names another label, is damaged. That block and every
  block after it are passed over, and their features start empty.

The markers start with `//`, as the field notes' own `//-- BEGIN FIELD NOTES` and
`//-- END FIELD NOTES` do, so the file reads as the rest of a save does.

### `Automap`

The decompilation's automap (`AUTOMAP`) writes its block after the set state, unframed
(`nocturne_automap_save`, `shims/game/automap.cpp`):

```
Automap
<geometry file>                 the set's .GEO, as the set names it
<x>,<y>,<z>,<complete>          the raytrace grid's size in cubes; 1 once every cube is explored
<run> <run> <run> ...           cube counts, alternately unexplored and explored, unexplored first
```

The recreation reads that form where the decompilation writes it, the first thing after the
last section. It writes the same lines framed, label `Automap`. The decompilation looks only for
its bare label, so it loads a recreation save with the level unexplored.

**The runs.** There are 20 runs to a line, and the last line ends however many are left. A
level whose first cube is explored starts with a run of 0. The runs cover the grid's cubes in
its own order and add up to its cube count.

**Reading:**
- Every cube is marked unexplored first.
- The block is read only if its label is there.
- If the geometry name or the grid size isn't the loaded set's, the block is ignored. Another
  level's map, a save from before the block existed, and a damaged block all leave the level
  unexplored.
- The block is read after the mission has started, so the set and its grid are the save's.

**Which games.** The block is not tied to a game. Any game whose manifest has the automap
(`[features.automap]`, Nocturne's alone among the shipped games) writes it for the set it is in,
and reads it back the same way. In a BW save it goes after the field notes. A game without the
automap skips the block by its count.

### `Walks`

A save keeps each character's motion, but no build keeps where a script had sent it, so one saved
partway along a walk played its walk on for ever once loaded. The recreation writes a line for
each character on a scripted walk, in any game:

```
"<walker>","<target>","<door>",<state>,<near>,<behind>,<timeout>,<turn>
```

| Field | Is |
|---|---|
| walker, target, door | actors' names; `(none)` for no target or no door |
| state | 0 there, 1 walking, 2 running, 3 lost |
| near | how near it is to come; below 0 to turn on the spot |
| behind | how far off it hurries |
| timeout | the seconds before it gives up; below 0 for never |
| turn | 1 if, given up, it stays where it stands |

**Reading:**
- The block is read after the mission has started and the script's state is back.
- A line that can't be read, or names an actor the mission doesn't have, is passed over.
- An NPC still walking or running with no walk is then told to stand, as the decompilation does
  (`LOAD_WALK`), which writes no block. That covers its saves and any from before the block.

### A new block

- **Label:** pick one no other block uses.
- **Framing:** write the block framed, after the original sections and any blocks before it.
- **When:** write it only when its feature has state to keep. A missing block means the state
  is empty.
- **Versions:** never change a save's version for a block, and never change an original
  section.
- **Format:** if the block's own format changes, give it a version on its first line. The
  framing doesn't carry one.

## The decompilation's own names

The save list and autosave (`SAVE_SLOTS`, `AUTOSAVE`) add only file names: `SLOT01.NOC` to
`SLOT99.NOC` and `AUTO.NOC` ([container.md](container.md#file-names)). The recreation keeps
both. For a game that writes `.sav` they would take its extension.
