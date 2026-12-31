#pragma once

// =============================================================================
// SCREEN FRAME — the game's own frame and its windows, kept on the renderer
// =============================================================================
//
// An addition, gated on NOCTURNE_AUTHENTIC_MENU. CGame::processFrame locks the
// frame for everything it draws over the scene, and a modal window copies the
// screen to put back under itself: each a read back and an upload of the whole
// frame. Both stay on the renderer here, the 2D as sprites
// (core/screen_sprites.h) and the copies as its own.

struct CGame;

#ifdef __cplusplus
extern "C" {
#endif

// The 2D of the frame, begun and ended. Each returns 0 for a frame its caller
// is to lock or unlock instead: in software, and where what is about to be drawn
// is painted straight into the CPU image or read back from it.
int nocturne_screen_frame_begin(const struct CGame *game);
int nocturne_screen_frame_end(void);

// The screen as it stands kept for `window`, counted from 0, and drawn again
// under it, until the window goes. Begin returns 0 when it is the caller's to
// keep; the rest do nothing for a window without one.
int nocturne_screen_window_hold(int window);
void nocturne_screen_window_show(int window);
void nocturne_screen_window_drop(int window);

#ifdef __cplusplus
}
#endif
