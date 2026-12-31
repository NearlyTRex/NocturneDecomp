// =============================================================================
// SCREEN SPRITES SUPPORT — see screen_sprites_support.h
// =============================================================================

#include "screen_sprites_support.h"

#include "nocturne.h"

namespace screen_sprites_support {

Stand stand;

void Stand::reset() {
    *this = Stand();
}

namespace {

int keep(uint64_t key, int width, int height, const unsigned *pixels, NocturneSpriteImage *out) {
    if (stand.holds_images == 0)
        return 0;
    stand.images.emplace_back(pixels, pixels + (size_t)width * (size_t)height);
    *out = {(unsigned)stand.images.size(), 0, 0, width, height, width, height};
    stand.kept[key] = *out;
    return 1;
}

} // namespace

} // namespace screen_sprites_support

using screen_sprites_support::stand;

extern "C" int nocturne_screen_on_target(void) {
    return stand.on_target;
}

extern "C" void nocturne_screen_settle(void) {
    stand.settles++;
    stand.on_target = 0;
}

extern "C" int nocturne_screen_scene_begin(void) {
    if (g_UseExternalRenderer == 0)
        return 0;
    stand.scenes.push_back(1);
    return 1;
}

extern "C" void nocturne_screen_scene_end(void) {
    stand.scenes.push_back(-1);
}

// FNV-1a, from the seed on.
extern "C" uint64_t nocturne_screen_key(const void *data, size_t size, uint64_t seed) {
    uint64_t key = seed ^ 0xcbf29ce484222325ULL;
    for (size_t i = 0; i < size; i++)
        key = (key ^ ((const unsigned char *)data)[i]) * 0x100000001b3ULL;
    return key;
}

extern "C" int nocturne_screen_picture(const struct CAlphaBitmap *, int x, int y, int width,
                                       int height, int alpha, int smooth) {
    if (stand.on_target == 0)
        return 0;
    stand.pictures.push_back({x, y, width, height, alpha, smooth});
    return 1;
}

extern "C" int nocturne_screen_picture_part(const struct CAlphaBitmap *, int left, int top,
                                            int width, int height, int x, int y, int scale,
                                            int alpha) {
    if (stand.on_target == 0)
        return 0;
    stand.parts.push_back({left, top, width, height, x, y, scale, alpha});
    return 1;
}

extern "C" void nocturne_screen_stamp(const NocturneSpriteImage *image, int x, int y,
                                      unsigned colour) {
    stand.stamps.push_back({stand.images[image->texture - 1], image->width, x, y, colour});
}

extern "C" int nocturne_sprite_find(uint64_t key, NocturneSpriteImage *out) {
    const auto found = stand.kept.find(key);
    if (found == stand.kept.end())
        return 0;
    *out = found->second;
    return 1;
}

extern "C" int nocturne_sprite_keep(uint64_t key, int width, int height, const unsigned *pixels,
                                    NocturneSpriteImage *out) {
    return screen_sprites_support::keep(key, width, height, pixels, out);
}

extern "C" int nocturne_sprite_keep_small(uint64_t key, int width, int height,
                                          const unsigned *pixels, NocturneSpriteImage *out) {
    return screen_sprites_support::keep(key, width, height, pixels, out);
}

// Exact for the opaque, the clear and the white, which is what is asked of it.
extern "C" unsigned nocturne_sprite_premultiplied(unsigned colour) {
    const unsigned alpha = colour >> 24;
    unsigned out = alpha << 24;
    for (int shift = 0; shift < 24; shift += 8)
        out |= ((colour >> shift) & 0xff) * alpha / 255 << shift;
    return out;
}

extern "C" void nocturne_sprite_draw(const NocturneSprite *sprite, const NocturneSpriteImage *) {
    stand.drawn.push_back(*sprite);
}
