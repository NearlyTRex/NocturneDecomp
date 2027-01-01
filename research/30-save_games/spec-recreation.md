# The recreation's save format

One format for all four games and anything added to them. The original formats
([Nocturne](spec-nocturne.md), [BW1](spec-blairwitch1.md), [BW2](spec-blairwitch2.md),
[BW3](spec-blairwitch3.md)) are read by position, their version numbers mean different layouts in
different games, and only their end has room for more. Here every part is named, carries a version
of its own, and can be passed over by a reader that doesn't know it.

| | |
|---|---|
| File | `save\<name>.nsav` |
| Format version | 1 |
| Library | `savegame/`, shared by the recreation and the decompilation |

## Container

| Bytes | Contents |
|---|---|
| 0–3 | `NSAV` |
| 4 on | the text, compressed as the originals' is ([the compression](container.md#the-compression)) |

A file that starts `nsav ` is the text itself, uncompressed. Lines end LF; CR LF is read too.

## The text

```
nsav 1
section save 1 3
game = "nocturne"
package = "nocturne"
writer = "recreation 1.2"
section mission 1 48211
// mission version, actor version
...
section heroes 1 2
local = 0
hero = "Stranger"
...
end
```

- **First line:** `nsav` and the format's version.
- **Section line:** `section <name> <version> <lines>`, then that many lines. Names are lower-case
  letters, digits and underscores.
- **Last line:** `end`. A file without it was cut short, and doesn't load.
- **Order:** any, and each section at most once.

### Fields

A section's lines are fields, but for `mission`'s:

```
<key> = <value>, <value>, ...
```

| Value | Written |
|---|---|
| whole number | `-12` |
| real number | the shortest digits that read back the same, `0.1` or `1e+30` |
| flag | `true` or `false` |
| text | `"..."`, with `\"`, `\\`, `\n`, `\r` and `\t` |

- **A list** is its key repeated, in order.
- **A value there isn't** (no speaker, no timer running) is its key left out.
- **Bytes over 127** are the game's own code page, unchanged.

### Versions

| Change | What to do |
|---|---|
| a new key, or a new value at a key's end | nothing: a reader passes over keys it doesn't know, and extra values |
| a new section | nothing: a reader passes over sections it doesn't know |
| a key's meaning, or its values' order | raise the section's version |
| the section line or the field syntax | raise the format's version |

A section or file of a later version than the reader's doesn't load, and says the save is from a
newer version of the game. A section's version is never raised for one game: a game's own values are
keys the others leave out.

## Sections

`Needed` sections must be there. Any other may be left out, and its part of the game then starts as
it does without a save.

| Section | Holds | Needed |
|---|---|---|
| [`save`](#save) | what made the save | yes |
| [`mission`](#mission) | every actor, and the gore | yes |
| [`heroes`](#heroes) | the players' heroes | yes |
| [`events`](#events) | events, timers, counters and flags | yes |
| [`script`](#script) | where the mission's script is | yes |
| [`craters`](#craters) | explosion craters | |
| [`lights`](#lights) | the master lights | |
| [`stats`](#stats) | times and kills | |
| [`cameras`](#cameras) | the set's cameras | |
| [`field_notes`](#field_notes) | the Blair Witch journal and maps | |
| [`walks`](#walks) | where scripts have sent characters | |
| [`automap`](#automap) | the explored map | |

### `save`

| Key | Values | |
|---|---|---|
| `game` | text | the game's id: `nocturne`, `blairwitch1`, `blairwitch2`, `blairwitch3`, or a mod's |
| `package` | text, repeated | the packages loaded, in load order |
| `writer` | text | the program and its version, to read when something goes wrong; never tested |

The game says which history the actor classes follow ([actors.md](actors.md#class-versions)), and
which original format an export is in.

### `mission`

The original mission block, line for line, from `// mission version, actor version` to the last of
the gore ([actors.md](actors.md)). It is a mission file's own format, with a version for the
mission and one for each actor class, so it is kept whole and has no fields.

What is added to an actor doesn't go in it: that is a section of its own that names the actor, as
`walks` does.

### `heroes`

| Key | Values | |
|---|---|---|
| `local` | whole number | which hero this machine plays, from 0 |
| `hero` | text, repeated | the hero's actor name |

### `events`

| Key | Values | |
|---|---|---|
| `event`, `current_event`, `persistent_event`, `game_flag` | text, repeated | its name |
| `timer` | real, text, repeated | the seconds left, the event it raises |
| `counter` | whole number, text, repeated | its value and name |
| `actor_variable` | text, text, repeated | the variable, the actor's name |

### `script`

| Key | Values | |
|---|---|---|
| `letterbox` | whole number | the letterbox mode |
| `letterbox_black` | real | how far it has closed |
| `damage_allowed`, `enemy_attack_allowed` | flag | heroes can be hurt; enemies attack |
| `next_line` | whole number | the next command's line |
| `message` | text | on screen |
| `command_seconds` | real | left of the command running; left out with none |
| `dialogue_seconds` | real | of the dialogue line; left out with none |
| `speaker`, `focus` | text | the actor's name; left out with none |
| `focus_locked` | flag | the focus held |
| `return_line` | whole number, repeated | the call stack, first call first |
| `crc` | whole number | the script's CRC-32 |

### `craters`

| Key | Values |
|---|---|
| `crater`, repeated | its place, 0 to 19; has smoke (flag); smoke delay; smoke timer; then x, y, z of the centre, of the 3 smokes and of the 4 corners |

Only active craters are written.

### `lights`

| Key | Values | |
|---|---|---|
| `master` | flag, repeated | each master light, in the set's order |

### `stats`

| Key | Values | |
|---|---|---|
| `act_seconds`, `earlier_seconds` | real | this act's play time, and the acts' before it |
| `act_kills`, `earlier_kills` | whole number | enemies dead in this act, and in those before it |
| `end_seconds` | real | BW3's countdown |
| `music` | text | BW3's piece playing |

### `cameras`

| Key | Values | |
|---|---|---|
| `camera` | flag, real, whole number, repeated | enabled, ambient light, group, in the set's order |

The light and group are left out when a converted save didn't have them. The camera then keeps
the set's.

### `field_notes`

| Key | Values | |
|---|---|---|
| `file` | text | the notes file |
| `entry` | text, whole number, repeated | an entry's name and kind |
| `map` | text, whole number, whole number, repeated | a map's name, width and height |
| `map_row` | text, repeated | after its `map`: a row of its coverage, two hex digits a cell |
| `map_annotation` | text, repeated | after its `map`: an annotation shown |

With entries and no `map` at all, as from BW2, every map shows whole.

### `walks`

| Key | Values | |
|---|---|---|
| `walk` | text, text, text, whole number, real, real, real, flag, repeated | walker, target, door, state, near, behind, timeout, turn |

The values are the [`Walks`](extensions.md#walks) block's. A target or door there isn't is `""`.

### `automap`

| Key | Values | |
|---|---|---|
| `geometry` | text | the set's `.GEO` |
| `grid` | three whole numbers | its size in cubes |
| `complete` | flag | every cube explored |
| `runs` | whole numbers, repeated | cube counts, alternately unexplored and explored, unexplored first |

## Converting

The library converts text to text, with no game running.

### From an original save

Any of the four games' saves loads as it is, and so do those the recreation and the decompilation
wrote before this format. Saving again writes `<name>.nsav` and leaves the original file alone.

An original save doesn't name its game. It is taken from the layout where that says, and
otherwise from the game loading it:

| Save version | Set state version | Game |
|---|---|---|
| 12 | | BW3 |
| 10 | 3 | BW1 |
| 10 | 1 | BW2 |
| 9 and under | | the game loading it |

### To an original save

An export is in the format of the save's `game`:

| | Nocturne | BW1 | BW2 | BW3 |
|---|---|---|---|---|
| save version | 9 | 10 | 10 | 12 |
| set state version | 1 | 3 | 1 | 3 |
| field notes version | none | 2 | 1 | 2 |
| extension | `.noc` | `.noc` | `.noc` | `.sav` |

- **Only what the game itself writes** is in it, `EFD\0` and compressed, each line ending CR LF.
- **What its format has no room for** is dropped: the automap, the walks, the cameras' light and
  groups under set state version 3, the packages, and any section the library doesn't know. The
  `.nsav` still has them. So is the separate gore section of a version 4 save, when it is converted.
- **A set with no cameras** has no camera comment lines, which BW1 and BW3 would fail on.
- **Text the original can't read back** is changed: a `"` in the message becomes `'`, and an event,
  flag or counter with no name is left out.
- **A mod's save** has no original game to go to unless the mod is of one of the four and adds no
  actor classes.

### Beside each other

The save lists show both formats. Of two with one name, the one written last is shown, so a game
played on in the original isn't hidden; of two written at once, the `.nsav` is. An export is given
its save's time, so the save goes on being shown. It never replaces a file.
