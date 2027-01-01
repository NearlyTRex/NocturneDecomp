#pragma once

// =============================================================================
// SHIM CONFIG — AUTHENTICITY TOGGLES
// =============================================================================
//
// Every NOCTURNE_AUTHENTIC_* flag in the build, whatever subsystem it touches.
// Each one answers the same question: does this build do what nocedit.exe did,
// or the thing we decided was better? 1 is always the shipped answer, so setting
// every flag here to 1 gives maximum fidelity to the binary.
//
// They are gathered by that question rather than by subsystem deliberately, so
// the fidelity of a build can be read and changed as one list. A feature's
// remaining knobs — the ones with no authentic answer, because the feature is an
// addition — live with that feature instead: see shim_config_netplay.h,
// shim_config_video.h, shim_config_media.h, shim_config_input.h and
// shim_config_debug.h.
//
// NOCTURNE_EDITOR_BUILD is the one flag here that is not an AUTHENTIC_ flag. Its
// axis is which binary rather than shipped-versus-improved, so neither of its
// values is less faithful than the other; it lives here because it is read the
// same way and belongs in the same list.
//
// Included from shim_config.h, which is what nocturne.h reaches.
//
// -----------------------------------------------------------------------------
// THE LIST
// -----------------------------------------------------------------------------
//
// Five kinds of deviation, which is what the "why" column names. A flag's kind
// is the honest reason its default is what it is:
//
//   host      the shipped behaviour depends on Win32 + DirectDraw and cannot be
//             reproduced on SDL/Linux at all
//   defect    the shipped binary is wrong, and the flag's doc comment carries
//             the instruction that proves it
//   choice    the shipped binary is not wrong; we prefer something else
//   addition  neither binary did this
//   binary    which of the two binaries this build is
//
// scripts/Python/check_authentic_flags.py checks this table against the
// #defines below, so a row that disagrees with its flag is a failing build
// rather than a stale comment.
//
// | Flag | Default | Why | What 0 does |
// | --- | --- | --- | --- |
// | `NOCTURNE_AUTHENTIC_FORMAT_STRINGS` | 1 | host | prints pointers at their native width on 64-bit |
// | `NOCTURNE_AUTHENTIC_WINDOWS` | 0 | host | keeps running unfocused; the window stays put |
// | `NOCTURNE_AUTHENTIC_UI_CURSOR_WARP` | 0 | host | no SetCursorPos warping; the cursor moves freely |
// | `NOCTURNE_AUTHENTIC_SOUND_DEVICE` | 0 | host | the Device line names the host audio API SDL opened |
// | `NOCTURNE_AUTHENTIC_RENDERER_DLL` | 0 | host | a compiled-in renderer loads without a file on disk |
// | `NOCTURNE_AUTHENTIC_HEAP_REPORT` | 0 | host | the memory line reports the host allocator, not an unwalkable heap |
// | `NOCTURNE_AUTHENTIC_SOUND_ERROR_LOG` | 0 | host | sound error and missing-wav reports go to local files, not a studio share |
// | `NOCTURNE_AUTHENTIC_MIRROR_CULL` | 0 | defect | actors appear in mirrors |
// | `NOCTURNE_AUTHENTIC_MIRROR_PROJECTION` | 0 | defect | accelerated geometry lines up with the backdrop |
// | `NOCTURNE_AUTHENTIC_MIRROR_DEPTH_WINDOW` | 0 | defect | a part-off-screen mirror opens its depth window to a real depth |
// | `NOCTURNE_AUTHENTIC_IRIS_FADE` | 0 | defect | an opening iris no longer teleports mid-growth |
// | `NOCTURNE_AUTHENTIC_DEATH_FADE_SKIP` | 0 | defect | ESC no longer cuts the closing death iris short |
// | `NOCTURNE_AUTHENTIC_ENVMAP_OVERLAY` | 0 | defect | a reflection comes out whole rather than speckled |
// | `NOCTURNE_AUTHENTIC_MENU_LIGHTING` | 0 | defect | the menu's moon puts back the lighting it found |
// | `NOCTURNE_AUTHENTIC_MENU_BAT_WRAP` | 0 | defect | a menu bat does not flash across the moon as its path wraps |
// | `NOCTURNE_AUTHENTIC_PLATFORM_LOOP_RETURN` | 0 | defect | a looping platform is not drawn sweeping back to its start |
// | `NOCTURNE_AUTHENTIC_WALK_ARRIVE` | 0 | defect | a scripted walk arrives instead of circling its target at a high frame rate |
// | `NOCTURNE_AUTHENTIC_CAMERA_SHAKE_TRACE` | 0 | defect | the shake trace prints its value and a newline |
// | `NOCTURNE_AUTHENTIC_FOG_PLANE_SCALE` | 0 | defect | the fog plane is resampled onto the camera grid, not cropped to it |
// | `NOCTURNE_AUTHENTIC_BACKDROP_FILTER` | 0 | defect | a rescaled backdrop keeps its own brightness |
// | `NOCTURNE_AUTHENTIC_FLASHLIGHT_DRAW` | 0 | defect | at HQ neither the draw nor the flashlight key brings the weapon out |
// | `NOCTURNE_AUTHENTIC_MODAL_FIT` | 0 | defect | a modal too wide for the screen is clamped, not pushed off both edges |
// | `NOCTURNE_AUTHENTIC_BURN_BONE_COUNT` | 0 | defect | a burning character can reach fully-burned and die |
// | `NOCTURNE_AUTHENTIC_BURN_LOOP_SOUND` | 0 | defect | the on-fire loop stops when the fire does |
// | `NOCTURNE_AUTHENTIC_SUCCUBUS` | 0 | defect | an explosion can kill the succubus, and her voice stops when she dies or is out of range |
// | `NOCTURNE_AUTHENTIC_DESTROYED_HERO` | 0 | defect | a hero blown or torn apart is drawn as his parts, not frozen whole |
// | `NOCTURNE_AUTHENTIC_GOD_MODE_FALL` | 0 | defect | god mode survives a lethal-height fall |
// | `NOCTURNE_AUTHENTIC_FATAL_FALL_HEAL` | 0 | defect | an already-fatal fall does not spend a health item |
// | `NOCTURNE_AUTHENTIC_STREAM_LENGTH` | 0 | defect | a streamed MP3 ends where the sample actually ends |
// | `NOCTURNE_AUTHENTIC_ACTOR_DELETE` | 0 | defect | references are cleared before the memory is freed |
// | `NOCTURNE_AUTHENTIC_HERO_WEAPON` | 0 | defect | each hero class starts with, and only holds, what it can actually use |
// | `NOCTURNE_AUTHENTIC_HERO_ACTIONS` | 0 | defect | the other eight classes can interact, escape a grab and use health items |
// | `NOCTURNE_AUTHENTIC_INPUT_REPEAT` | 0 | defect | an empty weapon's click repeats at a rate, not every frame |
// | `NOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA` | 0 | defect | 2D text blends at its own alpha, not the last pass's leftover |
// | `NOCTURNE_AUTHENTIC_BOTTOMLESS_FALL` | 0 | defect | a fall out of the world kills at once, not on chance geometry |
// | `NOCTURNE_AUTHENTIC_CLOTH` | 0 | defect | cloth comes to rest against the body, outside it, at any frame rate |
// | `NOCTURNE_AUTHENTIC_FILE_TIME` | 0 | defect | a file written under daylight saving is dated its own hour |
// | `NOCTURNE_AUTHENTIC_MISSING_INI` | 0 | defect | an install with no nocturne.ini is given the installer's instead of quitting |
// | `NOCTURNE_AUTHENTIC_MENU_FONT` | 0 | defect | menus use the game's dialog font from the first launch |
// | `NOCTURNE_AUTHENTIC_CHAPTER_SELECT` | 0 | defect | START offers the chapter lists, pod.ini or no pod.ini |
// | `NOCTURNE_AUTHENTIC_FRIENDLY_FIRE` | 0 | defect | heroes cannot damage each other in a network game |
// | `NOCTURNE_AUTHENTIC_MELEE_PICKUP` | 0 | defect | a melee weapon already held does not take a second slot |
// | `NOCTURNE_AUTHENTIC_ELEPHANT_GUN_SHELL` | 0 | defect | the elephant gun ejects a shell after a shot, as the shotgun does |
// | `NOCTURNE_AUTHENTIC_HELD_WEAPON_STATE` | 0 | defect | Gabriella's tommy gun keeps its firing loop; her weapon state is set only when it changes |
// | `NOCTURNE_AUTHENTIC_ITEM_NAMES` | 0 | defect | a new actor is never named after an item a hero carries |
// | `NOCTURNE_AUTHENTIC_SHADOW_DEPTH_READ` | 0 | defect | the shadow-pass depth test reads the width it was written at |
// | `NOCTURNE_AUTHENTIC_BODY_PART_BAKE` | 0 | defect | a settled body part goes into the background only through a background bake |
// | `NOCTURNE_AUTHENTIC_MOTION_TWEEN_INIT` | 0 | defect | a new animation controller starts with no stale transition to reverse |
// | `NOCTURNE_AUTHENTIC_HW_SFX_FALLOFF` | 0 | defect | hardware-mixed positional sounds fall off as the software mixer's do |
// | `NOCTURNE_AUTHENTIC_CUE_RETRIGGER` | 0 | defect | a script music cue does not stack copies of itself while it plays |
// | `NOCTURNE_AUTHENTIC_SCRIPT_QUIRKS` | 0 | defect | listed defects in the shipped mission scripts are corrected as they run |
// | `NOCTURNE_AUTHENTIC_STATE_BLEND_WEIGHT` | 0 | defect | a motion tweening into its own state keeps the state's full weight |
// | `NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME` | 0 | defect | a cutscene that switches the goggles off does not flash the untextured room |
// | `NOCTURNE_AUTHENTIC_GOGGLES_CAMERA_HOLD` | 0 | defect | a script's timed camera hold runs out while the goggles are on |
// | `NOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD` | 0 | defect | the HQ projector keeps its briefing slides after a save load |
// | `NOCTURNE_AUTHENTIC_LOAD_WALK` | 0 | defect | a character saved mid-walk walks on to where it was sent, or stands, instead of walking for ever |
// | `NOCTURNE_AUTHENTIC_LINE_STEP` | 0 | defect | a nearly level line has no stray dot at its end, and a clipped one keeps its steps |
// | `NOCTURNE_AUTHENTIC_HELPER_DEATH` | 0 | defect | a companion's death holds the hero still and ends on Game Over |
// | `NOCTURNE_AUTHENTIC_PAUSE_SOUND` | 0 | defect | pausing holds every sound where it is, dialogue and music included |
// | `NOCTURNE_AUTHENTIC_LIGHT_OUTLINE` | 0 | defect | a light whose edge passes the camera leaves no dark patch on the ground |
// | `NOCTURNE_AUTHENTIC_CLIPPED_FACING` | 0 | defect | triangle-shaped shadows do not blink on and off as a light sways |
// | `NOCTURNE_AUTHENTIC_PICKUP_WIELDS` | 0 | choice | a pickup is never drawn without the player asking |
// | `NOCTURNE_AUTHENTIC_OPTIONS_RESUMES_GAME` | 0 | choice | leaving Options returns to the pause menu |
// | `NOCTURNE_AUTHENTIC_CONFIRM_PROMPTS` | 0 | choice | no bracketed hotkey letters, and a short form when the long one will not fit |
// | `NOCTURNE_AUTHENTIC_SAVE` | 1 | choice | saves are written as readable plain text |
// | `NOCTURNE_AUTHENTIC_BUILD_STAMP` | 0 | choice | the console banner dates this build, not Terminal Reality's |
// | `NOCTURNE_AUTHENTIC_ENEMY_RETAIN` | 0 | choice | an enemy drops a victim it can neither see nor path to |
// | `NOCTURNE_AUTHENTIC_AUTOMAP` | 0 | addition | a bindable Doom-style map that fills in as you explore |
// | `NOCTURNE_AUTHENTIC_HOTKEYS` | 0 | addition | the quick help lists every key; F4 screenshot, F7 frame rate, F8 logging for everyone; the developer keys all work |
// | `NOCTURNE_AUTHENTIC_GOGGLE_LOOK` | 0 | addition | the goggle view looks up and down with empty hands, for every hero, and is held level as the Stranger's is |
// | `NOCTURNE_AUTHENTIC_HERO_LOOK_AIM` | 0 | addition | Scat's aim follows look input under auto-aim until a target takes it |
// | `NOCTURNE_AUTHENTIC_SAVE_SLOTS` | 0 | addition | saves are picked from a slot list, not typed |
// | `NOCTURNE_AUTHENTIC_AUTOSAVE` | 0 | addition | AUTO.NOC is written at a cutscene end and a mission start |
// | `NOCTURNE_AUTHENTIC_SET_STATE` | 0 | addition | a save keeps each camera's light and group, and a later set state loads |
// | `NOCTURNE_AUTHENTIC_SAVE_FORMAT` | 0 | addition | saves are .nsav, the recreation's format, and export to .noc |
// | `NOCTURNE_AUTHENTIC_GAMEPAD` | 0 | addition | SDL's game-controller layer instead of joyGetPos |
// | `NOCTURNE_AUTHENTIC_WINDOW_MESSAGES` | 0 | addition | the window proc sees a mouse wheel |
// | `NOCTURNE_AUTHENTIC_TEXT_PROMPTS` | 0 | addition | a text prompt brings up the platform's own keyboard |
// | `NOCTURNE_AUTHENTIC_MESSAGE_LISTS` | 0 | addition | a localised release translates the shims' own text too |
// | `NOCTURNE_AUTHENTIC_CHEAT_MENU` | 0 | addition | a CHEATS entry on Options, and WARPS on pause |
// | `NOCTURNE_AUTHENTIC_HUD_SCALE` | 0 | addition | the HUD scales with the framebuffer |
// | `NOCTURNE_AUTHENTIC_HUD` | 0 | addition | the in-game HUD is laid out in boxes in the scene's picture, with every HUD fix |
// | `NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH` | 0 | addition | a hero's status bar is as long as its maximum health |
// | `NOCTURNE_AUTHENTIC_PUSH_SOUND` | 0 | addition | a pushed box scrapes on every shove, not only the first |
// | `NOCTURNE_AUTHENTIC_MENU` | 0 | addition | the front end's screens are shim pages, with every menu addition |
// | `NOCTURNE_AUTHENTIC_CONSOLE` | 0 | addition | the console fills the window and keeps scrollback |
// | `NOCTURNE_AUTHENTIC_DEBUG_WINDOW` | 0 | addition | the script and light debug views open in a window of their own |
// | `NOCTURNE_AUTHENTIC_ATTRACT_MOVIES` | 0 | addition | the menu cycles NOC1..NOC4 after its music |
// | `NOCTURNE_AUTHENTIC_ENVMAP_SHADING` | 0 | addition | reflections are shaded per pixel, not per facet |
// | `NOCTURNE_AUTHENTIC_SHADOW_FILTER` | 0 | addition | shadow edges are soft, and sloping ground does not shade itself in stripes |
// | `NOCTURNE_AUTHENTIC_LIGHT_BEAM` | 0 | addition | the flashlight's beam is smooth from in front, not a stack of steps |
// | `NOCTURNE_AUTHENTIC_NETPLAY` | 0 | addition | netplay is reachable, with its fixes |
// | `NOCTURNE_AUTHENTIC_NET_CONFIG` | 0 | addition | network parameters come from system/netplay.ini |
// | `NOCTURNE_AUTHENTIC_RNG` | 0 | addition | every draw goes through the sim/cosmetic funnel |
// | `NOCTURNE_AUTHENTIC_WALK_TURN` | 0 | addition | a scripted walk slows to turn instead of arcing into doorframes |
// | `NOCTURNE_AUTHENTIC_WALK_UNPIN` | 0 | addition | a scripted walker pinned on a doorframe sidesteps, then is put on its target |
// | `NOCTURNE_AUTHENTIC_MOUSE_CAPTURE` | 0 | addition | the focused window holds the mouse pointer, as Control Options sets |
// | `NOCTURNE_EDITOR_BUILD` | 0 | binary | (default) the build presents as retail nocturne.exe |
// | `NOCTURNE_AUTHENTIC_D3D_OPTIONS` | 0 | binary | hardware acceleration can be turned on |

// =============================================================================
// A. THE HOST IS NOT WIN32 + DIRECTDRAW
// =============================================================================
//
// The shipped behaviour depends on the platform underneath it and cannot be
// reproduced here at all. 0 is not an improvement on the original so much as
// the nearest thing this machine can do.

// NOCTURNE_AUTHENTIC_FORMAT_STRINGS
//   Controls how pointer values are printed through the NOCTURNE_FMT_PTR /
//   NOCTURNE_ARG_PTR tokens (see below). The original nocedit.exe printed
//   pointers with a "%08X" field — 8 zero-padded hex digits, a 32-bit value.
//   1: authentic — reproduce the original "%08X" field exactly. On the 32-bit
//      matching build this is byte-identical and lossless. On the 64-bit build
//      the argument is narrowed to its low 32 bits so it still matches "%08X"
//      (compiles clean, but the printed address is truncated — authentic-
//      looking, lossy).
//   0: dev-friendly — print pointers at their native width so the full address
//      is visible: still "%08X" on 32-bit, but "%016lX" on 64-bit. Not
//      byte-identical to the original strings on 64-bit.
//
//   Override with -DNOCTURNE_AUTHENTIC_FORMAT_STRINGS=0 for full-width 64-bit
//   pointer diagnostics.
#ifndef NOCTURNE_AUTHENTIC_FORMAT_STRINGS
#define NOCTURNE_AUTHENTIC_FORMAT_STRINGS 1
#endif

// NOCTURNE_FMT_PTR / NOCTURNE_ARG_PTR — build-selected pointer-hex format field
// and its matching argument, resolved together so they always agree.
//
// A "%08X" pointer field baked into a keep's format literal is a hard
// -Werror,-Wformat error at 64-bit (pointer is 8 bytes, "%08X" wants 4). Rather
// than edit the authentic string literal, split the pointer field out of it and
// concatenate this token; pass the pointer through NOCTURNE_ARG_PTR:
//
//   traceMemory("debugFree(" NOCTURNE_FMT_PTR ", %s, %d)",
//               NOCTURNE_ARG_PTR(ptr), filename, line_number);
//
// The authentic text on both sides of the token is preserved verbatim, so in
// authentic mode the 32-bit reconstruction is byte-exact ("debugFree(%08X, ...)").
#include <inttypes.h>
#if NOCTURNE_AUTHENTIC_FORMAT_STRINGS || !(defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 8)
#define NOCTURNE_FMT_PTR "%08X"
#define NOCTURNE_ARG_PTR(p) ((unsigned int)(uintptr_t)(p))
#else
#define NOCTURNE_FMT_PTR "%016" PRIXPTR
#define NOCTURNE_ARG_PTR(p) ((uintptr_t)(p))
#endif

// NOCTURNE_AUTHENTIC_WINDOWS
//   1: game behaves like the original Windows binary. Main loop pauses while
//      the window is unfocused, the window auto-minimizes on deactivation,
//      thread priority drops to idle, etc. These are quirks of the original
//      DirectDraw engine that depend on Win32 + DirectDraw exclusive mode and
//      don't translate cleanly to SDL/Linux.
//   0: dev-friendly mode. Game keeps running while unfocused and the window
//      stays put. Easier to debug; keeps audio + sim ticking under inspection.
//
// Override with -DNOCTURNE_AUTHENTIC_WINDOWS=1 from CMake when you want to
// exercise the authentic behavior.
#ifndef NOCTURNE_AUTHENTIC_WINDOWS
#define NOCTURNE_AUTHENTIC_WINDOWS 0
#endif

// NOCTURNE_AUTHENTIC_UI_CURSOR_WARP
//   Controls whether the editor UI controls warp the OS cursor. The original
//   Windows build clamps the cursor to a CEdScrollBar during a drag and pins it
//   to the click point while a scroll/repeat button is held (via SetCursorPos).
//   Under DirectDraw exclusive mode on Windows this felt seamless; under SDL on
//   Linux SDL_WarpMouseInWindow physically yanks the visible cursor every frame
//   so it "jumps to a weird place and won't move until you release."
//   The same thing happens to the network pause dialog, by a different route.
//   Its pick list is polled from inside the running game loop rather than
//   blocking in displayChoicesAndWaitForInput the way the single-player pause
//   menu does, so CGame::playerControls still runs, sees g_ModalDialogActive
//   and calls CGame::resetInputAndCenterCursor — which recentres the cursor —
//   on every frame the dialog is up. The dialog reads g_MouseX/g_MouseY, so
//   nothing in it can be clicked.
//   1: authentic — the scrollbar warps/clamps the cursor like nocedit.exe, and
//      the modal recentre runs every frame.
//   0: dev-friendly default — the scrollbar never warps the cursor; the thumb
//      still tracks the mouse (the scroll position is clamped internally), the
//      cursor just moves freely. The per-frame modal recentre is skipped, and
//      the cursor is recentred once when the dialog closes so mouse-look still
//      resumes from a known baseline. Mouse-look recentring during play is
//      unaffected.
//
//   Override with -DNOCTURNE_AUTHENTIC_UI_CURSOR_WARP=1.
#ifndef NOCTURNE_AUTHENTIC_UI_CURSOR_WARP
#define NOCTURNE_AUTHENTIC_UI_CURSOR_WARP 0
#endif

// NOCTURNE_AUTHENTIC_SOUND_DEVICE
//   What the Sound Options "Device : " line calls the API behind the device.
//   The device names themselves are enumerated and are correct either way; this
//   is only the prefix the game sprintfs around them.
//   1: matches the shipped binary — "DirectSound: <device>", which was true on
//      Windows and is not true here. Nothing in this build reaches DirectSound;
//      the dsound shim mixes into an SDL audio device like everything else.
//   0: dev-friendly default. The prefix is the host audio API SDL actually
//      opened ("PulseAudio: <device>", "PipeWire: <device>", ...), from
//      nocturne_audio_backend_name(). Same shape as the shipped label, with
//      content that is true of the machine it is running on.
//
//   The sibling waveOut entry is untouched by this and keeps its "WavOutWrite: "
//   prefix, which comes from the localized string table rather than from code.
//
//   Override with -DNOCTURNE_AUTHENTIC_SOUND_DEVICE=1.
#ifndef NOCTURNE_AUTHENTIC_SOUND_DEVICE
#define NOCTURNE_AUTHENTIC_SOUND_DEVICE 0
#endif

// NOCTURNE_AUTHENTIC_RENDERER_DLL
//   Whether the 3D renderer has to be a file on disk. The game loads it as a
//   Win32 DLL — LoadLibraryA on the name in g_RendererDllPath, then
//   GetProcAddress for each "APIDLL*" entry point — and we own both of those
//   shims, so a renderer compiled into this executable can be resolved without
//   one.
//
//   That matters because the renderer this build actually uses is its own:
//   trigl, in shims/renderer/, which is the single row in the registry's table
//   (shims/renderer/builtin_dll.cpp). The commented-out rows beside it name the
//   original chain — tridx6, trid3d, tri3dfx — and are what a decompiled DX-era
//   renderer would be registered as.
//
//   It also matters for how a load is judged. The engine resolves 60 APIDLL
//   entry points, and the DX7 DLL as shipped exports 37, so "did every symbol
//   resolve" is not a usable test of whether a renderer loaded — see
//   NOCTURNE_AUTHENTIC_D3D_OPTIONS, which gates the site that makes that call.
//
//   1: matches the shipped binary — LoadLibraryA always goes to dlopen, so the
//      renderer must exist as a real loadable module on disk, and the Graphics
//      Options "3D API" selector cycles the original hardcoded
//      trid3d → tridx6 → tridx7 chain regardless of what this build can load.
//   0: LoadLibraryA/GetProcAddress consult the built-in module registry first
//      and fall back to dlopen for anything not registered, so a compiled-in
//      renderer links without shipping a .so. The 3D-API selector cycles over
//      exactly the registered modules, so a build only ever offers renderers it
//      can actually run. Which those are is a table row — no call site names a
//      DLL.
//
//   Override with -DNOCTURNE_AUTHENTIC_RENDERER_DLL=1.
#ifndef NOCTURNE_AUTHENTIC_RENDERER_DLL
#define NOCTURNE_AUTHENTIC_RENDERER_DLL 0
#endif

// =============================================================================
// B. THE SHIPPED BINARY IS WRONG
// =============================================================================
//
// Each of these carries the instruction that proves it. Where a flag says the
// original did something absurd, the address is in the doc comment and can be
// rechecked against the .asm rather than taken on trust.

// NOCTURNE_AUTHENTIC_MIRROR_CULL
//   Which camera an actor's bounding box is tested against, and so whether
//   actors appear in mirrors. CBoundingBox3D::isVisibleWithCamera projects the
//   box's 8 corners with the current camera, un-projects them back to world
//   space through g_InverseMatrix, and hands those world corners to the virtual
//   CDemonCamera::testVisibility, which installs g_BackgroundSavedCameraState
//   before re-projecting and rasterising the 6 box faces. That swap is
//   load-bearing on every actor — the background camera, not the current one,
//   is what the box test is meant to run against — so it is emphatically not a
//   no-op to remove in general. During a mirror pass, though, the renderer is
//   holding the mirrored camera that setupMirrorReflection installed, and the
//   swap throws it away and tests the reflection's virtual position — behind
//   the mirror plane, inside the wall — against the main scene camera. It
//   fails, and CCharacter::renderOpaque culls the model.
//   1: matches nocedit.exe as-shipped — the swap stands, so a mirror reflects
//      the room and a character's corona but never the character's model.
//      Static geometry is unaffected either way: it reflects through CMirror's
//      own polygon clipper and never reaches this gate.
//   0: dev-friendly default, and what retail nocturne.exe does. Retail carries
//      no CDemonCamera::testVisibility at all — it inlines the same face
//      rasterisation into isVisibleWithCamera (0x41d050, 1023 B against the
//      editor's 447 B) with no camera save/swap/restore, testing against
//      whatever camera is current. Reproduced here only while a mirror pass is
//      active (CDemonSet::active_mirror, set by setupMirrorRendering and
//      cleared by restoreCameraAfterMirror — the two only writers), so the
//      background-camera test every other actor depends on is untouched.
//      Installing the state just read back is a no-op:
//      getCameraAndViewportState and setupCameraAndViewport are exact inverses
//      over the same 39 globals, so this leaves the mirror camera in place and
//      the reflected box is tested where it is actually being drawn.
//
//   Override with -DNOCTURNE_AUTHENTIC_MIRROR_CULL=1 for reflection-less
//   mirrors.
#ifndef NOCTURNE_AUTHENTIC_MIRROR_CULL
#define NOCTURNE_AUTHENTIC_MIRROR_CULL 0
#endif

// NOCTURNE_AUTHENTIC_MIRROR_PROJECTION
//   Whether a reflected pass leaves the scene camera as it found it.
//   CDemonSet::restoreCameraAfterMirror does not restore a camera, it rebuilds
//   one from three loose globals that setupMirrorRendering sampled: an origin, a
//   rotation, and a field of view read back through calculateProjectionFactor as
//   18 * 65536 / g_ProjectionScale. That round trip is an exact involution, so
//   nothing is lost in it; what goes wrong is when it is sampled. pushViewport
//   stacks g_ProjectionScale and resets the live global to 0x10000 without
//   re-baking g_TransformMatrix — the stack carries the camera scalars, not the
//   matrices derived from them — so between the push and the next bake the
//   global and the matrix disagree by design, and CDemonCamera::beginBackgroundScene
//   opens exactly such a window around the pass that builds a camera angle. A
//   mirror pass inside it samples the default field of view instead of the
//   camera's, and the rebuild bakes g_TransformMatrix from it, scaling columns 0
//   and 1 by 0x100000000/g_ProjectionScale and leaving column 2 alone.
//   popViewport then restores the scale without re-baking, so the matrix stays
//   wrong until something else bakes it.
//   The same sample also builds the mirror's own camera, through
//   setupMirrorReflection and setupMirrorCamera. Only renderSceneGeometry sits
//   inside the window, so the reflected room is drawn at 18 while the per-actor
//   mirror loops in renderScene use the camera's own, and the room lands scaled
//   off the glass. Where it no longer covers renderMirrorQuadDepth's depth
//   window, that punch's near-infinite depth survives and every later mirror
//   pass draws there unoccluded.
//   1: matches nocedit.exe as-shipped. Retail nocturne.exe does NOT carry this:
//      its beginBackgroundScene (0x440b20) pushes no viewport, so nothing opens
//      a window around its mirror pass. It does carry the identical second pass
//      (0x5088f0) and pushViewport reset (0x4ce8e1, MOV ECX,0x10000).
//      In a mirror room, at any camera angle where
//      buildMirrorList found a visible mirror, everything drawn after the mirror
//      pass is scaled about the centre of the screen by 18/fov and never
//      self-corrects, because setCameraView runs once per camera angle.
//      Static geometry shifts against the backdrop it is composited over: doors
//      and walls sit away from it toward the left and right, worsening with
//      distance from centre. A free-standing background actor instead appears
//      TWICE, because setCameraView draws background actors three times
//      (0056b3e4, 0056b445, 0056b493) and only the last is outside the window —
//      one copy lands correctly and the other is pulled toward the centre.
//      Measured in the ACT3 speakeasy against camera speak12, fov 28.000151: two
//      chairs independently at 0.648 and 0.635 of their correct offset from
//      screen centre, against 18/28.000151 = 0.643 predicted. Collision is
//      unaffected. Under software rendering the reflected room is scaled the
//      same way and stays that way, since no second pass follows to redraw it.
//   0: dev-friendly default. setupMirrorRendering saves the renderer's whole
//      camera and viewport state before installing the mirror's, and
//      restoreCameraAfterMirror writes that state back instead of rebuilding
//      from the sampled field of view. getCameraAndViewportState carries the
//      transform matrix, its inverse and the projection scale, so the pass is
//      bracketed exactly and the transient disagreement is reproduced rather
//      than collapsed — nothing is re-baked, and no call site has to know which
//      field of view was in force. The saved state lives in
//      shims/renderer/mirror_projection.h. setupMirrorRendering also samples the
//      field of view over the stacked scale rather than the 0x10000 left live,
//      so the mirror's own camera is built at the camera's field of view and
//      the reflected room registers with the glass.
//
//   Override with -DNOCTURNE_AUTHENTIC_MIRROR_PROJECTION=1.
#ifndef NOCTURNE_AUTHENTIC_MIRROR_PROJECTION
#define NOCTURNE_AUTHENTIC_MIRROR_PROJECTION 0
#endif

// NOCTURNE_AUTHENTIC_MIRROR_DEPTH_WINDOW
//   Whether a mirror's depth window is opened from a real depth at every corner.
//   CMirror::renderMirrorQuadDepth transforms the four glass corners, scales
//   transformed_x/y/z by 16 and inv_z by 1/16 — the same screen position at
//   sixteen times the distance — and rasterises the quad with depth replacement
//   and no depth test, so the reflection can be drawn into the hole it leaves.
//   The depth interpolated across that hole comes from inv_z.
//   transformPoint only writes inv_z on its unclipped exit (0x5b5b36); a corner
//   outside the frustum takes the branch at 0x5b5b2f, which stores a clip
//   outcode into screen_x and returns, leaving inv_z holding whatever the
//   previous primitive put in that vertex-buffer slot.
//   1: matches nocedit.exe and retail nocturne.exe, which carry the same
//      transformPoint. Whenever a mirror is large enough or close enough to
//      reach past an edge of the screen, the window's depth is interpolated
//      through a leftover at the clipped corners. The leftover is whatever was
//      last projected, so the error is neither bounded nor stable: too far and
//      the window admits reflections it should have cut off, too near and it
//      rejects reflections that belong in the glass.
//   0: dev-friendly default. A corner whose screen_x carries a clip outcode has
//      its inv_z recomputed as 0x7fffffff / transformed_z — transformPoint's own
//      formula, over the already-scaled depth — so every corner describes the
//      glass at sixteen times its distance. Corners that are on screen keep the
//      shipped shift, so a fully visible mirror is unchanged.
//
//   Override with -DNOCTURNE_AUTHENTIC_MIRROR_DEPTH_WINDOW=1.
#ifndef NOCTURNE_AUTHENTIC_MIRROR_DEPTH_WINDOW
#define NOCTURNE_AUTHENTIC_MIRROR_DEPTH_WINDOW 0
#endif

// NOCTURNE_AUTHENTIC_IRIS_FADE
//   Whether an opening iris transition can teleport part-way through. The circle
//   that widens as a room loads is centred on the script's focus actor:
//   CGame::beginFadeIn seeds the centre to the middle of the window and calls
//   calculateIrisFadeCenter, and CGame::renderIrisFade calls it again on every
//   frame the iris is open (0x4e0add). That helper only writes the centre when
//   CDemonCamera::worldToScreenWithFrustumCull reports the actor on screen, so
//   while he is still outside the view the centre keeps the window-middle
//   fallback — and snaps onto him the moment he walks in.
//   1: matches nocedit.exe as-shipped. In any mission where the hero enters the
//      shot after the load, the opening circle jumps to him mid-growth and reads
//      as the transition starting over. Measured on the reproducing mission: the
//      centre moved from (320,240) to (451,326) during a single fade.
//   0: dev-friendly default. The opening iris (type 2) keeps the centre chosen
//      when the fade began; the closing iris (type 3) still re-centres every
//      frame, which is what makes it converge on the hero, and by then he is on
//      screen so there is nothing to snap to.
//
//   Override with -DNOCTURNE_AUTHENTIC_IRIS_FADE=1.
#ifndef NOCTURNE_AUTHENTIC_IRIS_FADE
#define NOCTURNE_AUTHENTIC_IRIS_FADE 0
#endif

// NOCTURNE_AUTHENTIC_DEATH_FADE_SKIP
//   What ESC does while the hero is dead and the closing iris is still running.
//
//   CGame::runGameSession reads ESC to raise the pause menu, and the first thing
//   that path does is refuse it to a dead player:
//
//       iVar7 = getAndClearKeyState(DIK_ESCAPE);
//       if (iVar7 != 0) {
//           CPickList::clear(&g_CPickList);
//           EVar6 = getDeathState(hero);
//           if (1 < (int)EVar6) goto LAB_004db434;   // DEATH_STATE_DEAD is 2
//           ... the pause menu is built past here ...
//
//   LAB_004db434 is the session's exit, and it runs the "Game Over" pick list of
//   "Load game" and "Quit". So ESC pressed after death does not pause: it leaves
//   the session at once.
//
//   The death sequence it cuts short is the one in the same loop -- four seconds
//   on `local_14`, then beginFadeOut and a close driven by
//   CGame::updateFadeTransition until the type reaches 5 and CGame::fadeIn
//   reports it settled. updateFadeTransition is reached only through
//   CGame::process, which CGame::processFrame skips once the loop has been left,
//   so the iris keeps whatever radius it had and never finishes. Measured on a
//   death interrupted part-way: g_IrisFadeType 3, g_IrisFadeRadius 595.05, still
//   3 and 595.05 seconds later, with nothing left running to move it.
//
//   1: shipped behaviour -- ESC after death ends the session on the spot, and if
//      the iris had started it freezes part-closed behind the Game Over menu.
//   0: ESC is inert from the moment the hero reads DEAD, the way the automap's
//      cancel swallows it a few lines above, so the four-second wait and the
//      close both run and the session exits on its own into the same Game Over
//      menu.
//
//   The whole dead window is covered rather than only the closing iris, because
//   the two are one sequence: for the first four seconds g_IrisFadeType is still
//   0, and CGame::fadeIn reports an idle iris as settled, so a test on the fade
//   alone would leave the banner's own window behaving as before.
//
//   Scoped to ESC. The death branch also takes RETURN as an explicit skip, which
//   reads as deliberate rather than as a guard that fires early. It is left
//   alone, and it is also what keeps the sequence escapable: nothing else can
//   end it early once ESC stops doing so.
//
//   A network guest is exempt. Its death never ends the session -- it waits for
//   the host to revive it -- and ESC is the only way to its "Leave network game"
//   dialog, which the session loop already offers a dead guest.
//
//   Override with -DNOCTURNE_AUTHENTIC_DEATH_FADE_SKIP=1.
#ifndef NOCTURNE_AUTHENTIC_DEATH_FADE_SKIP
#define NOCTURNE_AUTHENTIC_DEATH_FADE_SKIP 0
#endif

// NOCTURNE_AUTHENTIC_ENVMAP_OVERLAY
//   Whether a reflection comes out speckled.
//
//   The game reflects an environment map onto a surface that already carries its
//   own texture by drawing that surface twice: the texture first, the map blended
//   over it, both at the same depth. applyRenderState gives such a draw ZENABLE 1,
//   ZWRITEENABLE 1 and ZFUNC LESSEQUAL, which is meant to let the second pass win
//   the tie — and does, only while both passes interpolate the same depth. The
//   overlay covers a different mesh of the one surface, so they do not: the winner
//   alternates per pixel and the overlay comes out hatched. That is the black
//   speckle on Svetlana's blades.
//
//   One symptom, but the two renderers need different answers, which is why this
//   is one flag over two mechanisms:
//
//     accelerated  a blended draw that also tests depth is biased one unit toward
//                  the viewer. That settles the tie against the surface underneath
//                  and changes nothing about how the pass sorts against geometry
//                  genuinely in front or behind. Measured: the map covers the
//                  blades except for hatched patches, the texture beneath comes
//                  through exactly there, and removing the comparison fills every
//                  one (coverage +8.9%, hatching gone). research/16 has the
//                  captures.
//     software     the overlay is not drawn at all. There is no equivalent bias:
//                  its depth comes from the vertices of the surface underneath,
//                  which the overlay shares, so there is no per-pass depth to
//                  offset without reworking how it fills a span. A reflection
//                  that is absent is a surface lit as though nothing reflects in
//                  it; a reflection that is half there is a surface with dirt on
//                  it. Between two wrong pictures this takes the quieter one, and
//                  only where the renderer cannot do better.
//
//   1: as shipped, speckle included. The renderer reproduces the original's
//      flag-to-state table exactly, so this is also what retail draws.
//   0: the reflection comes out whole under acceleration, and is skipped in
//      software.
//
//   Override with -DNOCTURNE_AUTHENTIC_ENVMAP_OVERLAY=1. The accelerated half is
//   additionally settable at runtime through nocturne_trigl_overlay_bias /
//   NOCTURNE_TRIGL_OVERLAY_BIAS, so both can be seen in one run against one held
//   frame.
#ifndef NOCTURNE_AUTHENTIC_ENVMAP_OVERLAY
#define NOCTURNE_AUTHENTIC_ENVMAP_OVERLAY 0
#endif

// NOCTURNE_AUTHENTIC_MENU_LIGHTING
//   Whether the menu's moon leaves its lighting behind in the mission.
//
//   CMoon::render lights the moon and its bats by writing the set's own
//   light_direction, ambient_base_quick, rendering_mode and flat_color, and
//   restores only rendering_mode. The mission's values come from
//   CLevelLoader::update, which runs from the load paths — CDemonSet::load,
//   initScene, prepareAllActors, startMission — and never per frame. So once
//   the Options screen has drawn a single moon frame, the set carries
//   ambient_base_quick 0x2000 and light_direction (-0x4844, -0x4844, 0x4844)
//   for the rest of the mission.
//
//   Static geometry is lit into its lightmap at load and does not show it;
//   anything lit as it is drawn does.
//
//   1: the menu's lighting stays, as shipped.
//   0: the moon puts back what it found, so the menu cannot change how the
//      mission behind it is lit.
//
//   Override with -DNOCTURNE_AUTHENTIC_MENU_LIGHTING=1.
#ifndef NOCTURNE_AUTHENTIC_MENU_LIGHTING
#define NOCTURNE_AUTHENTIC_MENU_LIGHTING 0
#endif

// NOCTURNE_AUTHENTIC_MENU_BAT_WRAP
//   Whether a menu bat is drawn on the segment that closes its path.
//
//   menu1.pth, menu2.pth and menu3.pth are flagged loop=1 but are open: each
//   starts beside the camera (z 0..11) and ends far out (z 179..191). On a
//   looped course CCourse::interpolate wraps the next frame to 0 past the last
//   one (INC EDI / CMP EDI,ECX / JL, else XOR EDI,EDI at 0x004427d8), so for
//   a position in [len-1, len) the bat is lerped straight from the far end back
//   to the camera. That is one path unit, a frame or two at the bats' speed of
//   20 units a second: a bat appears in front of the moon and is gone.
//
//   1: the bat is drawn across the closing segment, as shipped.
//   0: the bat is not drawn there; it reappears at the start of its path.
//
//   Override with -DNOCTURNE_AUTHENTIC_MENU_BAT_WRAP=1.
#ifndef NOCTURNE_AUTHENTIC_MENU_BAT_WRAP
#define NOCTURNE_AUTHENTIC_MENU_BAT_WRAP 0
#endif

// NOCTURNE_AUTHENTIC_PLATFORM_LOOP_RETURN
//   Whether a looping platform is drawn on its way back to the start.
//
//   TRAIN.MSN streams scenery past the train with two CPlatforms whose
//   toStartEvent and toEndEvent are both "true": PlatformExtTerrain1, the
//   telephone pole, and PlatformExtTerrain2, the windmill. Each crosses the set
//   in 10 s and returns in 0.1 s, and the return is drawn like any move: the
//   pole sweeps back past the camera for a few frames, more of them the higher
//   the frame rate.
//
//   1: the platform is drawn on the return, as shipped.
//   0: a platform whose events are both "true" is not drawn while it moves along
//      its shorter leg (nocturne_platform_loop_return).
//
//   Override with -DNOCTURNE_AUTHENTIC_PLATFORM_LOOP_RETURN=1.
#ifndef NOCTURNE_AUTHENTIC_PLATFORM_LOOP_RETURN
#define NOCTURNE_AUTHENTIC_PLATFORM_LOOP_RETURN 0
#endif

// NOCTURNE_AUTHENTIC_WALK_ARRIVE
//   How near a scripted walk has to come before it steps onto its target.
//
//   CCharacter::walkToPoint steps a character straight onto a nearby target
//   only within four of its steps (0x004288db: walk_step_speed times the
//   constant 4.0, against the distance at 0x004288e8); further out it walks
//   forward and turns at no more than turn_speed. walk_step_speed is one
//   frame's walk, so the window shrinks as the frame rate rises, while the
//   circle the character turns in does not. In HQ-ACT1 the Colonel, walked onto
//   WayPointCSecretElevatorDow, arrives in 4 s at 20 fps, circles for 7-11 s at
//   30-60 fps, and circles for good above about 120.
//
//   1: four steps, as shipped.
//   0: for a scripted walk, at least the turning radius (step over turn), which
//      every lap of such a circle comes within (nocturne_walk_arrive_window).
//
//   Override with -DNOCTURNE_AUTHENTIC_WALK_ARRIVE=1.
#ifndef NOCTURNE_AUTHENTIC_WALK_ARRIVE
#define NOCTURNE_AUTHENTIC_WALK_ARRIVE 0
#endif

// NOCTURNE_AUTHENTIC_CAMERA_SHAKE_TRACE
//   CDemonCamera::beginScene runs the camera-shake ADSR state machine once per
//   rendered scene and traces the phase to the console on every one of them.
//   The shipped call passes the label and nothing else — the asm pushes one
//   string and g_CConsolePtr, no third argument — so it emits "Attack : ",
//   "Sustain : " or "Decay : " with no value after the colon and no newline,
//   and a shake that decays over a second writes "Decay : Decay : Decay : ..."
//   across one console line. The value the colon was introducing is the current
//   shake intensity, which the statement after the call feeds into
//   g_CameraShakeAccumulator; the developers evidently never finished the line.
//   1: authentic — the bare labels, run together, exactly as shipped.
//   0: the trace is completed rather than removed: same three labels, then the
//      intensity (16.16 converted to the float it stands for) and a newline.
//
//   This is on-screen console output and, with [Debug] logConsoleFlag set, goes
//   to the console log as well — CConsole::printf appends there whenever
//   file_logging_enabled is set, so the authentic form fills the log too.
//
//   Override with -DNOCTURNE_AUTHENTIC_CAMERA_SHAKE_TRACE=1.
#ifndef NOCTURNE_AUTHENTIC_CAMERA_SHAKE_TRACE
#define NOCTURNE_AUTHENTIC_CAMERA_SHAKE_TRACE 0
#endif

// NOCTURNE_AUTHENTIC_HUD
//   The in-game HUD: the inventory panels and their text (CInventory::
//   renderSelectedItems, renderAllItems), the message line, chapter title and
//   status bars (CGame::renderOverlay), the letterbox and subtitles
//   (CScript::renderSubtitles, getLetterboxHeight) and the death banner
//   (CGame::processFrame). The shipped routines place every element at an
//   offset from the window's corner, in whichever space it is drawn in, and
//   that goes wrong in four measured ways:
//        - Above 480 lines the panels are 3D in the camera's 640x480 space,
//          which the renderer stretches, but renderSelectedItems positions
//          them in window pixels: at 1280x1024 a panel is submitted at
//          x=1088..1279, stretched to 2176..2558, and is off the screen.
//        - The pickup help sentence and the "You've found" line both anchor to
//          the bottom: y = (H - 4) - charH * lines at 0x00500f6d against
//          y = (H - lines * charH) - letterbox - charH at 0x004d84c4, so a
//          sentence of more than one line overprints the name.
//        - The death banner, y = H - 2 * max_char_height at 0x004daa7a, lands
//          on the message line; it is drawn last, so it covers the message, and
//          centring it instead would put it under the Game Over dialog, which
//          CGame::runGameSession raises over the frozen frame.
//        - The letterbox bars are (H - W * 100 / 185) / 2: on a wider screen
//          they thin to a strip the subtitles do not fit in.
//   1: shipped behaviour - the keeps run as the binary has them, with each
//      element at its fixed pixel size.
//   0: each keep calls game/hud at its top. The HUD is laid out in boxes
//      (core/hud_layout.h) inside a frame - the scene's picture, so the 4:3
//      column when pillarboxed and the whole screen otherwise. The panels are
//      drawn over the finished scene in the camera's space laid onto the
//      frame's corner, and their text, ammo and counts are placed in the same
//      boxes. The pickup help moves under the top letterbox; the death banner
//      moves a quarter of the way down, clear of both; the companions' health
//      bars start right of the battery gauge, which they overlap as shipped,
//      and stay there with the light off; the letterbox is
//      measured over the 4:3 picture and holds three subtitle lines with half
//      a line of room above and below, which also keeps the subtitles off the
//      screen's bottom edge. Bitmaps and text scale as
//      NOCTURNE_AUTHENTIC_HUD_SCALE=0 describes, and that flag's own sites in
//      these routines are this one's.
//
//   Override with -DNOCTURNE_AUTHENTIC_HUD=1.
#ifndef NOCTURNE_AUTHENTIC_HUD
#define NOCTURNE_AUTHENTIC_HUD 0
#endif

// NOCTURNE_AUTHENTIC_FOG_PLANE_SCALE
//   Whether the fog plane is cropped onto the camera's grid or resampled onto it.
//
//   Fog planes are authored 320x240, and CDemonCamera::processCorona takes the
//   whole image across without regard to the camera:
//
//       _memcpy(&g_CameraPlaneWorkBuffer, g_CameraImageDecompressBuffer, 0x12c00);
//
//   0x12c00 is 76800, which is 320*240. CDemonCamera::compositeLightmapToFramebuffer
//   then samples the result at grid coordinates, which run 0..display_width-1.
//
//   CDemonCamera::init derives that grid by halving the camera framebuffer until
//   it is no wider than 320, so display_width is 320 at both 320x240 and 640x480
//   -- and at every mode above 480 lines, since those clamp to a 640x480 camera
//   first. Where the image and the grid are the same size a copy and a resample
//   are the same operation. Where they differ the image is cropped: at 400x300
//   the grid is 200x150, so the left 200 columns and top 150 rows are stretched
//   over the whole screen and the rest is never shown.
//
//   Measured at 400x300: the work buffer holds content out to column 319 while
//   the composite reads only 0..199. At 640x480 the same row ends at 319 with
//   the grid 320 wide, so nothing is left over.
//
//   It shows through holes in the floor, because that is where no geometry
//   covers the fog -- which is why it reads as a misplaced background rather
//   than as fog being wrong everywhere.
//
//   1: shipped behaviour -- the plane is copied whole and cropped to the grid.
//   0: the plane is point-sampled onto the grid, so it covers the view at any
//      mode. A 320x240 grid still takes the original memcpy, so the two modes
//      that were already correct stay byte-identical.
//
//   Nearest rather than bilinear: it reduces to the identity at 320x240, which
//   keeps the working modes provably unchanged, and fog is a low-frequency
//   gradient that gains little from interpolation.
//
//   Override with -DNOCTURNE_AUTHENTIC_FOG_PLANE_SCALE=1.
#ifndef NOCTURNE_AUTHENTIC_FOG_PLANE_SCALE
#define NOCTURNE_AUTHENTIC_FOG_PLANE_SCALE 0
#endif

// NOCTURNE_AUTHENTIC_BACKDROP_FILTER
//   Whether a backdrop rescaled to the camera framebuffer keeps its brightness.
//
//   Backdrops are 640x480. CDemonCamera::loadImage has a path for each case:
//   a 2x2 box average at 240 lines, a 1:1 copy at 480, and a general 2x2 filter
//   for anything else below 481. CDemonCamera::init clamps the camera to 480,
//   so the general path runs at exactly two of the modes the selector offers --
//   400x300 and 512x384 -- and 512x384 is in the shipped chain.
//
//   That path weights each of the four taps by an x weight PLUS a y weight
//   rather than by their product, so the eight terms come to
//   2 * ((255 - fx) + fx_end + (255 - fy) + fy_end), which changes from pixel to
//   pixel. It then divides by 307200 * 512 / (fb_w * fb_h), which is constant.
//   The quotient is therefore a gain the filter invents, and the backdrop is
//   drawn at that gain.
//
//   Replayed over a flat source:
//
//       400x300   divisor 1310   gain 0.46 .. 1.24, 36% of pixels clip
//       512x384   divisor  800   gain 1.585 everywhere
//
//   At 400x300 the source step is 640*256/400 = 409.6, so the fraction repeats
//   every 5 columns and every 5 rows: a period-5 grid of light and dark cells
//   over the whole backdrop. Only the backdrop, since actors are geometry drawn
//   after it. At 512x384 the step is a whole 320, the gain never varies, and the
//   image is uniformly 1.585x -- washed out rather than patterned.
//
//   1: shipped behaviour -- cross-hatching at 400x300, a blown-out backdrop at
//      512x384.
//   0: the same eight products, divided by the weight actually applied. A flat
//      source comes out flat by construction, at any mode. The filter keeps its
//      original shape, so this corrects the brightness and not the taps; it is
//      still a wide blur that never reduces to a single source texel, which for
//      a 1.6x downscale is reasonable. The 240-line and 480-line paths do not
//      go near this and are untouched.
//
//   Override with -DNOCTURNE_AUTHENTIC_BACKDROP_FILTER=1.
#ifndef NOCTURNE_AUTHENTIC_BACKDROP_FILTER
#define NOCTURNE_AUTHENTIC_BACKDROP_FILTER 0
#endif

// NOCTURNE_AUTHENTIC_FLASHLIGHT_DRAW
//   What the flashlight key does when the weapon it is mounted on is away.
//
//   The light belongs to the weapon -- CWeapon::process only lights while the
//   weapon is WEAPON_STATE_IN_HAND -- so CStranger::processFrame draws the
//   weapon as a side effect of switching the light on, and CStranger::drawWeapon
//   switches the light off whenever the weapon is put away.
//
//   Missions that do not want the player armed hold that with a script idle
//   loop, e.g. HQ-ACT1.SCR:
//
//       idle
//       if (isweapondrawn($))
//           holsterweapon($, true)
//
//   Pressing the light key there sets flashlight_active and guns_drawn and
//   plays flashlit.wav; the next script step sees isWeaponDrawn and calls
//   holsterWeapon, which reaches CStranger::drawWeapon, which clears the light
//   and plays flashlit.wav again. Two clicks and a frame of light, every press,
//   in a mission that was never going to allow it. The script is asking about
//   weapons; what it caught was a torch.
//
//   The HQ missions (every root name starting "HQ-") hold the weapon away this
//   way for their whole length; elsewhere it is only ever a cutscene's holster.
//
//   1: shipped behaviour -- the key draws the weapon to light it, and a scripted
//      holster clicks on its way past.
//   0: in an HQ mission CGame::playerControls drops the draw and flashlight
//      requests before the hero or netplay sees them (shims/game/hq_weapon.h),
//      so no key brings the weapon out, for host and guest alike. Elsewhere the
//      key draws the weapon as shipped. A holster the player did not ask for
//      clears the light without a click; the player's own holster still clicks
//      -- that path is in CStranger::processFrame and is not touched.
//
//   Override with -DNOCTURNE_AUTHENTIC_FLASHLIGHT_DRAW=1.
#ifndef NOCTURNE_AUTHENTIC_FLASHLIGHT_DRAW
#define NOCTURNE_AUTHENTIC_FLASHLIGHT_DRAW 0
#endif

// NOCTURNE_AUTHENTIC_MODAL_FIT
//   Where a modal goes when its contents are wider than the screen.
//
//   CEditorTools::createCenteredModal centres by subtraction and derives the far
//   edge from the near one:
//
//       left  = (g_WindowWidth  - min_width)  / 2;
//       top   = (g_WindowHeight - min_height) / 2;
//       createModalWindow(left, top, g_WindowWidth - left, g_WindowHeight - top, ...);
//
//   With min_width past g_WindowWidth the left edge is negative, and because the
//   right edge is g_WindowWidth - left it runs the same distance past the other
//   side, so the window is off-screen at both ends and only createModalWindow's
//   clamp of the clip rect brings it back.
//
//   A pick list then rebuilds its layout from that clipped rect rather than from
//   what it asked for -- CPickList::calculateLayoutAndCreateComponents recomputes
//   column_count from (g_ClipRight - g_ClipLeft) + 1 and then divides the width
//   back out into total_content_width -- so the column silently narrows while the
//   item is still drawn at its full measured width. CBitFont::drawCharacter drops
//   glyphs outside the clip rect, so the row is cut off at the window edge and
//   reads as text overflowing its button.
//
//   The confirm dialog is where it shows, because its choices are the longest
//   strings any pick list carries: "[Y]es, I know what I'm doing and I hate these
//   annoying prompts." is 62 characters, wider than a 320-pixel screen even at
//   editor scale 1, which is already the floor at that resolution.
//
//   1: shipped behaviour -- the modal is positioned past both screen edges and
//      the clip rect is what decides where it actually lands.
//   0: the requested size is clamped to the screen first, so the window is whole
//      and centred.
//
//   Clamping places the window correctly; it does not make an over-long string
//   fit inside it. Text that is wider than the screen at scale 1 still has to be
//   wrapped, truncated or shortened at its source.
//
//   Override with -DNOCTURNE_AUTHENTIC_MODAL_FIT=1.
#ifndef NOCTURNE_AUTHENTIC_MODAL_FIT
#define NOCTURNE_AUTHENTIC_MODAL_FIT 0
#endif

// NOCTURNE_AUTHENTIC_CONFIRM_PROMPTS
//   The wording of the two choices in the destructive-action confirm dialog.
//
//   CEditorTools::showDestructiveActionConfirmDialog offers
//
//       "[Y]es, I know what I'm doing and I hate these annoying prompts."
//       "[N]o, please, I didn't mean to do it!"
//
//   The bracketed letter is decoration: the keys are bound separately, by
//   CPickList::setItemHotKey over the localized string "yn", so removing the
//   brackets costs the dialog nothing.
//
//   The length does cost something. At 62 characters the first choice is wider
//   than a 320-pixel screen even at editor scale 1, which is the floor at that
//   resolution, so the row is cut off at the window edge and reads as text
//   spilling out of its button. NOCTURNE_AUTHENTIC_MODAL_FIT places the window
//   correctly but cannot make an over-long string fit inside it.
//
//   1: shipped behaviour -- the bracketed letters, and the long form at every
//      resolution.
//   0: no brackets, and a short form substituted whenever the long one measures
//      wider than the screen. The test is calculateButtonWidth, which is already
//      scale-aware, so it follows the editor scale rather than a hardcoded
//      resolution and answers for a translated string too.
//
//   Both forms go through getLocalizedString, so the short pair can be
//   translated like any other line rather than being pinned to English.
//
//   Override with -DNOCTURNE_AUTHENTIC_CONFIRM_PROMPTS=1.
#ifndef NOCTURNE_AUTHENTIC_CONFIRM_PROMPTS
#define NOCTURNE_AUTHENTIC_CONFIRM_PROMPTS 0
#endif

// NOCTURNE_AUTHENTIC_BURN_BONE_COUNT
//   How CCharacter::processFire decides a burning character is fully consumed.
//
//   It counts bones that are "done" and compares the total against the bone
//   count, but each bone is tested three times and every test increments:
//
//       if (65535 <= g_BoneBurnIntensity[b])                   iVar6++;   // burnt through
//       if (farthest_child_bone[b] == -1)                      iVar6++;   // leaf bone
//       if (visibility_flags[bone_to_part_map[b]] == 0)        iVar6++;   // hidden part
//       ...
//       if (iVar6 == bone_count) { burn_alpha = 1.0; is_fully_burned = 1; }
//
//   The three are independent in the binary, not an else-if chain: at 0042a935
//   the failing branch and the fall-through after the INC at 0042a937 both land
//   on 0042a938, and the same shape repeats for the second test. So one bone can
//   contribute up to three, and the comparison at 0042a992 is a strict CMP/JNZ.
//
//   A model whose bones are largely leaves, or that has hidden parts, therefore
//   overshoots bone_count before the count can equal it, the equality never
//   holds, is_fully_burned is never set, and the character burns indefinitely
//   without dying.
//
//   Counting once is necessary but not sufficient, because the budget is also
//   too small. Each fire adds size * 65535 / 3 to its bone, so a bone needs its
//   own fire to burn through, and fire_count is capped at the length of
//   CCharacter::flames -- 50. Every bone that is neither a leaf nor on a hidden
//   part must therefore hold one, and a model with more than 50 of them can
//   never reach bone_count however long it burns. Measured on a Sentinel:
//   71 bones, 14 leaves, 0 hidden, so 57 need fire against a cap of 50. A
//   Batman resolves at 38 fires and dies normally, which is the whole
//   difference between enemies that burn to death and enemies that do not.
//
//   fire_count only ever rises -- it is set to 0 in the constructor and
//   incremented in spawnFireOnBone, and nothing decrements it -- so a character
//   that cannot reach is_fully_burned has no other way to stop burning.
//
//   CCharacter::renderBurn carries a second copy of the same count and can set
//   is_fully_burned from it as well, with two conditions rather than three and
//   the same independent increments -- at 0042ae16 the failing branch and the
//   fall-through after the INC at 0042ae18 both land on 0042ae19. It is counted
//   once there too. Resolution of a burn the budget cannot finish stays in
//   processFire, so the two do not race to end the same burn.
//
//   1: shipped behaviour -- three increments per bone against a strict equality,
//      and no exit for a model the flame budget cannot cover.
//   0: each bone counts once if any of the three makes it done, and a burn that
//      provably cannot finish is resolved rather than left running. The second
//      test is false for any model the budget does cover, so enemies that
//      already burn to death are unaffected.
//
//   Override with -DNOCTURNE_AUTHENTIC_BURN_BONE_COUNT=1.
#ifndef NOCTURNE_AUTHENTIC_BURN_BONE_COUNT
#define NOCTURNE_AUTHENTIC_BURN_BONE_COUNT 0
#endif

// NOCTURNE_AUTHENTIC_BURN_LOOP_SOUND
//   What stops "character-onfire-loop.wav" once a character stops burning.
//
//   CCharacter::processFire starts the loop while fire_count is positive and
//   keeps it alive by restarting whenever the handle stops answering:
//
//       if (setSfxVolume(sfx_handle, vol) == 0) {
//           sfx_handle = playAmbientSound("character-onfire-loop.wav");
//       }
//
//   The only killSfx sits in the other arm, reached when is_fully_burned is set
//   and burn_alpha has counted below zero -- the fall-apart path. Any other way
//   out of burning leaves the handle playing: the fire going out on its own, or
//   the character dying of something else while alight. The loop is an ambient
//   sound positioned on the actor, so it goes on crackling where the body fell.
//
//   NOCTURNE_AUTHENTIC_BURN_BONE_COUNT makes this more likely to be heard, since
//   a character that can never become fully burned can never reach the one path
//   that stops the sound.
//
//   1: shipped behaviour -- only the fall-apart path stops the loop.
//   0: the loop is also stopped when fire_count reaches zero, which is the other
//      way a character stops being on fire.
//
//   Override with -DNOCTURNE_AUTHENTIC_BURN_LOOP_SOUND=1.
#ifndef NOCTURNE_AUTHENTIC_BURN_LOOP_SOUND
#define NOCTURNE_AUTHENTIC_BURN_LOOP_SOUND 0
#endif

// NOCTURNE_AUTHENTIC_SUCCUBUS
//   How the succubus dies, and what stops her voice. Both show in CASTLE1's
//   easter egg room, where she is tied up and never morphs.
//
//   CSuccubus::processDamage zeroes every hit (005c776a) and CCharacter::
//   processDamage returns at once on zero damage, before its dismember
//   dispatch, so nothing but burning ends her: not even the dynamite blast
//   CDemonSet::processActors deals as DAMAGE_TYPE_FALL_APART.
//
//   CSuccubus::process keeps her "succubus-horny-?.wav" voice in
//   CSuccubus::sfx_handle (+0xe32c, 005c7574), apart from CCharacter::
//   sfx_handle (+0xb7d4), and replays it 5-10 s after each line until
//   "succubusShutUp", which only MANSION.SCR raises. The two engine paths that
//   silence a character kill only CCharacter's handle: CCharacter::dismember
//   (0042b9fb), the end of burning to death, and processCharacter's cut when
//   no hero is within the character's detection range. Her line plays on
//   after she burns, and walking away never cuts it.
//
//   1: shipped behaviour - every hit is zeroed, and only succubusShutUp and
//      the morph stop the voice.
//   0: DAMAGE_TYPE_FALL_APART keeps its damage and blows her apart: an
//      explosion, a smiley's blast or a vehicle; every other hit is still
//      zeroed. The voice is killed when she is destroyed and when
//      processCharacter skips her, as CCharacter's own sound is.
//
//   Override with -DNOCTURNE_AUTHENTIC_SUCCUBUS=1.
#ifndef NOCTURNE_AUTHENTIC_SUCCUBUS
#define NOCTURNE_AUTHENTIC_SUCCUBUS 0
#endif

// NOCTURNE_AUTHENTIC_DESTROYED_HERO
//   Whether a hero who has been blown or torn apart is still drawn whole.
//
//   CCharacter::dismember detaches every body part and sets the hero
//   ACTOR_DESTROYED, as the deleteActor command does without the parts; either
//   drops him from the set's actor list, so he is never processed again.
//   CDemonSet::buildDisplayList puts the local hero at the head of the draw
//   list whatever his state, so the whole model stays drawn, frozen at its
//   last pose, over his parts if he has any. TRAIN.SCR deletes a hero who
//   falls from the train (see NOCTURNE_AUTHENTIC_SCRIPT_QUIRKS): the werewolves
//   come apart on the ground, the hero hangs in the air until the game-over
//   screen.
//
//   1: shipped behaviour - the destroyed hero is drawn where he was.
//   0: a destroyed hero is left off the draw list, as every other destroyed
//      character is, and only his detached parts, if any, are drawn.
//
//   Override with -DNOCTURNE_AUTHENTIC_DESTROYED_HERO=1.
#ifndef NOCTURNE_AUTHENTIC_DESTROYED_HERO
#define NOCTURNE_AUTHENTIC_DESTROYED_HERO 0
#endif

// NOCTURNE_AUTHENTIC_GOD_MODE_FALL
//   Whether a lethal-height fall kills the hero while god mode is on.
//
//   CStranger::processFrame's landing handler decides fatality from fall speed
//   *before* it deals the damage: under 20 units/s is a soft landing, above
//   that costs (speed - 20) * 5, and past 100 it latches "this landing was
//   fatal" and sets the damage to 9999. It then calls processDamage and takes
//   the death branch on `hit_points <= 0 || latch` (asm: the latch is zeroed at
//   005bda98, set at 005bdad5, and read back with CMP [ESP+0x27c],0x0 at
//   005bdb0e). God mode zeroes the damage inside processDamage, so hit_points
//   never moves — but the latch still stands, the death animation plays, and
//   CCharacter::getDeathState reports DEAD because it reads the *animation
//   state name* rather than health. So the hero dies at 100 hit points.
//   1: authentic — that is what both shipped binaries do. God mode makes you
//      immune to every enemy in the game and not to a staircase.
//   0: dev-friendly default — if processDamage zeroed the damage, the landing
//      was prevented rather than survived, so the latch is cleared with it and
//      the hero walks away.
//
//   This keys off the damage actually being zeroed rather than reading
//   god_mode_enabled, so it equally covers the script-driven allow_damage_flag,
//   which suppresses damage the same way and hits the same absurdity: a
//   cutscene that turns damage off cannot currently stop a scripted fall from
//   killing the player.
//
//   Override with -DNOCTURNE_AUTHENTIC_GOD_MODE_FALL=1.
#ifndef NOCTURNE_AUTHENTIC_GOD_MODE_FALL
#define NOCTURNE_AUTHENTIC_GOD_MODE_FALL 0
#endif

// NOCTURNE_AUTHENTIC_FATAL_FALL_HEAL
//   Whether a fall that was already fatal still spends a health item.
//
//   The Auto Use Health option (Options, `autoUseHealth` in the ini, off by
//   default) has exactly one consumer: CStranger::processDamage spends an
//   inventory item to pull the hero back from a killing blow, under
//
//       if (auto_use_health && 0xb < damage_type && hit_points <= 0.0)
//
//   The landing handler in CStranger::processFrame latches a fall as fatal
//   before dealing it (see NOCTURNE_AUTHENTIC_GOD_MODE_FALL for the latch), and
//   the damage it deals carries the DAMAGE_TYPE_ATTACK_GENERIC that SDamageInfo::ctor
//   leaves in place — 0x64, which clears that `0xb <` test. So the rescue fires
//   on a landing it cannot rescue: the item is consumed, hit_points comes back
//   above zero, and the latch then takes the death branch regardless. The hero
//   dies in the fatal-fall animation displaying the health bar the item just
//   refilled, one item poorer for it.
//
//   Only the fatal branch is affected. A survivable fall keeps DAMAGE_TYPE_
//   IMMUNE, so a landing that merely takes the hero to zero is still rescued —
//   that is the option working as intended.
//
//   1: authentic — a fatal fall spends an item and shows partial health on a
//      corpse.
//   0: the fatal branch deals DAMAGE_TYPE_FALL instead, which fails the
//      `0xb <` test. No item is spent, hit_points stays at 0, and the death
//      branch is reached on hit_points alone rather than on the latch.
//      DAMAGE_TYPE_FALL takes the same inert path through
//      CCharacter::processDamage's type dispatch as IMMUNE does: no explode,
//      shatter, dismember, decal or stagger.
//
//   Independent of GOD_MODE_FALL, which shares the branch: god mode zeroes
//   damage_amount whatever the type carries, so that flag's latch-clearing
//   still decides whether a prevented landing kills.
//
//   Override with -DNOCTURNE_AUTHENTIC_FATAL_FALL_HEAL=1.
#ifndef NOCTURNE_AUTHENTIC_FATAL_FALL_HEAL
#define NOCTURNE_AUTHENTIC_FATAL_FALL_HEAL 0
#endif

// NOCTURNE_AUTHENTIC_STREAM_LENGTH
//   Whether a streamed sample's end marker is corrected once its real length is
//   known. Only MP3s are streamed — a WAV is loaded whole, so its length is
//   exact from the start and none of this is reachable for one.
//
//   An MP3's length is an estimate until the decoder runs short:
//   CSfxSample::pollStream asks for a batch, gets fewer frames back, and that is
//   how the end is discovered. It then corrects the count —
//
//     MOV EAX,[EBX + 0x164]     ; stream_read_position
//     ADD EAX,EDI               ; + frames decoded
//     MOV [EBX + 0x110],EAX     ; sample_info.sample_count       005a6ba3
//
//   — and stops there. The function contains no store to 0x128 at all, so
//   loop_endpoints[0] keeps the estimate it was given at load.
//
//   That matters because the count is not what ends a voice. CSfxSlot::mix takes
//   loop_endpoints[loop_marker_index], subtracts the trigger time and divides by
//   the resample delta to decide the last frame it will mix. So the two disagree
//   from the moment the correction lands, and the voice is cut off early or run
//   past its end depending on which way the estimate was wrong.
//
//   1: shipped behaviour — the count is corrected, the end marker is not.
//   0: the end marker is corrected with it, so the mixer ends the voice where
//      the sample actually ends.
//
//   Override with -DNOCTURNE_AUTHENTIC_STREAM_LENGTH=1.
#ifndef NOCTURNE_AUTHENTIC_STREAM_LENGTH
#define NOCTURNE_AUTHENTIC_STREAM_LENGTH 0
#endif

// NOCTURNE_AUTHENTIC_ACTOR_DELETE
//   Nothing in the engine tells a holder that an actor is going away.
//   CDemonActor::dtor poisons validation_magic and swaps the vtable pointer
//   back to the base class *in place*, then frees the block — a design that
//   only works while the freed bytes stay readable, as they did under Watcom's
//   allocator: a stale pointer still found a valid vtable and dispatched
//   harmlessly to the base-class method. Under a real allocator (and certainly
//   under ASan) that same read is a use-after-free. Seen as CStranger::weapon
//   still pointing at a CCrossbow that the mission delete queue destroyed
//   earlier in the same frame, crashing in CStranger::renderOpaque.
//   The sound mixer holds them too, and reads them from its own thread: a
//   positional sound keeps a pointer to the emitter's position rather than a
//   copy of it, so deleting a light gun in mid-charge left the audio thread
//   re-reading &actor->location.position every mix.
//   1: shipped behaviour — deleting an actor leaves every reference to it
//      dangling and relies on the freed memory still being intact.
//   0: deleteActor first clears the references the heroes hold to that actor
//      (weapon in hand, both carry hands, the selected weapon/item) and unbinds
//      any sfx slot that tracks it, so the pointer is gone before the memory is.
//      The sound is not cut short: the slot keeps the last position it sampled
//      and finishes there, which is what the original produced by reading the
//      freed bytes. See shims/game/actor_delete.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_ACTOR_DELETE=1.
#ifndef NOCTURNE_AUTHENTIC_ACTOR_DELETE
#define NOCTURNE_AUTHENTIC_ACTOR_DELETE 0
#endif

// NOCTURNE_AUTHENTIC_HERO_WEAPON
//   CHero::ctor ends with a direct (not virtual — it is a constructor) call to
//   CHero::createDefaultWeapon, so every hero class is built holding a CGun
//   named "Your_weapon" with a hundred rounds. Only CScat corrects it, from its
//   own constructor. For the rest the pistol is wrong: Svetlana, IcePick and
//   Haystack attack from melee motion states and never read
//   inventory.selected_weapon at all, and Colonel and Moloch have no attack
//   whatsoever, so the weapon slot names a weapon none of them can fire. The
//   shipped game never showed it because the options screen pinned the player
//   to the Stranger, for whom a CGun is right.
//   1: shipped behaviour — every hero starts with the pistol.
//   0: CDemonMission::createOneHero gives each newly built player hero what its
//      class actually attacks with, or nothing when it attacks bare-handed
//      (Haystack and IcePick). The Colonel gets a pistol of his own, which
//      HERO_ACTIONS lets him draw and fire, with a reserve that never runs out.
//      Inventory contents only; no fire path and no damage changes. NPCs of the
//      same classes are untouched, and a hero carried over from a previous
//      mission keeps the inventory it earned. See hero_weapon.h for the models
//      chosen, where the slot's text comes from, and why this is not done from
//      the constructors. Also covers how a weapon with no ammunition is
//      presented: CInventory::renderAllItems suppresses the HUD ammo readout
//      for the two such weapons the shipped game could reach (a CLightGun by
//      class, a CMelee by category 3) but not for CBaronWeapon, which is
//      neither - so Scat's summon printed the 20 rounds of type 0 that
//      CWeapon::ctor left on it and that nothing reads or decrements. The
//      same goes for CShovel, which the melee classes' slot items and Moloch's
//      amulet are built as.
//      In a network game Scat also gains a pistol as a second weapon, with the
//      Baron keeping the starting selection. Its reserve is restored after each
//      shot: collecting ammunition runs through the pickup machinery, which is
//      CStranger's alone, so a finite magazine would be spent permanently the
//      first time it emptied.
//      Player heroes are also kept from holding what their class cannot use,
//      both from the cheat menu and from Gabriella's own pickups: Gabriella
//      takes guns but no melee weapon (CMelee::fire is an assert) and no gas
//      mask; every other class but the Stranger takes health items only, so
//      Scat and the Colonel keep just the weapons installed for them. The
//      table is in hero_weapon.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_HERO_WEAPON=1.
#ifndef NOCTURNE_AUTHENTIC_HERO_WEAPON
#define NOCTURNE_AUTHENTIC_HERO_WEAPON 0
#endif

// NOCTURNE_AUTHENTIC_HERO_ACTIONS
//   What the fire button does for the eight playable classes that are not the
//   Stranger, and whether any of them can break a grab.
//
//   All three parts below have one cause and one excuse. The shipped options
//   screen pinned the player to the Stranger, so no other class's fire path was
//   ever exercised, and each was left in a different unfinished state. They are
//   one flag because they are one question — is a class other than the Stranger
//   actually playable — and because a build that wants any of them wants all of
//   them.
//
//     interaction   Six of the nine classes reach the CHero interaction set from
//                   fire: tryInteract, a door, a conversation, a lever. CScat and
//                   CMoloch reach none of it — CScat::process goes from the button
//                   straight to the weapon, CMoloch::process reads fire only to
//                   struggle out of a grab. In a mission built around levers and
//                   locked doors that is a hero who cannot finish the level. None
//                   of it needs animation: CHero::tryOpenDoor calls
//                   CDoor::onOpened and CHero::executeLeverPull calls
//                   CLever::activate, which is why the other five work without
//                   the opendoor/pulllever motions only STRANGER.SKL carries.
//     sheathed fire With the weapon put away the melee heroes treat fire as the
//                   action button, and when nothing is found they do not stop:
//                   the binary jumps past the guard that would have suppressed
//                   the attack and swings anyway. In CSvetlana::process that is
//                   the JMP at 005d90cc landing on 005d9015, one instruction past
//                   the TEST/JZ at 005d9011 every successful interaction branches
//                   to; CIcePick and CHaystack are assembled the same way. It is
//                   deliberate in the original, not a decompilation artifact.
//     grab escape   Eight classes read grabbed_by only to face the grabber, call
//                   its attractActorToward and play a struggle motion; not one
//                   calls releaseFromGrab, so the grab ends when the grabber says
//                   so. Only CStranger's own grab_timer releases him, after 1.5
//                   seconds. Not survivable: CSentinel::attractActorToward moves
//                   the victim with setPositionAndOrientation, a teleport with no
//                   collision test, so a sentinel that never reaches its release
//                   event drags the hero through walls and off the map while
//                   mashing fire does nothing. The other two are harmless —
//                   CImp's moves nobody, CCharacter's pulls horizontally and caps
//                   the step at delta_time * 5 — but CSentinel's snaps the victim
//                   onto the midpoint of its claw bones on all three axes,
//                   uncapped.
//     health items  Using a health item, autoUseHealth and the health bar on
//                   damage are CStranger's alone (CStranger::processFrame and
//                   ::processDamage). Only CStranger, CScat and CIcePick tick
//                   CInventory::updateInventory, so for the rest the HUD timers
//                   never run down. CIcePick::ctor sets hit_points to 300 and
//                   leaves max_hit_points at 100, and the health code assumes a
//                   maximum of 100 throughout: the HUD figure fills from
//                   hit_points * 0.01, CHealthItem::useItem adds hp_restored as
//                   flat HP (the inventory prints it as a percentage) and caps at 100,
//                   CInventory::select refuses an item above 98, and the typed
//                   god-mode and health cheats set 100.
//     Scat's aim    CScat::updateAiming in auto-aim mode seeds its desired
//                   angles from the current ones, so when the target dies or the
//                   weapon is holstered the aim holds where it was. Only firing
//                   with no target snaps it back to centre.
//     weapon switch CGabriella::updateWeaponPosition sets the state of the
//                   selected weapon only, so a weapon switched away from stays
//                   IN_HAND. For the Baron that leaves him summoned. Switching
//                   back to him while he is still going away re-attaches him,
//                   and GOAWAY's signal 110 then clears that summon
//                   (CBaron::advanceMotion), leaving him frozen and undrawn.
//     held fire     CGabriella::updateAimTracking, in auto aim with no target,
//                   drops aim_weight on every frame fire_state is not 2, and
//                   canFireWeapon needs it at 1. A weapon that keeps fire held
//                   (tommy gun, flame thrower, light gun) fires every other
//                   frame and her arm bobs with the weight. CScat::process
//                   clears fire after every shot, which suits its AI (one
//                   fire per shot) but makes a player press again each time.
//     pickup button CGabriella picks up and rummages through her own
//                   findAndPickupNearbyObject, but only from use_item; every
//                   other class picks up from the action button.
//     strafing      GABRIELA.SKL authors STRAFE_L and STRAFE_R, and
//                   CGabriella::process moves her by their blend weights, but
//                   nothing ever selects them from strafe input. Their 3 s
//                   loop steps at a sixth of the Stranger's rate while she
//                   moves at his speed.
//     unarmed kick  GABRIELA.SKL authors "gab kick door open", a left-leg kick
//                   in state KICK_DOOR, and nothing ever asks for it.
//     turning       GABRIELA.SKL authors TURN_LEFT and TURN_RIGHT, and
//                   nothing ever asks for them.
//     fall damage   Only CStranger::processFrame reads the speed a landing
//                   was made at. Every other class lands from any height
//                   unhurt.
//     cold breath   Only CStranger, CSvetlana and CNPC call
//                   CCharacter::processSmoking, so the other six stand in a
//                   cold set without breath.
//     ladders       CGabriella::tryClimbLadder asks for LADDER from any
//                   state but only STAND routes there; pressed while moving,
//                   she keeps ladder_to_climb and runs on without collision.
//                   It takes a ladder only within 0.3 units of its centre
//                   line, and her climb is about half the Stranger's speed.
//     punch sounds  CHaystack::checkMeleeHit discards checkCylinderCollision-
//                   World's result and plays nothing (004f1b36), where
//                   CIcePick::performMeleeAttack plays a punch on a hit.
//
//   1: shipped behaviour — Scat and Moloch can interact with nothing, sheathed
//      fire falls through to an attack, only the Stranger can break a grab
//      while the sentinel's carry ignores the world, and only the Stranger can
//      use a health item or sees his health bar when hit.
//   0: Scat and Moloch reach the same interaction set the other melee heroes
//      use, through the shared nocturne_hero_interact; sheathed fire is only the
//      action button, and the attack needs the weapon drawn; a hero of any class
//      breaks out on the Stranger's own 1.5 second timer through the game's own
//      CHero::releaseFromGrab, playing its skeleton's GETGRABBED while held and
//      its ESCAPEGRAB or PUSHOFF on the way out (the Colonel's struggle asked
//      for state 9, DRAW, rather than his PUSHOFF at 0x0b); a player Svetlana
//      can be grabbed at all, where CSvetlana::getGrabbed refuses every grab
//      (her NPC still does); and the sentinel
//      reaches the same claw point
//      through CCharacter::moveAndCollide, so the carry stops at geometry and
//      keeps area_id right. Every player hero spends a selected health item on
//      use_item, is rescued by autoUseHealth under the Stranger's test, shows
//      its health bar when hit, and has its inventory ticked. IcePick's maximum
//      is 300, and every one of those sites works from the hero's own
//      max_hit_points: the figure fills as a fraction of it, items restore
//      hp_restored percent of it and cap at it,
//      select refuses above 98% of it, and the cheats restore it. Scat's auto
//      aim eases back to centre at its normal turn rate once it has no target.
//      A Baron called back while going away stays summoned and rises again,
//      and a player's Scat who puts the Baron away while standing dismisses
//      him rather than leaving him out.
//      Gabriella stows the weapon she switched away from, as Scat does, and
//      holds her aim while fire is held on a continuous weapon, and her
//      action button tries her own pickup first; she strafes on the
//      Stranger's test, with the strafe played at twice its authored rate; with
//      her weapon away and nothing else to act on, the action button kicks an
//      enemy in reach in front of her for 10-15 damage and a short shove;
//      she steps through her turn motions when turning in place; she takes a
//      ladder on the Stranger's test, only from STAND, lets go of one whose
//      state never started, and climbs at 1.75 times her authored rate;
//      her dynamite charge lights the fuse, which her code never did, so the
//      stick no longer explodes as it leaves her hand; she aims and charges
//      the throw by the Stranger's rules, throws it one-armed overhand, and
//      the charge shows his throw arc; her action button throws a
//      throwable carried object by his rules and puts anything else she
//      carries down on his floor test; her use_item uses the selected item,
//      as his does; and she can pick up and wear the gas mask, her arm posed
//      to her face in place of his motions (hero_gabriella.h). A player's
//      Scat keeps firing while fire is held; his AI is unchanged. Moloch's fire
//      strikes in demon form, alternating two of his unused attack motions
//      (hero_moloch.h). The Colonel's draw and fire layer his unused "draw" and
//      "shoot" motions over his upper body, so he keeps moving (holstering
//      plays "draw" backwards), and fire the pistol
//      HERO_WEAPON gives him; his arm aims it at the nearest enemy in front of
//      him, or level with look up/down, with Scat's laser sight
//      (hero_colonel.h). Every player hero but Moloch, who has no death of
//      his own, and Svetlana, who makes high jumps, takes the Stranger's fall
//      damage under his two fall flags, dying in its own class's death
//      (hero_fall.h), and every player hero but Moloch breathes in a cold set
//      as he does (hero_breath.h). A player's Moloch,
//      whom the inherited CCharacter::processDamage never hurt, takes damage
//      down to 1 hit point and no further, cannot be blown or cut apart, and
//      regenerates (hero_moloch.h). A player's Colonel dies in COLONEL.SKL's
//      DIE, where his processDamage asked for DAMAGE2 and he never died, and
//      breaking out of a grab hits and shoves back every enemy around him
//      (hero_colonel.h). A player hero killed while its DIE request has no
//      route, or is overridden by locomotion, is put into DIE rather than left
//      standing at zero hit points, and a player Svetlana does not regenerate
//      while dead (hero_death.h). Haystack's punch that lands plays his
//      box-punch, except in SPAR, whose motions sound their own blows; and
//      Moloch's plays IcePick's punch.
//
//      Not included: object pickup for classes other than Gabriella, using
//      items other than health for classes other than Gabriella, and box
//      pushing, which sit on carry-hand state
//      these classes do not maintain;
//      and scripted grabs, which still cannot be escaped. The grab escape is
//      given to every hero rather than only the player's, because control_type
//      is per-machine and gating on it breaks lockstep. See hero_interact.h,
//      hero_grab.h, hero_items.h and hero_gabriella.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_HERO_ACTIONS=1.
#ifndef NOCTURNE_AUTHENTIC_HERO_ACTIONS
#define NOCTURNE_AUTHENTIC_HERO_ACTIONS 0
#endif

// NOCTURNE_AUTHENTIC_INPUT_REPEAT
//   Holding fire with no ammunition retriggers the dry-fire click every frame,
//   so the repeat rate is the frame rate: rough on period hardware, a buzz at
//   60fps and above.
//
//   NOT A BOX'S PUSH SOUND. A push sound restarting every frame, and a box
//   that will not move, came from the CStranger::processFrame keep, not the
//   binary: Ghidra lost the stack depth across two PUSHes between the FPU
//   loads at 005bcf5b-005bcfd2 and read the box's centre and half-extents out
//   of the wrong slots, so the test that keeps a push going failed every frame,
//   stopPushingBox killed the sound, and the held press took the box again.
//   The keep now computes them as the asm does, as Gabriella's always did.
//
//   NOR THE PUSH-BOX BRANCH. CStranger::handleActionButton clears
//   player_input.action_state.fire in every successful branch but the push
//   (LAB_005c5db0 has no `MOV [EBX + 0xbe38], 0`), and that is required, not a
//   defect. fire is latched: processKeyboardControls writes it only when the
//   key changes, so it stays 1 while the button is held. A push is carried by
//   CStranger::processFrame's pushed_object branch, which keeps the box only
//   while fire reads non-zero, and handleActionButton is not called at all
//   while a box is held (bVar13 is cleared with pushed_object set), so a held
//   press cannot re-enter it. Clearing fire there ends every push the frame
//   after it starts: a pushable box, the castle chapel's statue among them,
//   never moves.
//
//   FIRING AN EMPTY WEAPON. Holding fire with no ammunition retriggers the
//   dry-fire click every frame. CWeapon::fire is the single ammunition test for
//   all six weapon classes and returns 0 when empty; each subclass then plays
//   its own click ("45-dry-!.wav", "shotgun-noammo.wav") and returns. Nothing
//   on that path advances any timer, and the gates in
//   CStranger::handleFireButton -- kickback, recoil, isReadyToFire -- are all
//   still satisfied next frame because a shot that did not happen moved none of
//   them. Holding the trigger is meant to keep firing, so the handler
//   deliberately does not consume the press; it is the failure path that is
//   missing a rate limit rather than the input handling.
//
//   1: shipped behaviour — the click restarts at the frame rate.
//   0: a failed fire arms CWeapon::fire_cooldown_timer so the click cannot
//      retrigger until it expires. That timer is the engine's own: CWeapon::ctor zeroes
//      it, CWeapon::process counts it down, CWeapon::isReadyToFire is the gate
//      that reads it, and nothing in the shipped binary ever sets it, so this
//      uses the mechanism as built rather than adding state.
//
//   Override with -DNOCTURNE_AUTHENTIC_INPUT_REPEAT=1.
#ifndef NOCTURNE_AUTHENTIC_INPUT_REPEAT
#define NOCTURNE_AUTHENTIC_INPUT_REPEAT 0
#endif

// NOCTURNE_AUTHENTIC_PUSH_SOUND
//   How often a pushed box is heard. CHero::tryPushNearbyBox plays the box's
//   pushSound once, as the push is taken, through playAmbientSound, which
//   does not loop; nothing plays it again until the push is let go and taken
//   anew. A push is a run of shoves, each moving the box as the push motion
//   passes its marker (CBoxActor::resolveRayPush), so a long push - the castle
//   chapel's statue - scrapes on its first shove and slides silently after.
//   1: shipped behaviour - one scrape per push.
//   0: each shove that moves the box plays the scrape again once the last one
//      has finished, never over it, under the same handle stopPushingBox
//      kills. See shims/game/box_push.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_PUSH_SOUND=1.
#ifndef NOCTURNE_AUTHENTIC_PUSH_SOUND
#define NOCTURNE_AUTHENTIC_PUSH_SOUND 0
#endif

// NOCTURNE_AUTHENTIC_CLOTH
//   Whether character cloth comes to rest against the body. As shipped,
//   CCloth::applyConstraints pushes a vertex inside a collision bone to 1.05
//   times its radius, past its surface, and the push becomes speed, so cloth
//   resting on the body bounces off it. On a bone wider than deep the push
//   puts the vertex at the angle it was at rather than out along its own line
//   from the axis, so each touch also slides it round the bone, and the cloth
//   circles. And a character not drawn skips its cloth
//   (CCharacter::applyGestureLookAt), which on its return swings by the whole
//   way the character went unseen, in one step; cloth is set up in the shape
//   it was made in, so the first time it is seen it falls into place on
//   screen. Whether cloth steps is decided by the frame before's drawing, so
//   the first frame a character is drawn again shows its cloth as last seen,
//   on a body since posed and moved anywhere, and a character warped or put
//   in place by a skipped cutscene swings its cloth by the whole way at once.
//   The bones are thinner than
//   the body they stand for, so cloth sinks into the arms, chest and legs it
//   lies on, and cloth lying on the body is drawn at its own depth, which the
//   depth buffer cannot tell from the body's, so the body shows through.
//   CCloth::process steps cloth once a frame by the frame's time, and
//   every setting is per step, so cloth swings more the faster the game runs:
//   Svetlana's cape sways with her idle five times as far at 60 frames a
//   second as at 30.
//   1: shipped behaviour.
//   0: a vertex inside a bone goes straight out from the bone's axis to its
//      surface, a vertex a little inside the body's own mesh (on the cloth's
//      bones) is put just outside it, cloth is drawn 0.11 ft nearer the
//      viewer along its line of sight, an unseen character's cloth follows
//      it, and cloth first seen since it was set up or unseen over half a
//      second while its character moved or changed pose, or whose
//      character went or turned further than anyone on
//      foot can (60 ft or two turns a second), is stepped where the
//      character stands until it is still, before it is drawn. Cloth steps 30
//      times a second whatever the frame rate, and is drawn between its last
//      two steps. The bones keep their shapes, the step is unchanged, and no
//      .CTH changes. See
//      shims/game/cloth_settle.h, and research 26 and 27.
//
//   Override with -DNOCTURNE_AUTHENTIC_CLOTH=1.
#ifndef NOCTURNE_AUTHENTIC_CLOTH
#define NOCTURNE_AUTHENTIC_CLOTH 0
#endif

// NOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA
//   Whether 2D text inherits the 3D renderer's leftover alpha. The font's
//   blend routine scales every glyph's coverage by a global the 3D pass owns:
//
//       render_color = g_CurrentRenderColor;                    ; 004ce240
//       alpha        = (coverage * render_byte) >> 8;
//       mixed        = text_byte * alpha + dst_byte * (0xff - alpha);
//
//   g_CurrentRenderColor is written only by engine/3d.c setRenderAlpha, which
//   CDemonRenderer::setRenderAlpha calls on behalf of whichever actor is being
//   drawn -- 0x808080 for a bullet-hole decal, 0xd1d1d1 for glass, 0xbbbbbb
//   for Svetlana -- with renderOpaqueActors resetting it to 0xffffff between
//   actors. Nothing resets it before the 2D pass, so a glyph is blended at
//   whatever alpha the last actor of that frame happened to leave behind, and
//   with a low value the text mixes into the scene instead of over it.
//
//   Measured on the death banner, which is the easiest place to see it: over
//   30 captured frames the scene was byte-identical (two sample patches held
//   96 and 110 in every frame) while the banner's red fell 189 -> 87 and then
//   snapped back to 189 the moment the actor responsible stopped rendering.
//   It reads as the text fading out and popping back at full colour. Any text
//   drawn while an alpha-blended actor is on screen is affected the same way;
//   the banner only makes it obvious because it sits still for four seconds.
//
//   The 3D pass is not the only source. The 2D pass clobbers the same globals
//   on the way through, and the two writers ahead of the death banner are both
//   FADING ones that never restore full opacity:
//
//       CInventory::renderAllItems  setRenderAlpha(message_display_timer * 65535)
//       CGame::renderOverlay        setRenderAlpha(message_timer * 65535)
//
//   renderOverlay only sets 0xffff inside its g_OverlayDisplayTimer block and
//   renderSubtitles only when a subtitle is actually up, so neither is a
//   reliable reset. So one reset before the 2D pass is not enough for the
//   banner: renderOverlay runs after it and re-clobbers. The banner needs its
//   own reset immediately ahead of its draw, which is where the second gate in
//   CGame::processFrame sits.
//
//   Resetting means calling setRenderAlpha, not assigning the colour. The two
//   glyph paths in CBitFont::drawCharacter read DIFFERENT globals -- the 16bpp
//   path multiplies by g_CurrentAlphaValue directly, the 32bpp path goes
//   through drawAlphaBlendedPixels, which reads g_CurrentRenderColor -- and
//   setRenderAlpha is what keeps the pair consistent: it shifts its argument
//   down 8, clamps to 0xff into g_CurrentAlphaValue, then replicates that into
//   g_CurrentRenderColor. Writing g_CurrentRenderColor = 0xffffff on its own
//   fixes 32bpp and leaves 16bpp reading a stale g_CurrentAlphaValue.
//
//   1: shipped behaviour -- glyph alpha follows the last write, 3D or 2D.
//   0: full opacity is restored before the 2D pass and again immediately
//      before the death banner, so subtitles, overlay text and the banner
//      blend at their own alpha. The 3D pass is unaffected: every actor sets
//      the value it wants on the way in, so nothing downstream reads a reset.
//
//   Override with -DNOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA=1.
#ifndef NOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA
#define NOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA 0
#endif

// NOCTURNE_AUTHENTIC_BOTTOMLESS_FALL
//   What happens to a character who falls out of the world. Death is gated
//   entirely on landing: CStranger::processFrame runs its fatal-landing branch
//   only under `if (is_on_ground != 0)`, and is_on_ground is set by
//
//       if (position.y < closest_distance_threshold + 0.1f) is_on_ground = 1;
//
//   With no floor beneath him the ground query never reports one, so nothing
//   in that chain fires -- no 9999 damage, no motion state 0x12, and so
//   CCharacter::getDeathState (which reads the *animation state name*, not
//   health) never returns DEAD and CGame::runGameSession never starts its
//   four-second game-over timer.
//
//   Measured on a pit fall: the ground query returns a phantom floor that
//   trails the hero down -- `threshold - y` held between -9.7 and -8.7 for the
//   whole descent, where standing on real ground gives exactly 0.0 -- which
//   makes the landing test `y < y - 9` false by construction. The collision
//   grid spanned y -239.6..184.8; the hero fell to y -1759.6, some 1520 units
//   past the bottom of it, before clipping stray geometry and coming to rest.
//   At the 16 Hz sim rate that is roughly 36 seconds of falling before the
//   game acknowledges anything.
//
//   Only CStranger and CZombie implement fall damage at all. Every other
//   character -- CSvetlana, CScat and the rest -- has no landing branch, so
//   nothing gates them even after they hit something.
//
//   1: shipped behaviour -- a fall out of the world resolves whenever the
//      character happens to strike geometry, or never.
//   0: once a character is below the collision grid, nothing beneath him can
//      ever stop him, so the fall is resolved immediately: full damage through
//      the class's own processDamage, motion state 0x12, and fall-?.wav. The
//      hook is in CCharacter::process, which every character class calls, so
//      the classes that never had a landing branch are covered too, and the
//      vtable dispatch gives each one its own damage handling and sound.
//      Guarded on the grid being loaded -- cube_data present and a
//      non-degenerate bbox -- so a level with no collision cannot trip it.
//      Note the grid-level `triangle_count` is NOT a usable liveness test:
//      it reads 0 throughout normal play (the triangles hang off each cube,
//      which is where the debug dumpers read them from), so guarding on it
//      disables the check entirely.
//
//      The hook runs every frame the character is below the grid, so it has to
//      land its damage on the first call and then stop. Three details in the
//      hero damage paths decide whether it does:
//
//      - The damage carries DAMAGE_TYPE_FALL rather than the DAMAGE_TYPE_ATTACK_GENERIC
//        that SDamageInfo::ctor leaves in place. CStranger::processDamage gates
//        two things on `0xb < damage_type` -- the invincibility early-return,
//        and the auto-health rescue that puts hit_points back above zero after
//        a fatal hit. A fall out of the world is not survivable and not worth a
//        health item, so neither applies. DAMAGE_TYPE_FALL takes the same inert
//        path through CCharacter::processDamage's type dispatch as IMMUNE did:
//        no explode, shatter, dismember, decal or stagger.
//      - CHero::invincibility_timer is cleared before the call, as
//        CStranger::processFrame's own fatal-landing branch does.
//        CSvetlana::processDamage gates on `ABS(invincibility_timer) != 0.0`
//        without consulting damage_type, and re-arms it to 3.0f on every call,
//        so a per-frame hook that did not clear it would block its own damage
//        for as long as the character kept falling.
//      - The motion state and the sound follow only when hit_points has reached
//        0, matching the landing branch's `hit_points <= 0.0 || fatal` gate, so
//        fall-?.wav marks a death rather than an attempt.
//
//      Re-entry is bounded by hit_points alone: every death path clamps it to
//      exactly 0, which fails the `0.0 < hit_points` guard for good. The motion
//      controller's state_index cannot serve as that latch -- it holds the
//      *desired* state, which the character's own per-frame logic overwrites,
//      and getCurrentMotion lags it by however long the transition runs, or
//      indefinitely when the current motion has no transition to 0x12.
//
//   Override with -DNOCTURNE_AUTHENTIC_BOTTOMLESS_FALL=1.
#ifndef NOCTURNE_AUTHENTIC_BOTTOMLESS_FALL
#define NOCTURNE_AUTHENTIC_BOTTOMLESS_FALL 0
#endif

// NOCTURNE_AUTHENTIC_CHAPTER_SELECT
//   What START on the main menu offers. CGame::showChapterSelect decides by
//   probing for pod.ini:
//
//       p_Var3 = openFile("pod.ini", ...);
//       if (bVar8 || p_Var3 != (_FILE *)0x0)  -> "*.msn" file browser
//       else                                  -> Volume / Chapter pick lists
//
//   so a build with a pod.ini beside it gets the editor's mission browser and
//   one without it gets the retail storyline. That is a sensible test for
//   "am I sitting in a content tree", and a poor one for "does this player want
//   to pick a chapter" - a working copy has a pod.ini in it, so the chapter
//   lists the retail game shows are unreachable here however the game is built.
//   The multiplayer host had no version of this at all: hostNetworkGame calls
//   showFileSelectionDialog("*.msn") straight into g_CNetGamePtr->mission_name,
//   so hosting means picking out of a raw listing of world\ and knowing which
//   file is which chapter. This covers that call site too.
//   1: shipped behaviour — the presence of pod.ini decides for START, and the
//      host always gets the file browser.
//   0: START always offers the chapter lists, and so does hosting. The mission
//      browser is still one keystroke away in both: holding CTRL on START
//      passes select_mode 1, which takes the browser branch on its own, and
//      holding CTRL while hosting asks for it explicitly.
//
//   Override with -DNOCTURNE_AUTHENTIC_CHAPTER_SELECT=1.
#ifndef NOCTURNE_AUTHENTIC_CHAPTER_SELECT
#define NOCTURNE_AUTHENTIC_CHAPTER_SELECT 0
#endif

// NOCTURNE_AUTHENTIC_FRIENDLY_FIRE
//   Whether a hero's damage lands on another hero in a network game. The
//   shipped damage path has no notion of sides - SDamageInfo carries an
//   attacker and a wielder and nothing asks which team either is on, because
//   the game as shipped only ever had one hero in the world. With two, every
//   weapon works on both, and a guest can end the host's run with one shot.
//   1: shipped behaviour — heroes damage each other normally.
//   0: a hit whose attacker or wielder is a hero does nothing to another hero,
//      in a network game only. Single player is untouched, and so is anything
//      an enemy does. See net_friendly.h.
//
//   Symmetric: it also stops the host killing a guest. Making it one-way is a
//   single test in nocturne_net_friendly_fire_block if that is wanted.
//
//   Override with -DNOCTURNE_AUTHENTIC_FRIENDLY_FIRE=1.
#ifndef NOCTURNE_AUTHENTIC_FRIENDLY_FIRE
#define NOCTURNE_AUTHENTIC_FRIENDLY_FIRE 0
#endif

// NOCTURNE_AUTHENTIC_MELEE_PICKUP
//   Whether picking up a melee weapon already in the inventory fills a second
//   slot with it.
//
//   CInventory::addItem handles a CWeapon two ways. Anything that is not a
//   CMelee is checked against what is already held: the loop compares
//   getActorClassName on both and the two ammo_types, and on a match folds the
//   incoming weapon into the held one, prints "Found same weapon, increasing
//   ammoCount" and destroys it. A second shotgun tops up the first.
//
//   The CMelee test sits ahead of that and returns before it is reached:
//
//       items[item_count++] = item_actor;
//       markActorToDelete(mission, item_actor, 0);
//       onPickup(item_actor, this);
//       return 1;
//
//   The carve-out is deliberate, because the scan it skips could not be used
//   here — every melee weapon's class name is "CMelee", so comparing class
//   names would fold an axe into a stake. What is missing is a comparison that
//   does distinguish them. Without one, nothing about a melee weapon is ever
//   compared against the inventory, and every pickup appends: two axes off the
//   same rack are two entries reading the same name, the same description and
//   the same icon, with no way to tell which is selected.
//
//   1: authentic — every melee pickup takes another slot.
//   0: the CMelee branch scans first, on the model name rather than the class
//      name, which is also what the inventory itself keys an item's name,
//      description and icon off (CInventory::getItemDisplayName through
//      getItemModel). A pickup whose model is already held is discarded with
//      markActorToDelete(mission, actor, 1), the disposal the merge above uses;
//      the held weapon is kept, as it is there. Melee weapons with different
//      models are unaffected, so a hero still carries an axe and a stake.
//
//   Model is not a perfect proxy for identity: the acts place axe1.kfm at
//   15-50 damage with a 0.9 dismember chance in ACT2 and at 10-25 with 0.7 in
//   ACT4, and the inventory carries across a chapter. Keeping the held weapon
//   means the first of those two a hero meets is the one it keeps. The
//   alternative is holding both, which is what the shipped game does, and the
//   two are indistinguishable on screen.
//
//   Override with -DNOCTURNE_AUTHENTIC_MELEE_PICKUP=1.
#ifndef NOCTURNE_AUTHENTIC_MELEE_PICKUP
#define NOCTURNE_AUTHENTIC_MELEE_PICKUP 0
#endif

// NOCTURNE_AUTHENTIC_ELEPHANT_GUN_SHELL
//   Whether the elephant gun ejects a shell when it is worked after a shot.
//
//   The shotgun and the elephant gun are both fire_mode 2 and weapon_type
//   SHOTGUN, so after either one fires the Stranger plays the same layer action,
//   draw_shotGunRecoil. Partway through it, CStranger::updateWeaponLayerActions
//   works the weapon by class name:
//
//       if (t crossed 0.6 && isOfClass(weapon, "CShotgun"))
//           weapon->onFired();
//
//   CElephantGun derives from CWeapon, not CShotgun, so the elephant gun goes
//   through the motion and never ejects. Its onFired is as complete as the
//   shotgun's - it throws shell.kfm and plays "sh-cock.wav" - and that call is
//   the binary's only caller of any onFired, so it never runs. sh-cock.wav
//   never shipped either: SOUND.POD's audit log names SH-COCK.WAV, but none of
//   its 732 files is that, and playing it reports "Can't find wav".
//
//   1: authentic — only the shotgun ejects a shell.
//   0: the elephant gun ejects one at the same point, for the Stranger and for
//      Gabriella (hero_gabriella.h), and cocks with the shotgun's
//      shotgun-cock.wav.
//
//   Override with -DNOCTURNE_AUTHENTIC_ELEPHANT_GUN_SHELL=1.
#ifndef NOCTURNE_AUTHENTIC_ELEPHANT_GUN_SHELL
#define NOCTURNE_AUTHENTIC_ELEPHANT_GUN_SHELL 0
#endif

// NOCTURNE_AUTHENTIC_HELD_WEAPON_STATE
//   Whether Gabriella re-sets her weapon's state every frame.
//
//   CGabriella::updateWeaponPosition places the selected weapon at her hip or
//   in her hand each frame, and with it calls the weapon's setWeaponState - 1
//   below a draw_blend of 0.64, 2 above - every frame, whether or not the
//   state changed. The Stranger calls it only as he draws or holsters
//   (CStranger::updateWeaponLayerActions). Three weapons do more than store
//   the state:
//
//       CTommyGun::setWeaponState   killSfx(sfx_handles[0])
//       CMelee::setWeaponState      blood_spurt_count = 0
//       CBaronWeapon::setWeaponState  attach or detach the Baron
//
//   So her tommy gun's firing loop, m-gun1.wav, is killed the frame after
//   CTommyGun::process starts it: each shot plays only the start of the
//   sample, restarted twice per shot, and never reaches the m-gun-t.wav tail
//   that process plays when firing stops - muffled beside the Stranger's.
//   The Baron is re-attached to her every frame, and a melee weapon's blood
//   never builds up - she holds one only under NOCTURNE_AUTHENTIC_HERO_WEAPON
//   1, which lets a player Gabriella pick one up, or as an NPC.
//
//   1: authentic — the state is set every frame.
//   0: it is set only when it changes.
//
//   Override with -DNOCTURNE_AUTHENTIC_HELD_WEAPON_STATE=1.
#ifndef NOCTURNE_AUTHENTIC_HELD_WEAPON_STATE
#define NOCTURNE_AUTHENTIC_HELD_WEAPON_STATE 0
#endif

// NOCTURNE_AUTHENTIC_ITEM_NAMES
//   Whether a generated actor name can repeat the name of a carried item.
//
//   CDemonMission::generateUniqueActorName tests each candidate with
//   findActorByName (CALL at 005246c4), which walks only the mission's actor
//   list. Inventory items are not on that list — CDemonMission::writeFile saves
//   them as a separate inventory section — so every weapon a cheat or pickup
//   adds gets the same name as the one already carried: seven CMelee all
//   "Melee0". A save then holds duplicate names, and loadActor resolves a
//   reference such as the hero's weapon to whichever comes first.
//
//   1: authentic — candidates are checked against the actor list only.
//   0: candidates are also checked against every CHero's inventory, the set
//      writeFile saves, so each carried item keeps a distinct name.
//
//   Override with -DNOCTURNE_AUTHENTIC_ITEM_NAMES=1.
#ifndef NOCTURNE_AUTHENTIC_ITEM_NAMES
#define NOCTURNE_AUTHENTIC_ITEM_NAMES 0
#endif

// NOCTURNE_AUTHENTIC_SHADOW_DEPTH_READ
//   How wide an element CDemonRenderer::depthTest reads during a shadow pass.
//
//   depthTest picks its depth buffer on CDemonRenderer::shadow_pass_active,
//   which setShadowPass writes alongside g_TexturesDisabled;
//   CDemonLight::beginScene and beginBackgroundScene set it and the matching
//   endScene clears it. Clear, it reads
//   g_ZBufferScanlineArray, whose rows are laid out render_width * 4 apart and
//   whose elements are 32 bits. Set, it reads g_ScreenBufferArray, whose rows
//   CDemonLight::beginScene has just repointed at that light's shadow buffer:
//
//       saved_screen_buffer_rows[y] = g_ScreenBufferArray[y];
//       g_ScreenBufferArray[y] = shadow_depth_buffer + shadow_map_width * y;
//
//   shadow_depth_buffer is a ushort *. CDemonLight::init allocates it as
//   shadow_map_width * shadow_map_height * 2 + 0x210 and the clear memsets
//   width * height * 2; renderDepthOnlyStandard, the span writer that fills it,
//   indexes it as (ushort *)g_ScreenBufferArray[y] + x and stores
//   depth_current >> 8; CDemonLight::drawShadowDepthBuffer reads it back at a
//   shadow_map_width stride. Every other party to the buffer treats it as 16
//   bits per pixel.
//
//   depthTest reads it as 32. It therefore takes four bytes from byte offset
//   4x where two were written at 2x: the wrong pixel, as a pair of adjacent
//   depths spliced into one value, and past the end of the row for any x above
//   half the width. On the last row that leaves the allocation — the 0x210 of
//   slack on the end absorbs it only up to a shadow map about 266 wide.
//
//   The comparison either side of the read is not affected. Edge setup seeds
//   depth_current as transformed_z * 0x100 minus the bias, and the writer
//   stores that >> 8, so what lands in the buffer is in the same units as the
//   transformed_z depthTest compares it against.
//
//   1: authentic — 32 bits, wrong pixel, and a read off the end of the buffer
//      on a shadow map wider than about 266.
//   0: 16 bits, which is the element renderDepthOnlyStandard wrote.
//
//   Override with -DNOCTURNE_AUTHENTIC_SHADOW_DEPTH_READ=1.
#ifndef NOCTURNE_AUTHENTIC_SHADOW_DEPTH_READ
#define NOCTURNE_AUTHENTIC_SHADOW_DEPTH_READ 0
#endif

// NOCTURNE_AUTHENTIC_BODY_PART_BAKE
//   When a dismembered CBodyPart stops being drawn per frame.
//
//   dismemberPartInternal creates the part with render_in_background = 1.
//   Once its physics box settles, CBodyPart::renderBackground sets it to 2 on
//   its next call whatever layer_flag is (0041964c..00419664; only the 0 -> 1
//   step tests layer_flag), and renderOpaque skips any part at 2. When that
//   call is a dynamic light's shadow pass (renderStaticLights passes
//   layer_flag 0), the part is drawn into the light's shadow map and never
//   into the camera image, so it vanishes the next time its pixels are
//   repainted - under a flashlight at once - until setCameraView bakes it.
//
//   1: shipped behaviour - any renderBackground call moves a settled part to 2.
//   0: only a call with layer_flag set does; any other pass leaves the part at
//      1, where renderOpaque keeps drawing it.
//
//   Override with -DNOCTURNE_AUTHENTIC_BODY_PART_BAKE=1.
#ifndef NOCTURNE_AUTHENTIC_BODY_PART_BAKE
#define NOCTURNE_AUTHENTIC_BODY_PART_BAKE 0
#endif

// NOCTURNE_AUTHENTIC_MOTION_TWEEN_INIT
//   CMotionController's tween fields before its first tween.
//
//   The ctor (0052d570), reset and clearTweenState write +0x0..+0x8, +0xc,
//   +0x14, +0x28, +0x2c, +0x30 and +0x50; tween_speed, tween_target_motion,
//   tween_target_frame, tween_direction and tween_set_new_state (+0x10..+0x24
//   less +0x14) are never written, and debugMalloc does not clear. A
//   MOTION_CMD_WAIT_EXIT transition sets in_transition without starting a
//   tween, after which setDesiredState reverses the transition when
//   tween_direction reads 0, swapping current_motion_index with whatever
//   tween_target_motion holds.
//
//   1: shipped behaviour - the fields hold whatever the heap held.
//   0: the ctor zeroes them, with tween_direction 1, the value every finished
//      tween leaves, so there is nothing to reverse.
//
//   Override with -DNOCTURNE_AUTHENTIC_MOTION_TWEEN_INIT=1.
#ifndef NOCTURNE_AUTHENTIC_MOTION_TWEEN_INIT
#define NOCTURNE_AUTHENTIC_MOTION_TWEEN_INIT 0
#endif

// NOCTURNE_AUTHENTIC_HW_SFX_FALLOFF
//   How loud a positional sound is under hardware mixing.
//
//   The software mixer (CSfxSlot::computeChannelVolumes) plays a positional
//   sound at chvol * ref / clamp(d, min_distance, max_distance). Under hardware
//   mixing, CDirectSoundDevice::applySfxChanges loads reference_distance (+0x100) and
//   max_distance (+0x108) but never min_distance (+0x104) (005af7cd..005af7e0),
//   passes ref * chvol as DirectSound's min distance, and divides the channel
//   volume out of SetVolume (FDIV ST0,ST0 at 005afa20). A sound whose
//   min_distance exceeds ref * chvol plays louder than in software; the pier
//   loop PIER59.WAV (ref 40, min 66.67, chvol 0.25) does so about 3x at 22 units.
//
//   1: shipped behaviour - min distance ref * chvol, unit volume.
//   0: min_distance and max_distance as DirectSound's distances, with
//      chvol * ref / min_distance as the volume, which reproduces the software
//      curve wherever that level does not exceed 0 dB.
//
//   Override with -DNOCTURNE_AUTHENTIC_HW_SFX_FALLOFF=1.
#ifndef NOCTURNE_AUTHENTIC_HW_SFX_FALLOFF
#define NOCTURNE_AUTHENTIC_HW_SFX_FALLOFF 0
#endif

// NOCTURNE_AUTHENTIC_CUE_RETRIGGER
//   Whether a script playSfx of a "cue" sound starts again while it is playing.
//
//   A level script re-runs every pass, and its conditions stay true for as long
//   as a trigger is occupied. ACT1's river block
//
//       if (Drown)
//           killcharacter($, drown)
//           playsfx(cue52.wav)
//
//   keeps firing while the drowned hero lies in TriggerDrownRiver. kill returns
//   early once the hero is dying; playSfx has no such guard, and startSfx takes
//   a fresh slot every call, so the sting stacks dozens deep.
//
//   1: shipped behaviour - every pass starts another copy.
//   0: a cue whose last start from a script is still playing is not restarted;
//      the script's handle name is bound to the copy already playing.
//
//   Override with -DNOCTURNE_AUTHENTIC_CUE_RETRIGGER=1.
#ifndef NOCTURNE_AUTHENTIC_CUE_RETRIGGER
#define NOCTURNE_AUTHENTIC_CUE_RETRIGGER 0
#endif

// NOCTURNE_AUTHENTIC_SCRIPT_QUIRKS
//   Whether the table of corrections to the shipped mission scripts is applied.
//
//   An unbraced if covers one command: CScript::step answers a false test
//   with skipCommands(next_cmd, 0), which passes one line, one {} block or
//   one nested if. TRAIN.SCR's :FallOffTrain gives its werewolf branch three
//   commands without braces, so a hero falling off the train skips only the
//   kill, is removed whole by deleteactor(@whotokill), and the else then
//   skips his own fallapart kill: he vanishes instead of coming apart. Of the
//   456 unbraced if and else in the 28 shipped scripts it is the only body
//   meant as more than one command; THEATER.SCR:456 and TOWN.SCR:1103 indent
//   lines after a goto that are not part of the body, so the rule itself
//   stays as shipped and each case is listed.
//
//   The dbSay lines MINE.SCR's gas room gives `$` are the Stranger's
//   recordings, which in a network game may be said by another hero.
//
//   1: shipped behaviour - every if covers one command, and every line plays
//      the voice and caption it was recorded with.
//   0: the entries in shims/game/script_quirks.cpp apply: TRAIN.SCR's
//      werewolf branch covers its three commands, and the gas room's lines
//      said by another hero are captioned with that hero's name, without the
//      Stranger's voice.
//
//   Override with -DNOCTURNE_AUTHENTIC_SCRIPT_QUIRKS=1.
#ifndef NOCTURNE_AUTHENTIC_SCRIPT_QUIRKS
#define NOCTURNE_AUTHENTIC_SCRIPT_QUIRKS 0
#endif

// NOCTURNE_AUTHENTIC_STATE_BLEND_WEIGHT
//   How much of a state CMotionController::getStateBlendWeight reports during a
//   tween between two motions of that same state.
//
//   Inside a tween it gives the target motion's state the tween's progress and
//   the current motion's state the rest, testing the target first. When both
//   motions are in the state asked about, only the target's share comes back, so
//   the state's weight drops to near 0 at the start and end of the tween. The
//   Stranger's "deadDrown" loops into itself through a 0.1 s tween, and
//   CStranger::makeDrawDecision draws the guns-out pose at 1 minus the DIE and
//   DEAD weights: each loop, a drowned Stranger with his guns out flashes upright
//   with his aim beams on. 55 motions in the shipped skeletons tween into their
//   own state (STAND, SPAR, BLIND, ...) and dip the same way.
//
//   1: shipped behaviour - the target motion's share alone.
//   0: 1 when both motions are in the state.
//
//   Override with -DNOCTURNE_AUTHENTIC_STATE_BLEND_WEIGHT=1.
#ifndef NOCTURNE_AUTHENTIC_STATE_BLEND_WEIGHT
#define NOCTURNE_AUTHENTIC_STATE_BLEND_WEIGHT 0
#endif

// NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME
//   What is drawn on the frame the goggles switch off mid-frame.
//
//   CGame::processFrame draws the world in one of two places: renderScene
//   before CGame::process if goggles_active is clear, renderGogglesView after
//   it if set. A letterboxed cutscene starting in CScript::step clears
//   goggles_active and runs evaluateVirtualDirector, which bakes the new
//   camera's background, between the two tests. Neither draw runs, and the
//   frame presents the bare bake: the room untextured, with no actors.
//
//   1: shipped behaviour - nothing is drawn that frame.
//   0: a frame that starts in goggles and ends out of them runs renderScene
//      after CGame::process, ahead of renderStaticLights as usual.
//
//   Override with -DNOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME=1.
#ifndef NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME
#define NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME 0
#endif

// NOCTURNE_AUTHENTIC_GOGGLES_CAMERA_HOLD
//   Whether a script's timed camera hold runs out while the goggles are on.
//
//   switchCamera(name, seconds) holds the view on a camera through
//   CDemonSet::setPendingCamera, and only evaluateVirtualDirector counts the
//   hold down. CGame::runGameSession does not run the director while the
//   goggles are on, so a hold set then waits, whole, for them to come off.
//   CASTLE1.SCR's ghoul spook holds cas2 for 3 s; set off with the goggles on,
//   it cuts the view to cas2 for 3 s whenever they next come off, wherever the
//   player is by then. In a network game the script runs on every machine, so
//   one player's spook does this to the other.
//
//   1: shipped behaviour - the hold waits out the goggles.
//   0: the hold counts down on every frame the goggles skip the director
//      (goggle_look.h).
//
//   Override with -DNOCTURNE_AUTHENTIC_GOGGLES_CAMERA_HOLD=1.
#ifndef NOCTURNE_AUTHENTIC_GOGGLES_CAMERA_HOLD
#define NOCTURNE_AUTHENTIC_GOGGLES_CAMERA_HOLD 0
#endif

// NOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD
//   Whether light filters a script added survive a save load.
//
//   Each HQ script (HQ-ACT1, 3, 4, 4B, 5) opens by appending its briefing
//   slides to the "projector" light with addLightFilter. Loading a save runs
//   startMission, whose loadSet re-reads the .SET and leaves the light with the
//   one filter HQ.SET ships; the save records only each light's on/off state,
//   and the opening lines do not run again. Every advanceLightFilter then wraps
//   on that one filter, so the briefing shows a single image throughout.
//
//   1: shipped behaviour - the slides are lost on a load.
//   0: after CScript::loadState, the addLightFilter lines of the script's
//      opening run that lie before the restored position are applied again,
//      giving the filter list a fresh start builds.
//
//   Override with -DNOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD=1.
#ifndef NOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD
#define NOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD 0
#endif

// NOCTURNE_AUTHENTIC_LOAD_WALK
//   What an NPC saved part way through a scripted walk does when the save
//   loads.
//
//   A save keeps each character's motion and frame, not where a script sent
//   it, and a loaded motion controller wants no state. CNPC::process picks
//   STAND or WALK only while a walk is under way, so an NPC loaded in its walk
//   or run motion plays it on with nothing to stop it, and its root motion
//   carries it forward for ever. HQ-ACT1's intro leaves the Colonel's walk to
//   WayPointCToElevator2 running when the cutscene ends.
//
//   1: shipped behaviour - the NPC walks on.
//   0: a save keeps the walks scripts have characters on, in a block after its
//      last section (shims/game/save_blocks.h), and a load takes them up
//      again. An NPC then left with no walk under way whose motion is in the
//      WALK or RUN state, as in a save without the block, is told to stand.
//
//   Override with -DNOCTURNE_AUTHENTIC_LOAD_WALK=1.
#ifndef NOCTURNE_AUTHENTIC_LOAD_WALK
#define NOCTURNE_AUTHENTIC_LOAD_WALK 0
#endif

// NOCTURNE_AUTHENTIC_LINE_STEP
//   Where a 2D line steps from one row or column to the next.
//
//   drawLine (004011b0) starts its error at twice the short side less the long
//   one, as Bresenham's does, but then steps it by the sides themselves rather
//   than by twice them. Its steps so come too late: a line one pixel off level
//   is flat up to its last pixel, which is left alone a row away. On the
//   automap it is a dot at the end of a wall that comes and goes as the map is
//   panned.
//
//   clipAndDrawLine (00402ca0) moves an end past the bounds onto their side and
//   has the shorter line drawn, whose steps fall elsewhere: a wall sliding past
//   the map's edge wavers along all of its length.
//
//   1: the shipped steps.
//   0: the error is stepped by twice the sides, so the steps are spread evenly
//      along the line, and one that is cut keeps the whole line's
//      (shims/core/screen_shapes.h).
//
//   Override with -DNOCTURNE_AUTHENTIC_LINE_STEP=1.
#ifndef NOCTURNE_AUTHENTIC_LINE_STEP
#define NOCTURNE_AUTHENTIC_LINE_STEP 0
#endif

// NOCTURNE_AUTHENTIC_HELPER_DEATH
//   What happens when a companion the mission needs (Svetlana in ACT1, Scat in
//   ACT2, Icepick in ACT3) dies.
//
//   The script focuses on the body, waits, fades out and runs "end", which only
//   sets CScript::mission_ended. runGameSession offers the Game Over menu only
//   for a dead hero, so the game drops to the main menu. While the script
//   waits its main loop is stopped, the drowning and pit checks with it, and
//   the hero can walk anywhere unharmed.
//
//   1: shipped behaviour - the player can roam, then lands on the main menu.
//   0: the hero is held still while the script camera is on a dead character
//      other than a player hero, and a session ended by "end" closes on the
//      Game Over menu.
//      See shims/game/helper_death.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_HELPER_DEATH=1.
#ifndef NOCTURNE_AUTHENTIC_HELPER_DEATH
#define NOCTURNE_AUTHENTIC_HELPER_DEATH 0
#endif

// NOCTURNE_AUTHENTIC_PAUSE_SOUND
//   What the pause menu does to the sound.
//
//   runGameSession opens the menu with CALL CSound::shutdown at 004db754,
//   whose resetSoundDevice kills every sound, and closes it with CALL
//   CSound::init at 004db97d, which starts the ambient loop and the event
//   list's sounds again from their beginnings. A line of dialogue is in
//   neither, so pausing a cutscene left it silent until its next line, and
//   the music began again from the top.
//
//   1: shipped behaviour - every sound stops, and only some start again.
//   0: the sounds playing are held where they are, while Options plays its
//      music, and Return, Save or Options carries on from the same sample. A
//      held sound lost to an Options change that reopens the output starts
//      again where it was. Load, Warps, Skip cinematic and Quit still shut the
//      sound down as shipped.
//      See shims/game/pause_sound.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_PAUSE_SOUND=1.
#ifndef NOCTURNE_AUTHENTIC_PAUSE_SOUND
#define NOCTURNE_AUTHENTIC_PAUSE_SOUND 0
#endif

// NOCTURNE_AUTHENTIC_LIGHT_OUTLINE
//   What happens to the flashlight's beam, or the light of a flame or lamp, when
//   its edge passes within a foot of the camera.
//
//   The beam's cone and a lamp's ball are drawn into g_CoronaDepthBuffer, and
//   only the backdrop behind them is lit. rasterizePolygonCustom shifts each
//   vertex's 1 / depth left by 8 (SHL EAX,0x8 at 005fd81e), which no longer fits
//   in 32 bits nearer than a foot. The depth between wraps round to a far one,
//   and a sharp-cornered patch of the ground under the light stays dark, like a
//   shadow of nothing there.
//
//   1: the wrapped depths, as shipped.
//   0: the outline says where on the screen to look and no more. Each pixel is
//      tested against the light's own view or radius after it in any case,
//      which rules out all the depth was there to.
//
//   Override with -DNOCTURNE_AUTHENTIC_LIGHT_OUTLINE=1.
#ifndef NOCTURNE_AUTHENTIC_LIGHT_OUTLINE
#define NOCTURNE_AUTHENTIC_LIGHT_OUTLINE 0
#endif

// NOCTURNE_AUTHENTIC_CLIPPED_FACING
//   Which way rasterizeTriangle (005fcfc0) and rasterizePolygonCustom (005fd4e0)
//   take a clipped polygon to face.
//
//   They test its first three corners alone. When a corner has only just crossed
//   the edge of the view, clipping puts two corners in one place, the three
//   enclose nothing, and the whole polygon is dropped as facing away. In a
//   light's shadow map that takes a wall or floor triangle out for a frame, and
//   a shadow the shape of the triangle blinks on or off as the light sways.
//   clipper.c's polygons are tested by every triangle in them, and do not blink.
//
//   1: the first three corners, as shipped.
//   0: the area all the corners enclose (polygon_facing.h).
//
//   Override with -DNOCTURNE_AUTHENTIC_CLIPPED_FACING=1.
#ifndef NOCTURNE_AUTHENTIC_CLIPPED_FACING
#define NOCTURNE_AUTHENTIC_CLIPPED_FACING 0
#endif

// =============================================================================
// C. THE SHIPPED BINARY IS NOT WRONG, WE PREFER OTHERWISE
// =============================================================================
//
// No defect to point at. These change something the original did on purpose,
// because the alternative is nicer to use or to work on, so the case for 0 is
// an argument rather than an address.

// NOCTURNE_AUTHENTIC_PICKUP_WIELDS
//   Whether picking a weapon up off the ground draws it.
//
//   CInventory::addItem ends with
//
//     if (weapon != NULL && this->selected_weapon == NULL)
//         selectWeapon(this, weapon, 5, 1);
//
//   so a weapon collected with the slot empty is selected on the spot, and one
//   collected while something is already held goes quietly into the pack. The
//   binary is not consistent about it: a CMelee takes an earlier return, several
//   lines above that block, and is never selected however empty the slot is. So
//   the shipped game already has two rules for the same action, and which one
//   applies depends on the class of what you walked over.
//   1: shipped behaviour — a gun taken into an empty slot is drawn at once, a
//      shovel or an axe is not.
//   0: every weapon behaves the way a melee weapon already does. A pickup is
//      collected and nothing is drawn; what the hero holds changes only when the
//      player asks for it. One rule for the whole action rather than one per
//      class, and the draw it removes is one the player then has to undo:
//      collecting an item needs the guns put away, so a weapon that arrives
//      drawn costs a holster press before the next thing on the floor can be
//      taken. In a room with several weapons lying about that is one per weapon.
//      Note that the guard above means this only ever fires into an empty slot —
//      the shipped code never swapped a held weapon out, so that is not what is
//      being avoided here.
//
//   The selection above is only half of it, and the quieter half. A weapon being
//   picked up sits in carry_hands[1] for the length of the animation, and
//   CStranger::updateWeaponLayerActions reads that hand ahead of the inventory:
//   with the guns out it casts whatever is held to CWeapon and wields it on the
//   spot, several frames before addItem is ever reached. That path never touches
//   selected_weapon, so the guard above cannot see it, and it fires whatever the
//   slot already holds — including over a weapon the player is carrying. It is
//   the one that is actually visible, and the one a report of "it drew the gun I
//   just picked up" is almost always about.
//
//   0 gates both: the hand is ignored while action_pending is 1, the state whose
//   terminal action is addCarriedItemToInventory, so a pickup changes nothing
//   about what is held. A carry hand reached any other way — an item taken out
//   to place, or dynamite drawn to throw, which arrives through
//   CHero::findItemUseTarget with target_actor set — still selects normally.
//
//   The starting weapon is not affected either way. CHero::createDefaultWeapon
//   and CScat::createDefaultWeapon call selectWeapon themselves after adding it,
//   as does the hero_weapon.h replacement, so a hero still begins a mission
//   holding something.
//
//   Override with -DNOCTURNE_AUTHENTIC_PICKUP_WIELDS=1.
#ifndef NOCTURNE_AUTHENTIC_PICKUP_WIELDS
#define NOCTURNE_AUTHENTIC_PICKUP_WIELDS 0
#endif

// NOCTURNE_AUTHENTIC_OPTIONS_RESUMES_GAME
//   Whether leaving the Options screen from the pause menu returns to the game
//   or back to the pause menu.
//
//   The shipped behaviour is to resume: the pause menu offers Options, Options
//   returns, and the game is running again. That makes it impossible to change
//   something on that screen and then look at the SAME frame, because the
//   simulation has advanced by the time the screen is gone.
//
//   Two reasons to prefer the pause menu. It is the ordinary expectation of a
//   settings screen — a player who opens Options to change one thing and then
//   wants to change a second should not have to pause again between them, and
//   one who opened it by accident should not be returned to a running game with
//   an enemy mid-swing.
//
//   It is also what makes a same-frame comparison possible. The 3D API selector
//   lives on that screen, so comparing two renderers otherwise means comparing
//   two different moments: characters idle, breath drifts, torches flicker, and
//   every difference between the two images mixes the renderer with the
//   animation past the point where a difference map can separate them. Holding
//   the simulation where it was lets the second renderer redraw the frame the
//   first one drew.
//
//   1: shipped behaviour — leaving Options resumes the game.
//   0: leaving Options returns to the pause menu, with the simulation still
//      held where it was.
//
//   Override with -DNOCTURNE_AUTHENTIC_OPTIONS_RESUMES_GAME=1.
#ifndef NOCTURNE_AUTHENTIC_OPTIONS_RESUMES_GAME
#define NOCTURNE_AUTHENTIC_OPTIONS_RESUMES_GAME 0
#endif

// NOCTURNE_AUTHENTIC_SAVE
//   Controls the on-disk save-game format written by CGame::saveGame.
//   1: authentic — matches the original retail nocturne.exe. The plain-text
//      save is written to a temp file (save\$$SAVE$$.TMP) and then
//      LZW-compressed into the real .noc with an "EFD" magic header, via the
//      CLZWCompress codec.
//   0: dev-friendly default — write the save uncompressed as plain text
//      directly to the .noc. Human-readable saves, easy to diff/inspect while
//      debugging.
//
//   loadGame reads either format transparently: it sniffs the leading 4 bytes
//   for the "EFD"/"LZW" magic and decompresses, otherwise parses plain text.
//   So a save written in one mode still loads in the other.
//
//   Override with -DNOCTURNE_AUTHENTIC_SAVE=1.
#ifndef NOCTURNE_AUTHENTIC_SAVE
#define NOCTURNE_AUTHENTIC_SAVE 1
#endif

// =============================================================================
// D. NEITHER BINARY DID THIS
// =============================================================================
//
// Additions. 1 is the absence of the feature rather than a behaviour the
// original had, so these are the flags whose 1 side costs nothing to keep
// faithful -- there is nothing to be faithful to.

// NOCTURNE_AUTHENTIC_AUTOMAP
//   Whether the game has a map. Neither shipped binary did — there is no map
//   item, no map screen, and nothing in any script refers to one.
//   1: shipped behaviour — no map.
//   0: a bindable action opens a Doom-style line map of the level, drawn from
//      the collision mesh and filling in as the player explores. Walls at his
//      own storey are bright and everything else he has seen is dimmed, so
//      changing floor does not erase what he learned. Panning, zooming and
//      re-centring reuse his existing movement bindings, which is what makes
//      the whole thing work on a gamepad without a second set of controls.
//      Past a share of the level explored the fog lifts and the rest is shown.
//
//   What has been explored is saved, as a block after the save's last section,
//   which the shipped games never reach (shims/game/save_blocks.h).
//
//   See research/19-automap/ for the extraction rules, which are less obvious
//   than they look, and automap.h for the API.
//
//   Override with -DNOCTURNE_AUTHENTIC_AUTOMAP=1.
#ifndef NOCTURNE_AUTHENTIC_AUTOMAP
#define NOCTURNE_AUTHENTIC_AUTOMAP 0
#endif

// NOCTURNE_AUTHENTIC_HOTKEYS
//   Which keys the game offers, and what F1's quick help lists. As shipped,
//   CGame::showCustomizableKeys lists seven function keys and the bindings,
//   leaving out F10, F11, F12, Ctrl+S, Ctrl+M and every developer key. F4
//   saves demon<n>.pcx from the software back buffer, which holds none of the
//   hardware renderer's scene, and only in developer mode. The stats display
//   (camera, frame rate, triangles, memory) is Ctrl+Z, also only in developer
//   mode. Alt+M switches the motion debug for anyone, so strafing on Left Alt
//   while pressing M for the map switches it too. Logging, which the shipped
//   game never did, would be on or off only as built. Of the developer keys,
//   Ctrl+E's edit mode shows nothing to say it is on; Ctrl+H puts out the
//   set's lights but a steady one never comes back; and Alt+M's motion debug
//   and Ctrl+V's director view draw into the CPU frame during the 3D pass,
//   which the hardware renderer's finished scene then covers, so neither shows.
//   Alt+M's names are placed in the scene's 640x480, so above 480 lines they
//   land away from their characters. Ctrl+W is the light view alone, where the
//   SCRIPT code's view is the light view and the script together. Geometry,
//   collision, event, memory and sound debug have no key, only their codes.
//   1: shipped behaviour.
//   0: the quick help lists every key: the function keys and shortcuts, every
//      binding the key bindings page has (the automap's among them), the main
//      menu's keys, and the developer's in developer mode, at the largest HUD
//      scale it fits. F4 saves the frame on screen as a PNG in screenshots\,
//      F7 shows or hides the frame rate overlay, in the menus as in the game but
//      not over a movie, and keeps that in nocturne.ini ([Debug] perfStats, off
//      to begin with), F8 turns logging on or off and
//      keeps that too ([Debug] logging, on to begin with), and Alt+M is a
//      developer key. Ctrl+E says when edit mode goes on or off; Ctrl+H gives
//      each light back as it was; the 2D drawn during the 3D pass waits for the
//      frame to be locked; and Alt+M's names are placed on the screen's
//      picture of the scene. Every debug view on the Debug page has a
//      developer key, which switches its line too, so key and line always
//      agree: Ctrl+W script (the light view and the script, as SCRIPT),
//      Ctrl+Z camera, Alt+M motion, Ctrl+V director, and, saying which way
//      they went, Ctrl+P geometry, Ctrl+L collision, Ctrl+N event, Ctrl+U
//      memory and Ctrl+O sound. See shims/game/hotkeys.h, keys_help.h,
//      set_lights.h, debug_views.h, shims/debug/perf_overlay.h and
//      scene_overlay.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_HOTKEYS=1.
#ifndef NOCTURNE_AUTHENTIC_HOTKEYS
#define NOCTURNE_AUTHENTIC_HOTKEYS 0
#endif

// NOCTURNE_AUTHENTIC_SAVE_SLOTS
//   How a save is named and chosen, and how the main menu is arranged.
//   1: shipped behaviour — CGame::saveGame opens showFilenameInputDialog, a
//      CInputString field the player types a name into, and CGame::loadGame
//      and CGame::promptLoadGame open showFileSelectionDialog, a list of bare
//      save\*.noc filenames. The main menu is START / OPTIONS / LOAD / QUIT.
//   0: saving picks a slot from a CPickList instead of naming a file — a
//      NEW SAVE row that takes the lowest unused SLOTnn, the existing slots
//      newest-first, and the autosave held at the top. Loading gets the same
//      rows. Each row carries the place the save is set in, the date it was
//      written and the play time, read out of the save itself.
//
//   This is the picker only. Where the main menu offers Load is
//   NOCTURNE_AUTHENTIC_MENU's business, and the two are
//   independent: either menu shape reaches whichever picker this selects.
//
//   Typing is the only way the shipped game can name a save, so a machine with
//   no keyboard can load but never save. Everything here is a CPickList, which
//   shims/game/gamepad.cpp already drives through g_KeyboardState, so the pad
//   needs no work of its own — see gamepad.h.
//
//   Holding CTRL while choosing Save or Load still opens the shipped dialogs,
//   the same gesture that turns the main menu's START into
//   showFileSelectionDialog over world\*.msn.
//
//   No save-file format changes: a slot is a filename and nothing else, so a
//   save written either way loads either way. See save_slots.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_SAVE_SLOTS=1.
#ifndef NOCTURNE_AUTHENTIC_SAVE_SLOTS
#define NOCTURNE_AUTHENTIC_SAVE_SLOTS 0
#endif

// NOCTURNE_AUTHENTIC_HEAP_REPORT
//   What the memory line in CEditorTools::displayMemoryDiagnostics reports —
//   the line the console prints at session start, the debug overlay shows, and
//   the developer tools menu writes to memdump.txt.
//   1: shipped behaviour — walk the Watcom heap with _heapwalk and print the
//      free block count, their total and the largest.
//   0: report what the host allocator can be asked for: bytes in use, bytes
//      free, and the number of free chunks.
//
//   _heapwalk enumerates the Watcom runtime's own heap. The game allocates
//   through the C library here and that heap has no portable walk, so the shim
//   in shims/watcom/watcom.cpp returns _HEAPEND straight away. The shipped code
//   prints its figures only when the walk found at least one free block, so
//   with a walk that finds none the line reads "Heap is empty." every time,
//   whatever the game is doing — the numbers are not wrong, they are absent.
//
//   The fields differ because the shipped ones describe free blocks in a heap
//   that is not there. See shims/core/heap_report.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_HEAP_REPORT=1.
#ifndef NOCTURNE_AUTHENTIC_HEAP_REPORT
#define NOCTURNE_AUTHENTIC_HEAP_REPORT 0
#endif

// NOCTURNE_AUTHENTIC_SOUND_ERROR_LOG
//   Where the sound system's error reports are written, and how much the
//   console says.
//   1: shipped behaviour — logSoundError appends each message, with the time,
//      user, machine and sound device, to \\q\xfer\fletch\sounderr.txt, and
//      playSfxInternal appends each missing wav name to
//      \\q\xfer\fletch\missingwavs.txt. allocateSfx prints only "no free
//      buffers".
//   0: the same reports are appended to sounderr.txt and missingwavs.txt in
//      the game directory, and allocateSfx's console line names the sample it
//      could not play and what holds the 30 hardware sfx buffers.
//
//   Both paths are a share on Terminal Reality's network. The open fails
//   anywhere else and each report is dropped, leaving only the console line.
//   See shims/debug/sound_report.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_SOUND_ERROR_LOG=1.
#ifndef NOCTURNE_AUTHENTIC_SOUND_ERROR_LOG
#define NOCTURNE_AUTHENTIC_SOUND_ERROR_LOG 0
#endif

// NOCTURNE_AUTHENTIC_FILE_TIME
//   The timestamp CFileFinder reports for a file, which is what every file
//   dialog dates its rows from and what the save list shows.
//   1: shipped behaviour — CFileFinder::convertStruct fills a tm from
//      FileTimeToLocalFileTime + FileTimeToSystemTime, sets tm_isdst to 0, and
//      calls mktime. The fields are already local wall-clock time, so calling
//      them standard time makes mktime re-apply the standard offset: any file
//      written while daylight saving is in force reads one hour late.
//   0: tm_isdst is -1, so mktime works the offset out from the date.
//
//   The shipped store is the XOR EAX,EAX / MOV [ESP+0x20],EAX at 0x00481ef7 —
//   offset 0x20 of the tm is tm_isdst — so this is the binary's own defect
//   rather than a reconstruction slip. Measured against a file written at
//   13:22 in a -0700 daylight zone: tm_isdst 0 yields a stamp 3600s late and
//   the row reads 02:22 PM; -1 yields the file's own time exactly.
//
//   Outside daylight saving the two agree, which is why it reads correct for
//   half the year.
//
//   Override with -DNOCTURNE_AUTHENTIC_FILE_TIME=1.
#ifndef NOCTURNE_AUTHENTIC_FILE_TIME
#define NOCTURNE_AUTHENTIC_FILE_TIME 0
#endif

// NOCTURNE_AUTHENTIC_MISSING_INI
//   readIniData opens with _chmod(".\system\nocturne.ini", read|write), which
//   makes a copy off the CD writable and fails when there is no file at all.
//   The v1.00.47 cabinets don't hold one; the installer's script wrote it. An
//   install made without running that script (copied off the disc, extracted
//   by scripts/Python/extract_release.py) has none.
//   1: shipped behaviour — such an install quits at startup with "Please copy
//      Nocturne to your hard drive".
//   0: nocturne_ini_create (shims/core/ini_setting.h) first writes the
//      installer's own file when neither directory has one. An empty one would
//      not do: CGame's constructor makes the player Gabriella, and HQ-ACT1's
//      script then stops on her missing "sitting" state, where the installer's
//      file says heroNumber=2, the Stranger. A file that is there but can't be
//      made writable still quits.
//
//   Override with -DNOCTURNE_AUTHENTIC_MISSING_INI=1.
#ifndef NOCTURNE_AUTHENTIC_MISSING_INI
#define NOCTURNE_AUTHENTIC_MISSING_INI 0
#endif

// NOCTURNE_AUTHENTIC_MENU_FONT
//   The dialog widgets (pick lists, the pause menu) draw in g_EditorFont.
//   initFonts leaves it on g_SmallEditorFont; outside the editor the game's own
//   code switches it to g_ThemeFont (setScreenResolutionAndDisplayFangs, the
//   pause menu's return from Options, chapter select, load), but the first of
//   those to stick is the end of a game session. So every list before the first
//   mission ends is drawn in the small font and holds more rows, and every one
//   after is drawn in the theme font.
//   1: shipped behaviour — small until the first session ends.
//   0: enterMainGameMenu applies the same rule on entry, so the first menu
//      already uses the theme font. CGame::loadGame also puts back the font it
//      found on its three error exits, as its cancel and success paths do. And
//      Graphics Options gains a "Menu text : Large/Small" line
//      (core/menu_font.h): every one of those sites asks it rather than naming
//      g_ThemeFont, so Small gives the small font everywhere. Large, the
//      default, is the theme font.
//
//   Override with -DNOCTURNE_AUTHENTIC_MENU_FONT=1.
#ifndef NOCTURNE_AUTHENTIC_MENU_FONT
#define NOCTURNE_AUTHENTIC_MENU_FONT 0
#endif

// NOCTURNE_AUTHENTIC_BUILD_STAMP
//   What the console banner says this build is. CGame::runGameSession prints it
//   at session start, under "Nocturne is alive and kicking".
//   1: shipped behaviour — "game.cpp built on Jan 10 2000 12:05:01", the two
//      strings literally in the binary, and nothing else. They record when
//      Terminal Reality compiled game.cpp, which is a fact about their build
//      and says nothing about this one.
//   0: when this binary was compiled, and which version it is.
//
//   The date is __DATE__/__TIME__ from shims/core/version.cpp — the same kind
//   of thing the shipped line held, the moment one translation unit was
//   compiled rather than the moment the link finished. That file is recompiled
//   whenever the generated version header changes, which is every commit.
//
//   This is the console line only. --version is not gated: a build always
//   knows its own identity, and a bug report that cannot get it out of the
//   binary is worse than an unfaithful console banner. Where the same line is
//   painted on the menu screen is NOCTURNE_AUTHENTIC_MENU's business.
//
//   Override with -DNOCTURNE_AUTHENTIC_BUILD_STAMP=1.
#ifndef NOCTURNE_AUTHENTIC_BUILD_STAMP
#define NOCTURNE_AUTHENTIC_BUILD_STAMP 0
#endif

// NOCTURNE_AUTHENTIC_ENEMY_RETAIN
//   Whether an enemy keeps a victim it can neither see nor reach.
//
//   CEnemy::updateVictim takes the nearest candidate it can see, else one its
//   path map reaches. When both fail for the victim it already had, it keeps
//   that victim anyway (CMP against the previous victim at 0x004a9d57, store at
//   0x004a9d65). The candidate filter allows |dy| up to victimHeight, which the
//   ACT4 skeletons set to 36, so a skeleton holds a hero two floors away, walks
//   to their x/z, and swings at the ceiling or floor between them. Its attack
//   range is horizontal only.
//
//   1: the enemy keeps the victim, as shipped.
//   0: the enemy drops it and returns to patrol until it sees or reaches one.
//
//   Override with -DNOCTURNE_AUTHENTIC_ENEMY_RETAIN=1.
#ifndef NOCTURNE_AUTHENTIC_ENEMY_RETAIN
#define NOCTURNE_AUTHENTIC_ENEMY_RETAIN 0
#endif

// NOCTURNE_AUTHENTIC_GOGGLE_LOOK
//   Whether the infrared goggles can be looked around with empty hands, and
//   whether every hero's goggle view is held level as the Stranger's is.
//   1: shipped behaviour — the goggle view pitches with the aim only while a
//      gun is drawn. Holstered or empty-handed it is pinned to the horizon and
//      look input up and down does nothing. With a gun drawn it keeps pitching
//      after the player is dead, through the death animation and Game Over.
//      For every hero but the Stranger it follows the head bone's animation,
//      swaying with the idle and swinging with each step.
//   0: look drives the goggle view whatever the hands are holding, and stops
//      when the player dies. Every hero's goggle view is level and faces
//      where the hero does, as the Stranger's does (goggle_look.h).
//
//   Two things produce the shipped behaviour, and both have to move.
//   CStranger::autoAimAtThreat returns early with no weapon, after setting
//   SArmAimData::aim_pitch and ::target_pitch to zero, so
//   SPlayerInput::look_up_down_speed is never integrated and there is no pitch
//   to show. CStranger::updateProceduralAnimation then blends that pitch into
//   the head bone only when `guns_drawn` and a weapon are both set — and the
//   head bone is the goggle camera, since CDemonSet::renderGogglesView builds
//   the view from the "Bip01 Head" world matrix.
//
//   The other eight heroes never pitch the head bone at all, so at 0 they get
//   the same pitch on the goggle camera alone — see shims/game/goggle_look.h.
//
//   Turning already works empty-handed: the goggle view's yaw is the hero's
//   own facing plus the head bone's yaw, and turning is ordinary locomotion.
//   The Stranger's head yaw is zero with the goggles on; every other hero's is
//   whatever its animation gives, which at 0 is levelled in the camera alone.
//
//   Both input paths already deliver the axis: CGame::processMouseControls
//   writes look_up_down_speed whatever is held, and so does the pad shim's
//   nocturne_gamepad_apply_analog. This is a consumer that drops it.
//
//   Death is part of this flag's remit rather than a flag of its own, because
//   the shipped build stops the pitch at death only by accident. Nothing in the
//   player's own aim path reads the player's death state — CGame::playerControls
//   keeps feeding input, `guns_drawn` is never cleared by dying, and
//   CStranger::autoAimAtThreat only ever asks a *threat* whether it is alive.
//   What stops the view is the empty-handed early return, so a player who dies
//   with a gun drawn can pitch the goggle view through Game Over in the shipped
//   build too. Restoring the empty-handed case without also stopping at death
//   would turn a rarely-met shipped defect into the normal one.
//
//   Override with -DNOCTURNE_AUTHENTIC_GOGGLE_LOOK=1.
#ifndef NOCTURNE_AUTHENTIC_GOGGLE_LOOK
#define NOCTURNE_AUTHENTIC_GOGGLE_LOOK 0
#endif

// NOCTURNE_AUTHENTIC_HERO_LOOK_AIM
//   Whether Scat and Gabriella can aim with look input while auto-aim is on.
//   CStranger::autoAimAtThreat integrates look_up_down_speed into the aim in
//   every aim mode, and auto-aim only overrides it once a threat is found.
//   CScat::updateAiming integrates it only for manual aim; under auto-aim with
//   no target the pitch holds where it was, and firing with no target snaps it
//   to level. CGabriella::updateAimTracking is built the same way, except that
//   with no target her aim weight runs down and the pitch returns to level.
//   1: shipped behaviour.
//   0: with no target and the weapon drawn, auto-aim follows look input as the
//      Stranger's does, at each class's own manual-aim rate and limits. A
//      target still takes the aim.
//
//   Override with -DNOCTURNE_AUTHENTIC_HERO_LOOK_AIM=1.
#ifndef NOCTURNE_AUTHENTIC_HERO_LOOK_AIM
#define NOCTURNE_AUTHENTIC_HERO_LOOK_AIM 0
#endif

// NOCTURNE_AUTHENTIC_AUTOSAVE
//   Whether the game saves on its own. Neither shipped binary did: every write
//   to save\ comes from CTRL+S, F2, F6 or the pause menu's Save game.
//   1: shipped behaviour — nothing is written unless the player asks.
//   0: save\AUTO.NOC is written when the game leaves a cinematic
//      (CGame::letterbox_mode dropping to 0) and when a mission starts that
//      was not reached by loading a save. One file, overwritten each time, and
//      the slot list refuses a manual save into it. The write waits half a
//      second of play, for the lines a script runs as its cutscene ends.
//
//   This also decides whether the single-player submenu offers Continue, since
//   Continue resumes the most recent save and is only worth offering to a game
//   that makes them by itself. See NOCTURNE_AUTHENTIC_MENU.
//
//   Never in a network session: CGame::saveGame writes one machine's world,
//   and restoring it on one peer of a lockstep session would desync it.
//
//   Separate from SAVE_SLOTS because each is worth wanting without the other.
//
//   Override with -DNOCTURNE_AUTHENTIC_AUTOSAVE=1.
#ifndef NOCTURNE_AUTHENTIC_AUTOSAVE
#define NOCTURNE_AUTHENTIC_AUTOSAVE 0
#endif

// NOCTURNE_AUTHENTIC_SET_STATE
//   Which versions of a save's set state CDemonSet::loadStateInfo (00571230)
//   reads.
//
//   nocedit and retail Nocturne write and read version 1, which cameras are
//   enabled. Blair Witch 1 and 3 write version 3, which adds each camera's
//   ambient light and group, which a script may change and version 1 loses. The
//   recreation has written version 3 for Nocturne too.
//
//   1: shipped behaviour — any version but 1 ends the game with "Set saveState
//      info is invalid version 3".
//   0: versions 1 to 3 are read (shims/game/set_state.h). Version 1 is still
//      what is written, so retail loads a save in its own format; the light and
//      groups go in a block after the last section (shims/game/save_blocks.h).
//
//   Override with -DNOCTURNE_AUTHENTIC_SET_STATE=1.
#ifndef NOCTURNE_AUTHENTIC_SET_STATE
#define NOCTURNE_AUTHENTIC_SET_STATE 0
#endif

// NOCTURNE_AUTHENTIC_SAVE_FORMAT
//   What a save is written as.
//
//   The shipped format has one version number for the whole file, which each
//   game moved its own way, and a place only at the end for anything new.
//   1: shipped behaviour — save\*.noc, which retail Nocturne loads.
//   0: save\*.nsav, the recreation's format, whose sections are each labelled
//      and versioned (shims/game/save_format.h). A .noc still loads and is left
//      as it is: saving over its row writes the .nsav beside it, and the lists
//      show the newer of the two. Retail can't read a .nsav; --export-save
//      writes one out as a .noc.
//
//   Nothing to do at NOCTURNE_AUTHENTIC_SAVE=0, whose plain text is the shipped
//   format's.
//
//   Override with -DNOCTURNE_AUTHENTIC_SAVE_FORMAT=1.
#ifndef NOCTURNE_AUTHENTIC_SAVE_FORMAT
#define NOCTURNE_AUTHENTIC_SAVE_FORMAT 0
#endif

// NOCTURNE_AUTHENTIC_GAMEPAD
//   Which controller the game can be played with.
//
//   nocedit.exe reaches a pad through winmm's joyGetPos/joyGetPosEx: two axes,
//   ten buttons, one hat, and a calibration screen to learn where the stick's
//   centre and extents are. CGame::resetKeyState turns that into fourteen
//   input codes — DIJ_BUTTON1..10 and DIJ_LEFT/RIGHT/UP/DOWN — and hands them
//   to the ordinary key-binding path. It is a 1999 analogue joystick, and a
//   controller made since then reports through it as an arbitrary subset: the
//   face buttons usually land somewhere in the first ten, the triggers arrive
//   as axes nothing reads, and the right stick does not exist.
//
//   1: authentic — the joyGetPos path, the ten buttons, the calibration
//      screen, and the shipped gamepad defaults (fire, draw, use item and the
//      four stick directions; everything else stays on the keyboard).
//   0: SDL's game-controller layer instead. Every pad SDL knows, named by its
//      own labels, with the full button set bindable, both sticks and both
//      triggers live, no calibration step, and a default map that reaches
//      every action. See shim_config_input.h for the knobs and gamepad.h for
//      how the codes are laid out.
//
//   Override with -DNOCTURNE_AUTHENTIC_GAMEPAD=1.
#ifndef NOCTURNE_AUTHENTIC_GAMEPAD
#define NOCTURNE_AUTHENTIC_GAMEPAD 0
#endif

// NOCTURNE_AUTHENTIC_WINDOW_MESSAGES
//   1: mainWindowProc handles exactly the message set the shipped binary
//      handled. Anything else falls through to DefWindowProc, as it did in
//      1999.
//   0: dev-friendly mode. The window proc first offers each message to
//      nocturne_window_message (shims/win32/window_message.h), which is where
//      input the original had no concept of gets handled — currently the mouse
//      wheel, which DirectInput of that era did not report and which the
//      shipped proc therefore has no case for. The SDL event pump only emits
//      those extra messages when this is 0, so with it set nothing reaches the
//      hook and the vocabulary is unchanged.
//
//   Deliberately separate from NOCTURNE_AUTHENTIC_WINDOWS: that one governs
//   focus, minimize and thread-priority behaviour, and wanting the shipped
//   focus quirks is unrelated to wanting a scroll wheel.
//
//   Override with -DNOCTURNE_AUTHENTIC_WINDOW_MESSAGES=1.
#ifndef NOCTURNE_AUTHENTIC_WINDOW_MESSAGES
#define NOCTURNE_AUTHENTIC_WINDOW_MESSAGES 0
#endif

// NOCTURNE_AUTHENTIC_TEXT_PROMPTS
//   1: the editor tools' text prompts (showTextInputDialog, and
//      showFilenameInputDialog, which names a save) read typed characters as
//      they come, as shipped. A machine whose only keyboard is the system's
//      on-screen one — a console, a handheld — has no way to type into them.
//   0: while a prompt is up it asks for SDL's text input
//      (shims/win32/text_input.h), which is what brings up that keyboard. On
//      the desktop SDL already has text input on, and nothing changes.
//
//   How characters are typed is not this flag's: the shipped game had them
//   from Windows in the player's own layout, and the event pump does the same
//   whenever SDL's text input is on.
//
//   Override with -DNOCTURNE_AUTHENTIC_TEXT_PROMPTS=1.
#ifndef NOCTURNE_AUTHENTIC_TEXT_PROMPTS
#define NOCTURNE_AUTHENTIC_TEXT_PROMPTS 0
#endif

// NOCTURNE_AUTHENTIC_MESSAGE_LISTS
//   1: readMessageFile holds only what the release's own msglist.txt has, as
//      shipped. That file knows the 1999 game's strings, so every line the shims
//      added stays English on a localised release.
//   0: after the shipped entries it merges the compiled-in
//      translations/nocturne/<region>/msglist.txt whose shipped.txt names the
//      shipped file's hash (shims/core/message_lists.h). Only keys the shipped file lacks are
//      added, so nothing the release translated changes.
//
//   Override with -DNOCTURNE_AUTHENTIC_MESSAGE_LISTS=1.
#ifndef NOCTURNE_AUTHENTIC_MESSAGE_LISTS
#define NOCTURNE_AUTHENTIC_MESSAGE_LISTS 0
#endif

// NOCTURNE_AUTHENTIC_CHEAT_MENU
//   Whether the game's forty-six cheats can only be reached the way the shipped
//   binary offered them: typed letter by letter into CGame::processCheatCodes'
//   rolling g_InputHistory, from codes stored encrypted so they could not be
//   read out of the executable, with nothing on any screen saying they exist.
//   1: authentic — that is the only route, and no cheat is ever applied by
//      itself.
//   0: the Options screen carries a CHEATS entry (see shims/cheats.h), an
//      On/Off list of eight of them. An armed line is applied when a mission
//      starts, so a cheat can be set once rather than re-entered every reload.
//      Typing a code still works and is unchanged. One of its lines, Mission
//      warps, puts a WARPS entry on the in-mission pause menu (shims/warps.h),
//      which reaches the scripts' own developer warps the way RAISE reaches
//      them; this flag gates that entry too.
//
//   Independent of NOCTURNE_EDITOR_BUILD: the developer-tools menu and the
//   cheats the editor gates behind developer mode are a different feature.
//   Developer mode itself has no line; --dev and GOLDMODE turn it on. The Options screen
//   builds its entry list from both, so the two appear together in one #if
//   there, but neither decides the other.
//
//   Override with -DNOCTURNE_AUTHENTIC_CHEAT_MENU=1.
#ifndef NOCTURNE_AUTHENTIC_CHEAT_MENU
#define NOCTURNE_AUTHENTIC_CHEAT_MENU 0
#endif

// NOCTURNE_AUTHENTIC_HUD_SCALE
//   The in-game HUD is fixed-size 640x480 pixel art — the battery and health
//   bitmaps, the ammo icons, and every string, since CBitFont draws glyph
//   bitmaps and the scalable OS-font path only exists when msglist.txt is
//   present (it is not in the shipped POD). The engine scales the HUD DOWN
//   below 384 lines and does nothing above 480, so at 1024x768 and up it
//   shrinks into the corner.
//   1: shipped behaviour — HUD elements are always one screen pixel per art
//      pixel, however large the framebuffer is.
//   0: HUD bitmaps and text are blitted at an integer scale chosen from the
//      framebuffer height (1 at 480 and 600, 2 at 768 through 1080, ...), so
//      they keep the size relative to the screen that they had at 640x480.
//      Exact at scale 1, so 640x480 is unchanged.
//      In-game HUD text under NOCTURNE_AUTHENTIC_HUD=0 is instead drawn at
//      H / 480 unrounded, area-filtered between whole scales, so it keeps the
//      same share of the screen at every resolution and fits its boxes, which
//      grow by the same factor. Under 1.5 it stays whole, where filtering
//      costs more legibility than the size gains. The description and subtitles are also
//      clipped to their box, which is what holds the subtitles inside a bar
//      that is still animating in.
//
//   Override with -DNOCTURNE_AUTHENTIC_HUD_SCALE=1.
#ifndef NOCTURNE_AUTHENTIC_HUD_SCALE
#define NOCTURNE_AUTHENTIC_HUD_SCALE 0
#endif

// NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH
//   The bars CGame::renderOverlay stacks at the bottom left (another network
//   player when hit, a companion, a hostage, the vampire boss) carry only a
//   fill fraction, and every one is a quarter of the screen wide.
//   1: shipped behaviour — every bar is the same width, whatever the
//      character's maximum health.
//   0: a hero's bar (any CHero: another player, or a companion) is
//      max_hit_points / 100 of that width, so IcePick's 300 draws three times
//      a Stranger's 100, clamped to the screen. Other bars are unchanged.
//      See shims/game/status_bar.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH=1.
#ifndef NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH
#define NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH 0
#endif

// NOCTURNE_AUTHENTIC_MENU
//   The front end: the main menu, Options and the screens under it, and how a
//   menu list is drawn. Each shipped screen is one function holding its loop,
//   its lines and what each line does, at a start-y of its own.
//   1: shipped behaviour - the reconstructed screens, as the binary has them.
//      The window is always fullscreen, the picture is scaled with the
//      standard filter, text is whatever the message file picks, movies play
//      at their mastered level, and a resolution picked in the menu waits for
//      a mission to load.
//   0: the screens are pages in the shims, each a title, the lines it lists
//      this frame and what a press on each does, run by one loop
//      (core/menu_page) and drawn by one routine (core/menu_render). The menu
//      .keep files call them at their tops and are otherwise the binary's. The
//      pages bring:
//        - Layout. A titled screen draws its title at the height the shipped
//          Sound Options uses, below the logo. The settings that are neither
//          display nor device move from Graphics and Control Options to a
//          Gameplay page, so each page fits. Options ends on Credits.
//        - The front end's size and who draws it (core/front_end_layout,
//          core/menu_screen, core/screen_sprites). With acceleration it runs
//          at the picked resolution rather than at 640x480, the layout scaled
//          to it and centred, and the renderer draws all of it: the moon and
//          its bats at their 4:3 size against the layout, with more sky at
//          the sides, and the clouds, pictures and text as sprites
//          (renderer/sprites). Without, it is 640x480 and drawn on the CPU as
//          shipped. The developer tools always are. The 640x480
//          pictures it shows - loading, stats, promo, monitor calibration -
//          are centred with what they place over them, as are the gamepad
//          calibration prompts; the credits picture keeps to the left, and its
//          text column, over the picture's black right side, runs on to the
//          screen's right edge.
//        - The mission's 2D (core/screen_frame, core/screen_shapes). With
//          acceleration the HUD, subtitles, map, console, iris fade, windows
//          and what is under them stay on the renderer, where the shipped game
//          reads each frame back to draw them. The goggles' view and a movie
//          being recorded still do.
//        - The loading picture (core/loading_screen). It stays until the mission
//          fades in; the shipped game's mode set blanks it and leaves the moon
//          alone on black while the lights are built. A loading screen is up
//          for at least three seconds, where a quick load flashed it by.
//        - Main menu (game/main_menu). PLAY opens Start, Load and, with
//          autosave, Continue; MULTIPLAYER is listed with netplay; attract
//          movies play at the end of the menu music. Where the platform ends
//          the app (NOCTURNE_PLATFORM_NO_QUIT) there is no QUIT, and Escape
//          does nothing. The build's version sits in the bottom left.
//        - Graphic Options (game/options_menu). Resolutions come from one
//          ordered table (shims/gl/resolution.cpp; research/18 has the shipped
//          chain and its left-step gap), 16:9 among them with a 4:3 mode at
//          each of their heights, up to 3840x2160, and apply
//          straight away. Window picks windowed, fullscreen or borderless;
//          Widescreen picks how a scene fills a screen wider than 4:3 -
//          stretched, pillarboxed, or panned and scanned after the focus actor
//          (shims/gl/widescreen.h; the HUD lays itself out in its picture, and
//          the iris fade asks it where a scene point lands); Upscaler picks the filter
//          that enlarges the picture - Standard, FSR, Lanczos, GSR, NIS or xBR
//          - and Sharpness tunes the three that sharpen (shims/gl/upscaler.h,
//          shims/gl/upscale_shaders.h; their licences are in
//          THIRD_PARTY_NOTICES.txt). With acceleration, Anti-aliasing picks
//          Off or FXAA, one pass over the renderer's scene before the 2D is
//          drawn over it (shims/gl/antialias.h, shims/gl/antialias_shaders.h).
//        - Display Options (game/options_menu). Frame limit holds each frame
//          until its share of a second has passed, for those who don't want
//          the game drawing as fast as it can: off, or 30 to 240 frames a
//          second (shims/gl/frame_limit.h).
//        - Gameplay, first on Options. Always run, aiming, auto health,
//          subtitles and the rating, with Text font picking bitmap or system
//          text from the next launch (shims/core/os_font.h) and Menu text the
//          menus' font.
//        - Sound Options (game/sound_options). A Movie Vol line, and with
//          hardware mixing a Reverb line, which turns off the rooms' echo
//          (game/reverb_setting.h, directx/reverb.h).
//        - Control Options (game/control_options). Movement picks tank
//          controls or movement relative to the camera (game/movement.h,
//          applied in CGame::playerControls as the controls SPlayerInput
//          already carries). Under either, a pan-and-scan shot can be moved up
//          and down by two bindings, View up and View down, or by the
//          gamepad's right stick, which otherwise aims; Moved view picks
//          whether it returns once let go or stays until the camera changes
//          (game/view_look.h). Mouse capture, unless
//          NOCTURNE_AUTHENTIC_MOUSE_CAPTURE is set, holds the pointer in the
//          focused window: Off, In game or Always (win32/mouse_capture.h). The
//          gamepad's stick and tuning lines, with Calibrate after them.
//          A change of control type applies that type's defaults, any binding
//          can be moved onto a key, and Restore defaults goes back to Control
//          Options. The shipped screen did none of the three, so a type whose
//          defaults were never applied left a list that accepted only Escape.
//        - Options. A Cheats line, and in the editor build Developer tools.
//        - The chosen line's shimmer takes the cosmetic random stream.
//      Settings persist in system\nocturne.ini: [Graphics] windowMode,
//      widescreen, upscaler, fsrSharpness, frameLimit and osFont, [Control]
//      movement, stickUpDown, movedView, keyViewUp, keyViewDown and
//      mouseCapture, and [Sound] MovieVolume.
//
//   THE PAGES CARRY EVERY ADDITION. MENU_FONT, CHEAT_MENU, AUTOSAVE,
//   ATTRACT_MOVIES, NETPLAY, GAMEPAD, RNG and AUTOMAP also reach play outside
//   the front end and keep those sites; on these screens their additions are
//   this flag's. NOCTURNE_EDITOR_BUILD, D3D_OPTIONS and RENDERER_DLL choose the
//   binary or the host rather than the fidelity, and both sides read them.
//
//   Override with -DNOCTURNE_AUTHENTIC_MENU=1.
#ifndef NOCTURNE_AUTHENTIC_MENU
#define NOCTURNE_AUTHENTIC_MENU 0
#endif

// NOCTURNE_AUTHENTIC_CONSOLE
//   1: the on-screen debug console is the binary's original 40 cols ×
//      32 rows (280 × 352 px), drawn 1x out of CConsole::console_buffer
//      and framed by its border box.
//   0: dev-friendly mode. The console fills the window: glyphs scale up
//      with the framebuffer and the grid is sized to fit, so 1920 × 1080
//      gives 137 × 49 at 2x where the shipped code gave 40 × 32 in a
//      corner. Three departures, all in shims/core/console.{h,cpp}:
//        - The grid belongs to the shim (256 × 200) instead of the
//          struct's 4000-byte buffer, whose 80-byte row stride is baked
//          into writeChar's addressing and caps the console at 80 × 50.
//        - The write cursor is bounded by that grid rather than by the
//          visible row count, so lines scrolling off the top are kept
//          rather than destroyed. PageUp/PageDown page through them and
//          End returns to the newest.
//        - The border box is not drawn. It is laid out from the grid
//          extent, so at any scale that does not divide the framebuffer
//          evenly it frames the glyph cells rather than the screen.
//
//   Override with -DNOCTURNE_AUTHENTIC_CONSOLE=1.
#ifndef NOCTURNE_AUTHENTIC_CONSOLE
#define NOCTURNE_AUTHENTIC_CONSOLE 0
#endif

// NOCTURNE_AUTHENTIC_DEBUG_WINDOW
//   Where the script and light debug views are drawn.
//
//   The SCRIPT cheat, the typed "script" cheat and F5 turn on the script view
//   and the light view together, and Ctrl+W the light view alone. Each reinits
//   the camera at 240 lines (CDemonSet::reinitCamera -> CDemonCamera::init),
//   leaving CScript::renderEditor the rows below and
//   CDemonSet::renderLightDebugView the columns beside it, at the six screen
//   places g_LightDebugScreenX/Y give, which were laid out for 640x480. At
//   any other size only the 3D layer shrinks into the top-left corner while
//   the static backgrounds keep the whole screen, and a seventh shadow map
//   lands on the first.
//
//   1: shipped behaviour - the views share the game's frame, and the camera
//      shrinks to make room.
//   0: the camera keeps the screen, and the views open in a second, resizable
//      window, the shadow maps in a grid; closing it turns them off.
//      See shims/debug/debug_window.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_DEBUG_WINDOW=1.
#ifndef NOCTURNE_AUTHENTIC_DEBUG_WINDOW
#define NOCTURNE_AUTHENTIC_DEBUG_WINDOW 0
#endif

// NOCTURNE_AUTHENTIC_ATTRACT_MOVIES
//   Whether the main menu ever plays a movie by itself. Neither shipped binary
//   does: NOC1..NOC4.AVI have no call site anywhere in nocedit.exe or
//   nocturne.exe, so the four files sit in the data unreferenced.
//   1: shipped behaviour — the menu plays nothing.
//   0: once the opening movie has played, the menu plays a random NOC1..NOC4
//      whenever its splash music finishes, then restarts the music, so it
//      cycles. Arcade attract-mode behaviour.
//
//   Session-only: nothing is persisted, so the opening still plays every launch
//   and attract movies only ever follow it within the same run. Needs the movies
//   to be where the game looks (the hardcoded "video\" directory), and is inert
//   when opening.avi is missing, or while sound is muted, since no splash music
//   means no trigger.
//
//   Override with -DNOCTURNE_AUTHENTIC_ATTRACT_MOVIES=1.
#ifndef NOCTURNE_AUTHENTIC_ATTRACT_MOVIES
#define NOCTURNE_AUTHENTIC_ATTRACT_MOVIES 0
#endif

// NOCTURNE_AUTHENTIC_ENVMAP_SHADING
//   Whether a reflection is only what the captured image holds.
//
//   The pass sphere-maps a captured backdrop onto a surface, and what it captures
//   at night is a sky: dark, and flat enough that where a facet samples it barely
//   matters. The surface is some thirty-eight triangles, and the engine computes
//   one coordinate per vertex for the hardware to interpolate flat across each of
//   them, so the reflection arrives as panels of nearly one colour with steps
//   between them. It reads as cut crystal rather than as metal.
//
//   0 lets the renderer treat those draws as the reflections they are: the
//   direction interpolated and put back on the sphere per pixel rather than the
//   coordinate interpolated flat, a coarser level sampled so a flat patch becomes
//   a gradient, and a highlight where the surface turns away. An invented
//   environment — sky, ground, horizon and a moving highlight, all from the
//   direction — is available too and off by default, since it shows something the
//   game's own data does not contain.
//
//   Which terms are on is nocturne_trigl_envmap, live-settable, so a look can be
//   judged on a frame rather than argued about. Software mode has none of this;
//   see NOCTURNE_AUTHENTIC_ENVMAP_OVERLAY, which is where software's answer to
//   the same pass lives.
//
//   1: only the captured image, as shipped.
//   0: the terms above, on the draws the pass marks as reflections.
//
//   Override with -DNOCTURNE_AUTHENTIC_ENVMAP_SHADING=1.
#ifndef NOCTURNE_AUTHENTIC_ENVMAP_SHADING
#define NOCTURNE_AUTHENTIC_ENVMAP_SHADING 0
#endif

// NOCTURNE_AUTHENTIC_SHADOW_FILTER
//   How the backdrop's pixels are tested against a light's shadow map.
//
//   A map is 256 texels across and holds 1/256ths of a foot. The flashlight's
//   beam (CDemonCamera::renderLightCoronas) and the set's lights
//   (precomputeLight, addLightmapToCorona) each compare a pixel with the one
//   texel it falls in, half a foot of tolerance either way, and light it wholly
//   or not at all. Where the light grazes the ground, the ground's own depth
//   changes by more than that within a texel, so it shades itself in stripes,
//   and an edge is a staircase of texels.
//
//   The beam is also dropped from any surface facing away from the way the
//   light points, rather than from the light. Ground nearly level with the beam
//   goes from lit to dark all at once as the hand holding it sways.
//
//   1: one texel, all or nothing, as shipped.
//   0: the share of the texels round the pixel that pass (shadow_filter.h),
//      each compared with the depth the pixel's own surface has there, by its
//      normal. The beam fades out as it comes to graze a surface, by the angle
//      at the pixel, and falls off by the pixel's own depth.
//
//   Override with -DNOCTURNE_AUTHENTIC_SHADOW_FILTER=1.
#ifndef NOCTURNE_AUTHENTIC_SHADOW_FILTER
#define NOCTURNE_AUTHENTIC_SHADOW_FILTER 0
#endif

// NOCTURNE_AUTHENTIC_LIGHT_BEAM
//   How the flashlight's beam is built up when it points toward the camera.
//
//   CDemonLight::renderVolumetricLightShaft adds 25 pictures of one round glow
//   to the frame, each as wide as the beam is at its distance. Three things
//   leave the layers showing as steps: there are few enough to see the rim of
//   each; each adds so little that rounding it to one of a channel's 256 levels
//   leaves an edge wherever it goes from one level to the next; and the depth
//   test cuts each off in a line where it meets the ground or whatever lies on
//   it. More layers alone have more such edges.
//
//   1: 25 layers, each rounded alike, as shipped.
//   0: three times the layers for the same light (light_beam.h). The renderer
//      rounds each up or down by a pattern that differs with the pixel and the
//      layer, so that the rounding averages out, and fades each out as it nears
//      the scene behind it. Hardware rendering only: the software renderer
//      draws the shipped beam.
//
//   Override with -DNOCTURNE_AUTHENTIC_LIGHT_BEAM=1.
#ifndef NOCTURNE_AUTHENTIC_LIGHT_BEAM
#define NOCTURNE_AUTHENTIC_LIGHT_BEAM 0
#endif

// NOCTURNE_AUTHENTIC_NETPLAY
//   1: matches the shipped binary — netplay is unreachable from any menu.
//      Neither retail Nocturne nor this editor build ever exposed multiplayer
//      UI, so this is the "original behavior" mode.
//   0: dev-friendly mode. Ctrl+H on the main menu hosts a network game;
//      Ctrl+J joins one. Routes through the orphan CNetGame / trisock
//      infrastructure. Useful for exercising the unfinished netplay code.
//      This mode also patches the netplay bugs that mode 1 preserves:
//        - CDemonMission::createOneHero requires a CHeroPlaceholder whose
//          index equals the hero number, but every mission the game shipped
//          contains exactly one placeholder, always at index 0. Any session
//          with two or more players died on hero 1 before the mission
//          started. Extra heroes are no longer placed there at all - there is
//          no safe spot to choose that early, since createHeros runs before
//          loadSet - but are held out of the world until the host brings them
//          in from the pause menu. See net_respawn.h.
//        - Seven engine features assume a single hero and bail out in a
//          network game - two of them (CMimic::setup, CTVBat::process) by
//          quitting the process outright, which killed any mission that
//          contained either actor. They now resolve as follows:
//            CMimic              is built from the leader's model, skeleton
//                                and cloth, and mirrors that same hero, so
//                                every machine shows the same mimic. It
//                                chases through the nearest-hero rule every
//                                other enemy uses. See net_sim.h.
//            CTVBat::process     follows hero 0
//            '$' actor specifier resolves to hero 0 (both the event and the
//                                script parser)
//            killHero()          kills every hero
//            hasItem()           true if any hero holds the item
//            hasKeyMask()        true if any hero holds the key
//            removeKeys()        takes the key from every hero
//          Hero 0 rather than the local hero wherever the choice would
//          otherwise make two machines disagree about what a script did.
//        - A PACKET_PLAYER_ANNOUNCE arriving after the lobby had closed was
//          answered with a half-written refusal (the status byte the client
//          reads was never assigned) and then admitted anyway. The joiner
//          landed in a running session with sim_frame_index 0, which pinned
//          the sim-frame history's trim watermark at 0 until the host quit
//          with "allocSimFrame - sim history list full". Such a join is now
//          refused properly, with the status the client already knows how to
//          report ("Connection refused - already in the game").
//        - Health handling assumes the hero it runs for is the local one.
//          CInventory::select heals g_HeroActors[g_LocalHeroIndex] (the load
//          at 004ff9d2) whoever owns the item, and CGame::resetInventory-
//          DisplayTimer restarts the local hero's health bar whoever was hit.
//          Both now act on the inventory's owner. autoUseHealth is an ini
//          option read for every hero on every machine, so the host's value
//          travels with the cheat announcement. See net_cheats.h.
//        - The flashlight, its beam and the goggles existed once, for the
//          local hero. A second Stranger without a light-capable weapon
//          cleared the first one's light every frame, nobody saw another
//          player's beam, and every battery drained off the local player's
//          flashlight and goggles. Each hero now has its own. See
//          hero_light.h.
//        - CDemonMission::run keeps the local hero across a mission
//          transition, but createHeros builds every network hero fresh, so
//          the kept hero is orphaned on every machine and nobody's health or
//          inventory carries over. Hero 0, the host's, is now kept on every
//          machine and carried as in single player, revived if it was down;
//          guests are still built fresh.
//        - The host copies a guest's latest input sample into every sim frame
//          it builds until the next one arrives, so the one-frame pulses
//          (use_item, light, draw, jump) landed twice or not at all: a draw
//          that toggled straight back, a press that was lost. Guests send a
//          running press count instead and the host turns each increase into
//          one pulse. See net_input.h.
//      Mode 0 also adds three things the shipped game never had:
//        - A host-only pause-menu item that respawns the other players
//          somewhere safe and on camera. See net_respawn.h.
//        - A lobby hero selector for guests, since hero_number was seeded once
//          from the ini and never written again, so two machines sharing an
//          ini both arrived as the same character. The lobby also names the
//          hero instead of printing its number. See net_hero.h.
//        - A way to skip a cinematic. The shipped skip is an item on the full
//          pause menu, and CGame::runGameSession never builds that menu in a
//          network game, so no network player could reach it. Both players
//          press fire to agree, the host names the sim frame, and every
//          machine skips on it. See net_skip.h.
//
//   Override with -DNOCTURNE_AUTHENTIC_NETPLAY=1 to revert to authentic
//   shipped behavior.
#ifndef NOCTURNE_AUTHENTIC_NETPLAY
#define NOCTURNE_AUTHENTIC_NETPLAY 0
#endif

// NOCTURNE_AUTHENTIC_NET_CONFIG
//   Where the network parameters come from. Every one of them is a compile-time
//   constant in the shipped game: UDP port 0x1ddf appears as a literal in four
//   places, the socket binds INADDR_ANY, and the Ctrl+J prompt is pre-filled
//   from g_IpAddress, which is baked in as an original developer's LAN address.
//   Nothing in any menu changes them.
//   1: shipped behaviour — the built-in constants always apply, the join prompt
//      included, and no file is read.
//   0: they are read from system/netplay.ini when it exists; see net_config.h
//      for the format. bindAddress and port fall back to the shipped constant.
//      serverAddress falls back to 127.0.0.1 instead, since the baked-in address
//      is a developer's old LAN machine and could only ever be a wrong answer.
//
//   Override with -DNOCTURNE_AUTHENTIC_NET_CONFIG=1.
#ifndef NOCTURNE_AUTHENTIC_NET_CONFIG
#define NOCTURNE_AUTHENTIC_NET_CONFIG 0
#endif

// NOCTURNE_AUTHENTIC_RNG
//   1: matches the shipped binary — every random draw in the game is the
//      verbatim rand() the binary made, from whichever stream the original
//      author happened to reach for.
//   0: dev-friendly mode. Every rand() call site is routed through one of the
//      three doors in rng.h, which record at the call site whether the draw
//      reaches simulation state:
//        nocturne_rng_sim()      the result reaches simulation state, so every
//                                machine must draw the same number. In a network
//                                game this comes off the sim stream
//                                (g_RandomSeedValue, re-seeded every frame from
//                                the host's broadcast seed); outside one it is
//                                rand() unchanged.
//        nocturne_rng_fx()       cosmetic only — a texture flip, a corona
//                                flicker. Always rand(), free to differ.
//        nocturne_rng_offframe() the is_processing == 0 fallback inside the
//                                game's own RNG primitives. Always rand().
//      Modes are behaviour-identical outside a network game: every door is
//      rand() there, so single player keeps the shipped sequence exactly.
//
//   This is deliberately its own switch rather than part of
//   NOCTURNE_AUTHENTIC_NETPLAY. The partition is a determinism property, not a
//   netplay feature — replay and reproducible-repro debugging want the same
//   split — and keeping it separate means one toggle governs every draw site in
//   the game instead of entangling them with the netplay UI.
//
//   Override with -DNOCTURNE_AUTHENTIC_RNG=1 to revert to the shipped draws.
#ifndef NOCTURNE_AUTHENTIC_RNG
#define NOCTURNE_AUTHENTIC_RNG 0
#endif

// NOCTURNE_AUTHENTIC_WALK_TURN
//   Whether a scripted walk slows down to turn.
//
//   CCharacter::walkToPoint moves a path-following character forward at full
//   walk speed every step while turning it toward the path heading at no more
//   than turn_speed, so at a doorway it arcs into the frame before it has
//   turned. Cutscene walks have no stuck recovery unless the script set a
//   timeout, so a character caught there stays caught.
//
//   1: full speed whatever the heading, as shipped.
//   0: while a walk_to_target or door_target is set, the forward step scales
//      from full at 30 degrees off the heading to a stop at 90
//      (shims/game/walk_turn.cpp). Enemy pursuit is unchanged.
//
//   Override with -DNOCTURNE_AUTHENTIC_WALK_TURN=1.
#ifndef NOCTURNE_AUTHENTIC_WALK_TURN
#define NOCTURNE_AUTHENTIC_WALK_TURN 0
#endif

// NOCTURNE_AUTHENTIC_WALK_UNPIN
//   Whether a scripted walker pinned against a doorframe or wall gets free.
//
//   The path planner's grid does not know how wide a character is, so past a
//   doorway's edge it can send one straight into the frame, and it answers the
//   same spot the same way every frame. Cutscene walks have no recovery unless
//   the script set a timeout, so the script waits on that walk forever: in
//   HQ-ACT1 the Stranger on the proxy office's door jamb, and the Colonel on
//   the wall by the secret panel, about one run in ten.
//
//   1: the walker presses on, as shipped.
//   0: a walker that has neither moved nor turned for 0.75 s has its path
//      heading bent 45 degrees for a second, to alternate sides; after four
//      tries it is put on its target as a timed-out walk is, and the walk ends
//      (shims/game/walk_unpin.cpp).
//
//   Override with -DNOCTURNE_AUTHENTIC_WALK_UNPIN=1.
#ifndef NOCTURNE_AUTHENTIC_WALK_UNPIN
#define NOCTURNE_AUTHENTIC_WALK_UNPIN 0
#endif

// NOCTURNE_AUTHENTIC_MOUSE_CAPTURE
//   Whether the game window holds the mouse pointer while it has the focus.
//
//   Mouse-look puts the hidden cursor back in the middle of the screen with
//   SetCursorPos every frame, so the system's pointer is flung about and
//   pulled back all through play. On Windows nothing watched it. macOS takes a
//   quick flick for a shake and draws its giant locate-me pointer over the
//   game, and a flick faster than a frame leaves the window, where a click is
//   another program's.
//
//   1: the pointer is warped every frame, as shipped, and Control Options has
//      no Mouse capture line.
//   0: the pointer is held in SDL's relative mode and only its movement is
//      read; the game's point is kept by the window shim and SetCursorPos
//      moves that instead (shims/win32/mouse_capture.h). The [Control]
//      mouseCapture setting picks when: Off, In game (the default) while
//      mouse-look runs, or Always. Only while the window is shown and
//      focused: losing the focus lets it go.
//
//   Override with -DNOCTURNE_AUTHENTIC_MOUSE_CAPTURE=1.
#ifndef NOCTURNE_AUTHENTIC_MOUSE_CAPTURE
#define NOCTURNE_AUTHENTIC_MOUSE_CAPTURE 0
#endif

// =============================================================================
// E. WHICH BINARY THIS BUILD IS
// =============================================================================
//
// The other axis. 1 is nocedit.exe and 0 is nocturne.exe, and neither is less
// faithful than the other -- which is why the first of these does not wear the
// AUTHENTIC_ prefix.

// NOCTURNE_EDITOR_BUILD
//   Which binary this build presents itself as. The only flag here on that axis
//   rather than the shipped-versus-improved one, which is why it does not carry
//   the AUTHENTIC_ prefix: 1 is nocedit.exe, 0 is nocturne.exe, and neither is
//   less faithful than the other.
//
//   It covers the whole editor surface, in three parts:
//
//     developer tools   The "Developer tools" entry on the Options screen and
//                       the Ctrl+D / Ctrl+L hotkeys on the main menu, which
//                       reach showDeveloperToolsMenu.
//     branding          A "NON-RELEASE EDITOR BUILD" line with "Press CTRL+D to
//                       access the editor menu" under it, drawn top-left on
//                       every menu screen by renderMenuAndGetChoice, and the
//                       window title "Nocturne Editor" that winMain passes to
//                       CreateWindowExA. Only the window *title* changes:
//                       g_ApplicationTitle is separately the window class name
//                       and the key FindWindowA uses for the single-instance
//                       check, so it keeps its value either way.
//     dialogs           Everything nocedit puts on a dialog that nocturne.exe
//                       does not. The OK/Cancel pair on a pick list — retail's
//                       ctor sets no button text and its layout and render
//                       (00475470, 004759d0) never touch CEdButton, so leaving
//                       the two strings empty drops the buttons from the
//                       measured size, the layout and the paint at once, and
//                       every downstream user is already guarded on
//                       ok_button_text[0] != '\0'. The strip they sit in:
//                       drawWindowSeparator(1) above the row, and the column
//                       rule stopped short of it rather than run to
//                       g_ClipBottom. CEdButton::paint's additions over
//                       retail's 00476f40 — the clip pushed to the button's
//                       top, the label offset by button_state,
//                       getCharYOffset('A') in the centring, a dashed focus
//                       ring, the underlined shortcut key. The dashed ring
//                       around the selected row. drawMousePointer's
//                       use_clipping, 0 here against retail's 1, so the
//                       crosshair is not confined to the dialog. The confirm
//                       prompt's class — a CStrList through
//                       showMultiChoiceDialog against retail's CPickList, which
//                       gates all ~20 callers at once — and the Y/N row
//                       shortcut that comes with it. And paintCurrentWindow's
//                       chrome, shared by every dialog: paintWindowBackground,
//                       the shadow lines down the right and bottom edges, the
//                       title-bar fill behind the caption, the "j" measurement
//                       holding the rule below a descender, the second line
//                       making that rule a 2px bevel, and the caption one pixel
//                       higher than retail's.
//
//   1: the editor, as nocedit.exe shipped it — tools reachable, banner drawn,
//      the editor's dialogs, buttons and window chrome.
//   0: retail. No banner, the window titled "Nocturne", no Options entry and no
//      hotkeys, no buttons on a pick list and no strip around them, a plain
//      highlight, a cursor clipped to the dialog, the confirm prompt a two-row
//      list with working Y/N, retail's flat window chrome, and any button
//      another dialog does draw uses nocturne.exe's paint, instruction for
//      instruction.
//
//   NOT part of this: whether hardware acceleration is available. The editor
//   kills it outright, so folding that in would make an editor build unable to
//   accelerate — it lives on its own as NOCTURNE_AUTHENTIC_D3D_OPTIONS, which
//   this flag gates three of the sites of but does not decide. Nor the cheats
//   menu: NOCTURNE_AUTHENTIC_CHEAT_MENU is its own feature, and "Developer mode"
//   is one of the lines it can arm.
//
//   Override with -DNOCTURNE_EDITOR_BUILD=1.
#ifndef NOCTURNE_EDITOR_BUILD
#define NOCTURNE_EDITOR_BUILD 0
#endif

// NOCTURNE_AUTHENTIC_D3D_OPTIONS
//   Whether hardware acceleration can be turned on at all. The editor does not
//   merely default it off — it holds it off from four places, so no sequence of
//   menu actions can reach an accelerated frame:
//
//     initializeGameSystems       g_UseDirect3D = 0 at startup, unconditional.
//     configureGraphicsOptions    g_UseDirect3D = 0 every time the Graphics
//                                 Options screen is drawn, with the line
//                                 relabelled "Acceleration disabled in editor".
//     configureGraphicsOptions    the Acceleration selector itself sets
//                                 g_GraphicsCardCount = 0 and g_UseDirect3D = 0,
//                                 so the toggle can only ever turn it off.
//     loadExternalRenderer        the load is judged by g_DLLFunctionsMissing
//                                 rather than by whether the entry points it
//                                 needs actually resolved — see
//                                 NOCTURNE_AUTHENTIC_RENDERER_DLL, which is
//                                 where the 60-against-37 entry-point mismatch
//                                 that makes this matter is described.
//
//   Three "3D acceleration has been turned off!" notices on menu entry go with
//   it, and those are additionally gated on NOCTURNE_EDITOR_BUILD: a build not
//   presenting as the editor has no such screen to draw. That is the only
//   coupling between the two — this flag decides the behaviour, that one the
//   surface. It is deliberately NOT folded into NOCTURNE_EDITOR_BUILD, because
//   an editor build that cannot accelerate cannot exercise the renderer.
//
//   1: as the editor shipped — acceleration permanently off, 3D-API cycling
//      inert.
//   0: the Graphics Options menu picks a renderer and g_UseDirect3D keeps the
//      choice, which is what retail did. It also survives a restart: readIniData
//      reads "useDirect3D" from [Graphics], and writeIniData is the only reader
//      of that section with no matching write, so at 1 the key is never created
//      and acceleration begins off however it was left.
//
//   Override with -DNOCTURNE_AUTHENTIC_D3D_OPTIONS=1 to revert to the editor
//   build's permanently-disabled state.
#ifndef NOCTURNE_AUTHENTIC_D3D_OPTIONS
#define NOCTURNE_AUTHENTIC_D3D_OPTIONS 0
#endif
