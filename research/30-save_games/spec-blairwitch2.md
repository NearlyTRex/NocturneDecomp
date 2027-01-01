# Blair Witch Volume II's save format

The complete layout of a Blair Witch Volume II: The Legend of Coffin Rock save. It is
[Nocturne's](spec-nocturne.md), set state included, with the field notes after it. Evidence and
addresses are in [sections.md](sections.md), [actors.md](actors.md) and
[container.md](container.md).

| | |
|---|---|
| File | `save\<name>.noc` |
| Save version | 10; versions 3 and up are read |
| Set state version | 1; no other is read |
| Field notes version | 1; no other is read |
| Container | `EFD\0` and the compressed text, as Nocturne's; plain text is read |

BW1 writes save version 10 as well, with a set state and field notes this game can't read. The set
state's version tells the two apart.

## Layout

The mark `*` is on what isn't in a Nocturne save. `×n` repeats a line n times.

```
// .NOC file version
10                                               *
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
<x>,<y>,<z>                                       ×pools, three lines each
<expired>,<blood type>
<texture>,<age>,<fixed x>,<fixed y>,<fixed z>
<splats>
<x>,<y>,<z>                                       ×splats, four lines each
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
<act seconds>,<earlier seconds>,<enemies dead>,<earlier kills>
// Set state version
1
// Camera count, enabled list
<n>
<0 or 1>                                          ×n, each camera
//-- BEGIN FIELD NOTES ------------------------------   *, to the end
// field notes file version
1
// filename
"<the notes file>"
// entry count, list("name", type)
<n>
"<entry name>", <kind>                            ×n; kinds 1, 3, 4 and 6
//-- END FIELD NOTES --------------------------------
```

Its maps have no saved coverage: a load shows each one whole.

## Differences from Nocturne in the same lines

- **Actor classes.** `CCharacter` from version 10, `CHero` from 14 and `CShadow` from 2 mean other
  fields here than in Nocturne: [actors.md](actors.md#class-versions).
- **Limits.** 3000 actors and 16 sets. The rest are Nocturne's.

## Rules for a writer

Nocturne's, and an empty notes file name ends the reading there, which is safe only because the
section is the last.
