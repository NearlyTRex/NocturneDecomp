# Nocturne's save format

The complete layout of a Nocturne save, as retail Nocturne and nocedit write it. Evidence and
addresses for each part are in [sections.md](sections.md), [actors.md](actors.md) and
[container.md](container.md).

| | |
|---|---|
| File | `save\<name>.noc` |
| Save version | 9; versions 3 and up are read |
| Set state version | 1; no other is read |
| Field notes | none |
| Container | retail compresses; nocedit writes plain text; both read either |

## Container

| Bytes | Contents |
|---|---|
| 0–3 | `EFD\0`; a file starting `LZW` is read the same way |
| 4 on | the text, LZW-compressed ([the compression](container.md#the-compression)) |

A file with neither magic is the text itself. Lines end CR LF; LF alone is read too.

## Layout

`<x>` is a value. `×n` repeats a line n times. Comment lines are skipped unread, but each must be
there.

```
// .NOC file version
9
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
```

## Sections by save version

| Section | Read from |
|---|---|
| fire | 7 |
| light state | 6 |
| stats | 8 |
| set state | 9 |
| a gore block of its own, after the script | 4 alone |

## Limits

| What | Most |
|---|---|
| actors, and actors with carried items | 2000 |
| sets | 4 |
| heroes | 4 |
| events, current events, persistent events, game flags | 100 each |
| timers, counters | 10 each |
| actor variables | 25 |

Only the actor limit is checked.

## Rules for a writer

- **Names** of events, flags and counters can't be empty: an empty line can't be read back.
- **The message** can't hold a `"`.
- **Actor fields** follow each class's version in the type list:
  [actor_fields.md](actor_fields.md).
- **Anything after the last section** is never read, so more can follow it.
