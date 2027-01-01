# Blair Witch Volume III's save format

The complete layout of a Blair Witch Volume III: The Elly Kedward Tale save. It is
[BW1's](spec-blairwitch1.md) with an area on each gore record and longer stats. Evidence and
addresses are in [sections.md](sections.md), [actors.md](actors.md) and
[container.md](container.md).

| | |
|---|---|
| File | `save\<name>.sav` |
| Save version | 12; versions 3 and up are read, each as if it were 12 |
| Set state version | 3; 1 to 3 are read |
| Field notes version | 2; 1 and 2 are read |
| Container | `EFD\0` and the compressed text, as Nocturne's; plain text is read |

The game never tests for version 12. It reads its own gore and stats lines whatever the version,
so it misreads every other game's saves.

## Layout

The mark `*` is on what isn't in a Nocturne save, and `**` on what isn't in BW1's either. `×n`
repeats a line n times.

```
// .SAV file version                             **
12                                               **
// mission version, actor version
7,4
// Root name of mission
<mission name>
// setList
<n>
<set file>                                        ×n
// actorTypeList
<n>
<class> <class version>                           ×n
// actor count
<a>
// inventory actor count
<c>
// actor name list
<class> "<name>"                                  ×a, the mission's actors
<class> "<name>"                                  ×c, the heroes' carried items
// actor data list
{ <class> "<name>"                                ×a
<the actor's fields>
} <class> "<name>"
--- Gore ---
<pools>
<x>,<y>,<z>,<area>                               **×pools, three lines each
<expired>,<blood type>
<texture>,<age>,<fixed x>,<fixed y>,<fixed z>
<splats>
<x>,<y>,<z>,<area>                               **×splats, four lines each
<on wall>,<blood type>,<expired>
<rotation x>,<rotation z>,<rotation y>
<texture>,<fixed x>,<fixed y>,<fixed z>,<normal x>,<normal y>,<normal z>
// Hero count, local hero index, hero list
<n>, <local index>
<actor name>                                      ×n
// CEventList version
5
// eventCount, list
<n>
<event name>                                      ×n
// currentEventCount, list
<n>
<event name>                                      ×n
// persistentEventCount, list
<n>
<event name>                                      ×n
// timerCount, list(duration, name)
<n>
<seconds left>, <event name>                      ×n
// counterCount, list(value, name)
<n>
<value>, <counter name>                           ×n
// actorVarCount, list(varName, actorName)
<n>
"<variable>", "<actor name>"                      ×n
// gameFlagCount, list
<n>
<flag name>                                       ×n
// CScript version
6
// gGame->letterboxMode
<mode>
// gGame->allowDamageFlag
<0 or 1>
// gGame->allowEnemyAttackFlag
<0 or 1>
// letterBoxBlackT
<amount>
// nextCmd
<script line>
// currentMessage
"<message>"
// cmdTimer
<seconds, or -1>
// dialogWavTime
<seconds, or -1>
// whoIsSpeaking
"<actor name, or (none)>"
// focusActor
"<actor name, or (none)>"
// focusActorLocked
<0 or 1>
// callStack count, list
<n>
<script line>                                     ×n
// CRC
<the script's CRC-32>
Fire state
1
<active>,<has smoke>,<smoke delay>,<smoke timer>  ×20 craters, nine lines each
<centre x>,<y>,<z>
<smoke x>,<y>,<z>                                 ×3
<corner x>,<y>,<z>                                ×4
Light state
<n>
<0 or 1>                                          ×n, each master light
Game stats
<act seconds>,<earlier seconds>,<end timer>,<enemies dead>,<earlier kills>   **
<music name>                                     **
// Set state version
3                                                *
// Camera count, enabled list
<n>
<0 or 1>                                          ×n, each camera
// Camera ambient light                          *
<ambient>                                        *×n
// Camera groups                                 *
<group>                                          *×n
//-- BEGIN FIELD NOTES ------------------------------   *, to the end
// field notes file version
2
// filename
"<the notes file>"
// entry count, list("name", type)
<n>
"<entry name>", <kind>                            ×n; kinds 1, 3, 4 and 6
// map coverage count
<m>
// map entry name, xSize, ySize                   ×m, each map to its annotations
<name>, <width>, <height>
	// map coverage data
		<width × two hex digits>                  ×height, how far each cell is shown
	// map annotation count, list
	<k>
		<annotation name>                         ×k
//-- END FIELD NOTES --------------------------------
```

## Differences from Nocturne in the same lines

- **Actor classes.** `CCharacter` from version 10, `CHero` from 14 and `CShadow` from 2 mean other
  fields here than in Nocturne: [actors.md](actors.md#class-versions).
- **Limits.** 6000 actors and 16 sets. The rest are Nocturne's.

## Rules for a writer

[BW1's](spec-blairwitch1.md#rules-for-a-writer), and:
- **The music name** can't hold a space. With no music it is an empty line, which the game reads
  back as `//` without losing its place.
