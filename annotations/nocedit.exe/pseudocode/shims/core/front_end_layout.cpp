// =============================================================================
// FRONT-END LAYOUT — implementation
// =============================================================================
//
// See front_end_layout.h.

#include "core/front_end_layout.h"

#include "core/screen_sprites.h"
#include "gl/upscaler.h"
#include "nocturne.h"
#include "renderer/trigl_device.h"

#include <cmath>
#include <cstring>
#include <utility>
#include <vector>

namespace {

const int kFrontEndBits = 0x20;
const int kHighColourBits = 0x10;
// What the front end's width is a multiple of. clearScreen fills a row 32 bytes
// at a time, which is 16 pixels at 16 bits, where the front end is left in
// software; a row that is not a multiple overruns into the next and, on the
// last, off the buffer. The display scales the frame to the window, so a pick
// such as 1366 runs the front end at 1360.
const int kWidthStep = 16;
// The engine's row blend: at least this much of a pixel covers it, at most
// this little leaves it alone (renderAlphaRow32).
const int kSolidCoverage = 64999;
const int kClearCoverage = 0xff;
const int kAdditiveBlend = 1;

// Where a screen pixel's centre falls in the picture, in picture pixels from
// its first centre.
float source_position(int offset, int screen_length, int picture_length) {
    return ((float)offset + 0.5f) * (float)picture_length / (float)screen_length - 0.5f;
}

// The picture pixel under a screen pixel `offset` into the drawn length.
int nearest(int offset, int screen_length, int picture_length) {
    return offset * picture_length / screen_length;
}

// A pixel centre's position falls short of the picture's last centre, so only
// the first edge needs holding.
int first_sample(float position) {
    const int at = (int)std::floor(position);
    return at > 0 ? at : 0;
}

float share_past(float position, int sample) {
    const float share = position - (float)sample;
    return share > 0.0f ? share : 0.0f;
}

// A pixel's four channels worked at once, in the compiler's own vector types:
// as bytes, as the blend's 16-bit words, and as a mix. A mix is three colours,
// each weighted by opacity so a clear pixel lends none of its colour, and the
// opacity they come to, 0 to 1.
typedef uchar Bytes __attribute__((vector_size(4)));
typedef ushort Words __attribute__((vector_size(8)));
typedef int Ints __attribute__((vector_size(16)));
typedef float Mix __attribute__((vector_size(16)));
const int kMixOpacity = 3;

// The colours a mix of some opacity stands for, and that opacity, to 255.
Ints mixed_levels(Mix mix) {
    const float unweighted = 1.0f / mix[kMixOpacity];
    const Mix scale = {unweighted, unweighted, unweighted, 255.0f};
    const Ints levels = __builtin_convertvector(mix * scale + 0.5f, Ints);
    const Ints over = levels > 0xff;
    return (levels & ~over) | (over & 0xff);
}

Words words_of(const SAlphaEntry &entry) {
    Words words;
    static_assert(sizeof(words) == sizeof(entry), "an alpha entry is four words");
    memcpy(&words, &entry, sizeof(words));
    return words;
}

void store_pixel(uint *dest, Words levels) {
    const Bytes bytes = __builtin_convertvector(levels, Bytes);
    memcpy(dest, &bytes, sizeof(*dest));
}

// renderAlphaRow32's blend of one pixel, from a mix rather than a palette
// index.
void blend_mix(uint *dest, Mix mix, int alpha) {
    const Ints levels = mixed_levels(mix);
    const uint coverage = (uint)levels[kMixOpacity] * ((uint)alpha >> 8);
    Words source = __builtin_convertvector(levels, Words);
    source[kMixOpacity] = 0;
    if (g_BlendMode != kAdditiveBlend) {
        if ((int)coverage >= kSolidCoverage) {
            store_pixel(dest, source);
            return;
        }
        if ((int)coverage <= kClearCoverage)
            return;
    }
    Bytes onto_bytes;
    memcpy(&onto_bytes, dest, sizeof(onto_bytes));
    const Words onto = __builtin_convertvector(onto_bytes, Words);
    const Words weights = words_of(g_AlphaTable[coverage >> 8]);
    const Words lit = source * weights;
    if (g_BlendMode == kAdditiveBlend) {
        // A sum that wrapped is less than what went into it, and is held full.
        const Words sum = lit + (onto << 8);
        store_pixel(dest, (sum | (Words)(sum < lit)) >> 8);
    } else {
        store_pixel(dest, (lit + onto * (weights ^ words_of(g_AlphaTable[0xff]))) >> 8);
    }
}

// The picture pixels a screen column (or row) reads: the nearest, and the two
// a smooth mix takes, with the second's share.
struct Span {
    int nearest;
    int first;
    int second;
    float share;
};

Span span_at(int offset, int screen_length, int picture_length) {
    const float position = source_position(offset, screen_length, picture_length);
    Span span;
    span.nearest = nearest(offset, screen_length, picture_length);
    span.first = first_sample(position);
    span.second = span.first + 1 < picture_length ? span.first + 1 : picture_length - 1;
    span.share = share_past(position, span.first);
    return span;
}

// A picture row mixed between its columns, a mix to each drawn column. Several
// screen rows read the same one, so it is kept until another is asked for.
struct ColumnMix {
    int row = -1;
    bool clear = true; // no pixel of the row has any opacity
    std::vector<Mix> mixes;
};

void mix_columns(ColumnMix *mixed, const CAlphaBitmap *picture, int row,
                 const std::vector<Span> &columns) {
    if (mixed->row == row)
        return;
    mixed->row = row;
    mixed->clear = true;
    const size_t width = (size_t)picture->width;
    const uchar *raw = (const uchar *)picture->raw + (size_t)row * width;
    const uchar *opa = (const uchar *)picture->opa + (size_t)row * width;
    std::vector<Mix> pixels(width);
    for (size_t x = 0; x < width; x++) {
        if (opa[x] == 0)
            continue;
        mixed->clear = false;
        Bytes colour;
        memcpy(&colour, &g_Hardware32BitPalette[raw[x]], sizeof(colour));
        const float opacity = (float)opa[x] / 255.0f;
        pixels[x] = __builtin_convertvector(colour, Mix) * opacity;
        pixels[x][kMixOpacity] = opacity;
    }
    if (mixed->clear)
        return;
    mixed->mixes.resize(columns.size());
    Mix *out = mixed->mixes.data();
    for (const Span &column : columns) {
        *out++ = pixels[(size_t)column.first] * (1.0f - column.share) +
                 pixels[(size_t)column.second] * column.share;
    }
}

// The picture rows a screen row of a smooth draw lies between.
struct SmoothRows {
    ColumnMix upper;
    ColumnMix lower;
};

// One screen row of a smooth draw: the two picture rows mixed and blended on.
// A mix of no opacity leaves the pixel as it was, so it is passed over.
void smooth_row(uint *dest, SmoothRows *rows, const CAlphaBitmap *picture, const Span &row,
                const std::vector<Span> &columns, int alpha) {
    // A step down the picture makes the lower row the upper one.
    if (rows->lower.row == row.first)
        std::swap(rows->upper, rows->lower);
    mix_columns(&rows->upper, picture, row.first, columns);
    mix_columns(&rows->lower, picture, row.second, columns);
    if (rows->upper.clear && rows->lower.clear)
        return;
    // A clear row's mixes are not worked out: it only thins the other's.
    const Mix *upper = rows->upper.clear ? nullptr : rows->upper.mixes.data();
    const Mix *lower = rows->lower.clear ? nullptr : rows->lower.mixes.data();
    for (size_t i = 0; i < columns.size(); i++) {
        Mix mix = {};
        if (upper != nullptr)
            mix = upper[i] * (1.0f - row.share);
        if (lower != nullptr)
            mix += lower[i] * row.share;
        if (mix[kMixOpacity] > 0.0f)
            blend_mix(dest + i, mix, alpha);
    }
}

} // namespace

#if !NOCTURNE_AUTHENTIC_MENU

extern "C" NocturneLayout nocturne_layout(void) {
    NocturneLayout layout = {1.0f, 0, 0};
    const float wide = (float)g_WindowWidth / (float)NOCTURNE_LAYOUT_WIDTH;
    const float tall = (float)g_WindowHeight / (float)NOCTURNE_LAYOUT_HEIGHT;
    const float scale = wide < tall ? wide : tall;
    if (scale > 1.0f)
        layout.scale = scale;
    const int left = (g_WindowWidth - nocturne_layout_length(layout, NOCTURNE_LAYOUT_WIDTH)) / 2;
    const int top = (g_WindowHeight - nocturne_layout_length(layout, NOCTURNE_LAYOUT_HEIGHT)) / 2;
    layout.left = left > 0 ? left : 0;
    layout.top = top > 0 ? top : 0;
    return layout;
}

extern "C" void nocturne_front_end_mode(int *width, int *height) {
    const CGame *game = g_CGamePtr;
    *width = NOCTURNE_LAYOUT_WIDTH;
    *height = NOCTURNE_LAYOUT_HEIGHT;
    if (g_UseDirect3D == 0 || game->game_pixx < NOCTURNE_LAYOUT_WIDTH ||
        game->game_pixy < NOCTURNE_LAYOUT_HEIGHT)
        return;
    *width = game->game_pixx / kWidthStep * kWidthStep;
    *height = game->game_pixy;
}

namespace {

// The mode last asked for, whether or not the screen took it. No width where it
// is to be asked for again.
struct Asked {
    int width;
    int height;
    bool accelerated;
};
Asked s_asked = {};
bool s_tools_open = false;

Asked mode_wanted() {
    Asked wanted = {};
    nocturne_front_end_mode(&wanted.width, &wanted.height);
    wanted.accelerated = g_UseDirect3D != 0;
    return wanted;
}

// As CGame::setGameRes starts it. One that is not ours has no sprites, so the
// front end stays in software with it.
void start_renderer() {
    if (g_UseDirect3D == 0 || s_tools_open)
        return;
    if (g_CurrentGraphicsBoard != 0)
        engine_special_cpp_selectCard_FUN_005b7d90(g_CurrentGraphicsBoard);
    engine_2d_c_resetGraphicsSystem_FUN_00402a70();
    if (g_UseExternalRenderer != 0 && nocturne_trigl_device_width() != g_WindowWidth)
        nocturne_front_end_software();
    // The frame it was started with is not one to show.
    g_ExternalFrameLocked = 0;
}

int set_screen(int width, int height) {
    return wincore_wddvmem_cpp_setScreenResolution_FUN_005ecef0(width, height, kFrontEndBits);
}

} // namespace

extern "C" int nocturne_front_end_set_mode(void) {
    const Asked wanted = mode_wanted();
    if (set_screen(wanted.width, wanted.height) == 0 &&
        set_screen(NOCTURNE_LAYOUT_WIDTH, NOCTURNE_LAYOUT_HEIGHT) == 0)
        return 0;
    start_renderer();
    s_asked = wanted;
    return 1;
}

extern "C" int nocturne_front_end_mode_held(void) {
    const Asked wanted = mode_wanted();
    return s_asked.width == wanted.width && s_asked.height == wanted.height &&
           s_asked.accelerated == wanted.accelerated;
}

extern "C" void nocturne_front_end_release_renderer(void) {
    if (g_UseExternalRenderer == 0)
        return;
    g_GraphicsResetFlag = 0;
    engine_special_cpp_restoreVideoMode_FUN_005b75b0();
    wincore_wddvmem_cpp_reinitializeDirectDraw_FUN_005ec980();
}

extern "C" void nocturne_front_end_software(void) {
    s_asked = Asked();
    if (g_UseExternalRenderer != 0)
        wincore_wddvmem_cpp_setScreenResolution_FUN_005ecef0(g_WindowWidth, g_WindowHeight,
                                                             g_BitsPerPixel);
}

extern "C" void nocturne_front_end_tools(int open) {
    s_tools_open = open != 0;
    if (s_tools_open)
        nocturne_front_end_software();
    else
        nocturne_front_end_set_mode();
}

#else

extern "C" NocturneLayout nocturne_layout(void) {
    const NocturneLayout layout = {1.0f, 0, 0};
    return layout;
}

extern "C" void nocturne_front_end_mode(int *width, int *height) {
    (void)kWidthStep;
    *width = NOCTURNE_LAYOUT_WIDTH;
    *height = NOCTURNE_LAYOUT_HEIGHT;
}

extern "C" int nocturne_front_end_set_mode(void) {
    return wincore_wddvmem_cpp_setScreenResolution_FUN_005ecef0(
        NOCTURNE_LAYOUT_WIDTH, NOCTURNE_LAYOUT_HEIGHT, kFrontEndBits);
}

extern "C" int nocturne_front_end_mode_held(void) {
    return 1;
}

extern "C" void nocturne_front_end_release_renderer(void) {}
extern "C" void nocturne_front_end_software(void) {}
extern "C" void nocturne_front_end_tools(int) {}

#endif // !NOCTURNE_AUTHENTIC_MENU

extern "C" int nocturne_layout_filter(float scale) {
    switch (nocturne_upscaler_get()) {
    case NOCTURNE_UPSCALER_NEAREST:
    case NOCTURNE_UPSCALER_XBR:
        return NOCTURNE_LAYOUT_FILTER_NEAREST;
    case NOCTURNE_UPSCALER_STANDARD:
        return std::floor(scale) == scale ? NOCTURNE_LAYOUT_FILTER_NEAREST
                                          : NOCTURNE_LAYOUT_FILTER_SMOOTH;
    default:
        return NOCTURNE_LAYOUT_FILTER_SMOOTH;
    }
}

// A row at a time: the picture's indices picked through the engine's own row
// blend for NEAREST, its colours mixed and blended as that does for SMOOTH.
extern "C" void nocturne_alpha_display_scaled(struct CAlphaBitmap *bitmap, int x, int y, int width,
                                              int height, int alpha, int filter) {
    CAlphaBitmap *picture = (CAlphaBitmap *)bitmap;
    if (nocturne_screen_picture(picture, x, y, width, height, alpha,
                                filter == NOCTURNE_LAYOUT_FILTER_SMOOTH ? 1 : 0) != 0)
        return;
    if (width == picture->width && height == picture->height) {
        engine_alphabit_cpp_CAlphaBitmap_display_FUN_00410950(picture, x, y, alpha);
        return;
    }
    if (width <= 0 || height <= 0 || picture->width <= 0 || picture->height <= 0 || x + width < 0 ||
        x >= g_WindowWidth || y + height < 0 || y >= g_WindowHeight)
        return;
    if (g_BitsPerPixel != kFrontEndBits)
        filter = NOCTURNE_LAYOUT_FILTER_NEAREST;
    engine_alphabit_cpp_CAlphaBitmap_initPalette_FUN_00410cf0(picture);
    const int left = x > 0 ? x : 0;
    const int top = y > 0 ? y : 0;
    const int right = x + width < g_WindowWidth ? x + width : g_WindowWidth;
    const int bottom = y + height < g_WindowHeight ? y + height : g_WindowHeight;
    const int count = right - left;
    const uchar *raw = (const uchar *)picture->raw;
    const uchar *opa = (const uchar *)picture->opa;
    const int picture_width = picture->width;
    // Where each drawn column reads the picture, the same on every row.
    std::vector<Span> columns((size_t)count);
    for (int i = 0; i < count; i++)
        columns[(size_t)i] = span_at(left + i - x, width, picture_width);
    std::vector<uchar> indices((size_t)count);
    std::vector<uchar> opacity((size_t)count);
    SmoothRows smooth_rows;
    for (int row = top; row < bottom; row++) {
        const Span source_row = span_at(row - y, height, picture->height);
        void *line = g_ScreenBufferArray[row];
        if (filter == NOCTURNE_LAYOUT_FILTER_SMOOTH) {
            smooth_row((uint *)line + left, &smooth_rows, picture, source_row, columns, alpha);
            continue;
        }
        const int at = source_row.nearest * picture_width;
        for (int i = 0; i < count; i++) {
            indices[(size_t)i] = raw[at + columns[(size_t)i].nearest];
            opacity[(size_t)i] = opa[at + columns[(size_t)i].nearest];
        }
        if (g_BitsPerPixel == kFrontEndBits) {
            engine_special_cpp_renderAlphaRow32_FUN_005b555c((uint *)line + left, indices.data(),
                                                             opacity.data(), alpha, count);
        } else if (g_BitsPerPixel == kHighColourBits) {
            engine_special_cpp_renderAlphaRow16_FUN_005b55f7((ushort *)line + left, indices.data(),
                                                             opacity.data(), alpha, count);
        }
    }
}

extern "C" void nocturne_layout_display(struct CAlphaBitmap *bitmap, int x, int y, int alpha) {
    const NocturneLayout layout = nocturne_layout();
    const CAlphaBitmap *picture = (const CAlphaBitmap *)bitmap;
    nocturne_alpha_display_scaled(bitmap, nocturne_layout_x(layout, x),
                                  nocturne_layout_y(layout, y),
                                  nocturne_layout_length(layout, picture->width),
                                  nocturne_layout_length(layout, picture->height), alpha,
                                  nocturne_layout_filter(layout.scale));
}
