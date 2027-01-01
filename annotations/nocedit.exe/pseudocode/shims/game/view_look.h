#pragma once

// =============================================================================
// VIEW LOOK — the player moving a pan-and-scan shot up and down
// =============================================================================
//
// An addition, not a reconstruction. Gated by NOCTURNE_AUTHENTIC_MENU, whose
// Control Options page sets it. A pan-and-scan crop (gl/widescreen.h) leaves
// some of the shot above and below the screen; the player looks at it with two
// keys, or with a pad's right stick, under tank and camera movement alike.
//
// The stick's up and down does one thing at a time: it aims, as shipped, or it
// moves the view. Until the player picks, that follows the movement scheme
// (game/movement.h): aiming under Tank, the view under Camera. Through the
// goggles it always aims.
//
// Let go, the view goes back to following the focus actor, or stays where it
// was left until the camera changes.
//
// All of it lives in [Control] of system\nocturne.ini: stickUpDown, absent
// until picked, movedView, keyViewUp and keyViewDown. Each is read on first
// use and cached.

struct CGame;

#ifdef __cplusplus
extern "C" {
#endif

// The values are what [Control] stickUpDown stores.
enum { NOCTURNE_STICK_AIMS = 0, NOCTURNE_STICK_MOVES_VIEW = 1, NOCTURNE_STICK_COUNT = 2 };

// The values are what [Control] movedView stores.
enum { NOCTURNE_VIEW_RETURNS = 0, NOCTURNE_VIEW_STAYS = 1, NOCTURNE_VIEW_COUNT = 2 };

// The two keys.
enum { NOCTURNE_VIEW_KEY_UP = 0, NOCTURNE_VIEW_KEY_DOWN = 1, NOCTURNE_VIEW_KEY_COUNT = 2 };

// What the stick's up and down does, and steps it, wrapping, and saves it.
int nocturne_view_stick_get(void);
int nocturne_view_stick_cycle(int step);

// What the view does once let go, and steps it, wrapping, and saves it.
int nocturne_view_moved_get(void);
int nocturne_view_moved_cycle(int step);

// Where key `which`'s code is kept, and its name on the bindings page,
// translated; empty under NOCTURNE_AUTHENTIC_MENU=1, which has no such key.
int *nocturne_view_key_binding(int which);
char *nocturne_view_key_label(int which);

// Saves both codes, after the bindings page has changed one.
void nocturne_view_keys_save(void);

// Puts Page Up and Page Down back, and saves them.
void nocturne_view_keys_restore(void);

// Whether a pad's stick moves the view this frame rather than aiming.
int nocturne_view_stick_has_view(const struct CGame *game);

// How far the player looks, -1 (down) to 1 (up): a key held, else the stick
// while it has the view. None while the automap has the controls.
float nocturne_view_look(const struct CGame *game);

#ifdef __cplusplus
}
#endif
