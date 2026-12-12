# Nocturne mods

Missions made with the [Nocturne Editor](extras.md#nocturne-editor). The first three were
released online by their authors around 2000. The Polish release later gathered them on its
first disc, with their dialogue subtitles translated into Polish; the copies here are those.
The Act 5 Expansion is a recent one, still on ModDB. See [checksums.md](../checksums.md) for
what the columns mean.

## Playing a mission

A mission is one POD. Put it in the Nocturne folder and list it in `pod.ini` there: every POD
the game mounts on a line of its own, with the number of them on the first line.

```
3
STARTUP.POD
ENGLISH.POD
MOTEL.pod
```

With a `pod.ini`, the game's START menu lists every mission (`.msn`) in the mounted PODs in
place of the volumes and chapters. Pick the mission there. Delete `pod.ini` to play the
chapters again. The editor's `mount.exe` adds a POD to `pod.ini` and keeps the count, and the
editor writes a `pod.ini` listing every POD in the folder when it starts.

When two PODs hold the same file, the one mounted first wins: the earlier line in `pod.ini`,
or without one, the earlier name in the folder.

## Alternate Ending

By Evan Russell. A different ending to the story: the Stranger comes back to a ransacked
Spookhouse headquarters, its staff dead, and a General he soon suspects is not what he seems.
It carries only its own script, dialogue, sounds and art, and plays on the full game's wrecked
headquarters set (`HQWRECK`).

| File | Size | MD5 | XXH3-128 |
|---|--:|---|---|
| `ALTERNATEENDING.pod` | 1,218,307 | `839c224358c8afabaea7ebf36d4a1745` | `f776fd567fa413c2fc199aa4887b9c9e` |

## Motel 666

By "Idiot", Terminal Reality's webmaster. Twelve rooms of a motel,
each showing how the editor builds something: switches, triggers, camera cuts, keys and locked
doors, scripted characters, dialogue and a switch puzzle. The script is commented throughout,
and the empty motel set (`motel.S3D`) comes with it for building missions of your own; the
author let anyone change and pass it on. Not for anyone under 18.

| File | Size | MD5 | XXH3-128 |
|---|--:|---|---|
| `MOTEL.pod` | 23,295,172 | `1c06d536d0ec236d1f46f7d491409811` | `1c4f6da5b00c454f0d5c1485ed0dfa28` |

| File | Size | MD5 | SHA-256 |
|---|--:|---|---|
| `motel.S3D` | 140,423 | `2eb8cf0d24266f754ecd166ffbc57104` | `04d1e36f0affd10ae043c323aea7c1f423a9b935bfe2c4dedf7f97887ececa87` |
| `motel.txt` | 3,533 | `94764b1e2ffcb95f8d1d4d90a676e1de` | `af657eb953272a750e4c4f9ec859a1f9f7807e469255b413def62dad2ce99a4a` |

The original download also had `makeini.bat`, which wrote a `pod.ini`; the Polish release left
it out.

## Unusual

"A short film" by RWarrior1CO, finished February 15, 2000. A comedy at Spookhouse: Hiram
teases the Stranger, and Doctor Holliday has plans for him. The author voiced it. Its readme
says the editor must be installed to play it, recommends software rendering (hardware
rendering showed glitches on the author's Voodoo3), and asks for the sound to be turned up.

| File | Size | MD5 | XXH3-128 |
|---|--:|---|---|
| `Unusual.pod` | 25,456,372 | `8de2e387210fe53d1e7e2d6f172a9264` | `475875fb829e8d89cad09e20b2ec0e36` |

| File | Size | MD5 | SHA-256 |
|---|--:|---|---|
| `unusual.doc` | 10,752 | `8e023e769898df7665af01a719b130b6` | `6605ee9a45697bfaa41cc995f60f3753778e421e078e09bbfbd8d00e86895817` |

## As the Polish release bundled them

The Polish release added a readme in Polish crediting the three authors, a `pod.ini` listing its
own PODs and the three missions, and the editor's `mount.exe`.

| File | Size | MD5 | SHA-256 |
|---|--:|---|---|
| `mount.exe` | 48,128 | `0fe9d727b0488b4cec7f13e0b683fb37` | `8c7aceee085cbdccadc42c3c7be71d66ac5f2675c8d891425ab6ab3f9ff14b58` |
| `pod.ini` | 524 | `302e47cf2a015c10fc90e5f871ebe2b4` | `d85c95cbe2f9404fb6ba2bd2542a7bededab5cbf04ba5aef549e0c874c17fed0` |
| `read-dodatki.txt` | 653 | `e9d84602174c3c860c9bf96a79a894a1` | `85b0ba0e2c1e9b12ce332384fdc3a4d692730f1cd4dab559ebd3d57bf4bcc023` |

## Act 5 Expansion

A longer Act 5, on [ModDB](https://www.moddb.com/mods/nocturne-act-5-expansion). Its own
`HQ-ACT5.MSN` replaces the game's last mission: where the game rolled the credits, the
Stranger now finds the headquarters wrecked (the opening is Alternate Ending's, 21 of its 24
lines) and follows a trail to Chicago and Capone. From there it runs through Chicago's
streets, the speakeasy, a hotel taken by the mob, the Crescent Theater and Hell, back to the
headquarters, and ends on a scene with Nazi soldiers before the credits. It adds the hotel and
Hell sets, new characters and skeletons for the old ones, and replaces 140 of the game's files.

Put the PODs in the Nocturne folder and play Act 5 through; the expansion takes over at the
last mission. `ACT0.POD` has to mount before the game's `ACT5.POD`, which its name does when
there is no `pod.ini`. With a `pod.ini`, list it above `ACT5.POD`, and the expansion's
missions can be started from the mission list: `HQ-ACT5` at the start, the rest under `FIN…`,
`HOTEL` and `HELL`.

1.2 keeps 1.1's files except `ACT0.POD`, which gains a grave model and a changed `ACT0.VOX`,
and adds four missions of their own, outside the story, started from the mission list:
`HOSPITAL`, `WATER`, `WWII` and `WWZOM` (`WWII` with zombies). `MAP.POD` holds the missions,
the other three PODs their sets.

| Archive | Size | CRC32 | MD5 | SHA-1 |
|---|--:|---|---|---|
| `Nocturne_Act_5_Expansion_1.1.rar` | 159,600,350 | `32e38c93` | `fb94940ac994a8cef0460a12332af008` | `f9478b7dcdc34158001d190dab18236ef52a4e2d` |
| `Nocturne_Act_5_Expansion_1.2.rar` | 177,965,519 | `581d8da3` | `636678a0cf93541ff5793437a2f08c86` | `e7cf560f12467f0a443d79867ca4550c073de471` |

| File | Versions | Size | MD5 | XXH3-128 |
|---|---|--:|---|---|
| `ACT0.POD` | 1.1 | 322,775,146 | `0c70d1846012ab6fd089c51c333559c7` | `2ffb34723c9858562fbbaefb43aba379` |
| `ACT0.POD` | 1.2 | 323,024,362 | `002dc6b579ff523246da856b795eff9b` | `4f77c95b025b060241be93bda27ebb9d` |
| `HELL.POD` | 1.1, 1.2 | 15,117,661 | `b05fe66f00a127ad49f69301fd98b029` | `cfffb9b62b42290e2ced9edb291e69ef` |
| `HOTEL.POD` | 1.1, 1.2 | 41,280,252 | `154c463a4ec852b970521ab14fd903dc` | `16557df81b0eb153cba63dac6962a4a7` |
| `HOSPITAL.POD` | 1.2 | 23,914,093 | `11e914d8663714f82e0df3324b64fd05` | `413216ffffb7f9cc192940e4f2256ce1` |
| `MAP.POD` | 1.2 | 20,558,720 | `6aa8dbae865c9857ca5c02205885d58e` | `ce84d4095323f1c1e2a1d63c62d28369` |
| `WATER.POD` | 1.2 | 4,890,968 | `40c732d5332254a16a3058359d3299f1` | `5616c6b259db2f36cc5318d6201b118d` |
| `WWII.POD` | 1.2 | 7,832,359 | `bf06eeef33e5a9a3e37df0edf26453bc` | `c5bc8605ae43f35d183e33e1fb65a708` |
