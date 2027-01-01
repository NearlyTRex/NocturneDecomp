// =============================================================================
// SCREEN SPRITES — implementation
// =============================================================================
//
// See screen_sprites.h.

#include "core/screen_sprites.h"

#include "nocturne.h"
#include "renderer/trigl_device.h"

#include <algorithm>
#include <vector>
#include <xxhash.h>

namespace {

const size_t kPaletteBytes = 256 * sizeof(uint);
const int kTrueColourBits = 0x20;
const int kAdditiveBlend = 1;
const uint kWhite = 0xffffff;
const uint kOpaque = 0xff000000;

// Whether nocturne_screen_scene_begin opened a pass to close, and a scene.
bool s_pass_open = false;
bool s_scene_open = false;

uint64_t picture_key(const CAlphaBitmap &picture) {
    const size_t texels = (size_t)picture.width * (size_t)picture.height;
    const int size[2] = {picture.width, picture.height};
    uint64_t key = nocturne_screen_key(size, sizeof(size), 0);
    key = nocturne_screen_key(picture.act, kPaletteBytes, key);
    key = nocturne_screen_key(picture.opa, texels, key);
    return nocturne_screen_key(picture.raw, texels, key);
}

// Its colours scaled by its opacity.
std::vector<uint> picture_pixels(const CAlphaBitmap &picture) {
    const size_t texels = (size_t)picture.width * (size_t)picture.height;
    const uchar *raw = (const uchar *)picture.raw;
    const uchar *opa = (const uchar *)picture.opa;
    std::vector<uint> pixels(texels);
    for (size_t i = 0; i < texels; i++)
        pixels[i] =
            nocturne_sprite_premultiplied((uint)opa[i] << 24 | (picture.act[raw[i]] & kWhite));
    return pixels;
}

// The image `picture` is kept as, made when there is none. Where it cannot be,
// the CPU image is ready for its caller.
bool picture_image(const CAlphaBitmap &picture, NocturneSpriteImage *image) {
    const uint64_t key = picture_key(picture);
    if (nocturne_sprite_find(key, image) != 0 ||
        nocturne_sprite_keep(key, picture.width, picture.height, picture_pixels(picture).data(),
                             image) != 0)
        return true;
    nocturne_screen_settle();
    return false;
}

uint alpha_colour(int alpha) {
    return (uint)std::clamp(alpha >> 8, 0, 0xff) << 24 | kWhite;
}

#if !NOCTURNE_AUTHENTIC_MENU
// The engine's scanlines are the renderer's CPU image, and not a buffer of its
// own that mapFrameBuffer has it drawing on.
bool screen_is_the_renderers() {
    return g_UseExternalRenderer != 0 && g_StoredWindowWidth == 0;
}
#endif

} // namespace

extern "C" int nocturne_screen_on_target(void) {
#if !NOCTURNE_AUTHENTIC_MENU
    if (screen_is_the_renderers() && g_BitsPerPixel == kTrueColourBits &&
        nocturne_trigl_device_target_ahead() != 0)
        return 1;
#endif
    nocturne_screen_settle();
    return 0;
}

extern "C" void nocturne_screen_settle(void) {
#if !NOCTURNE_AUTHENTIC_MENU
    if (!screen_is_the_renderers() || nocturne_trigl_device_target_ahead() == 0)
        return;
    nocturne_trigl_device_settle();
    // What is drawn there from here on has to be copied over at the swap.
    g_ExternalFrameLocked = 0;
#endif
}

extern "C" int nocturne_screen_finish(void) {
#if NOCTURNE_AUTHENTIC_MENU
    return 0;
#else
    return nocturne_trigl_device_finish_frame();
#endif
}

extern "C" int nocturne_screen_scene_begin(void) {
#if !NOCTURNE_AUTHENTIC_MENU
    if (g_UseExternalRenderer == 0)
        return 0;
    nocturne_trigl_device_publish();
    s_pass_open = nocturne_trigl_device_begin_overlay(1.0f, 1.0f, 0.0f, 0.0f) != 0;
    s_scene_open = s_pass_open && engine_special_cpp_beginScene_FUN_005b7280() != 0;
#endif
    return s_pass_open ? 1 : 0;
}

extern "C" void nocturne_screen_scene_end(void) {
    if (s_scene_open)
        engine_special_cpp_endScene_FUN_005b72a0();
    if (s_pass_open)
        nocturne_trigl_device_end_overlay();
    s_scene_open = false;
    s_pass_open = false;
}

extern "C" uint64_t nocturne_screen_key(const void *data, size_t size, uint64_t seed) {
    return XXH3_64bits_withSeed(data, size, seed);
}

extern "C" int nocturne_screen_picture(const struct CAlphaBitmap *picture, int x, int y, int width,
                                       int height, int alpha, int smooth) {
    if (picture->width <= 0 || picture->height <= 0 || nocturne_screen_on_target() == 0)
        return 0;
    NocturneSpriteImage image;
    if (!picture_image(*picture, &image))
        return 0;
    const NocturneSprite sprite = {(float)x,
                                   (float)y,
                                   (float)width,
                                   (float)height,
                                   alpha_colour(alpha),
                                   g_BlendMode == kAdditiveBlend,
                                   smooth};
    nocturne_sprite_draw(&sprite, &image);
    return 1;
}

extern "C" int nocturne_screen_picture_part(const struct CAlphaBitmap *picture, int left, int top,
                                            int width, int height, int x, int y, int scale,
                                            int alpha) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    NocturneSpriteImage image;
    const int right = std::min(left + width, picture->width);
    const int bottom = std::min(top + height, picture->height);
    if (left < 0 || top < 0 || left >= right || top >= bottom)
        return 1;
    if (!picture_image(*picture, &image))
        return 0;
    image.left += left;
    image.top += top;
    image.width = right - left;
    image.height = bottom - top;
    const NocturneSprite sprite = {(float)x,
                                   (float)y,
                                   (float)(image.width * scale),
                                   (float)(image.height * scale),
                                   alpha_colour(alpha),
                                   g_BlendMode == kAdditiveBlend,
                                   0};
    nocturne_sprite_draw(&sprite, &image);
    return 1;
}

extern "C" int nocturne_screen_hline(int x1, int y, int x2) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    const int left = std::max(x1, g_ClipLeft);
    const int right = std::min(x2, g_ClipRight);
    if (left > right || y < g_ClipTop || y > g_ClipBottom)
        return 1;
    const NocturneSprite sprite = {(float)left,
                                   (float)y,
                                   (float)(right - left + 1),
                                   1.0f,
                                   g_ColorTable32[g_ActiveRenderColor] | kOpaque,
                                   0,
                                   0};
    nocturne_sprite_draw(&sprite, nullptr);
    return 1;
}

extern "C" void nocturne_screen_stamp(const NocturneSpriteImage *image, int x, int y,
                                      unsigned colour) {
    const int left = std::max(x, g_ClipLeft);
    const int top = std::max(y, g_ClipTop);
    const int right = std::min(x + image->width, g_ClipRight + 1);
    const int bottom = std::min(y + image->height, g_ClipBottom + 1);
    if (left >= right || top >= bottom)
        return;
    NocturneSpriteImage part = *image;
    part.left += left - x;
    part.top += top - y;
    part.width = right - left;
    part.height = bottom - top;
    const NocturneSprite sprite = {
        (float)left, (float)top, (float)part.width, (float)part.height, colour, 0, 0};
    nocturne_sprite_draw(&sprite, &part);
}
