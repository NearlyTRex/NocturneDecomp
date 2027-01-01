# Mod support

The recreation loads game content as **packages**. Nocturne itself is one, the Blair Witch
games are meant to be others, and community episodes and total conversions are too. This is
recreation-only: the decompilation keeps the original's fixed set of PODs. Packages become
playable when the recreation does.

## Packages

- **A package is a folder with a `nocturne.toml`** in it. Its PODs and loose files are relative
  to that folder, and it can sit anywhere under the install. A folder of PODs without a manifest
  is loaded as a package too, named after its path.
- **ZIP and 7z archives** are recognised by their contents, not their extension. Each one is
  unpacked once into a cache and then read as a folder. An archive holding absolute paths, `..`
  or links is refused whole.
- **`loadorder.txt`** lists package ids one per line, first loaded first, later ones winning.
  `# id` turns a package off. A package it doesn't name is added turned off, so nothing new loads
  until you choose it. A total conversion can leave the games out.
- **Each game is a package like any mod.** Copy each game's install into a folder of its own,
  for example `games/nocturne/` and `games/blairwitch1/`. The PODs are matched to the releases
  `recreation/data/releases.toml` includes, and each game found gets a manifest written in its
  folder, its id the game's: `nocturne`, `blairwitch1`, `blairwitch2`, `blairwitch3`. Without a
  `loadorder.txt` the first game found is turned on. One game runs at a time, since the games
  share POD names: the first one turned on loads, and the others are left out with a note. To
  play another, turn the one you have off and the other on:

  ```text
  # nocturne
  blairwitch1
  ```

## Game content in the manifest

What the original binary hard-coded about its own game lives in the manifest, so another game
or a mod can change it without code. Each game's file is in `recreation/data/games/`, Nocturne's
`nocturne.toml`. Past the game's name and copyright, every table belongs to a section and is
named under it, `[hud.health_bar]` in `hud`, so a table's name says where it is documented and
where it sits in the games' files, which are laid out in the same order. A table a package
leaves out is Nocturne's.

When several packages set these, a scalar takes the last value set, stories, loading screens and
act stats layouts merge by id, sets by name, and labels and translations merge per key.

### The game

| Key | What it sets |
|---|---|
| `title` | The game's name |
| `copyright` | The copyright line, `{ bitmap_font = "...", os_font = "..." }`: the bitmap fonts' line, and the OS fonts' with the (c) only they have |

### `menu`: the front end

| Key | What it sets |
|---|---|
| `[menu.styles]` | The style of each front-end part, named for how it is drawn and for the table it is drawn from: `backdrop` (Nocturne's `sky_scene`, BW1's and BW2's `figure_scene`, BW3's `tiled_scroll`), `loading_indicator` (Nocturne's and BW1's `moon`, BW2's `progress_bar`, BW3's `icon`), `credits` (Nocturne's and BW1's `column_scroll`, BW2's `fade_loop`, BW3's `two_column`) and `select` (Nocturne's and BW1's `story_list`, BW2's and BW3's `direct_start`). A mod can change one part and keep the rest |
| `[menu.backdrop.sky_scene]` | The menus' moon, bats, clouds and title animation |
| `[menu.backdrop.figure_scene]` | A still backdrop with animated models before a fixed camera, and the title animation; the backdrop and models are optional |
| `[menu.backdrop.tiled_scroll]` | A picture tiled and scrolling, a picture over it fading in and out, and an overlay |
| `[menu.credits]` | Credits text, image and music, and in `[menu.credits.column_scroll]`, `[menu.credits.fade_loop]` or `[menu.credits.two_column]` how they scroll and look |
| `[menu.act_stats.<id>]` | A layout of the act's stats, shown over `image` as a mission that chains on loads the next, by the id a set names it by (`sets`, below): `lines`, the stats in order, each `"time"` (the act's play time), `"kills"` (its body count), `"total_time"` or `"total_kills"` (the game's so far, the act's added), the act's time then its kills when left out; the column they are centred in (`column_left`, `column_right`, from `top`), `wrap_width`, `font` and colours, and where "Press any key to continue..." ends (`prompt_right`, `prompt_foot`). Nocturne's, BW1's and BW3's `standard`, and their `total` for a finished act (`[features.finished_act]`), are the same; BW2 has only `total`, over `test_logo`. A mod's layout with an id taken replaces it |
| `[menu.startup]` | The picture and "Loading..." label while the game starts, and the opening movie. An optional `min_seconds` (0 to 60) keeps the loading screen up at least that long, so a quick load still shows it |
| `[menu]` and its other tables | Where the menus sit and how they look: alignment, a point per main-menu line, colours, fonts, spacing, glow, a drop copy under each line, each page's top, where the copyright and build line go, calibration, slider, sound page, music and attract movies |

Each still picture's table (`[menu.startup]`, `[[stories.loading]]`,
`[menu.backdrop.figure_scene]`, `[menu.backdrop.tiled_scroll]`, `[menu.credits]`,
`[menu.act_stats.<id>]`, `[menu.calibration]`) says how it fills a wide screen: `fit = "keep_aspect"` with an optional
`anchor = "centre" | "left" | "right"`, or `fit = "stretch"`. What stands on the picture, such as
BW1's figures or the credits' lines, moves with it. A footer line's `edge = "backdrop"` keeps it
in the title picture's corner.

The startup and loading pictures each list their art by aspect, so a picture can have its own
version for a wide screen:

```toml
pictures = [
    { aspect = "4:3", picture = "fangs", label_x = 320, label_y = 240 },
    { aspect = "16:9", picture = "fangs_wide", width = 854, height = 480, label_x = 427, label_y = 240 },
]
```

A screen shows the version whose `aspect` is nearest its own shape, the first of those as near.
Each version's art is `width` by `height` pixels (640x480 when left out), and what stands on it is
in its own pixels: the startup's `label_x` and `label_y`, a loading picture's `moon` and `icon`.
Text and the moon's window stay as large against the screen whatever the art's size. The shipped
games' manifests give their one 640x480 picture for both 4:3 and 16:9.

### `hud`: in play

| Key | What it sets |
|---|---|
| `[hud.battery_gauge]` | The flashlight battery's gauge, while `[features.battery]` has one: `place` |
| `[hud.health_bar]` | The hero's health bar while the inventory shows: `place` |
| `[hud.inventory]` | The inventory's weapon and item panels: `place`, and `[[hud.inventory.view]]` for how a model shows in them (below) |
| `[hud.status_bars]` | The other heroes' and characters' bars: `place`, the rest stacked away from its edge |
| `[hud.message]` | The message line, such as an item's pickup: `place` |
| `[hud.death_banner]` | The line over the frame while the hero is dead (`text`; Nocturne's only, the Blair Witch games show none) and its `place` |
| `[hud.chapter_title]` | The chosen story's year and title over the game: how long, its format, colour, shadow, alpha and fonts by screen height, and its `place` |

Every HUD element has a `place`, `{ anchor = "top_left", x = 4, y = 4 }`: a point of the scene's
picture (`top_left`, `top`, `top_right`, `left`, `centre`, `right`, `bottom_left`, `bottom`,
`bottom_right`) and the element's box x and y in from that edge, or right and down from the middle
along an axis the anchor centres on; negative values go the other way. Each element counts in its
own unit, so its default stays where the game put it at every resolution:

| Element | Unit |
|---|---|
| `battery_gauge`, `health_bar` | HUD pixels: 640x480 ones at the HUD's whole-number scale |
| `inventory` | The scene camera's pixels laid onto the frame at its height |
| `status_bars`, `death_banner` | 640x480 shares of the frame |
| `message` | 640x480 pixels at the HUD's text scale, a line clear of the letterbox bar on its edge |
| `chapter_title` | Glyph widths at the HUD's text scale, clear of the letterbox bar on its edge |

`[hud.inventory]` also takes `detail_view = true`, for a hero's panels to start in the
description view, as BW1's and BW3's do; Nocturne's start in the quick view. Each key it leaves
out keeps what an earlier package gave, so a package can add views alone. Each
`[[hud.inventory.view]]` says how one model shows in the panels; a later package's view of the
same model, in any case, replaces it:

```toml
[[hud.inventory.view]]
model = "axe1.kfm"            # the item's model, as itemlist.txt names it
turn = { x = -90, z = -90 }   # degrees about each axis; y adds to the panel's own spin
distance = 2                  # the camera's distance in the model's largest half-extents
spin = false                  # the panel's own spin left out, so turn's y is the whole of it
```

Each value left out takes the item's class's own: no turn, and a distance of 4 for a gun, 2 for
anything else. The weapon's panel turns its model side on, 90° about y; the item's doesn't. A
box from a BW1 or BW2 file turns by its own `camOrient` in place of the panel's spin. Each
game's manifest turns its models as the original did by their names: Nocturne's, BW1's and BW3's
two axes, and BW2's axes, melee weapon and cross.

### `features`: how the game's own features behave

| Key | What it sets |
|---|---|
| `[features.battery]` | The flashlight's battery: `gauge`, whether it has its gauge on the HUD (Nocturne's alone; BW2 kept the code but its hero never turns on what shows it) |
| `[features.flashlight]` | The flashlight: `options`, Graphic Options' halo and range lines (Nocturne's and BW1's, whose heroes light their weapons; BW2's and BW3's carry lanterns) |
| `[features.difficulty]` | The puzzle and combat difficulty: `options`, the gameplay page's lines for them (BW1's alone) |
| `[features.script]` | The mission script: `steps_per_frame`, from 1 to 100000, the most steps a frame's run takes before the script warns of a loop (Nocturne's and BW2's 201, BW1's and BW3's 1551) |
| `[features.death]` | A dead hero's wait: `fades`, whether the screen closes on the hero four seconds after the death and ends the session, as Enter does at any time (Nocturne's, BW1's and BW3's; BW2's waits for Enter alone) |
| `[features.next_mission]` | Going on to a mission the last one chained to, after a set missions don't start from (`sets`, below): `continue`, what the started mission waits for, `"key"` (a key, under the prompt when the set shows the act's stats; Nocturne's and the default), `"release"` (the keys held let go; BW2's) or `"none"` (BW1's and BW3's) |
| `[features.save]` | The saves: `game`, which of the four games they are of, `"nocturne"` (the default), `"blairwitch1"`, `"blairwitch2"` or `"blairwitch3"`. Saves are written in the recreation's own format whatever this says ([formats/save.md](formats/save.md)); it is the format an export is made in, so that game's shipped binary reads it, and what an old save is taken for when it doesn't say. A mod of one of the four leaves it as it is |
| `[features.automap]` | A map of the set's raytrace grid that fills in, cube by cube, as the hero sees it, and is kept in the save; without the table the game has none (Nocturne's alone, measured against its castle). Every key is needed, in world units but the last: `reveal_radius`, how far across the ground a cube is seen (22); `eye_height`, how far above the feet sight lines start (5); `cell_pullback`, how far short of a cube's middle a sight line stops, so it ends on the face turned to the hero rather than inside the wall the cube holds (5.5); `band_below` and `band_above`, the storey the hero is on, below and above the feet, as far up and down as a cube is seen (2 and 11); and `completion_percent`, from 1 to 100, the share of the cubes holding walls seen past which the whole map shows (75). The distances run from 0 to 1000 |
| `[features.flame]` | The flames missions place: `torch_sound`, the sound a torch plays while it draws its corona, without its pitch (Nocturne's, BW1's and BW2's `torch.wav`, BW3's `env-torch.wav`; the default is `torch.wav`) |
| `[features.smoke]` | The smoke of shots and put-out flames: `opacity`, how solid a puff starts, from 0 to 65535 (Nocturne's, BW1's and BW2's 0xffff, the default; BW3's 0x4000) |
| `[features.bullet_holes]` | The holes bullets leave: `on_level_ground`, whether floors and ceilings take them as walls do (BW3's; the others' and the default are walls alone), `opacity`, how solid they are, from 0 to 65535 (Nocturne's 0xffff, the default; BW1's to BW3's 0x8000), and `tinted_by_backdrop`, whether those in the set take the colour of the backdrop behind them (Nocturne's, the default) or stay white (BW1's to BW3's) |
| `[features.blood]` | The blood: `ichor_colour`, the colour of the blood that isn't red, as red, green and blue from 0 to 65535 (Nocturne's, BW1's and BW3's green `[0, 0x7f80, 0]`, the default; BW2's pale violet `[0x9000, 0x9a80, 0xb100]`), and `splat_opacity`, how solid a splat of any blood is, from 0 to 65535 (Nocturne's, BW1's and BW3's 0xffff, the default; BW2's 0x8000) |
| `[features.walk_timeout]` | When scripted walks give up. A walk to anything but a character is given `seconds_per_unit` for its distance, no fewer than `least_seconds` nor more than `most_seconds`, and its walker is then put where it was going (BW1 to BW3: 0.5, 5 and 60). The three go together; without them a walk never gives up. A turn on the spot ends after `turn_seconds` (BW3: 2), and never without it. Each is more than 0. Nocturne has no such table, and an empty one turns off a game's |
| `[features.finished_act]` | The end of an act a script ends with `finishedAct()` or `rollCredits()`, once the missions are over: `act_stats`, the id of the `[menu.act_stats.<id>]` layout the game's stats so far show in until a key (every game's `total`; BW2's over `test_logo`). After `finishedAct()` the stats show. After `rollCredits()`, in order: "To be continued..." when the table has a `[features.finished_act.to_be_continued]` table, for its `seconds` (more than 0, at most 60), centred on the screen in the layout's font, colours and scale (Nocturne's 5); the credits; then the stats when `stats_after_credits = true` (BW2's and BW3's). Both need `act_stats`. Without the table, or with a layout no package has, the act's time and body count are still added to the game's but nothing shows |

### `sets`: what each set is in the game's terms

A set's file is the level designer's: its geometry, places, speeds and sounds (`docs/formats/set.md`).
What the set means to the game, whatever its geometry, is here, in a table named by the set
file's stem in any case, `[sets.hq]` for `HQ.SET`; `[sets.default]` is for the sets without
their own.

| Key | What it sets |
|---|---|
| `act_stats` | When a mission that ends in the set chains to another: the id of the `[menu.act_stats.<id>]` layout the act's stats show in as the next one loads, or `false` for a place missions start from, as Nocturne's headquarters is (the original checked for its geometry, `hq.geo`): no stats, the next mission loading behind its loading screen's second picture and going straight on |

```toml
[sets.default]
act_stats = "standard"

[sets.hq]
act_stats = false
```

Nocturne's headquarters starts missions; BW1's, HQBW, shows the stats as its game did, since
the original's check names Nocturne's geometry. BW2 has no sets: after every set it loads and
waits as any other but shows no stats, and doesn't add each act's time and kills to the game's. A
layout no package has shows no stats, and is noted.

### `weapons`: the weapons the game knows

Each `[[weapons.weapon]]` is one weapon, by an `id` of its own; a later package's weapon of the
same id replaces it, so a package can change one weapon or add another of an existing class:

```toml
[[weapons.weapon]]
id = "colonel_sidearm"   # any unique id
class = "CGun"           # the weapon class, or one it derives from
model = "colt.kfm"       # optional: only a weapon of this model
actor = "Sidearm"        # optional: only a weapon actor of this name
counted = false          # optional: its panel shows no count (shown when none says)
names_rounds = true      # optional: its description names the rounds it loads (not when none says)
damage_min = 10          # optional, both or neither: what each hit takes,
damage_max = 15          #   drawn between the two
dismember_chance = 0.15  # optional: from 0 to 1, that a hit takes off a limb
seconds_between_shots = 0.333  # optional: before it can fire again
harmless_blanks = false  # optional: blanks do no damage (they do when none says)
```

The five from `damage_min` on are a `CGun`'s; its values above are the ones it has when no weapon
gives them, which are Nocturne's.

An actor is each weapon whose class it is of and whose model and name, where given, it has, in
either case. Each value it takes comes from the most specific of them that gives it: a weapon
naming the actor first, then one naming its model, then the one of the nearest class. So a hero's
own weapon, like the sidearm above, only says what differs from the weapon of its model.

A weapon's `name` and `description` show where the language's `itemlist.txt` has no row for its
model; a weapon naming its actor is that actor's own, and its text comes ahead of the item
list's.

Each game's manifest lists the weapons it can hold, by its missions or its cheats: Nocturne's
pistols and long guns name their rounds and its melee weapons, the Baron's and the shovel show no
count; BW1's add the rifle, and its flashlight shows no count; BW2's are the revolver, the sword
and the axe. The original also grouped weapons by the weapon key that cycles them, which comes
with weapon selection.

### `controls`

| Key | What it sets |
|---|---|
| `[controls]` | The control modes the Control line steps through (`keyboard`, `keyboard_mouse`, `gamepad`), each with its label, aim and default codes per action, and the bindings page's rows, which the F1 keys help lists too, by a row's `help` where its name there differs. The actions and hotkeys are the engine's, the Blair Witch games' own included: compass, field notes, quick turn, SPS, drop, action and voodoo doll |

### `looks`

| Key | What it sets |
|---|---|
| `[looks.iris]` | The iris scenes fade in and out through: whether a session opens on it (`opens_session`: BW2's doesn't) and how many frames it starts black (`black_frames`: Nocturne's 1, BW1's and BW3's 3) |
| `[[looks.font]]` | Each bitmap font by role (`medium`, `tiny`, `theme`, `small_editor`, `console`, `micro`), or of the game's own under any other id: its sheet, spacing, character offsets, shadow and OS font size. A mod's font replaces the one with its id |
| `[looks.list]`, `[looks.dialog]` | How pick lists, dialog windows, prompts, the progress bar, scroll bars and buttons look |

### `stories`: loading and the stories

| Key | What it sets |
|---|---|
| `[[stories.loading]]` | Loading screens: each picture, with its moon placement and tint or its icon |
| `[stories.loading_indicator]` | An optional `min_seconds` (0 to 60) keeps a level's loading screen up at least that long, so a quick load doesn't flash by; the shipped games have 3 |
| `[stories.loading_indicator.moon]` | The loading moon's model, glow, windows, light and status line |
| `[stories.loading_indicator.progress_bar]` | The loading bar's size and colours, and its status line's box, font and colour |
| `[stories.loading_indicator.icon]` | How the loading picture's icon fades in; each picture version's `icon = { picture, x, y, width, height }` places it on that version's art |
| `[stories.select.story_list]`, `[stories.select.direct_start]` | How START picks a story and its difficulty, or starts the first story at once |
| `[[stories.story]]`, `[[stories.story.chapter]]` | The episodes, their chapters and missions, and unlock codes |

### `text`

| Key | What it sets |
|---|---|
| `[text.labels]` | The menus' text by id (`main_play = "P L A Y"`), before translation. Every game lists every id; a mod can change one |
| `[text.translation.<lang>]` | Text translations, picked by `language=` in `nocturne.ini` |

A localised release's message file only translates its own game's text. The enhanced game's
text is translated by `translations/<game>/<region>/msglist.txt`, keyed by English like the
message file, for the releases whose message files its `shipped.txt` names by hash.

## The Blair Witch games

Blair Witch Volume 1, 2 and 3 were built on the Nocturne engine. The goal is for each to run as
a package with its own release entry, front end and game code.

Done so far:

- All three binaries are in the Ghidra project beside `nocedit.exe` and `nocturne.exe`, with
  their strings, functions, class records and translation units recovered.
- 60–67% of each game's functions match `nocedit.exe` function for function, and Volume 1
  matches Volumes 2 and 3 at 72–75%. Roughly 1,100–1,300 functions per game are named from
  those matches.
- The units each game added are identified, for example `fldnotes`, `mini3d`, `bmppuzzl` and
  `carved`, plus `shadow` in Volume 2 and `prye`, `tawiscara` and `zombiepriest` in Volume 3.
- Each game's retail install is a file in `recreation/data/releases/`: its PODs, its executables
  and DLLs, and the loose data the game reads.
- Each game's front end runs from its `data/games/` file: its title backdrop, menus, fonts,
  controls, loading screens and indicator, credits and story select, all drawn by the
  recreation. The differences between the games are keys in the manifest, not code. See the
  [screenshots](../screenshots/README.md).
- Each game's own actions, such as the compass and field notes, can be bound on its controls
  page.

Still to do:

- Structs, enums and typedefs the games use without class records. They hold back about 400–480
  signatures per game.
- Decompiling each game's own units and porting them into the recreation, selected by the data
  that reaches them. Until then, starting a story stops where the recreation's port does, as
  it does for Nocturne.

Progress per binary is on the [progress page](progress.md).

## Other mods

Anything that fits the package model works the same way: a new episode, replaced assets, a
translation, or a whole new game on the engine. Still open:

- Loading a missing package's save should fail with a message.
- Netplay should check that both sides have the same load order.
- Load notes should be shown to players, not only written to the developer log.
- The 100-POD limit.
