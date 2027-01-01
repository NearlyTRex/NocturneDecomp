#pragma once

// =============================================================================
// SCREEN SPRITES SUPPORT — the renderer's 2D stood in for
// =============================================================================
//
// core/screen_sprites.h and renderer/sprites.h for the suites of what draws
// through them: whether the frame is on the renderer's target is the test's to
// say, and each picture, stamp and scene is recorded. An image kept is its own
// pixels, `images` at its texture's number less one.

#include "core/screen_sprites.h"

#include <map>
#include <string>
#include <vector>

namespace screen_sprites_support {

struct Stamp {
    std::vector<unsigned> pixels; // the image's
    int width;
    int x;
    int y;
    unsigned colour;
};

struct Picture {
    int x;
    int y;
    int width;
    int height;
    int alpha;
    int smooth;
};

struct Part {
    int left;
    int top;
    int width;
    int height;
    int x;
    int y;
    int scale;
    int alpha;
};

struct Stand {
    int on_target = 0;       // nocturne_screen_on_target
    int holds_images = 1;    // whether an image can be kept
    int settles = 0;         // nocturne_screen_settle, which takes the frame off
    std::vector<int> scenes; // 1 for each scene opened, -1 for an end
    std::vector<Stamp> stamps;
    std::vector<Picture> pictures;
    std::vector<Part> parts;
    std::vector<NocturneSprite> drawn; // nocturne_sprite_draw
    std::vector<std::vector<unsigned>> images;
    std::map<uint64_t, NocturneSpriteImage> kept;

    void reset();
};

extern Stand stand;

} // namespace screen_sprites_support
