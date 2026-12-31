// =============================================================================
// SPRITES — implementation
// =============================================================================
//
// See sprites.h.

#include "renderer/sprites.h"

#include "renderer/trigl_batch.h"
#include "renderer/trigl_device.h"
#include "renderer/trigl_gl.h"

#include <algorithm>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace {

// How many pictures are kept. The menu's logo is an animation of 30, and a
// screen shows a few more; past this the one longest undrawn is let go.
const size_t kPictures = 48;

// The sheet's sides, and the gap that keeps a smoothed edge off its neighbour.
const int kSheetSide = 2048;
const int kSheetGap = 1;

struct Kept {
    NocturneSpriteImage image;
    bool on_sheet;
    unsigned drawn; // the clock when it was last asked for
};

struct Sheet {
    unsigned texture = 0;
    int x = 0; // the next place on the row being filled
    int y = 0;
    int row_height = 0;
};

std::unordered_map<uint64_t, Kept> g_kept;
Sheet g_sheet;
size_t g_pictures = 0;
unsigned g_clock = 0;
// The renderer's images as they were when these were made: a change of mode or
// of device drops them all.
unsigned g_image_epoch = 0;

// What the batch holds, if it is sprites: one image drawn one way.
struct Run {
    unsigned texture;
    int additive;
    int smooth;
};
Run g_run;
unsigned g_run_epoch = 0;
bool g_run_open = false;

void forget_dropped_images() {
    const unsigned epoch = nocturne_trigl_gl_image_epoch();
    if (epoch == g_image_epoch)
        return;
    g_image_epoch = epoch;
    g_kept.clear();
    g_sheet = Sheet();
    g_pictures = 0;
    g_run_open = false;
}

void let_go_of_oldest_picture() {
    auto oldest = g_kept.end();
    for (auto it = g_kept.begin(); it != g_kept.end(); ++it) {
        if (!it->second.on_sheet &&
            (oldest == g_kept.end() || it->second.drawn < oldest->second.drawn))
            oldest = it;
    }
    // Rectangles of it may be waiting.
    nocturne_trigl_device_flush();
    nocturne_trigl_gl_free_image(oldest->second.image.texture);
    g_kept.erase(oldest);
    g_pictures--;
    // The next image may be given its name, and has still to be bound.
    g_run_open = false;
}

void clear_sheet() {
    nocturne_trigl_device_flush();
    for (auto it = g_kept.begin(); it != g_kept.end();)
        it = it->second.on_sheet ? g_kept.erase(it) : std::next(it);
    g_sheet.x = g_sheet.y = g_sheet.row_height = 0;
}

// A place for `width` by `height`, on the row being filled or a new one below;
// the sheet started again when it is full.
void place_on_sheet(int width, int height, int *left, int *top) {
    if (g_sheet.x + width > kSheetSide) {
        g_sheet.y += g_sheet.row_height;
        g_sheet.x = g_sheet.row_height = 0;
    }
    if (g_sheet.y + height > kSheetSide)
        clear_sheet();
    *left = g_sheet.x;
    *top = g_sheet.y;
    g_sheet.x += width + kSheetGap;
    g_sheet.row_height = std::max(g_sheet.row_height, height + kSheetGap);
}

int keep(uint64_t key, const NocturneSpriteImage &image, bool on_sheet, NocturneSpriteImage *out) {
    g_kept[key] = Kept{image, on_sheet, ++g_clock};
    *out = image;
    return 1;
}

NocturneTriglPipelineState state_for(const Run &run) {
    NocturneTriglPipelineState state;
    memset(&state, 0, sizeof(state));
    const int filter =
        run.smooth != 0 ? NOCTURNE_TRIGL_FILTER_LINEAR : NOCTURNE_TRIGL_FILTER_NEAREST;
    state.texture_enabled = run.texture != 0;
    state.blend_enabled = 1;
    // The colours are scaled by their alpha already.
    state.src_blend = NOCTURNE_TRIGL_BLEND_ONE;
    state.dst_blend =
        run.additive != 0 ? NOCTURNE_TRIGL_BLEND_ONE : NOCTURNE_TRIGL_BLEND_INV_SRC_ALPHA;
    state.depth_func = NOCTURNE_TRIGL_DEPTH_ALWAYS;
    state.modulate_texture_alpha = 1;
    state.min_filter = filter;
    state.mag_filter = filter;
    state.mip_filter = NOCTURNE_TRIGL_MIP_NONE;
    return state;
}

// The batch made ready for `run`: as it is, when it holds the same already and
// nothing else has drawn since, or else landed and the pipeline set.
void open_run(const Run &run) {
    if (g_run_open && g_run_epoch == nocturne_trigl_gl_state_epoch() &&
        run.texture == g_run.texture && run.additive == g_run.additive &&
        run.smooth == g_run.smooth)
        return;
    nocturne_trigl_device_begin_sprites();
    // The draws around these keep records of their own, which moving the epoch
    // makes them state again.
    nocturne_trigl_gl_invalidate_state();
    const NocturneTriglPipelineState state = state_for(run);
    nocturne_trigl_gl_apply_state(&state);
    nocturne_trigl_gl_bind_texture(run.texture);
    g_run = run;
    g_run_epoch = nocturne_trigl_gl_state_epoch();
    g_run_open = true;
}

} // namespace

extern "C" unsigned nocturne_sprite_premultiplied(unsigned colour) {
    const unsigned alpha = colour >> 24;
    unsigned out = alpha << 24;
    for (int shift = 0; shift < 24; shift += 8)
        out |= (((colour >> shift) & 0xff) * alpha + 127) / 255 << shift;
    return out;
}

extern "C" int nocturne_sprite_find(uint64_t key, NocturneSpriteImage *out) {
    forget_dropped_images();
    const auto found = g_kept.find(key);
    if (found == g_kept.end())
        return 0;
    found->second.drawn = ++g_clock;
    *out = found->second.image;
    return 1;
}

extern "C" int nocturne_sprite_keep(uint64_t key, int width, int height, const unsigned *pixels,
                                    NocturneSpriteImage *out) {
    forget_dropped_images();
    if (g_pictures == kPictures)
        let_go_of_oldest_picture();
    const unsigned texture = nocturne_trigl_gl_image(width, height, pixels);
    if (texture == 0)
        return 0;
    g_pictures++;
    return keep(key, NocturneSpriteImage{texture, 0, 0, width, height, width, height}, false, out);
}

extern "C" int nocturne_sprite_keep_small(uint64_t key, int width, int height,
                                          const unsigned *pixels, NocturneSpriteImage *out) {
    forget_dropped_images();
    if (width > kSheetSide || height > kSheetSide)
        return 0;
    if (g_sheet.texture == 0)
        g_sheet.texture = nocturne_trigl_gl_image(kSheetSide, kSheetSide, nullptr);
    if (g_sheet.texture == 0)
        return 0;
    NocturneSpriteImage image = {g_sheet.texture, 0, 0, width, height, kSheetSide, kSheetSide};
    place_on_sheet(width, height, &image.left, &image.top);
    nocturne_trigl_gl_image_part(image.texture, image.left, image.top, width, height, pixels);
    return keep(key, image, true, out);
}

extern "C" void nocturne_sprite_draw(const NocturneSprite *sprite,
                                     const NocturneSpriteImage *image) {
    NocturneTriglBatch *batch = nocturne_trigl_device_batch();
    if (batch == nullptr)
        return;
    forget_dropped_images();
    open_run(Run{image != nullptr ? image->texture : 0, sprite->additive, sprite->smooth});
    NocturneTriglScreenVertex *corner = nocturne_trigl_batch_add_polygon(batch, 4);
    if (corner == nullptr) {
        nocturne_trigl_device_flush();
        corner = nocturne_trigl_batch_add_polygon(batch, 4);
    }
    const unsigned colour = nocturne_sprite_premultiplied(sprite->colour);
    for (int i = 0; i < 4; i++) {
        // Round the rectangle from its top left.
        const float across = (i == 1 || i == 2) ? 1.0f : 0.0f;
        const float down = i >= 2 ? 1.0f : 0.0f;
        NocturneTriglScreenVertex &v = corner[i];
        v = NocturneTriglScreenVertex();
        v.x = sprite->x + across * sprite->width;
        v.y = sprite->y + down * sprite->height;
        v.rhw = 1.0f;
        v.diffuse = colour;
        if (image == nullptr)
            continue;
        v.u = ((float)image->left + across * (float)image->width) / (float)image->texture_width;
        v.v = ((float)image->top + down * (float)image->height) / (float)image->texture_height;
    }
    if (nocturne_trigl_batch_should_flush(batch))
        nocturne_trigl_device_flush();
}
