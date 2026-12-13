#pragma once

// =============================================================================
// MOUSE CAPTURE — the pointer held by the window while it has the focus
// =============================================================================
//
// An addition, not a reconstruction. Gated by NOCTURNE_AUTHENTIC_MOUSE_CAPTURE;
// the Control Options page sets it. Mouse-look reads how far the cursor has
// moved from the middle of the screen and puts it back there with SetCursorPos
// every frame, so the system's pointer, hidden, is flung about and pulled back
// all through play. macOS takes a quick flick of it for a shake and draws its
// giant locate-me pointer over the game, and a flick faster than a frame
// carries it out of the window, where a click is another program's.
//
// Held, the system's pointer is SDL's relative mode: it stays where it is,
// hidden, and only its movement is read. The game's point is kept here
// instead, in window units so movement smaller than a game pixel adds up, and
// the window shim reports it in the game's own coordinates as before.
// SetCursorPos moves this point rather than the system's pointer.
//
// The setting picks when it is held:
//
//   Off      never; the pointer is warped every frame, as shipped
//   In game  while mouse-look is running: SetCursorPos has come at least
//            twice, each within half a second of the one before, the latest
//            within half a second. Menus put the cursor once, if at all, so
//            they have the pointer free; with keyboard-only controls play
//            never puts it, and nothing is held
//   Always   all the time, menus too
//
// Whatever the setting, it is held only while the game window is shown and
// has the focus, and let go as soon as it is not: switching to another
// program always hands the pointer back.
//
// The setting lives in [Control] mouseCapture of system\nocturne.ini, In game
// unless the INI says otherwise, read on first use and cached.

struct SDL_Window;

#ifdef __cplusplus
extern "C" {
#endif

// The values are what [Control] mouseCapture stores.
enum {
    NOCTURNE_MOUSE_CAPTURE_OFF = 0,
    NOCTURNE_MOUSE_CAPTURE_IN_GAME = 1,
    NOCTURNE_MOUSE_CAPTURE_ALWAYS = 2,
    NOCTURNE_MOUSE_CAPTURE_COUNT = 3
};

// The stored setting; In game when the INI does not name one, and always Off
// under NOCTURNE_AUTHENTIC_MOUSE_CAPTURE=1.
int nocturne_mouse_capture_get(void);

// Steps the setting by `step`, wrapping, and saves it. Returns the new value.
int nocturne_mouse_capture_cycle(int step);

// The game put the cursor, as mouse-look does every frame. What In game
// watches for.
void nocturne_mouse_capture_cursor_put(void);

// Holds or lets go of the pointer for `window`, as the setting, the window and
// `focused` say. Called after each drain of the event queue. The held point
// starts where the system's pointer is. Returns 1 when the pointer was let go
// just now, for the caller to put the system's pointer at the game's point; 0
// otherwise. A host whose SDL cannot hold the pointer is never asked again.
int nocturne_mouse_capture_update(struct SDL_Window *window, int focused);

// 1 while the pointer is held.
int nocturne_mouse_capture_held(void);

// Moves the held point by `dx`, `dy` in window units, kept inside the window,
// and gives the game's point after it.
void nocturne_mouse_capture_move(int dx, int dy, int *x, int *y);

// The game's point: the held point in the game's coordinates.
void nocturne_mouse_capture_point(int *x, int *y);

// Puts the held point on the game's `x`, `y`, as SetCursorPos asks. What was
// left over within the game pixel it leaves goes with it, so slow movement
// still adds up; the game's point is `x`, `y` afterwards either way.
void nocturne_mouse_capture_place(int x, int y);

#ifdef __cplusplus
}
#endif
