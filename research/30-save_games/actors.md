# The mission block

The largest part of a save is the mission, written by `CDemonMission::writeFile`, the writer a
mission file in `world\` also uses. It holds every actor in the mission, each with its own
fields, the items each hero carries, and the gore. The fields each class writes are listed in
[actor_fields.md](actor_fields.md).

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `CDemonMission::writeFile` | `0x00523600` | `0x004d8720` | `0x0051ac40` | `0x004fbce0` | `0x004f6410` |
| `CDemonMission::readMissionFile` | `0x00522eb0` | `0x004d7fe0` | `0x0051a4f0` | `0x004fb590` | `0x004f5cc0` |
| `CDemonMission::saveActor` | `0x00523af0` | `0x004d8c00` | `0x0051b100` | `0x004fc1a0` | `0x004f68d0` |
| `CDemonMission::loadActor` | `0x00523990` | `0x004d8aa0` | `0x0051afa0` | `0x004fc040` | `0x004f6770` |
| `CDemonActor::save` | `0x0040af30` | `0x0040c040` | `0x0040adb0` | `0x0040b0a0` | `0x0040aff0` |
| `CDemonActor::load` | `0x0040b050` | `0x0040c160` | `0x0040aed0` | `0x0040b1c0` | `0x0040b110` |
| `CInventory::save` | `0x004ff210` | `0x004c0fa0` | `0x004f95b0` | `0x004dc2c0` | `0x004dc560` |
| `CInventory::load` | `0x004ff400` | `0x004c1190` | `0x004f97a0` | `0x004dc4b0` | `0x004dc750` |

## Layout

```
// mission version, actor version
7,4
// Root name of mission
<mission name>
// setList
<n>
<set file>                  n of these
// actorTypeList
<n>
<class> <version>           n of these: every registered class and its latest version
// actor count
<a>
// inventory actor count
<c>
// actor name list
<class> "<name>"            a of these: every actor in the mission, in list order
<class> "<name>"            c of these: each hero's carried items, hero by hero, no heading
// actor data list
{ <class> "<name>"          a actors, each framed (below); a hero's items are inside it
...
} <class> "<name>"
--- Gore ---
<pools>
...
```

Every build writes mission version **7** and actor format **4**. Every build reads a mission
version up to 7 and an actor format from 4 up. Above 7 is fatal ("Invalid mission version
number: %d, current version is %d.  (You probably have an old .exe)"), and so is a format under
4 ("This mission uses actor format version %d, which we don't support anymore!"). The actor
format is read and not stored.

On load:
- Comment lines are skipped with an `fgetc` loop to the end of the line.
- The mission name, the set count and the set names are read with `"%s\n"` and `"%d\n"`.
- Class and name lines are read with `"%s \"%[^\"]\"\n"`.

| Part | Read from mission version |
|---|---|
| name | 2; fatal "No name in mission" below that |
| class version table | 3 |
| carried items (inventory actor count and names) | 6 |
| two lines skipped where the gore is | under 4 |
| gore | 7 |

**Assets.** `readMissionFile` clears the mission, and frees the loaded models and textures
unless the load asks to keep them.

**Carried items.** The name list's last `c` entries are the carried items. Each is created like
any actor, and the first becomes the next one waiting to be claimed.
- A hero's inventory, read inside the hero's data, claims them in order
  (`getNextLoadedInventoryActor`).
- A name that isn't the next one is fatal ("... requested %s, but next actor was %s!"), and so
  is a claim with none left ("... no more!").
- Once all heroes are read, `CInventory::loadItems` takes each item off the mission's list,
  since the hero holds it now.
- Any left unclaimed is fatal ("actor list count mismatch #4!").
- Missions before version 6 have no carried items. Each inventory creates its own items by
  class.

**Limits.** The name list is capped, and the same cap applies to the actors and to the
actors and items together:

| Build | Cap | Set names room |
|---|---|---|
| nocedit, retail | 2000 | 4 |
| bw1, bw3 | 6000 | 16 |
| bw2 | 3000 | 16 |

Past the cap is fatal ("Too many actors"). The set count is not checked against the room on
either side.

**Build differences.**
- nocedit sets every actor up before writing, if they aren't already ("Preparing actors...").
  Retail keeps the step. The BW builds drop it.
- nocedit alone can skip the gore on read, an editor setting.
- Otherwise the block is identical in all five builds, apart from bw3's gore records (below).

## Framing

Each actor is written by `CDemonActor::save` between a start and an end line naming it:

```
{ CWayPoint "Exit"
<tab>2,10.5,0,-4.25
<tab>0,0,1.5
...
} CWayPoint "Exit"
```

**Indentation.** The lines inside are indented with tabs by `g_PropertyNamePrefix`.
`adjustIndentationLevel` adds or removes a tab, so a nested block such as a hero's inventory is
indented a level deeper.

**Writing.**
- Each value is the prefix and the value. Then comes either `    // <property>` or nothing, as
  [container.md](container.md#property-comments) explains.
- An actor with no name is fatal ("CDemonActor::save - tried to save actor of class %s with no
  name"). So is a write error ("IO Error after writing actor of type %s").

**Reading.**
- `CDemonActor::load` reads the start line with `" { %s \"%[^\"]\"\n"`, then the class's
  `archive`, then the end line.
- The class must be the actor's own ("Start of actor file tag mismatch for class %s"). The end
  line must name the same class and actor ("End of actor file tag mismatch for class %s name
  \"%s\"").
- The name on the start line becomes the actor's name.

**Values.** `CDemonActor::archive` and each class's override write and read their fields
through one helper per kind of value:

| Kind | Written | Read |
|---|---|---|
| integer | `%d` | `%d` |
| float | `%g` | `%f` |
| vector, orientation | `%g,%g,%g` | `%f,%f,%f` |
| location | `%d,%g,%g,%g` (area, then x, y, z) | `%d,%f,%f,%f` |
| quaternion | `%g,%g,%g,%g` | `%f,%f,%f,%f` |
| string | `"%s"` | `%[^"]` |
| localized string | as a string, then ` !LOCALIZE!` | |
| box, motion state | `{ // <property>` … `}` around their own lines | |
| rules | `%d // ruleCount`, then `"<from>" => "<to>"` each | |
| cloth list | `%d // clothCount`, then `"<name>"` each | |
| actor | see [References](#references) | |

Everything after the value on a line is skipped on read, comment or not.
- A value that won't parse is fatal: "Error loading actor property.\nActor name: %s\nActor type:
  %s\nProperty description: %s\nProperty type: %s\n".
- The helpers are the same in all five builds.

## Class versions

Each class's fields are written at that class's latest version, and read at the version its
save or mission has.

- Each registered class (`registerActorClass`) has a latest version, and a global holding the
  version its fields are now read at (`g_CDemonActorClassVersion` and so on).
- **Writing:** `syncActorTypeIDs` sets every class's global to its latest version, and the type
  table records each class and that version.
- **Reading:**
  - `resetActorTypeInfo` first sets every class's global to 1.
  - The type table then sets each class it names to the version recorded.
  - A class the game doesn't have is passed over. A version above the class's latest is fatal:
    "Actor type %s is saved in mission in format version %d, but the latest version this .EXE
    supports is %d!"
  - A mission before version 3 has no table, so every class is read at version 1.
- Each class's `archive` tests its own global. For example, `CDemonActor::archive`:

| Field | Kind | Read |
|---|---|---|
| location | location | always |
| orient | orientation | always |
| fov | float, discarded | version < 7 |
| wasCreated | integer | version >= 6 |
| createProb | float | version >= 6 |
| createEvent | string | version >= 6 |

A class's `archive` starts by calling an ancestor's `archive`, and which one can depend on its
own version. `CHero::archive` (`0x004f2610`) calls `CDemonActor::archive` at hero version 3 and
under, and `CCharacter::archive` from 4. An actor's fields therefore follow the chain of calls
its class makes, each part read at its own class's version. The tables in
[actor_fields.md](actor_fields.md) follow the same calls.

The builds numbered their class versions separately. In three classes the same version means
different fields in different games:

| Class | Fork from version |
|---|---|
| `CCharacter` | 10 |
| `CHero` | 14 |
| `CShadow` | 2 |

A save's type table alone therefore doesn't say how to read those classes past the fork; the
game it came from does. The forks, and the manifest's `[archive]` table designed to name each
game's history, are in
[archive-histories.md](../29-blair_witch_engine_changes/archive-histories.md).

## References

A field naming another actor is written by `CDemonMission::saveActor` and read by `loadActor`.

**Written** after the prefix:

| Pointer | Written |
|---|---|
| null | `"(none)"` |
| an actor | `"<its name>"` |
| at or above `0xff000000` | `%08x`, unquoted |

The line then ends with `\t\t// <property>` or nothing. This writer ignores the comment flag.

**Read:**
- A quoted name is found with `findActorByName`, and `(none)` reads as null.
- A name not found warns "WARNING.  Can't find actor '%s' in %s property %s.  (Please note this
  in a bug report...)" and reads as null.
- An empty `""` is fatal ("Error reading actor pointer.\nOwner: %s\nDescription: %s\n").
- Anything unquoted is read back with `%x` as the raw value.

Which code puts a value of `0xff000000` or above in an actor field is not known. Outside
`saveActor`, nocedit compares with `0xff000000` only in its debug pointer check.

The same writer and reader serve every build. The builds other than nocedit drop the debug
pointer check.

## Inventory

A hero's inventory is written inside the hero's data, at hero class version 6 and up
(`CHero::archive`, nocedit `0x004f2610`):

```
<tab>{ // Inventory
<tab><tab>// fileVersion
<tab><tab>2
<tab><tab>// itemCount
<tab><tab><n>
<tab><tab>// currentWeapon
<tab><tab><index>           the weapon held's place among the items, or -1 for none
<tab><tab>// battery strength
<tab><tab><charge>          %f
<tab><tab>// actor name list
<tab><tab><class> "<name>"  n of these
<tab><tab>// actor data list
<tab><tab>{ <class> "<name>" ... }     n framed items
<tab>} // End inventory
```

On load:
1. The heading and version lines.
2. The battery from inventory version 1.
3. The items, each claimed from the mission's carried items or, before mission version 6,
   created.
4. The closing line from version 2.

A weapon index of 0 or more must name a weapon ("CInventory::load - Can't find your weapon").
Every build writes inventory version 2.

## Gore

The mission ends with the gore, `CGore::save` and `CGore::load` (nocedit `0x004ee290` and
`0x004ee1e0`):

```
--- Gore ---
<p>                 then p blood pools, three lines each
<s>                 then s blood splats, four lines each
```

| Record | Lines (nocedit, retail, bw1, bw2) |
|---|---|
| blood pool | `%f,%f,%f` position; `%d,%d` expired, blood type; `%d,%f,%d,%d,%d` texture, age, fixed-point position |
| blood splat | `%f,%f,%f` position; `%d,%d,%d` on a wall, blood type, expired; `%f,%f,%f` rotation x, z, y; `%d,%d,%d,%d,%d,%d,%d` texture, fixed-point position, fixed-point normal |

**bw3** adds the area to each record's first line: `%f,%f,%f,%d`.
- Pool: writer `0x004ce11b`, reader `0x004ce0aa`.
- Splat: writer `0x004cdc0b`, reader `0x004cdb6a`.

Nothing versions the change. The mission is still version 7, and the gore block has no version
of its own. So a bw3 gore block misreads in the other four builds, and theirs in bw3. Both
have the same number of lines, so a reader that passes the records over line by line reads
either.

On load the gore is emptied first (`CGore::reset`), then read from mission version 7.
