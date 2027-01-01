// =============================================================================
// SCREEN SHAPES — lines, the 8x8 font and the iris as sprites
// =============================================================================
//
// What each shape covers, painted here from the sprites it is drawn as and held
// against the engine's own rule for it. The sprites are stood in for by
// screen_sprites_support.cpp.

#include "core/screen_shapes.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "screen_sprites_support.h"

#include <cstdlib>
#include <utility>
#include <vector>

int g_ActiveRenderColor = 0;
int g_ClipLeft = 0;
int g_ClipTop = 0;
int g_ClipRight = 0;
int g_ClipBottom = 0;
int g_WindowWidth = 0;
int g_WindowHeight = 0;
int g_UseExternalRenderer = 1; // the sprites' stand-in asks
uint g_ColorTable32[448] = {};
SFontGlyph g_FontTable[224] = {};

using screen_sprites_support::stand;

namespace {

const int kSide = 32;
const unsigned kInk = 0xff123456;

void reset() {
    stand.reset();
    stand.on_target = 1;
    g_WindowWidth = g_WindowHeight = kSide;
    g_ClipLeft = g_ClipTop = 0;
    g_ClipRight = g_ClipBottom = kSide - 1;
    g_ActiveRenderColor = 5;
    g_ColorTable32[5] = kInk & 0xffffff;
    g_ColorTable32[6] = 0x654321;
}

// How often each pixel is covered.
using Canvas = std::vector<int>;

Canvas painted() {
    Canvas canvas((size_t)kSide * kSide);
    for (const NocturneSprite &sprite : stand.drawn) {
        CHECK_EQ(sprite.additive, 0);
        for (int y = 0; y < (int)sprite.height; y++) {
            for (int x = 0; x < (int)sprite.width; x++)
                canvas.at((size_t)(((int)sprite.y + y) * kSide + (int)sprite.x + x))++;
        }
    }
    return canvas;
}

// Where nocturne_plot_line has plotted.
Canvas plotted;

// drawLine_FUN_004011b0's steps, a pixel at a time, its error stepped twice as
// far.
const int kErrorScale = 2;

Canvas engine_line(int x1, int y1, int x2, int y2) {
    Canvas canvas((size_t)kSide * kSide);
    if (y2 < y1) {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }
    const int step = x2 < x1 ? -1 : 1;
    const int across = std::abs(x2 - x1);
    const int down = y2 - y1;
    int error = (down < across) ? down * 2 - across : across * 2 - down;
    for (int i = 0; i <= (down < across ? across : down); i++) {
        canvas[(size_t)(y1 * kSide + x1)]++;
        if (down < across) {
            if (error > 0) {
                y1++;
                error -= across * kErrorScale;
            }
            x1 += step;
            error += down * kErrorScale;
        } else {
            if (error > 0) {
                error -= down * kErrorScale;
                x1 += step;
            }
            y1++;
            error += across * kErrorScale;
        }
    }
    return canvas;
}

} // namespace

void __cdecl engine_2d_c_plotPixel_FUN_00401140(int x, int y) {
    plotted[(size_t)(y * kSide + x)]++;
}

// Every slope, both ways about, each pixel once.
NOCTURNE_TEST(a_line_covers_the_pixels_the_engine_steps_through) {
    for (int y = 0; y < kSide; y += 3) {
        for (int x = 0; x < kSide; x += 3) {
            reset();
            CHECK_EQ(nocturne_screen_line(16, 15, x, y), 1);
            CHECK(painted() == engine_line(16, 15, x, y));
            CHECK_EQ(stand.drawn[0].colour, kInk);
            reset();
            CHECK_EQ(nocturne_screen_line(x, y, 16, 15), 1);
            CHECK(painted() == engine_line(x, y, 16, 15));
        }
    }
}

// On the CPU image it is the same line.
NOCTURNE_TEST(a_plotted_line_covers_the_same_pixels) {
    for (int y = 0; y < kSide; y += 3) {
        for (int x = 0; x < kSide; x += 3) {
            plotted.assign((size_t)kSide * kSide, 0);
            nocturne_plot_line(16, 15, x, y);
            CHECK(plotted == engine_line(16, 15, x, y));
        }
    }
}

// The part of a canvas within the bounds.
Canvas within(Canvas canvas, int left, int top, int right, int bottom) {
    for (int y = 0; y < kSide; y++) {
        for (int x = 0; x < kSide; x++) {
            if (x < left || x > right || y < top || y > bottom)
                canvas[(size_t)(y * kSide + x)] = 0;
        }
    }
    return canvas;
}

// Cut, it is the whole line's pixels within the bounds, as sprites or plotted:
// from inside them, across them and past them.
NOCTURNE_TEST(a_cut_line_keeps_the_whole_lines_pixels) {
    const int starts[][2] = {{16, 15}, {2, 3}, {29, 17}, {14, 29}};
    for (const auto &start : starts) {
        for (int y = 0; y < kSide; y += 3) {
            for (int x = 0; x < kSide; x += 3) {
                const Canvas expected =
                    within(engine_line(start[0], start[1], x, y), 8, 10, 20, 24);
                reset();
                nocturne_clip_line(start[0], start[1], x, y, 8, 10, 20, 24);
                CHECK(painted() == expected);
                reset();
                stand.on_target = 0;
                plotted.assign((size_t)kSide * kSide, 0);
                nocturne_clip_line(start[0], start[1], x, y, 8, 10, 20, 24);
                CHECK(plotted == expected);
                CHECK(stand.drawn.empty());
            }
        }
    }
}

// One pixel off level, it turns half way along.
NOCTURNE_TEST(a_nearly_level_line_turns_half_way) {
    plotted.assign((size_t)kSide * kSide, 0);
    nocturne_plot_line(0, 0, 20, 1);
    int lower = 0;
    for (int x = 0; x < kSide; x++)
        lower += plotted[(size_t)(kSide + x)];
    CHECK_EQ(lower, 10);
}

// One that keeps to a row or a column is one sprite.
NOCTURNE_TEST(a_straight_line_is_one_sprite) {
    reset();
    nocturne_screen_line(30, 4, 2, 4);
    nocturne_screen_line(7, 1, 7, 29);
    nocturne_screen_line(9, 9, 9, 9);
    CHECK_EQ(stand.drawn.size(), (size_t)3);
    CHECK_EQ(stand.drawn[0].width, 29.0f);
    CHECK_EQ(stand.drawn[1].height, 29.0f);
    CHECK_EQ(stand.drawn[2].width, 1.0f);
}

NOCTURNE_TEST(a_point_is_a_pixel_of_the_active_colour) {
    reset();
    g_ActiveRenderColor = 0x105; // the byte of it plotPixel takes
    CHECK_EQ(nocturne_screen_point(3, 4), 1);
    CHECK_EQ(stand.drawn[0].x, 3.0f);
    CHECK_EQ(stand.drawn[0].y, 4.0f);
    CHECK_EQ(stand.drawn[0].width, 1.0f);
    CHECK_EQ(stand.drawn[0].height, 1.0f);
    CHECK_EQ(stand.drawn[0].colour, kInk);
}

// A column takes in both its ends, within the clip rectangle.
NOCTURNE_TEST(a_column_is_cut_to_the_clip) {
    reset();
    g_ClipLeft = 4;
    g_ClipRight = 8;
    g_ClipTop = 10;
    g_ClipBottom = 20;
    CHECK_EQ(nocturne_screen_vline(4, 0, 12), 1);
    CHECK_EQ(stand.drawn[0].y, 10.0f);
    CHECK_EQ(stand.drawn[0].height, 3.0f);
    CHECK_EQ(nocturne_screen_vline(8, 19, 30), 1);
    CHECK_EQ(stand.drawn[1].y, 19.0f);
    CHECK_EQ(stand.drawn[1].height, 2.0f);
    CHECK_EQ(nocturne_screen_vline(3, 10, 20), 1);
    CHECK_EQ(nocturne_screen_vline(9, 10, 20), 1);
    CHECK_EQ(nocturne_screen_vline(6, 0, 9), 1);
    CHECK_EQ(stand.drawn.size(), (size_t)2);
}

// In a colour, the glyph alone; as a cell, its own colours and the black column
// drawCharacter leaves after it. Kept, and each its own image.
NOCTURNE_TEST(a_glyph_is_drawn_from_a_kept_image) {
    reset();
    SFontGlyph &glyph = g_FontTable['A' - 0x20];
    glyph = SFontGlyph();
    glyph.width = 2;
    glyph.bitmap[0] = 6;
    glyph.bitmap[3] = 5;
    CHECK_EQ(nocturne_screen_glyph('A', 10, 12, 5, 2), 1);
    CHECK_EQ(stand.images[0].size(), (size_t)(2 * 11));
    CHECK_EQ(stand.images[0][0], 0xffffffffu);
    CHECK_EQ(stand.images[0][1], 0u);
    CHECK_EQ(stand.images[0][3], 0xffffffffu);
    CHECK_EQ(stand.drawn[0].x, 10.0f);
    CHECK_EQ(stand.drawn[0].y, 12.0f);
    CHECK_EQ(stand.drawn[0].width, 4.0f);
    CHECK_EQ(stand.drawn[0].height, 22.0f);
    CHECK_EQ(stand.drawn[0].colour, kInk);
    CHECK_EQ(stand.drawn[0].smooth, 0);
    nocturne_screen_glyph('A', 10, 12, 6, 1);
    CHECK_EQ(stand.images.size(), (size_t)1);
    CHECK_EQ(stand.drawn[1].colour, 0xff654321u);

    CHECK_EQ(nocturne_screen_glyph('A', 0, 0, NOCTURNE_GLYPH_CELL, 1), 1);
    CHECK_EQ(stand.images[1].size(), (size_t)(3 * 11));
    CHECK_EQ(stand.images[1][0], 0xff654321u);
    CHECK_EQ(stand.images[1][1], 0xff000000u);
    CHECK_EQ(stand.images[1][2], 0xff000000u);
    CHECK_EQ(stand.images[1][4], kInk);
    CHECK_EQ(stand.drawn[2].width, 3.0f);
    CHECK_EQ(stand.drawn[2].colour, 0xffffffffu);
}

// One with no width has nothing to draw; one there is no keeping is the
// caller's, on an image ready for it.
NOCTURNE_TEST(a_glyph_the_renderer_cannot_draw_is_the_callers) {
    reset();
    SFontGlyph &glyph = g_FontTable['B' - 0x20];
    glyph = SFontGlyph();
    CHECK_EQ(nocturne_screen_glyph('B', 0, 0, 5, 1), 1);
    CHECK(stand.drawn.empty());
    glyph.width = 1;
    stand.holds_images = 0;
    CHECK_EQ(nocturne_screen_glyph('B', 0, 0, 5, 1), 0);
    CHECK_EQ(stand.settles, 1);
    CHECK(stand.drawn.empty());
}

NOCTURNE_TEST(the_screen_is_blacked_whole) {
    reset();
    CHECK_EQ(nocturne_screen_black(), 1);
    CHECK(painted() == Canvas((size_t)kSide * kSide, 1));
    CHECK_EQ(stand.drawn[0].colour, 0xff000000u);
}

// Black is what lies further from the centre than the radius, on the screen or
// off it, each pixel once.
NOCTURNE_TEST(the_iris_blacks_what_is_outside_its_circle) {
    const int centres[][2] = {{16, 16}, {3, 28}, {-6, 10}, {40, 12}, {10, -5}, {12, 38}};
    for (const auto &centre : centres) {
        for (int squared : {1, 50, 100, 101, 400, 5000}) {
            reset();
            CHECK_EQ(nocturne_screen_iris(centre[0], centre[1], squared), 1);
            Canvas black((size_t)kSide * kSide);
            for (int y = 0; y < kSide; y++) {
                for (int x = 0; x < kSide; x++) {
                    const int across = centre[0] - x;
                    const int down = centre[1] - y;
                    black[(size_t)(y * kSide + x)] = squared < across * across + down * down;
                }
            }
            CHECK(painted() == black);
        }
    }
}

NOCTURNE_TEST(where_the_cpu_has_the_frame_every_shape_is_the_callers) {
    reset();
    stand.on_target = 0;
    CHECK_EQ(nocturne_screen_point(0, 0), 0);
    CHECK_EQ(nocturne_screen_vline(0, 0, 1), 0);
    CHECK_EQ(nocturne_screen_line(0, 0, 1, 1), 0);
    CHECK_EQ(nocturne_screen_glyph('A', 0, 0, 5, 1), 0);
    CHECK_EQ(nocturne_screen_black(), 0);
    CHECK_EQ(nocturne_screen_iris(0, 0, 1), 0);
    CHECK(stand.drawn.empty());
}

NOCTURNE_TEST_MAIN()
