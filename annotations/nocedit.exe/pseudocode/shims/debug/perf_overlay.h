#pragma once

// =============================================================================
// PERF OVERLAY — frame rate in the top-right corner
// =============================================================================
//
// An addition, switched by F7 (game/hotkeys.h) and kept in nocturne.ini as
// [Debug] perfStats, off to begin with. It changes nothing in the simulation,
// so it is this machine's own: a netplay host has no say in it. Gated by
// NOCTURNE_AUTHENTIC_HOTKEYS.
//
// Four lines, right-aligned in the HUD's font and colour:
//   the frame rate, the mean and worst frame time over the last half second,
//   how much of a frame on average was spent waiting in the swap (the display
//   or the GPU rather than the game), and the resolution with the renderer in
//   use.
// Measured by wall clock between calls, so it counts everything the frame
// cost, not only the game's own delta time.

#ifdef __cplusplus
extern "C" {
#endif

// Takes the saved setting. Called once the ini is there, as the game reads its
// own settings.
void nocturne_perf_overlay_load(void);

// Shows or hides the overlay and saves it. Returns 1 when it is now shown.
int nocturne_perf_overlay_toggle(void);

// Called once per rendered game frame, after the HUD, a cutscene's black bars
// and the iris fade, which would cover it. Costs one test while the overlay is
// hidden.
void nocturne_perf_overlay_render(void);

// Before swapBuffers copies the frame to the screen, for every screen the game
// does not draw through CGame::processFrame: the menus, loading screens and
// dialogs. Takes F7 and draws the readout, unless the frame has it already.
void nocturne_perf_overlay_before_present(void);

// Puts back what is under the readout, where the frame has it: once a frame is
// shown, since a screen may show the same picture again, and before a window
// keeps the screen as its backdrop.
void nocturne_perf_overlay_take_off(void);

#ifdef __cplusplus
}
#endif
