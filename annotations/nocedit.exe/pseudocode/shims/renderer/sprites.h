#pragma once

// =============================================================================
// SPRITES — pictures and letters drawn by the renderer
// =============================================================================
//
// 2D through the renderer's own batch: a rectangle of an image, or of plain
// colour, placed in the target's pixels over whatever is there. Rectangles that
// share an image and a way of drawing go out as one draw.
//
// Images are kept by a key the caller makes from their contents, so one that
// changes is another image and nothing has to say so. A picture has an image to
// itself; small ones, letters above all, share a sheet. Pixels are 0xAARRGGBB
// with the colour already scaled by the alpha, which is what lets a smoothed
// edge keep its colour.

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// An image, or a part of the sheet, and its size in pixels.
typedef struct NocturneSpriteImage {
    unsigned texture;
    int left;
    int top;
    int width;
    int height;
    int texture_width;
    int texture_height;
} NocturneSpriteImage;

typedef struct NocturneSprite {
    float x;
    float y;
    float width;
    float height;
    unsigned colour; // 0xAARRGGBB, scaling the image's; not scaled by its alpha
    int additive;    // added to what is under it, rather than laid over
    int smooth;      // its pixels mixed where they are enlarged, rather than kept
} NocturneSprite;

// The image kept as `key`. Returns 0 when there is none.
int nocturne_sprite_find(uint64_t key, NocturneSpriteImage *out);

// `width` by `height` `pixels` kept as `key`: an image of their own, or a place
// on the sheet. Returns 0 when the renderer cannot hold them.
int nocturne_sprite_keep(uint64_t key, int width, int height, const unsigned *pixels,
                         NocturneSpriteImage *out);
int nocturne_sprite_keep_small(uint64_t key, int width, int height, const unsigned *pixels,
                               NocturneSpriteImage *out);

// A 0xAARRGGBB colour with its three channels scaled by its alpha.
unsigned nocturne_sprite_premultiplied(unsigned colour);

// One rectangle, of `image` or, with none, of plain colour.
void nocturne_sprite_draw(const NocturneSprite *sprite, const NocturneSpriteImage *image);

#ifdef __cplusplus
}
#endif
