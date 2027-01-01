#pragma once

// =============================================================================
// SHIM CONFIG — build-time toggles for shim/keep behavior
// =============================================================================
//
// This file is the entry point: nocturne.h includes it, and it pulls in every
// toggle and every shim API declaration that decompiled TUs reach through
// nocturne.h. Nothing else needs to include it directly, and nothing else does.
//
// The toggles themselves live in four files beside this one:
//
//   shim_config_authentic.h  every NOCTURNE_AUTHENTIC_* flag, whatever
//                            subsystem it touches — the fidelity dial board.
//                            Set them all to 1 for maximum fidelity to
//                            nocedit.exe.
//   shim_config_netplay.h    the netplay ini, drop timeout and diagnostics.
//   shim_config_video.h      window ownership, window mode, resolution and
//                            window scale.
//   shim_config_media.h      attract-mode movies.
//   shim_config_input.h      controller deadzones, thresholds and menu
//                            auto-repeat.
//   shim_config_debug.h      the FPU trap and the gdb dump helpers.
//
// A flag with an authentic answer is in the first file; a flag that tunes an
// addition is with its feature. Where that split separates the two halves of
// one subsystem, each side names the other.

// The toggles. Authenticity first: NOCTURNE_AUTHENTIC_NETPLAY and
// NOCTURNE_AUTHENTIC_RNG gate features whose own config headers follow.
#include "config/shim_config_authentic.h"
#include "config/shim_config_debug.h"
#include "config/shim_config_input.h"
#include "config/shim_config_media.h"
#include "config/shim_config_netplay.h"
#include "config/shim_config_video.h"

// =============================================================================
// SHIM API DECLARATIONS
// =============================================================================
//
// Reached by decompiled TUs through nocturne.h, which includes this file before
// system.h and types.h — so everything below must be forward-declaration only.

// Registry queries (nocturne_builtin_dll_available / _next) — declared here so
// decompiled TUs reach them through nocturne.h like the other shim toggles.
#include "renderer/builtin_dll.h"

// GL version query (nocturne_gl_version_short) — declared here so the Graphics
// Options 3D API line can name the shader renderer by the version actually
// running. Separate from gl_present.h, which names SDL types.
#include "gl/gl_version.h"

// Audio backend query (nocturne_audio_backend_name) — the same idea one screen
// over: the Sound Options Device line names the host API SDL opened rather than
// the DirectSound the shipped enumerator hardcodes.
#include "core/audio_backend.h"

// The Graphics Options resolution list (nocturne_resolution_*) — one ordered
// table in place of the shipped selector's hardcoded game_pixy chain.
#include "gl/resolution.h"

// Window mode (nocturne_window_mode_*) — declared here so decompiled TUs
// reach it through nocturne.h.
#include "gl/window_mode.h"

// The filter that enlarges the frame onto the window (nocturne_upscaler_*),
// read by the presenter and set from the Graphic Options page. Inert under
// NOCTURNE_AUTHENTIC_MENU=1.
#include "gl/upscaler.h"

// Anti-aliasing of the scene (nocturne_antialias_*), run by the presenter for
// the renderer and set from the Graphic Options page. Inert under
// NOCTURNE_AUTHENTIC_MENU=1.
#include "gl/antialias.h"

// How a 4:3 scene fills a wider screen (nocturne_widescreen_*), set from the
// Graphic Options page; the HUD asks it where the picture is, and the iris
// fade where a scene point lands. Inert under NOCTURNE_AUTHENTIC_MENU=1.
#include "gl/widescreen.h"

// The crop's per-scene look at the focus actor (nocturne_widescreen_note_scene),
// reached from CDemonSet::renderScene.
#include "game/widescreen_focus.h"

// The in-game HUD (nocturne_hud_*), each entry point called at the top of the
// shipped routine it stands in for. Inert under NOCTURNE_AUTHENTIC_HUD=1.
#include "game/hud.h"

// Tank or camera movement (nocturne_movement_*), set from the Control Options
// page and applied in CGame::playerControls. Inert under
// NOCTURNE_AUTHENTIC_MENU=1.
#include "game/movement.h"

// The player moving a pan-and-scan shot up and down (nocturne_view_*), set from
// the Control Options page. Inert under NOCTURNE_AUTHENTIC_MENU=1.
#include "game/view_look.h"

// The filtered shadow tests (nocturne_shadow_*), reached from the dcamera TU's
// lighting. Gated there on NOCTURNE_AUTHENTIC_SHADOW_FILTER.
#include "renderer/shadow_filter.h"

// The flashlight's beam (nocturne_light_beam_render), called at the top of
// CDemonLight::renderVolumetricLightShaft. Gated there on
// NOCTURNE_AUTHENTIC_LIGHT_BEAM.
#include "renderer/light_beam.h"

// Which way a clipped polygon faces (nocturne_polygon_faces_viewer), reached from
// the zraster.c rasterisers. Gated there on NOCTURNE_AUTHENTIC_CLIPPED_FACING.
#include "renderer/polygon_facing.h"

// The software rasteriser's opaque textured row (nocturne_span_fill32), reached
// from renderMMXPerspectiveScanline32. The same pixels, so ungated.
#include "renderer/span_fill.h"

// The draws between these carry a reflection direction rather than a position in
// an image, which only the pass emitting them knows. Reached from
// CDemonSet::renderEnvMapTriangles and gated there on
// NOCTURNE_AUTHENTIC_ENVMAP_SHADING. Declared rather than included:
// renderer/trigl_gl.h carries the batch and pipeline types with it, and no
// decompiled TU needs those.
#ifdef __cplusplus
extern "C" {
#endif
void nocturne_trigl_envmap_pass_begin(void);
void nocturne_trigl_envmap_pass_end(void);

#ifdef __cplusplus
}
#endif

// Attract-mode session state (nocturne_attract_*) — declared here so decompiled
// TUs reach it through nocturne.h, same as the registry queries below.
#include "game/attract.h"

// Console sizing, history and glyphs (nocturne_console_*) — declared here so
// the engine/console.cpp TUs reach it through nocturne.h. Inert under
// NOCTURNE_AUTHENTIC_CONSOLE.
#include "core/console.h"

// The window proc's extension point for messages the shipped one never saw
// (nocturne_window_message, the mouse wheel) — declared here so the wincore TU
// reaches it through nocturne.h. Inert under
// NOCTURNE_AUTHENTIC_WINDOW_MESSAGES.
#include "win32/window_message.h"

// The text prompts asking for SDL's text input (nocturne_text_input_*) —
// declared here so the editor-tools TU reaches it through nocturne.h.
#include "win32/text_input.h"

// HUD scaling (nocturne_ui_*) — declared here so the HUD TUs reach it through
// nocturne.h.
#include "core/ui_scale.h"

// The engine's 2D drawn by the renderer (nocturne_screen_*) — declared here so
// the routines that draw it, and the swap that shows it, reach it through
// nocturne.h.
#include "core/screen_frame.h"
#include "core/screen_shapes.h"
#include "core/screen_sprites.h"

// The shims' settings in nocturne.ini (nocturne_ini_*) — declared here so the
// inivar TU reaches nocturne_ini_create through nocturne.h. Inert under
// NOCTURNE_AUTHENTIC_MISSING_INI.
#include "core/ini_setting.h"

// The translations merged into the shipped msglist.txt
// (nocturne_merge_message_lists) — declared here so the message TU reaches it
// through nocturne.h. Inert under NOCTURNE_AUTHENTIC_MESSAGE_LISTS.
#include "core/message_lists.h"

// The level movies play at (nocturne_movie_*), reached from the menu TU for
// the Sound Options line and from the movie decoder for the gain itself.
#include "game/movie_audio.h"

// Goggle-camera pitch for the heroes other than CStranger
// (nocturne_goggle_look_*), reached from the set and game TUs. Inert under
// NOCTURNE_AUTHENTIC_GOGGLE_LOOK.
#include "game/goggle_look.h"

// A script's timed camera hold counted down while the goggles skip the
// director (nocturne_goggles_camera_hold_tick), from CGame::runGameSession.
// Gated there on NOCTURNE_AUTHENTIC_GOGGLES_CAMERA_HOLD.
#include "game/goggles_camera_hold.h"

// The pause menu holding the sound where it is (nocturne_pause_sound_*), from
// CGame::runGameSession. Gated there on NOCTURNE_AUTHENTIC_PAUSE_SOUND.
#include "game/pause_sound.h"

// Flashlight, beam, goggles and battery per hero (nocturne_hero_*), reached
// from the stranger, weapon, inv, set and game TUs. Inert under
// NOCTURNE_AUTHENTIC_NETPLAY.
#include "game/hero_light.h"

// The light button for hero classes that never read it, switching the gun-
// mounted flashlight (nocturne_gun_flashlight_*), reached from netgame.cpp's
// applySimFrameHistory. Gated by NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/gun_flashlight.h"

// One Baron per Baron weapon (nocturne_baron_*), reached from the baron and
// game TUs. Inert under NOCTURNE_AUTHENTIC_NETPLAY.
#include "game/hero_baron.h"

// Modern controller support (nocturne_gamepad_*), reached from the game TU's
// input path and from the menu TU's key-name and validity helpers. The pad
// input codes it defines are reached the same way. Every entry point is inert
// when NOCTURNE_AUTHENTIC_GAMEPAD is 1, which leaves the shipped joyGetPos
// path in charge.
#include "game/gamepad.h"

// The pad's tuning (nocturne_pad_tuning_*), stepped from the Control Options
// screen in the menu TU.
#include "game/pad_tuning.h"

// Netplay configuration (nocturne_net_*) — declared here so the netgame TUs
// reach it through nocturne.h.
#include "net/net_config.h"

// Network session state and the broadcast every netplay module sends with
// (nocturne_net_session_*). Not gated: it only reads g_CNetGamePtr.
#include "net/net_session.h"

// The packet types the netplay additions send, in one enum so no two collide,
// and the header fill and type test every module makes (nocturne_net_packet_*).
#include "net/net_packets.h"

// The main menu's MULTIPLAYER submenu (nocturne_net_menu_*), reached from the
// main.c menu loop.
#include "net/net_menu.h"

// Clearing what the sound mixer holds when an actor is deleted
// (nocturne_actor_delete_unbind_sounds), reached from actor.cpp's deleteActor
// alongside the hero references it already clears. Both halves are gated by
// NOCTURNE_AUTHENTIC_ACTOR_DELETE.
#include "game/actor_delete.h"

// The playSfx command's guard against restarting a music cue that is still
// playing (nocturne_script_cue_*), reached from event.cpp's executeCommand.
// Gated by NOCTURNE_AUTHENTIC_CUE_RETRIGGER.
#include "game/script_cue.h"

// Corrections to the shipped mission scripts (nocturne_script_quirk_*): an
// unbraced if with a multi-command body, reached from script.cpp's step, and
// a dialogue line spoken by a hero it was not recorded for, reached from
// startDialogLine. Gated by NOCTURNE_AUTHENTIC_SCRIPT_QUIRKS.
#include "game/script_quirks.h"

// The detailed sound error console lines (nocturne_sound_report_*), reached
// from snddx.cpp's allocateSfx. Gated by NOCTURNE_AUTHENTIC_SOUND_ERROR_LOG.
#include "debug/sound_report.h"

// Re-applying a script's opening addLightFilter lines after a save load
// (nocturne_light_filter_load_replay), reached from game.cpp's loadGame.
// Gated by NOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD.
#include "game/light_filter_load.h"

// What the automap, scripted walks and cameras keep in a save
// (nocturne_save_blocks_*), reached from game.cpp's saveGame and loadGame. Gated
// there by NOCTURNE_AUTHENTIC_AUTOMAP, NOCTURNE_AUTHENTIC_LOAD_WALK and
// NOCTURNE_AUTHENTIC_SET_STATE.
#include "game/save_blocks.h"

// A save's camera state in the versions the Blair Witch games write
// (nocturne_set_state_*), reached from set.cpp's loadStateInfo. Gated there by
// NOCTURNE_AUTHENTIC_SET_STATE.
#include "game/set_state.h"

// Saves in the recreation's format (nocturne_save_format_*), reached from
// game.cpp's saveGame, loadGame, promptLoadGame and processHotkeys. Gated by
// NOCTURNE_AUTHENTIC_SAVE_FORMAT.
#include "game/save_format.h"

// A helper's death ending on Game Over with the hero held still
// (nocturne_helper_death_*), reached from script.cpp's step, game.cpp's
// runGameSession and playerControls. Gated by NOCTURNE_AUTHENTIC_HELPER_DEATH.
#include "game/helper_death.h"

// The Options screen's CHEATS submenu (nocturne_cheats_menu) and the mission-
// start application of whatever it armed (nocturne_cheats_apply), reached from
// the menu and mission TUs. Both are no-ops under NOCTURNE_AUTHENTIC_CHEAT_MENU.
#include "game/cheats.h"

// F7's frame-rate readout (nocturne_perf_overlay_*), drawn from
// CGame::processFrame after the HUD, and from swapBuffers on the screens that
// does not draw. Inert under NOCTURNE_AUTHENTIC_HOTKEYS.
#include "debug/perf_overlay.h"

// The script and light debug views in a window of their own
// (nocturne_debug_window_*), drawn from CGame::processFrame. Gated by
// NOCTURNE_AUTHENTIC_DEBUG_WINDOW.
#include "debug/debug_window.h"

// The cutscene simulation (nocturne_cutscene_sim_*): started in place of the
// main menu, timed and watched from CGame::processFrame, and passing over
// movies in playMovie. Compiled in by NOCTURNE_CUTSCENE_SIM.
#include "debug/cutscene_sim.h"

// The HQ missions' refusal of the draw and flashlight keys
// (nocturne_hq_filter_input), applied in CGame::playerControls. Gated by
// NOCTURNE_AUTHENTIC_FLASHLIGHT_DRAW.
#include "game/hq_weapon.h"

// The automap (nocturne_automap_*), reached from the game TU for its per-frame
// update and draw, from the set TU to rebuild when a level's geometry lands,
// and from the menu TU for its key binding. Every entry point is inert under
// NOCTURNE_AUTHENTIC_AUTOMAP.
#include "game/automap.h"

// The forward-step scale for scripted walks (nocturne_walk_turn_scale), reached
// from CCharacter::walkToPoint and gated there by NOCTURNE_AUTHENTIC_WALK_TURN.
#include "game/walk_turn.h"

// How near a scripted walk steps straight onto its target
// (nocturne_walk_arrive_window), reached from CCharacter::walkToPoint and gated
// there by NOCTURNE_AUTHENTIC_WALK_ARRIVE.
#include "game/walk_arrive.h"

// A scripted walker pinned on a doorframe sidesteps, then is put on its target
// (nocturne_walk_unpin_update, nocturne_walk_unpin_bias), reached from
// CCharacter::processWalking and walkToPoint and gated there by
// NOCTURNE_AUTHENTIC_WALK_UNPIN.
#include "game/walk_unpin.h"

// Whether a looping platform is on its way back (nocturne_platform_loop_return),
// reached from CPlatform::renderOpaque and gated there by
// NOCTURNE_AUTHENTIC_PLATFORM_LOOP_RETURN.
#include "game/platform_loop.h"

// The pause menu's WARPS entry (nocturne_warps_*): the developer warps the
// shipped mission scripts already listen for, raised the way RAISE raises them.
// Reached from CGame::runGameSession, shown only when the Mission warps line in
// the cheats menu above is on, and gated by the same NOCTURNE_AUTHENTIC_CHEAT_MENU.
#include "game/warps.h"

// Host-authoritative cheats (nocturne_net_cheats_*), reached from the netgame
// TU. A lockstep session cannot carry two cheat lists, so the host's stands in
// for a guest's for the length of it. Inert outside a network game.
#include "net/net_cheats.h"

// Lobby hero selection (nocturne_net_hero_*), reached the same way from the
// netgame TU. Unlike the netplay additions below, nothing here is compiled out
// under NOCTURNE_AUTHENTIC_NETPLAY — the name table and the cycle step are
// ordinary functions; it is the lobby's call sites that are gated.
#include "net/net_hero.h"

// Which heroes are players (nocturne_hero_slot, nocturne_hero_is_player): the
// one membership test every hero shim keys on.
#include "game/hero_slot.h"

// Motion, movement and aim helpers the hero shims share (nocturne_hero_motion_*,
// nocturne_hero_move_world, nocturne_hero_approach, nocturne_hero_look_pitch).
#include "game/hero_motion.h"

// Melee helpers the hero shims share (nocturne_hero_melee_*,
// nocturne_hero_bone_world, nocturne_hero_in_set).
#include "game/hero_melee.h"

// The weapon each hero class starts holding (nocturne_hero_default_weapon),
// reached from CDemonMission::createOneHero — the one place a player hero is
// built, and the only one whose inventory is not immediately overwritten by
// CInventory::load. Gated there on NOCTURNE_AUTHENTIC_HERO_WEAPON, not on the
// netplay flag: the CGun that CHero::ctor hands every class is wrong for that
// class whoever is driving it, so the correction belongs to the hero rather
// than to the lobby.
#include "game/hero_weapon.h"

// The CHero interaction set (nocturne_hero_interact), reached from the two
// hero classes whose fire button never had it, and breaking out of a grab
// (nocturne_hero_grab_escape), reached from the eight that never had that.
// Both are gated at their call sites on NOCTURNE_AUTHENTIC_HERO_ACTIONS, which
// also covers the sheathed-fire fall-through in the three melee classes — one
// flag over the whole fire-button and grab surface of the classes the shipped
// options screen never let anyone play.
#include "game/hero_grab.h"
#include "game/hero_interact.h"

// A player Svetlana can be grabbed (nocturne_svetlana_get_grabbed), from
// CSvetlana::getGrabbed. Gated on NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_svetlana.h"

// Health-item use, auto-use and the health bar on damage (nocturne_hero_items_*),
// reached from the process and processDamage of the classes that had none of
// it. Gated at those call sites on NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_items.h"

// The Stranger's fall damage (nocturne_hero_fall_move), reached from the
// moveAndCollide call in each other class's process. Gated at those call sites
// on NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_fall.h"

// A killed hero whose DIE request was lost (nocturne_hero_check_death),
// checked from the process of each class that is not the Stranger. Gated at
// those call sites on NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_death.h"

// Cold breath (nocturne_hero_breath), reached from the process of the six
// classes that never call CCharacter::processSmoking. Gated at those call
// sites on NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_breath.h"

// The one per-frame call each non-Stranger hero class makes
// (nocturne_hero_frame), which runs the death check, health items, breath and
// Moloch's regeneration for the classes each applies to. Gated at the call
// sites on NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_frame.h"

// Shoving an enemy back from a hero (nocturne_hero_shove_*), used by
// Gabriella's kick and the Colonel's push-off.
#include "game/hero_shove.h"

// A pushed box's scrape on each shove (nocturne_box_push_sound), reached from
// the Stranger's and Gabriella's frames where a push moves its box. Gated
// there on NOCTURNE_AUTHENTIC_PUSH_SOUND.
#include "game/box_push.h"

// Cloth that comes to rest against the body, outside it, at any frame rate
// (nocturne_cloth_*), reached from CCloth::setup, CCloth::process,
// CCloth::applyConstraints, CCloth::step, CCloth::render and
// CClothList::render, and from CCharacter::applyGestureLookAt for an unseen
// character. Gated there on NOCTURNE_AUTHENTIC_CLOTH.
#include "game/cloth_settle.h"

// The keys added beside the shipped ones (nocturne_hotkeys_*) and the quick
// help listing every key (nocturne_keys_help_*), reached from
// CGame::processHotkeys and CGame::processFrame; the logging switch they
// toggle (nocturne_logging_*), read in from readIniData; and the screenshot
// one of them takes (nocturne_screenshot_*). Gated at those call sites on
// NOCTURNE_AUTHENTIC_HOTKEYS. The debug views (nocturne_debug_view_*) are
// shared by the developer keys and the cheats' Debug page.
#include "core/logging_setting.h"
#include "debug/scene_overlay.h"
#include "game/debug_views.h"
#include "game/hotkeys.h"
#include "game/keys_help.h"
#include "game/screenshot.h"
#include "game/set_lights.h"

// Status bars sized by a hero's maximum health (nocturne_status_bar_*), noted
// from CCharacter::process and processDamage and read by CGame::renderOverlay.
// Gated at those call sites on NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH.
#include "game/status_bar.h"

// Name lookup that also sees carried items (nocturne_item_names_find_actor),
// reached from CDemonMission::generateUniqueActorName and gated there on
// NOCTURNE_AUTHENTIC_ITEM_NAMES.
#include "game/item_names.h"

// Moloch's attacks (nocturne_moloch_*): fire strikes in demon form, draw still
// morphs. Gated at the CMoloch::process call sites on
// NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_moloch.h"

// The Colonel's pistol (nocturne_colonel_*): draw, fire, the hand it is carried
// in and its draw. Gated at the CColonel::process and renderOpaque call sites
// on NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_colonel.h"

// Gabriella's action-button pickup and kick, strafe selection and strafe
// playback rate (nocturne_hero_gabriella_*). Gated at the CGabriella::process call sites on
// NOCTURNE_AUTHENTIC_HERO_ACTIONS.
#include "game/hero_gabriella.h"

// Which of the engine's two text paths is used (nocturne_os_font_*), reached
// from CGame::initFonts to apply the stored choice and set from the Text
// Options page. Inert under NOCTURNE_AUTHENTIC_MENU=1.
#include "core/os_font.h"

// The OS fonts made again at the text's scale (nocturne_os_font_scaled), which
// core/ui_scale draws and measures them through.
#include "core/os_font_scale.h"

// The dialog widgets' font (nocturne_menu_font*), chosen on the Graphics
// Options screen and asked for wherever the game would set g_ThemeFont. Gated
// at those sites on NOCTURNE_AUTHENTIC_MENU_FONT.
#include "core/menu_font.h"

// The front end's 640x480 layout drawn at the game's resolution
// (nocturne_layout*, nocturne_front_end_*), reached from the front-end screens.
#include "core/front_end_layout.h"

// The moon backdrop, start-y and cancel test every front-end list shares
// (nocturne_menu_*), reached from the main menu, Options and Graphics Options.
#include "core/menu_screen.h"

// CMoon::render at the front end's layout (nocturne_moon_render), reached from
// the top of its keep. Gated there on NOCTURNE_AUTHENTIC_MENU.
#include "core/moon_render.h"

// The loading pictures and the promo at the front end's layout
// (nocturne_level_loader_show, nocturne_promo_screen), reached from the tops of
// CLevelLoader::show's and showPromoScreen's keeps, and the picture's return
// after CGame::runGameSession's mode set (nocturne_level_loader_resume) and its
// least time up once all is loaded (nocturne_level_loader_hold). Gated there on
// NOCTURNE_AUTHENTIC_MENU.
#include "core/loading_screen.h"

// The act's stats, its finish and the credits at the front end's layout
// (nocturne_act_stats, nocturne_finish_act, nocturne_roll_credits), reached
// from the tops of their keeps. Gated there on NOCTURNE_AUTHENTIC_MENU.
#include "core/act_screens.h"

// The gamepad's calibration and the monitor's test pattern at the front end's
// layout (nocturne_calibrate_gamepad, nocturne_check_and_calibrate_gamepad,
// nocturne_calibration_test_pattern), reached from the tops of their keeps.
// Gated there on NOCTURNE_AUTHENTIC_MENU.
#include "core/calibration_screens.h"

// The front end as pages, and how a menu list is drawn (nocturne_main_menu,
// nocturne_options_menu, nocturne_graphics_options_menu,
// nocturne_sound_options_menu, nocturne_control_options_menu,
// nocturne_key_bindings_menu, nocturne_menu_render), reached from the tops of
// the keeps of the screens they stand for. Gated there on
// NOCTURNE_AUTHENTIC_MENU.
#include "core/menu_render.h"
#include "game/control_options.h"
#include "game/main_menu.h"
#include "game/options_menu.h"
#include "game/sound_options.h"

// The names bindings are shown by (nocturne_key_display_name), with the
// controller's own, reached from getKeyDisplayName's top. Gated there on
// NOCTURNE_AUTHENTIC_GAMEPAD.
#include "game/key_names.h"

// What this build calls itself (nocturne_version*), reached from the entry
// point for --version and from the game TU for the console banner and the menu
// corner. Not gated: a build always knows its own version, and only where it is
// shown on the shipped menu screen is a deviation.
#include "core/version.h"

// The memory line (nocturne_heap_report), reached from
// CEditorTools::displayMemoryDiagnostics. Gated there on
// NOCTURNE_AUTHENTIC_HEAP_REPORT; the shipped _heapwalk cannot see the host's
// heap, so without this the line only ever says "Heap is empty."
#include "core/heap_report.h"

// The slot save/load UI (nocturne_save_pick_slot, nocturne_load_pick_slot,
// nocturne_save_continue_target) and the autosave (nocturne_autosave_poll),
// reached from the save and load keeps, the main menu TU and the mission loop.
// The pickers are inert under NOCTURNE_AUTHENTIC_SAVE_SLOTS and the poll under
// NOCTURNE_AUTHENTIC_AUTOSAVE, which are separate flags.
#include "game/save_slots.h"

// The retail Volume/Chapter picker (nocturne_chapter_pick_mission), lifted out
// of CGame::showChapterSelect so the multiplayer host can offer the same choice
// its START menu does. Reached from the game TU; gated at that call site on
// NOCTURNE_AUTHENTIC_CHAPTER_SELECT.
#include "game/chapter_select.h"

// Host-scheduled safe respawn (nocturne_net_respawn_*), the desync detector
// (nocturne_net_sync_*) and the sim-state trace (nocturne_sim_trace_*) —
// declared here so the netgame, mission and game TUs reach them through
// nocturne.h. Every entry point in all three is a no-op when
// NOCTURNE_AUTHENTIC_NETPLAY is 1.
#include "net/net_respawn.h"
#include "net/net_sync.h"
#include "net/sim_trace.h"

// Mission-to-mission transitions (nocturne_net_mission_*), which the shipped
// game moves through with no rendezvous and no packet at all. Reached from the
// mission, game and netgame TUs. Every entry point is inert outside a network
// game, and when NOCTURNE_AUTHENTIC_NETPLAY is 1.
#include "net/net_mission.h"

// Socket servicing for screens inside a mission that run their own loop and do
// not return to CGame::processFrame (nocturne_net_keepalive) — declared here so
// the game TU reaches it through nocturne.h. A no-op outside a network game.
#include "net/net_keepalive.h"

// Friendly fire (nocturne_net_friendly_fire_block), reached from each hero's
// processDamage. Gated there on NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, and inert
// outside a network game.
#include "net/net_friendly.h"

// Synchronised weapon/item selection (nocturne_net_weapon_*), reached the same
// way from CGame::processKeyboardControls and the netgame TU. Outside a network
// game every entry point applies the selection immediately and locally, exactly
// as the shipped code did.
#include "net/net_weapon.h"

// The synchronised camera behind the isCurrentCamera script atom
// (nocturne_net_camera_*), reached from the event TU and the netgame TU. Inert
// outside a network game.
#include "net/net_camera.h"

// Dev traces of per-machine netplay state (nocturne_net_trace_*), reached from
// the game TU. Empty unless NOCTURNE_NETPLAY_RNG_TRACE is on.
#include "debug/net_trace.h"

// Leaving a network game without waiting on the disconnect handshake
// (nocturne_net_disconnect_notify), reached from CNetGame::disconnect.
#include "net/net_disconnect.h"

// Guest button presses counted rather than pulsed on the wire
// (nocturne_net_input_*), reached from CGame::playerControls and the netgame
// TU. Gated at those call sites on NOCTURNE_AUTHENTIC_NETPLAY.
#include "net/net_input.h"

// Agreed cinematic skip (nocturne_net_skip_*), reached from CGame::processHotkeys
// and the netgame TU. The shipped skip lives in the full pause menu, which a
// network game never builds.
#include "net/net_skip.h"

// The path-map cache rewound at each mission start (nocturne_net_pathcache_*),
// reached from the mission TU. Inert under NOCTURNE_AUTHENTIC_NETPLAY.
#include "net/net_pathcache.h"

// Deterministic hero selection for simulation code (nocturne_net_sim_*). Unlike
// the two above this is NOT gated on NOCTURNE_AUTHENTIC_NETPLAY: it returns the
// local hero unchanged outside a network game, so the AI call sites can use it
// unconditionally and single player keeps the shipped behaviour.
#include "net/net_sim.h"

// The funnel itself (nocturne_rng_*) — declared here so every game TU reaches
// it through nocturne.h. Every entry point collapses to rand() when
// NOCTURNE_AUTHENTIC_RNG is 1.
#include "net/rng.h"

// One saved camera state (g_MirrorCullCameraState) shared by
// CDemonSet::setupMirrorRendering and CDemonCamera::testVisibility, so a
// reflected actor's bounding box is tested against the mirror camera rather
// than through the actor transform its caller pushed. Declares nothing when
// NOCTURNE_AUTHENTIC_MIRROR_CULL is 1.
#include "renderer/mirror_cull.h"

// The other saved camera state (g_MirrorSceneCameraState), shared by
// CDemonSet::setupMirrorRendering and CDemonSet::restoreCameraAfterMirror, so
// the scene camera is put back after a reflected pass rather than rebuilt from
// a field of view sampled while a pushed viewport had reset it. Declares
// nothing when NOCTURNE_AUTHENTIC_MIRROR_PROJECTION is 1.
#include "renderer/mirror_projection.h"
