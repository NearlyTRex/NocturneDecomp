// =============================================================================
// SPAN FILL — a textured, lit, opaque row, pixel for pixel the MMX's
// =============================================================================

#include "nocturne.h"
#include "nocturne_test.h"
#include "renderer/span_fill.h"

#include <algorithm>
#include <vector>

namespace {

const unsigned long long kFullLight = 0x7f807f807f807f80ULL;
const unsigned kUntouched = 0xdeadbeef;

// A 4x4 texture whose texel is its own index, over colours 0x030201 apart, read
// along its top row a texel a pixel.
struct Row {
    std::vector<unsigned char> texels;
    std::vector<unsigned> palette;
    std::vector<unsigned> pixels;
    NocturneSpan32 span = {};

    explicit Row(int count) : palette(256), pixels((size_t)count + 1, kUntouched) {
        for (int i = 0; i < 16; ++i)
            texels.push_back((unsigned char)i);
        for (unsigned i = 0; i < 256; ++i)
            palette[i] = i * 0x030201u;
        span.count = count;
        span.u_step = 0x10000;
        span.u_shift = 16;
        span.v_shift = 14;
        span.u_mask = 3;
        span.v_mask = 12;
        span.light = kFullLight;
    }

    const std::vector<unsigned> &fill() {
        span.pixels = pixels.data();
        span.texels = texels.data();
        span.palette = palette.data();
        nocturne_span_fill32(&span);
        return pixels;
    }
};

// One byte of a pixel by the original's arithmetic.
unsigned lit_byte(unsigned byte, int light) {
    return (unsigned)std::max(0, ((int)(byte << 4) * (light >> 3)) >> 16);
}

} // namespace

// Full light takes at most one from a byte, and the pixel past the end is
// untouched.
NOCTURNE_TEST(the_texture_is_read_along_the_row_and_wraps) {
    Row row(5);
    row.palette = {0x000000, 0x646464, 0xc8c8c8, 0xffffff};
    CHECK(row.fill() ==
          (std::vector<unsigned>{0x000000, 0x636363, 0xc7c7c7, 0xfefefe, 0x000000, kUntouched}));
}

// A step of v moves a whole row of texels down.
NOCTURNE_TEST(v_picks_the_textures_row) {
    Row row(4);
    row.palette[4] = 0xffffff;
    row.palette[8] = 0x646464;
    row.span.u_step = 0;
    row.span.v_step = 0x10000;
    row.fill();
    CHECK_EQ(row.pixels[1], 0xfefefeu);
    CHECK_EQ(row.pixels[2], 0x636363u);
}

// Each byte has its own light: here blue half lit, green dark and red full.
NOCTURNE_TEST(each_channel_is_lit_by_its_own_light) {
    Row row(1);
    row.palette[0] = 0xffc8c8c8;
    row.span.light = 0x00007f8000004000ULL;
    CHECK_EQ(row.fill()[0], 0x00c70064u);
}

// Light falling past zero stays there; one that starts below draws black, then
// climbs from zero.
NOCTURNE_TEST(light_is_held_at_zero) {
    Row falling(4);
    falling.span.u_step = 0;
    falling.palette[0] = 0xc8;
    falling.span.light = 0x4000;
    falling.span.light_step = (unsigned short)-0x3000;
    CHECK(falling.fill() == (std::vector<unsigned>{100, 25, 0, 0, kUntouched}));

    Row rising(3);
    rising.span.u_step = 0;
    rising.palette[0] = 0xc8;
    rising.span.light = (unsigned short)-0x7000;
    rising.span.light_step = 0x4000;
    CHECK(rising.fill() == (std::vector<unsigned>{0, 0, 100, kUntouched}));
}

// A long row in every channel, against the arithmetic done a byte at a time.
NOCTURNE_TEST(a_long_row_matches_the_original_byte_by_byte) {
    const int start[3] = {0x7000, 0x0100, 0x4321};
    const int step[3] = {-37, 41, -9};
    Row row(700);
    for (int c = 0; c < 3; ++c) {
        row.span.light &= ~(0xffffULL << (c * 16));
        row.span.light |= (unsigned long long)(unsigned short)start[c] << (c * 16);
        row.span.light_step |= (unsigned long long)(unsigned short)step[c] << (c * 16);
    }
    for (unsigned i = 0; i < 16; ++i)
        row.palette[i] = (i * 0x9e3779b1u) & 0xffffffu;
    row.fill();
    int light[3] = {start[0], start[1], start[2]};
    int wrong = 0;
    for (unsigned i = 0; i < 700; ++i) {
        const unsigned colour = row.palette[i & 3];
        unsigned want = 0;
        for (int c = 0; c < 3; ++c) {
            want |= lit_byte((colour >> (c * 8)) & 0xff, light[c]) << (c * 8);
            light[c] = std::max(0, light[c] + step[c]);
        }
        wrong += row.pixels[i] != want ? 1 : 0;
    }
    CHECK_EQ(wrong, 0);
}

// A row as the scanline sets it up in the engine's globals: textured, with no
// depth and no blend, it is filled; anything else is left to the scanline.
NOCTURNE_TEST(a_scanlines_row_is_filled_when_it_is_plain) {
    Row row(4);
    row.fill();
    const std::vector<unsigned> want = row.pixels;
    g_CurrentTextureData = row.texels.data();
    for (int i = 0; i < 256; ++i)
        g_Hardware32BitPalette[i] = row.palette[(size_t)i];
    g_StartTextureU = 0;
    g_StartTextureV = 0;
    g_HardwareDeltaTextureU = (int)row.span.u_step;
    g_HardwareDeltaTextureV = 0;
    g_TextureShift1.u32[0] = row.span.u_shift;
    g_TextureShift2.u32[0] = row.span.v_shift;
    g_TextureMask1.u32[0] = row.span.u_mask;
    g_TextureMask2.u32[0] = row.span.v_mask;

    std::vector<unsigned> pixels(5, kUntouched);
    const unsigned others[] = {0, RENDER_TEX_ENABLE | RENDER_DEPTH_TEST,
                               RENDER_TEX_ENABLE | RENDER_DEPTH_WRITE,
                               RENDER_TEX_ENABLE | RENDER_SOLID_ALPHA_BLEND};
    for (const unsigned flags : others) {
        g_RenderStateFlags.dword = flags;
        CHECK_EQ(nocturne_span_fill_row32(pixels.data(), 4, kFullLight, 0), 0);
        CHECK_EQ(pixels[0], kUntouched);
    }
    g_RenderStateFlags.dword = RENDER_TEX_ENABLE;
    CHECK_EQ(nocturne_span_fill_row32(pixels.data(), 4, kFullLight, 0), 1);
    CHECK(pixels == want);
}

NOCTURNE_TEST_MAIN()
