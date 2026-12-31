// =============================================================================
// SCREEN SHAPES — implementation
// =============================================================================
//
// See screen_shapes.h.

#include "core/screen_shapes.h"

#include "core/screen_sprites.h"
#include "nocturne.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {

const uint kOpaque = 0xff000000;
const uint kWhite = 0xffffffff;
const int kGlyphRows = 11;
const int kFirstGlyph = 0x20;

// Both ends in it.
void fill(int left, int top, int right, int bottom, uint colour) {
    if (left > right || top > bottom)
        return;
    const NocturneSprite sprite = {(float)left,
                                   (float)top,
                                   (float)(right - left + 1),
                                   (float)(bottom - top + 1),
                                   colour | kOpaque,
                                   0,
                                   0};
    nocturne_sprite_draw(&sprite, nullptr);
}

// A line's pixels as they come, gathered into the rows or columns they make.
class Strokes {
public:
    Strokes(int x, int y, uint colour)
        : left_(x), top_(y), right_(x), bottom_(y), colour_(colour) {}

    void add(int x, int y) {
        const bool along_row = top_ == bottom_ && y == top_;
        const bool down_column = left_ == right_ && x == left_;
        if (!along_row && !down_column) {
            draw();
            left_ = right_ = x;
            top_ = y;
        }
        left_ = std::min(left_, x);
        right_ = std::max(right_, x);
        bottom_ = y;
    }
    void draw() const {
        fill(left_, top_, right_, bottom_, colour_);
    }

private:
    int left_;
    int top_;
    int right_;
    int bottom_;
    uint colour_;
};

uint plot_colour() {
    return g_ColorTable32[g_ActiveRenderColor & 0xff];
}

// White where the glyph is, for the sprite to colour, or its cell in its own
// colours, with drawCharacter's black column after it.
std::vector<uint> glyph_pixels(const SFontGlyph &glyph, bool cell) {
    const int width = (int)glyph.width;
    const uchar *source = glyph.bitmap;
    std::vector<uint> pixels;
    pixels.reserve((size_t)(width + 1) * kGlyphRows);
    for (int row = 0; row < kGlyphRows; row++) {
        for (int column = 0; column < width; column++) {
            const uchar index = *source++;
            if (cell)
                pixels.push_back(g_ColorTable32[index] | kOpaque);
            else
                pixels.push_back(index != 0 ? kWhite : 0);
        }
        if (cell)
            pixels.push_back(kOpaque);
    }
    return pixels;
}

} // namespace

extern "C" int nocturne_screen_point(int x, int y) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    fill(x, y, x, y, plot_colour());
    return 1;
}

extern "C" int nocturne_screen_vline(int x, int y1, int y2) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    if (x >= g_ClipLeft && x <= g_ClipRight)
        fill(x, std::max(y1, g_ClipTop), x, std::min(y2, g_ClipBottom),
             g_ColorTable32[g_ActiveRenderColor]);
    return 1;
}

extern "C" int nocturne_screen_line(int x1, int y1, int x2, int y2) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    if (y2 < y1) {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }
    const int step = x2 < x1 ? -1 : 1;
    const int across = std::abs(x2 - x1);
    const int down = y2 - y1;
    const int length = std::max(across, down);
    const int rise = std::min(across, down);
    int x = x1;
    int y = y1;
    int error = rise * 2 - length;
    Strokes strokes(x, y, plot_colour());
    for (int i = 0; i < length; i++) {
        const bool turn = error > 0;
        if (down < across || turn)
            x += step;
        if (down >= across || turn)
            y++;
        error += turn ? rise - length : rise;
        strokes.add(x, y);
    }
    strokes.draw();
    return 1;
}

extern "C" int nocturne_screen_glyph(int char_code, int x, int y, int color, int scale) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    const SFontGlyph &glyph = g_FontTable[char_code - kFirstGlyph];
    const bool cell = color == NOCTURNE_GLYPH_CELL;
    const int width = (int)glyph.width + (cell ? 1 : 0);
    if (width == 0)
        return 1;
    const std::vector<uint> pixels = glyph_pixels(glyph, cell);
    const uint64_t key =
        nocturne_screen_key(pixels.data(), pixels.size() * sizeof(uint), (uint64_t)width);
    NocturneSpriteImage image;
    if (nocturne_sprite_find(key, &image) == 0 &&
        nocturne_sprite_keep_small(key, width, kGlyphRows, pixels.data(), &image) == 0) {
        nocturne_screen_settle();
        return 0;
    }
    const NocturneSprite sprite = {(float)x,
                                   (float)y,
                                   (float)(width * scale),
                                   (float)(kGlyphRows * scale),
                                   cell ? kWhite : g_ColorTable32[color] | kOpaque,
                                   0,
                                   0};
    nocturne_sprite_draw(&sprite, &image);
    return 1;
}

extern "C" int nocturne_screen_black(void) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    fill(0, 0, g_WindowWidth - 1, g_WindowHeight - 1, 0);
    return 1;
}

extern "C" int nocturne_screen_iris(int center_x, int center_y, int radius_squared) {
    if (nocturne_screen_on_target() == 0)
        return 0;
    const int right = g_WindowWidth - 1;
    int black_from = 0; // the first of the rows with none of the circle in them
    for (int y = 0; y < g_WindowHeight; y++) {
        const int64_t down = center_y - y;
        const int64_t left_over = radius_squared - down * down;
        if (left_over < 0)
            continue;
        fill(0, black_from, right, y - 1, 0);
        black_from = y + 1;
        const int half = (int)std::sqrt((double)left_over);
        fill(0, y, std::min(center_x - half - 1, right), y, 0);
        fill(std::max(center_x + half + 1, 0), y, right, y, 0);
    }
    fill(0, black_from, right, g_WindowHeight - 1, 0);
    return 1;
}
