# Authenticity flags

This is not a byte-for-byte matching decompilation, but it is a *faithful* one: where the
project deviates from what the shipped binary does, the deviation is deliberate, documented and
switchable. That is what `NOCTURNE_AUTHENTIC_*` is for.

**Most of this page is temporary.** The enhancements, bug fixes and additions gated here are
moving to the [recreation](project-structure.md#recreation), which is where the enhanced game will
come from. Once it is finished they leave the decompilation. What remains will be the minimal shim
needed to play the original, vanilla game on a modern system: roughly the `host` flags below,
where Win32 and DirectDraw behaviour can't be reproduced, and the choice of which binary to
present as.

All of them live in
[`shims/config/shim_config_authentic.h`](../annotations/nocedit.exe/pseudocode/shims/config/shim_config_authentic.h),
which opens with a table of every flag, its default and its kind. That table is the index; the
doc comment beside each flag is the authority, and it explains *why*.

## The convention

```
1 = shipped behaviour, bugs included
0 = the alternative
```

Most flags default to `0`. Two default to `1` — `FORMAT_STRINGS` and `SAVE` — and each says in
its doc comment why the shipped answer is the one worth having.

Flip any of them on the configure line:

```sh
cmake --preset exe-linux-asan-x86_64 -DNOCTURNE_AUTHENTIC_HUD_SCALE=1
```

`cmake/authenticity.cmake` forwards every `NOCTURNE_AUTHENTIC_*` and `NOCTURNE_EDITOR_BUILD` set that way
into the compile definitions of the whole build, and prints what it forwarded. Clear one again
with `-UNOCTURNE_AUTHENTIC_HUD_SCALE` to fall back to the header's default.

They are global on purpose: `shim_config.h` reaches every translation unit through `nocturne.h`,
so a toggle that reached only some targets would leave two halves of the build disagreeing about
what the game does. Changing one is therefore a full rebuild.

Each flag carries a doc comment stating what the original did, what the alternative does, and —
importantly — the evidence. Several cite the exact instruction that proves the shipped
behaviour, so the claim can be rechecked rather than trusted.

`NOCTURNE_EDITOR_BUILD` is the one flag in that file without the `AUTHENTIC_` prefix. Its axis
is *which binary* — `1` is nocedit.exe, `0` is nocturne.exe — so neither value is less faithful
than the other. It lives there because it is read the same way and belongs in the same list.

## How a gate is written

Both paths stay visible in the source, at the call site:

```c
#if NOCTURNE_AUTHENTIC_HUD_SCALE
    iVar7 = engine_font_cpp_CBitFont_getTextWidth_FUN_004cfe80(this_ptr_00, *text);
#else
    iVar7 = nocturne_ui_text_width(this_ptr_00, *text, ui_scale);
#endif
```

Not hidden inside a helper that silently returns the shipped value — a reader of the `.keep`
must be able to see what the binary did without opening another file.

When a function has several gated sites, hoist the decision to one variable near the top rather
than repeating the `#if` at every call:

```c
#if !NOCTURNE_AUTHENTIC_HUD_SCALE
  int ui_scale;

  ui_scale = nocturne_ui_scale();
#endif
```

Before adding a flag, check whether an existing one already covers the behaviour — extend its
doc comment rather than minting a near-duplicate. A flag earns its place by being something
somebody would want to set on its own; two flags nobody would ever set differently are one
flag.

## What is gated

99 toggles. The kinds below are the same ones the header's table names, and a flag's kind is the
honest reason its default is what it is.

**`host` — the shipped behaviour depends on Win32 + DirectDraw and cannot be reproduced**

| Flag | Off |
|---|---|
| `FORMAT_STRINGS` | pointers print at their native width on 64-bit *(defaults on)* |
| `WINDOWS` | the game keeps running unfocused and the window stays put |
| `UI_CURSOR_WARP` | no `SetCursorPos` warping; the cursor moves freely |
| `SOUND_DEVICE` | the Sound Options Device line names the host audio API SDL opened |
| `RENDERER_DLL` | a compiled-in renderer loads without a file on disk |
| `HEAP_REPORT` | the memory line reports the host allocator, since the Watcom heap it walks is not there |
| `SOUND_ERROR_LOG` | sound error and missing-wav reports are written to `sounderr.txt` and `missingwavs.txt` in the game directory, since the network share they were written to is not there, and a "no free buffers" console line names the sound and what holds the buffers |

**`defect` — the shipped binary is wrong, and the doc comment carries the instruction that proves it**

"The shipped binary" here means **nocedit.exe**, the editor build of the game, where the
decompilation started. Each defect was found and proved there. Retail nocturne.exe is a
separate build, and its function bodies are still being decompiled, so most of these have
not yet been checked against it. Where a doc comment does settle it:

- **nocedit.exe only:** `MIRROR_CULL` and `MIRROR_PROJECTION`. Retail has no camera swap in its
  visibility test and pushes no viewport around its mirror pass, so `0` there is also what retail
  does.
- **Both binaries:** `MIRROR_DEPTH_WINDOW` and `ENVMAP_OVERLAY`.

A defect that turns out to be nocedit-only is still gated, since `1` means "as nocedit.exe
shipped", but it is not a bug in the retail game.

| Flag | Off |
|---|---|
| `MIRROR_CULL` | actors appear in mirrors |
| `MIRROR_PROJECTION` | a mirror pass leaves the scene camera as it found it, so nothing after it is drawn at the wrong field of view |
| `MIRROR_DEPTH_WINDOW` | a mirror that reaches past the edge of the screen opens its depth window to a real depth at every corner |
| `IRIS_FADE` | an opening iris no longer teleports part-way through |
| `DEATH_FADE_SKIP` | ESC no longer cuts the closing death iris short and jumps to Game Over |
| `ENVMAP_OVERLAY` | a reflection comes out whole rather than speckled |
| `MENU_LIGHTING` | the menu's moon puts back the lighting it found |
| `MENU_BAT_WRAP` | a menu bat does not flash across the moon as its path wraps |
| `PLATFORM_LOOP_RETURN` | the train's passing scenery (the telephone pole and the windmill) is not drawn sweeping back past the camera as it returns to its start |
| `WALK_ARRIVE` | a cutscene character walked onto a spot steps onto it instead of circling it, which it does for longer the higher the frame rate |
| `CAMERA_SHAKE_TRACE` | the shake trace prints its value and a newline |
| `FOG_PLANE_SCALE` | fog covers the view at modes whose camera grid is not 320 wide |
| `BACKDROP_FILTER` | a backdrop rescaled to the camera framebuffer keeps its own brightness |
| `FLASHLIGHT_DRAW` | in the HQ missions neither the draw nor the flashlight key brings the weapon out; elsewhere the flashlight key draws it as shipped |
| `MODAL_FIT` | a modal too wide for the screen is clamped rather than pushed off both edges |
| `BURN_BONE_COUNT` | a burning character can reach fully-burned and die instead of burning forever |
| `BURN_LOOP_SOUND` | the on-fire crackle stops when the fire does |
| `SUCCUBUS` | an explosion blows the succubus apart instead of leaving her unharmed, and her voice stops when she dies or no hero is in range |
| `DESTROYED_HERO` | a hero blown or torn apart is drawn as his parts instead of hanging frozen and whole where he died |
| `GOD_MODE_FALL` | god mode survives a lethal-height fall |
| `FATAL_FALL_HEAL` | a fall that was already fatal does not spend a health item to no effect |
| `STREAM_LENGTH` | a streamed MP3 ends where the sample actually ends |
| `ACTOR_DELETE` | references to a deleted actor are cleared before the memory is freed |
| `HERO_WEAPON` | each hero class starts holding what it can actually use |
| `HERO_ACTIONS` | the other eight classes can interact, escape a grab and use health items |
| `CHAPTER_SELECT` | START offers the chapter lists whether or not pod.ini is present |
| `FRIENDLY_FIRE` | heroes cannot damage each other in a network game |
| `MELEE_PICKUP` | a melee weapon you already carry does not fill a second inventory slot |
| `ELEPHANT_GUN_SHELL` | the elephant gun ejects a shell and cocks after a shot, as the shotgun does |
| `HELD_WEAPON_STATE` | Gabriella's tommy gun sounds like the Stranger's instead of a muffled restart each shot, and the Baron is not re-attached to her every frame |
| `ITEM_NAMES` | a new actor is never named after an item a hero carries, so a save holds no duplicate names |
| `SHADOW_DEPTH_READ` | the shadow-pass depth test reads the 16-bit value the span writer actually wrote |
| `BODY_PART_BAKE` | a settled body part stays on screen until a background bake draws it, instead of vanishing under a light |
| `MOTION_TWEEN_INIT` | a new animation controller starts with no stale transition to reverse |
| `HW_SFX_FALLOFF` | hardware-mixed positional sounds fall off as the software mixer's do |
| `CUE_RETRIGGER` | a script music cue does not stack copies of itself while it plays, as ACT1's river drowning did |
| `SCRIPT_QUIRKS` | listed defects in the shipped mission scripts are corrected as they run: a hero falling off the train comes apart instead of vanishing, and the gas room's lines take the speaking hero's name |
| `STATE_BLEND_WEIGHT` | a motion tweening into its own state keeps the state's full weight, so a drowned Stranger with his guns out no longer flashes upright with his aim beams on each loop |
| `GOGGLES_OFF_FRAME` | a cutscene that switches the goggles off draws its first frame instead of presenting the untextured background bake |
| `GOGGLES_CAMERA_HOLD` | a script's timed camera hold (a scare cut such as CASTLE1's ghoul spook) runs out while the goggles are on, instead of cutting the view away when they next come off |
| `LIGHT_FILTER_LOAD` | the HQ projector keeps the briefing slides its script added when a save is loaded, instead of showing one image throughout |
| `LOAD_WALK` | a character saved part way through a scripted walk walks on to where it was sent when the save loads, or stands if the save doesn't say, instead of walking forward for ever (the Colonel after HQ-ACT1's intro) |
| `LINE_STEP` | a nearly level 2D line steps evenly along its length, instead of leaving a stray dot at its end that comes and goes as the automap is panned, and one cut at the map's edge keeps its steps instead of wavering as it slides |
| `HELPER_DEATH` | when a companion the mission needs dies, the hero is held still through the death sequence and the game ends on the Game Over menu instead of dropping to the main menu |
| `PAUSE_SOUND` | the pause menu holds every sound where it is, so Return, Save or a visit to Options carries on mid-line and mid-song, even across a switch of mixing, rate or device, instead of killing them all and restarting only the ambience and the music from the top |
| `LIGHT_OUTLINE` | a beam or lamp whose edge passes within a foot of the camera leaves no sharp-cornered dark patch on the ground |
| `CLIPPED_FACING` | a wall or floor triangle at the edge of a light's view stays in its shadow map, so triangle-shaped shadows no longer blink on and off as the light sways |
| `INPUT_REPEAT` | holding fire on an empty weapon clicks at a rate rather than every frame |
| `TEXT_RENDER_ALPHA` | 2D text blends at its own alpha, not the last pass's leftover |
| `BOTTOMLESS_FALL` | a fall out of the world kills at once, rather than on whatever geometry it happens to strike |
| `CLOTH` | character cloth comes to rest against the body instead of bouncing and circling round it, stays outside the body instead of sinking into it or showing it through, doesn't jolt when its character comes back into view, is warped or is placed by a skipped cutscene, or fall into place the first time it is seen, and moves the same at any frame rate instead of swinging more the faster the game runs |
| `FILE_TIME` | a file written while daylight saving is in force is dated with its own hour |
| `MISSING_INI` | an install with no `system\nocturne.ini` (v1.00.47's cabinets have none; its installer's script wrote it) is given the installer's own file instead of quitting with "Please copy Nocturne to your hard drive" |
| `MENU_FONT` | menus use one dialog font from the first launch, not only after a mission, chosen on Graphics Options (Menu text: Large/Small) |

**`choice` — the shipped binary is not wrong; we prefer something else**

| Flag | Off |
|---|---|
| `PICKUP_WIELDS` | a weapon picked up is never drawn without the player asking |
| `OPTIONS_RESUMES_GAME` | leaving Options returns to the pause menu, simulation held |
| `CONFIRM_PROMPTS` | no bracketed hotkey letters, and a short form when the long one will not fit |
| `SAVE` | saves are written as readable plain text *(defaults on, i.e. compressed)* |
| `BUILD_STAMP` | the console banner carries this build's date and version, not Terminal Reality's |
| `ENEMY_RETAIN` | an enemy drops a victim it can neither see nor path to, instead of tracking them through floors |

**`addition` — neither binary did this**

| Flag | Off |
|---|---|
| `AUTOMAP` | a bindable Doom-style map that fills in as you explore |
| `HOTKEYS` | F1's quick help lists every key; F4 saves a PNG screenshot, F7 shows the frame rate and F8 turns logging on or off, for everyone; Alt+M is a developer key; Ctrl+E says when edit mode changes, Ctrl+H's lights come back, and Alt+M's motion debug and Ctrl+V's director view show under the hardware renderer, Alt+M's over the characters at any resolution; every debug view on the cheats' Debug page has a developer key (Ctrl+W, Ctrl+Z, Alt+M, Ctrl+V, Ctrl+P, Ctrl+L, Ctrl+N, Ctrl+U, Ctrl+O) that keeps its line in step |
| `GOGGLE_LOOK` | the goggle view looks up and down with empty hands, not only with a gun drawn, and for every hero rather than only the Stranger; every hero's goggle view is held level as the Stranger's is, rather than swaying with the head's animation |
| `HERO_LOOK_AIM` | Scat's aim follows look input under auto-aim until a target takes it, as the Stranger's does |
| `SAVE_SLOTS` | saves are picked from a slot list instead of typed |
| `AUTOSAVE` | `AUTO.NOC` is written when a cutscene ends and when a mission starts, and the single-player submenu offers Continue |
| `SET_STATE` | a save keeps each camera's ambient light and group, as the recreation's do, and one whose set state is version 2 or 3 loads instead of ending the game with "Set saveState info is invalid version 3" |
| `SAVE_FORMAT` | saves are written as `.nsav`, the recreation's format, and either game loads the other's; a `.noc` still loads and is never written over. Retail can't read a `.nsav`: `--export-save <path>` writes it out as a `.noc` |
| `GAMEPAD` | SDL's game-controller layer instead of 1999's joyGetPos |
| `WINDOW_MESSAGES` | the window proc sees a mouse wheel |
| `TEXT_PROMPTS` | a text prompt brings up the platform's own keyboard, where it has one |
| `MESSAGE_LISTS` | a localised release translates the shims' own text too, from `translations/nocturne/<region>/msglist.txt` merged after its own msglist.txt |
| `CHEAT_MENU` | a CHEATS entry on Options, and WARPS on the pause menu |
| `HUD_SCALE` | HUD bitmaps, text and the goggles scale with the framebuffer |
| `HUD` | the in-game HUD is shim code laid out in boxes inside the scene's picture: the inventory panels drawn over the finished scene with their text on them at any size, the pickup help under the top letterbox, the death banner clear of the message line and the Game Over dialog, and letterbox bars that keep their proportion on a wider screen |
| `STATUS_BAR_WIDTH` | another player's or a companion's status bar is as long as its maximum health, 100 being the shipped width |
| `PUSH_SOUND` | a pushed box scrapes on every shove of a long push, not only the first |
| `MENU` | the front end's screens are shim pages carrying every menu addition: titles below the logo, a Gameplay page beside Graphic Options, PLAY and MULTIPLAYER, window mode, the resolution table applied at once with 16:9 modes and a 4:3 mode at each of their heights up to 3840x2160, widescreen pillarbox or pan-and-scan, a choice of upscaling filters (FSR, Lanczos, GSR, NIS, xBR), FXAA anti-aliasing, a frame limit, system text, Movie Vol, Reverb, the gamepad's tuning, tank or camera movement, moving a pan-and-scan shot up and down, bindings that follow the control type, and the build's version in the corner |
| `CONSOLE` | the console fills the window and keeps scrollback |
| `DEBUG_WINDOW` | the script and light debug views open in a resizable window of their own, and the game's camera keeps the whole screen |
| `ATTRACT_MOVIES` | the menu cycles NOC1..NOC4 after its splash music |
| `ENVMAP_SHADING` | reflections are shaded per pixel rather than flat per facet |
| `SHADOW_FILTER` | shadow edges are soft, sloping ground no longer shades itself in stripes, and the flashlight fades off ground it grazes instead of flicking on and off |
| `LIGHT_BEAM` | the flashlight's beam is a smooth glow when it points toward the camera, not a stack of visible steps (hardware rendering) |
| `NETPLAY` | netplay is reachable, with its fixes |
| `NET_CONFIG` | network parameters come from `system/netplay.ini` |
| `RNG` | every draw goes through the sim/cosmetic funnel |
| `WALK_TURN` | a scripted walk slows to turn instead of arcing into doorframes |
| `WALK_UNPIN` | a cutscene character pinned on a doorframe or wall sidesteps off it, and after a few tries is put where it was walking to, so the scene does not wait on it forever |
| `MOUSE_CAPTURE` | the focused window holds the mouse pointer and reads only its movement, so it cannot leave the window and macOS does not take mouse-look for a shake and draw its giant pointer; Control Options' Mouse capture line holds it in game (the default), always, or never |

**`binary` — which of the two binaries this build is**

| Flag | Off |
|---|---|
| `EDITOR_BUILD` | the build presents as retail nocturne.exe — the default |
| `D3D_OPTIONS` | hardware acceleration can be turned on |

`D3D_OPTIONS` is deliberately not part of `EDITOR_BUILD`: the editor holds acceleration off from
four places, so folding it in would leave an editor build unable to render an accelerated frame.

## Keeping the list honest

`scripts/Python/check_authentic_flags.py` checks six things, each because one of them got
through review once, and `tests/unit/meta/test_authentic_flags.py` runs it on the tree with the
rest of the Python suite:

1. every flag has at least one gate site outside `config/`
2. every flag referenced in the tree is defined in the header
3. flags gated inside another flag's gate are reported for review — sometimes correct, sometimes
   a flag that is dead at its own default
4. this document names exactly the header's flags, and the header's index table matches its
   `#define`s
5. every doc comment has a `1:` line, a `0:` line and an override line
6. this document's count of flags is the header's, and `docs/releasing.md` shows what a vanilla
   build makes of the index table: how many flags it sets, and which `host` flags it leaves

Reviewed exemptions live in `scripts/Python/check_authentic_flags_skip.txt`, each with the
reason it is one.

```sh
python3 scripts/Python/check_authentic_flags.py
```

## When not to gate

A `.keep` that fixes a **decompiler artifact** — a wrong type, a dropped store, an unrolled
`memcpy`, a phantom cast — is not a deviation and needs no flag. The shipped binary did the
right thing; only Ghidra's rendering of it was wrong. Gates are for places where the shipped
binary's own behaviour is being changed.
