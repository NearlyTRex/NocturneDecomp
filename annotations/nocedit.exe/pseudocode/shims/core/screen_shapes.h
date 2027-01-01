#pragma once

// =============================================================================
// SCREEN SHAPES — lines, the 8x8 font and the iris as sprites
// =============================================================================
//
// An addition, gated on NOCTURNE_AUTHENTIC_MENU: the rest of the engine's 2D
// that goes where core/screen_sprites.h puts its pictures. Each returns 0,
// having drawn nothing and made the CPU image ready, where the caller is to
// draw. The pixels covered are the ones the engine's own routine covers.

#ifdef __cplusplus
extern "C" {
#endif

// In the active colour: plotPixel's pixel, drawVLine's column from y1 to y2,
// both in it, and drawLine's steps from one end to the other.
int nocturne_screen_point(int x, int y);
int nocturne_screen_vline(int x, int y1, int y2);
int nocturne_screen_line(int x1, int y1, int x2, int y2);

// drawLine on the CPU image, stepped as nocturne_screen_line's is. Gated at
// drawLine's keep on NOCTURNE_AUTHENTIC_LINE_STEP.
void nocturne_plot_line(int x1, int y1, int x2, int y2);

// The pixels of that line within the bounds, their edges inside, wherever the
// frame is being drawn. Gated at clipAndDrawLine's keep on the same flag.
void nocturne_clip_line(int x1, int y1, int x2, int y2, int left, int top, int right, int bottom);

// A character of the 8x8 font with its top left at (x, y), each of its pixels
// `scale` across: in `color`, over what is there, or, where that is
// NOCTURNE_GLYPH_CELL, in the font's own colours with its cell filled in, as
// drawCharacter draws it. Whether it fits the clip is its caller's to say.
#define NOCTURNE_GLYPH_CELL (-1)
int nocturne_screen_glyph(int char_code, int x, int y, int color, int scale);

// The whole screen black, and all of it but a circle: what is further from the
// centre than the square root of `radius_squared`.
int nocturne_screen_black(void);
int nocturne_screen_iris(int center_x, int center_y, int radius_squared);

#ifdef __cplusplus
}
#endif
