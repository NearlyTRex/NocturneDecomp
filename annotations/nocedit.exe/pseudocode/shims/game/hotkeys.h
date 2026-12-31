#pragma once

// =============================================================================
// HOTKEYS — the function keys the shipped game left free
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_HOTKEYS, which carries the reasoning.
//   F4  saves the frame on screen (game/screenshot.h), and says whether it did
//   F7  shows or hides the frame rate overlay (debug/perf_overlay.h, which
//       takes the key itself on every other screen)
//   F8  turns logging on or off (core/logging_setting.h), and says which
// And in developer mode, the debug views the shipped game had only as typed
// codes, each switching its Debug page line too (game/debug_views.h), and
// saying which way it went:
//   Ctrl+P  geometry debug (PORTER)
//   Ctrl+L  collision render (COLLISION)
//   Ctrl+N  event debug (EVENT)
//   Ctrl+U  memory debug (MEMORY)
//   Ctrl+O  sound debug (SFXDEBUG)
// None of these in script debug, where the shipped function keys run the
// script and the script editor takes Ctrl and a letter; nor the debug view
// keys in edit mode, whose editors take them. And says when Ctrl+E
// has turned edit mode on or off, which shows nothing else.

struct CGame;

#ifdef __cplusplus
extern "C" {
#endif

// Takes this frame's F4, F7, F8 and debug view keys for `game`, and reports a
// screenshot taken since the last frame. Called from CGame::processHotkeys.
void nocturne_hotkeys_poll(struct CGame *game);

// Says whether `game` is in edit mode, which Ctrl+E has just changed: the
// camera holds still instead of following the director, and C picks it.
void nocturne_hotkeys_edit_mode_changed(struct CGame *game);

#ifdef __cplusplus
}
#endif
