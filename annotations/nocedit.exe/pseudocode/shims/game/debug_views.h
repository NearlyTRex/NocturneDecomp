#pragma once

// =============================================================================
// DEBUG VIEWS — the four developer views, one switch each
// =============================================================================
//
// Script, camera, motion and director debug, named by their lines on the
// cheats' Debug page (NOCTURNE_CHEAT_SCRIPT_DEBUG and on, game/cheats.h). The
// page and the developer keys both switch them here, so both always agree:
//   script    Ctrl+W, the SCRIPT code: the script view and the light view
//   camera    Ctrl+Z: the camera, frame rate and memory read-out
//   motion    Alt+M: each character's name and motion state
//   director  Ctrl+V: the cameras the director chose between
// The keys are behind NOCTURNE_AUTHENTIC_HOTKEYS and the page behind
// NOCTURNE_AUTHENTIC_CHEAT_MENU.

#ifdef __cplusplus
extern "C" {
#endif

// Whether the view is on, 0 or 1.
int nocturne_debug_view_on(int view);

// Turns the view on (1) or off (0).
void nocturne_debug_view_set(int view, int on);

// What a developer key does: turns the view the other way, and keeps the
// page's line in step.
void nocturne_debug_view_toggle(int view);

#ifdef __cplusplus
}
#endif
