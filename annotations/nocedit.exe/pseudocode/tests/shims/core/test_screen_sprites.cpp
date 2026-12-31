// =============================================================================
// SCREEN SPRITES — the engine's 2D drawn by the renderer that has the frame
// =============================================================================
//
// Where 2D goes and what is made ready for it, what a picture, a row and a
// stamp become as sprites, and the scene opened over the screen. The renderer
// and its sprites are stood in for here.

#include "core/screen_sprites.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "renderer/trigl_device.h"

#include <string>
#include <vector>

int g_UseExternalRenderer = 1;
int g_BitsPerPixel = 32;
int g_ExternalFrameLocked = 1;
int g_StoredWindowWidth = 0;
int g_BlendMode = 0;
int g_ClipLeft = 0;
int g_ClipTop = 0;
int g_ClipRight = 639;
int g_ClipBottom = 479;
int g_ActiveRenderColor = 0;
uint g_ColorTable32[448] = {};

namespace {

struct Drawn {
    NocturneSprite sprite;
    NocturneSpriteImage image; // none's is all 0
};

struct Stand {
    int target_ahead = 1;
    int overlay_opens = 1;
    int scene_begins = 1;
    int holds_images = 1;
    std::vector<std::string> calls;
    std::vector<Drawn> drawn;
    std::vector<unsigned> kept_pixels; // the last image kept
    uint64_t kept_key = 0;
    int keeps = 0;
};
Stand stand;

void reset() {
    stand = Stand();
    g_UseExternalRenderer = 1;
    g_BitsPerPixel = 32;
    g_ExternalFrameLocked = 1;
    g_BlendMode = 0;
    g_ClipLeft = g_ClipTop = 0;
    g_ClipRight = 639;
    g_ClipBottom = 479;
}

// Two pixels: palette entry 1 opaque, and 2 half clear.
struct Pair {
    char raw[2] = {1, 2};
    char opa[2] = {(char)0xff, (char)0x80};
    uint act[256] = {};
    CAlphaBitmap bitmap = {};
    Pair() {
        bitmap.act = act;
        bitmap.raw = raw;
        bitmap.opa = opa;
        bitmap.width = 2;
        bitmap.height = 1;
        bitmap.act[1] = 0xffu << 24 | 0x102030;
        bitmap.act[2] = 0x00ff00;
    }
};

} // namespace

// --- the renderer --------------------------------------------------------------

extern "C" int nocturne_trigl_device_target_ahead(void) {
    return stand.target_ahead;
}
extern "C" void nocturne_trigl_device_settle(void) {
    stand.calls.emplace_back("settle");
    stand.target_ahead = 0;
}
extern "C" void nocturne_trigl_device_publish(void) {
    stand.calls.emplace_back("publish");
}
extern "C" int nocturne_trigl_device_finish_frame(void) {
    stand.calls.emplace_back("finish");
    return stand.target_ahead;
}
extern "C" int nocturne_trigl_device_begin_overlay(float scale_x, float scale_y, float, float) {
    stand.calls.push_back("overlay " + std::to_string((int)scale_x) + " " +
                          std::to_string((int)scale_y));
    return stand.overlay_opens;
}
extern "C" void nocturne_trigl_device_end_overlay(void) {
    stand.calls.emplace_back("end overlay");
}
int __cdecl engine_special_cpp_beginScene_FUN_005b7280(void) {
    stand.calls.emplace_back("scene");
    return stand.scene_begins;
}
int __cdecl engine_special_cpp_endScene_FUN_005b72a0(void) {
    stand.calls.emplace_back("end scene");
    return 1;
}
extern "C" int nocturne_sprite_find(uint64_t key, NocturneSpriteImage *out) {
    if (stand.keeps == 0 || key != stand.kept_key)
        return 0;
    *out = {9, 0, 0, 2, 1, 2, 1};
    return 1;
}
extern "C" int nocturne_sprite_keep(uint64_t key, int width, int height, const unsigned *pixels,
                                    NocturneSpriteImage *out) {
    if (stand.holds_images == 0)
        return 0;
    stand.keeps++;
    stand.kept_key = key;
    stand.kept_pixels.assign(pixels, pixels + (size_t)width * (size_t)height);
    *out = {9, 0, 0, width, height, width, height};
    return 1;
}
extern "C" unsigned nocturne_sprite_premultiplied(unsigned colour) {
    return colour ^ 0x1; // marked, to show it was asked
}
extern "C" void nocturne_sprite_draw(const NocturneSprite *sprite,
                                     const NocturneSpriteImage *image) {
    stand.drawn.push_back({*sprite, image != nullptr ? *image : NocturneSpriteImage()});
}

// -----------------------------------------------------------------------------

// On the target while it has the frame, at 32 bits. Otherwise the CPU image is
// brought up to it, and has to be copied over it at the swap.
NOCTURNE_TEST(two_d_goes_where_the_frame_is) {
    reset();
    CHECK_EQ(nocturne_screen_on_target(), 1);
    CHECK(stand.calls.empty());
    CHECK_EQ(g_ExternalFrameLocked, 1);

    g_BitsPerPixel = 16;
    CHECK_EQ(nocturne_screen_on_target(), 0);
    CHECK(stand.calls == std::vector<std::string>{"settle"});
    CHECK_EQ(g_ExternalFrameLocked, 0);

    // The image has it already, or there is no renderer: nothing to bring.
    reset();
    stand.target_ahead = 0;
    CHECK_EQ(nocturne_screen_on_target(), 0);
    stand.target_ahead = 1;
    g_UseExternalRenderer = 0;
    CHECK_EQ(nocturne_screen_on_target(), 0);
    CHECK(stand.calls.empty());
    CHECK_EQ(g_ExternalFrameLocked, 1);

    // The engine is drawing on a buffer of its own, which leaves the screen be.
    g_UseExternalRenderer = 1;
    g_StoredWindowWidth = 640;
    CHECK_EQ(nocturne_screen_on_target(), 0);
    CHECK(stand.calls.empty());
    g_StoredWindowWidth = 0;
}

NOCTURNE_TEST(a_frame_is_finished_by_the_renderer_that_has_it) {
    reset();
    CHECK_EQ(nocturne_screen_finish(), 1);
    stand.target_ahead = 0;
    CHECK_EQ(nocturne_screen_finish(), 0);
}

// The screen goes up first, then the pass and the scene, which are closed the
// other way about. One that did not open is not closed.
NOCTURNE_TEST(a_scene_is_drawn_over_the_screen) {
    reset();
    CHECK_EQ(nocturne_screen_scene_begin(), 1);
    nocturne_screen_scene_end();
    CHECK(stand.calls == (std::vector<std::string>{"publish", "overlay 1 1", "scene", "end scene",
                                                   "end overlay"}));
    stand.calls.clear();
    nocturne_screen_scene_end();
    CHECK(stand.calls.empty());

    stand.scene_begins = 0;
    CHECK_EQ(nocturne_screen_scene_begin(), 1);
    nocturne_screen_scene_end();
    CHECK_EQ(stand.calls.back(), std::string("end overlay"));
    CHECK_EQ(stand.calls.size(), (size_t)4);

    stand.calls.clear();
    stand.overlay_opens = 0;
    CHECK_EQ(nocturne_screen_scene_begin(), 0);
    nocturne_screen_scene_end();
    CHECK_EQ(stand.calls.back(), std::string("overlay 1 1"));

    stand.calls.clear();
    g_UseExternalRenderer = 0;
    CHECK_EQ(nocturne_screen_scene_begin(), 0);
    CHECK(stand.calls.empty());
}

// A key follows the bytes and what came before them.
NOCTURNE_TEST(a_key_follows_what_it_is_made_of) {
    const char a[] = "abc";
    const char b[] = "abd";
    CHECK(nocturne_screen_key(a, 3, 0) == nocturne_screen_key(a, 3, 0));
    CHECK(nocturne_screen_key(a, 3, 0) != nocturne_screen_key(b, 3, 0));
    CHECK(nocturne_screen_key(a, 3, 0) != nocturne_screen_key(a, 3, 1));
}

// Its colours, each with its own opacity, are an image kept from one drawing to
// the next until any of it changes; the alpha and blend are the sprite's.
NOCTURNE_TEST(a_picture_is_kept_and_drawn_as_a_sprite) {
    reset();
    Pair pair;
    CHECK_EQ(nocturne_screen_picture(&pair.bitmap, 10, -20, 4, 2, 0x8000, 1), 1);
    CHECK(stand.kept_pixels == (std::vector<unsigned>{0xff102030u ^ 1, 0x8000ff00u ^ 1}));
    CHECK_EQ(stand.drawn.size(), (size_t)1);
    const Drawn first = stand.drawn[0];
    CHECK_EQ(first.sprite.x, 10.0f);
    CHECK_EQ(first.sprite.y, -20.0f);
    CHECK_EQ(first.sprite.width, 4.0f);
    CHECK_EQ(first.sprite.height, 2.0f);
    CHECK_EQ(first.sprite.colour, 0x80ffffffu);
    CHECK_EQ(first.sprite.additive, 0);
    CHECK_EQ(first.sprite.smooth, 1);
    CHECK_EQ(first.image.texture, 9u);

    g_BlendMode = 1;
    CHECK_EQ(nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0), 1);
    CHECK_EQ(stand.keeps, 1);
    CHECK_EQ(stand.drawn[1].sprite.colour, 0xffffffffu); // held at full
    CHECK_EQ(stand.drawn[1].sprite.additive, 1);

    pair.bitmap.act[2] = 0x0000ff;
    nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0);
    CHECK_EQ(stand.keeps, 2);
    pair.opa[0] = 1;
    nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0);
    pair.raw[0] = 2;
    nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0);
    CHECK_EQ(stand.keeps, 4);
}

// One of no size, one there is no holding, and any while the CPU image has the
// frame are the caller's to draw, on an image ready for it.
NOCTURNE_TEST(a_picture_the_renderer_cannot_draw_is_the_callers) {
    reset();
    Pair pair;
    pair.bitmap.width = 0;
    CHECK_EQ(nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0), 0);
    pair.bitmap.width = 2;
    pair.bitmap.height = 0;
    CHECK_EQ(nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0), 0);
    pair.bitmap.height = 1;
    CHECK(stand.calls.empty());
    stand.holds_images = 0;
    CHECK_EQ(nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0), 0);
    CHECK(stand.calls == std::vector<std::string>{"settle"});
    CHECK_EQ(nocturne_screen_picture(&pair.bitmap, 0, 0, 2, 1, 0x10000, 0), 0);
    CHECK(stand.drawn.empty());
}

// A part of a picture is that part of its image, no further than the picture
// goes, each pixel as many across as it is scaled.
NOCTURNE_TEST(a_part_of_a_picture_is_drawn_from_its_image) {
    reset();
    Pair pair;
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, 1, 0, 1, 1, 10, 20, 3, 0x8000), 1);
    const Drawn part = stand.drawn[0];
    CHECK_EQ(part.image.left, 1);
    CHECK_EQ(part.image.width, 1);
    CHECK_EQ(part.image.height, 1);
    CHECK_EQ(part.image.texture_width, 2);
    CHECK_EQ(part.sprite.x, 10.0f);
    CHECK_EQ(part.sprite.y, 20.0f);
    CHECK_EQ(part.sprite.width, 3.0f);
    CHECK_EQ(part.sprite.height, 3.0f);
    CHECK_EQ(part.sprite.colour, 0x80ffffffu);
    CHECK_EQ(part.sprite.additive, 0);

    g_BlendMode = 1;
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, 0, 0, 9, 9, 0, 0, 1, 0xffff), 1);
    CHECK_EQ(stand.drawn[1].sprite.width, 2.0f);
    CHECK_EQ(stand.drawn[1].sprite.height, 1.0f);
    CHECK_EQ(stand.drawn[1].sprite.additive, 1);

    // None of it.
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, -1, 0, 2, 1, 0, 0, 1, 0xffff), 1);
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, 0, -1, 2, 1, 0, 0, 1, 0xffff), 1);
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, 2, 0, 1, 1, 0, 0, 1, 0xffff), 1);
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, 0, 1, 1, 1, 0, 0, 1, 0xffff), 1);
    CHECK_EQ(stand.drawn.size(), (size_t)2);

    // The caller's: one there is no holding, and any the CPU image has.
    reset();
    stand.holds_images = 0;
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, 0, 0, 1, 1, 0, 0, 1, 0xffff), 0);
    CHECK_EQ(stand.target_ahead, 0);
    CHECK_EQ(nocturne_screen_picture_part(&pair.bitmap, 0, 0, 1, 1, 0, 0, 1, 0xffff), 0);
    CHECK(stand.drawn.empty());
}

// A row takes in both its ends, solid, within the clip rectangle.
NOCTURNE_TEST(a_row_is_a_sprite_a_pixel_high) {
    reset();
    g_ActiveRenderColor = 5;
    g_ColorTable32[5] = 0x123456;
    CHECK_EQ(nocturne_screen_hline(10, 7, 19), 1);
    CHECK_EQ(stand.drawn[0].sprite.x, 10.0f);
    CHECK_EQ(stand.drawn[0].sprite.y, 7.0f);
    CHECK_EQ(stand.drawn[0].sprite.width, 10.0f);
    CHECK_EQ(stand.drawn[0].sprite.height, 1.0f);
    CHECK_EQ(stand.drawn[0].sprite.colour, 0xff123456u);
    CHECK_EQ(stand.drawn[0].image.texture, 0u);

    g_ClipLeft = 12;
    g_ClipRight = 15;
    g_ClipTop = 4;
    g_ClipBottom = 8;
    CHECK_EQ(nocturne_screen_hline(10, 7, 19), 1);
    CHECK_EQ(stand.drawn[1].sprite.x, 12.0f);
    CHECK_EQ(stand.drawn[1].sprite.width, 4.0f);
    CHECK_EQ(nocturne_screen_hline(10, 3, 19), 1);
    CHECK_EQ(nocturne_screen_hline(10, 9, 19), 1);
    CHECK_EQ(nocturne_screen_hline(16, 7, 19), 1);
    CHECK_EQ(stand.drawn.size(), (size_t)2);

    stand.target_ahead = 0;
    CHECK_EQ(nocturne_screen_hline(12, 7, 14), 0);
}

// An image cut to the clip rectangle shows the part of it that is inside.
NOCTURNE_TEST(a_stamp_is_cut_to_the_clip) {
    reset();
    const NocturneSpriteImage image = {3, 100, 200, 8, 6, 2048, 2048};
    nocturne_screen_stamp(&image, 20, 30, 0x80ffffffu);
    CHECK_EQ(stand.drawn[0].sprite.x, 20.0f);
    CHECK_EQ(stand.drawn[0].sprite.width, 8.0f);
    CHECK_EQ(stand.drawn[0].image.left, 100);
    CHECK_EQ(stand.drawn[0].sprite.colour, 0x80ffffffu);

    g_ClipLeft = 22;
    g_ClipTop = 31;
    g_ClipRight = 25;
    g_ClipBottom = 33;
    nocturne_screen_stamp(&image, 20, 30, 0xffffffffu);
    const Drawn cut = stand.drawn[1];
    CHECK_EQ(cut.sprite.x, 22.0f);
    CHECK_EQ(cut.sprite.y, 31.0f);
    CHECK_EQ(cut.sprite.width, 4.0f);
    CHECK_EQ(cut.sprite.height, 3.0f);
    CHECK_EQ(cut.image.left, 102);
    CHECK_EQ(cut.image.top, 201);
    CHECK_EQ(cut.image.width, 4);
    CHECK_EQ(cut.image.height, 3);

    nocturne_screen_stamp(&image, 26, 30, 0xffffffffu);
    nocturne_screen_stamp(&image, 20, 34, 0xffffffffu);
    CHECK_EQ(stand.drawn.size(), (size_t)2);
}

NOCTURNE_TEST_MAIN()
