#pragma once

// =============================================================================
// SCREEN SPRITES — the engine's 2D drawn by the renderer that has the frame
// =============================================================================
//
// An addition, gated on NOCTURNE_AUTHENTIC_MENU. The engine draws its pictures,
// letters and boxes into the CPU image, which with acceleration on means
// reading the renderer's frame back, drawing, and sending it up again. At a
// large screen the copies and the drawing are most of a frame's time, the
// front end's above all, which redraws the whole of it.
//
// So where the renderer's target holds the newest of the frame, and the CPU has
// nothing locked, the engine's 2D goes there as sprites (renderer/sprites.h).
// Each routine here that draws says whether it did. One that did not has
// brought the CPU image up to the target, and leaves its caller to draw there
// as it always has.

#include "renderer/sprites.h"

#include <stddef.h>
#include <stdint.h>

struct CAlphaBitmap;

#ifdef __cplusplus
extern "C" {
#endif

// Whether 2D drawn now goes on the renderer's target. The CPU image is made
// ready for it otherwise.
int nocturne_screen_on_target(void);

// The CPU image made ready to be drawn on, wherever the newest of the frame is.
void nocturne_screen_settle(void);

// Whether the frame about to be shown is whole on the target, and the CPU image
// not to be copied over it.
int nocturne_screen_finish(void);

// 3D drawn over the screen as it stands, in the screen's own pixels. Returns 0,
// with nothing to end, where the software rasteriser is drawing.
int nocturne_screen_scene_begin(void);
void nocturne_screen_scene_end(void);

// A key for an image from what it is made of, `seed` the key so far.
uint64_t nocturne_screen_key(const void *data, size_t size, uint64_t seed);

// `picture` drawn into `width` by `height` at (x, y) as the engine's alpha blend
// draws it at `alpha`, its pixels mixed when `smooth`.
int nocturne_screen_picture(const struct CAlphaBitmap *picture, int x, int y, int width, int height,
                            int alpha, int smooth);

// The `width` by `height` of it from (left, top), as much as it has, at (x, y)
// with each pixel `scale` across.
int nocturne_screen_picture_part(const struct CAlphaBitmap *picture, int left, int top, int width,
                                 int height, int x, int y, int scale, int alpha);

// drawHLine: row `y` from x1 to x2, both in it, in the active colour.
int nocturne_screen_hline(int x1, int y, int x2);

// `image` at its own size with its top left at (x, y), scaled by `colour`,
// within the clip rectangle.
void nocturne_screen_stamp(const NocturneSpriteImage *image, int x, int y, unsigned colour);

#ifdef __cplusplus
}
#endif
