# Versions

A save carries one version, on its second line. `CGame::loadGame` tests it against a minimum
before each section that a later version added. No section is ever taken away, so a reader
expects every section from its version down. Sections also carry versions of their own, listed
after the save versions.

## Save versions

| Version | Adds | Written by |
|---|---|---|
| under 3 | (unreadable: "Can't load old save game file %s.  Sorry.") | none of the five builds |
| 3 | header, mission, heroes, events, script | none |
| 4 | a gore block after the script | none |
| 5 | the gore moves into the mission block, after its actors; the block after the script goes | none |
| 6 | light state | none |
| 7 | fire (the craters) | none |
| 8 | game stats | none |
| 9 | set state | nocedit, retail |
| 10 | field notes | bw1, bw2 |
| 11 | nothing | none |
| 12 | nothing that any build tests; bw3's changes are below | bw3 |

The version 3 to 5 rows come from the tests in `loadGame`:
- Under 4, the gore is reset.
- At exactly 4, the block after the script is read.
- From 5, neither.

That the gore moved into the mission at 5 is inferred: the mission's gore is read from mission
version 7, and no save version tests for it.

Which shipped game wrote versions 3 to 8 is not known. All five builds write 9 or later.

bw3 writes 12, and its changes are in the layout but nothing tests for them:

| bw3 change | Where | Version test |
|---|---|---|
| `.sav` name and `// .SAV file version` header | file | none; the header line is never read |
| five-number stats line and a music name | game stats | none; the stats line is still read from 8, the music name always |
| area on each gore record | mission gore | none; mission version still 7 |

So bw3 reads any save with its own layout, and the other builds would misread bw3's stats and
gore. `loadGame` has no test at 11 or 12 in any build, and no build has an upper bound.

## Section versions

| Section | Version written | Versions read | Where it differs |
|---|---|---|---|
| mission | 7 | up to 7 | |
| actor format | 4 | 4 and up | |
| class versions | each class's latest | up to each class's latest | per class: [actor_fields.md](actor_fields.md) |
| inventory | 2 | any (1 adds the battery, 2 the closing line) | |
| events | 5 | up to 5 (a later one warns and reads on) | |
| script | 6 | up to 6 (a later one warns and reads on) | |
| fire | `1`, never tested | | |
| set state | nocedit, retail, bw2: 1; bw1, bw3: 3 | 1, or 1–3 | bw1, bw3 add ambient (2) and groups (3) |
| field notes | bw1, bw3: 2; bw2: 1 | bw1, bw3: 1–2; bw2: 1 | 2 adds map coverage |

## Between games

The format reads the same in every build, but a save carries its game's actor classes. A save
from another game fails on the first class the reading game doesn't register, since
`createActorByName` quits on an unknown class. Apart from that, the version rules give:

| Save from | Read by nocedit, retail | Read by bw1, bw3 | Read by bw2 |
|---|---|---|---|
| nocedit, retail (9) | yes | yes; bw3 misreads the stats line | yes |
| bw1, bw3 | fatal at set state version 3; bw3's gore misreads first | bw1 reads bw3's stats and gore wrong, and the reverse | fatal at set state version 3 |
| bw2 (10) | yes, field notes left unread | yes; bw3 misreads the stats line | yes |

The recreation reads every version and every game's layout, as
[extensions.md](extensions.md) sets out, so these failures don't carry over.
