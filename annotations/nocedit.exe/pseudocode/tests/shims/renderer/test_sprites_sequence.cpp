// =============================================================================
// SPRITES — pictures and letters drawn by the renderer
// =============================================================================
//
// What goes out as one draw and what starts another, the blend each is drawn
// with, the corners a rectangle and its image are given, and how many images
// are kept and for how long.

#include "gl_present_support.h"
#include "gl_recorder.h"
#include "nocturne_test.h"
#include "renderer/sprites.h"
#include "renderer/trigl_batch.h"
#include "renderer/trigl_device.h"
#include "renderer/trigl_gl.h"

#include <cstdint>
#include <string>
#include <vector>

namespace {

const int kPictures = 48;
const int kSheetSide = 2048;

// A device at a mode, a frame begun on its target and the log empty.
struct Screen {
    gl_recorder::State &log;

    Screen() : log(gl_recorder::state()) {
        gl_recorder::install();
        gl_present_support::presenter.reset();
        CHECK_EQ(nocturne_trigl_device_open(), 1);
        CHECK_EQ(nocturne_trigl_device_set_mode(64, 32, 32, nullptr), 1);
        nocturne_trigl_device_clear_color();
        log.calls.clear();
    }
    ~Screen() {
        nocturne_trigl_device_close();
    }

    int draws() const {
        nocturne_trigl_device_flush();
        return log.count("DrawElements");
    }
};

NocturneSpriteImage keep(uint64_t key, int width = 2, int height = 2) {
    const std::vector<unsigned> pixels((size_t)width * (size_t)height, 0xffffffffu);
    NocturneSpriteImage image = {};
    CHECK_EQ(nocturne_sprite_keep(key, width, height, pixels.data(), &image), 1);
    return image;
}

NocturneSpriteImage keep_small(uint64_t key, int width, int height) {
    const std::vector<unsigned> pixels((size_t)width * (size_t)height, 0xffffffffu);
    NocturneSpriteImage image = {};
    CHECK_EQ(nocturne_sprite_keep_small(key, width, height, pixels.data(), &image), 1);
    return image;
}

bool kept(uint64_t key) {
    NocturneSpriteImage image;
    return nocturne_sprite_find(key, &image) != 0;
}

void draw(const NocturneSpriteImage *image, int additive = 0, int smooth = 0) {
    const NocturneSprite sprite = {8.0f, 4.0f, 16.0f, 8.0f, 0x80ff0000u, additive, smooth};
    nocturne_sprite_draw(&sprite, image);
}

void APIENTRY no_textures(GLsizei, GLuint *out) {
    *out = 0;
}

} // namespace

NOCTURNE_TEST(a_colour_is_scaled_by_its_alpha) {
    CHECK_EQ(nocturne_sprite_premultiplied(0xff102030u), 0xff102030u);
    CHECK_EQ(nocturne_sprite_premultiplied(0x80ff8000u), 0x80804000u);
    CHECK_EQ(nocturne_sprite_premultiplied(0x00ffffffu), 0u);
}

// Its corners go round from the top left, over the part of the image it shows.
NOCTURNE_TEST(a_rectangle_shows_its_part_of_the_image) {
    const Screen screen;
    const NocturneSpriteImage part = {1, 16, 8, 32, 4, 64, 16};
    draw(&part);
    const NocturneTriglBatch *batch = nocturne_trigl_device_batch();
    CHECK_EQ(batch->vertex_count, 4);
    const float corners[4][4] = {{8.0f, 4.0f, 0.25f, 0.5f},
                                 {24.0f, 4.0f, 0.75f, 0.5f},
                                 {24.0f, 12.0f, 0.75f, 0.75f},
                                 {8.0f, 12.0f, 0.25f, 0.75f}};
    for (int i = 0; i < 4; i++) {
        const NocturneTriglScreenVertex &v = batch->vertices[i];
        CHECK_EQ_AT(v.x, corners[i][0], std::to_string(i));
        CHECK_EQ_AT(v.y, corners[i][1], std::to_string(i));
        CHECK_EQ_AT(v.u, corners[i][2], std::to_string(i));
        CHECK_EQ_AT(v.v, corners[i][3], std::to_string(i));
        CHECK_EQ_AT(v.rhw, 1.0f, std::to_string(i));
        CHECK_EQ_AT(v.diffuse, 0x80800000u, std::to_string(i));
    }
}

// The same image drawn the same way is one draw; another image, blend or
// filter, or none, starts another. All of them blend and none tests depth.
NOCTURNE_TEST(what_is_alike_goes_out_together) {
    const Screen screen;
    const NocturneSpriteImage one = keep(1);
    const NocturneSpriteImage two = keep(2);
    draw(&one);
    draw(&one);
    CHECK_EQ(screen.draws(), 1);
    const gl_recorder::Call drawn =
        screen.log.calls[(size_t)screen.log.index_of_last("DrawElements")];
    CHECK_EQ(drawn.a, one.texture);
    CHECK_EQ(drawn.b, 12u); // two rectangles of two triangles
    CHECK_EQ(drawn.blend, 1);
    CHECK_EQ(drawn.depth_test, 0);
    CHECK_EQ(drawn.depth_write, 0);

    draw(&one);
    draw(&two);
    draw(&two, 1);
    draw(&two, 1, 1);
    draw(nullptr);
    CHECK_EQ(screen.draws(), 6);
}

// Laid over what is there by its alpha, or added to it.
NOCTURNE_TEST(a_sprite_is_laid_over_or_added) {
    const Screen screen;
    draw(nullptr);
    int blend = screen.log.index_of_last("BlendFunc");
    CHECK(blend >= 0);
    CHECK_EQ(screen.log.calls[(size_t)blend].a, (unsigned)GL_ONE);
    CHECK_EQ(screen.log.calls[(size_t)blend].b, (unsigned)GL_ONE_MINUS_SRC_ALPHA);
    draw(nullptr, 1);
    blend = screen.log.index_of_last("BlendFunc");
    CHECK_EQ(screen.log.calls[(size_t)blend].a, (unsigned)GL_ONE);
    CHECK_EQ(screen.log.calls[(size_t)blend].b, (unsigned)GL_ONE);
}

// Something else drawn between two sprites leaves the pipeline as it likes, so
// the second states it again.
NOCTURNE_TEST(a_sprite_after_something_else_states_its_pipeline) {
    const Screen screen;
    const NocturneSpriteImage one = keep(1);
    draw(&one);
    const unsigned epoch = nocturne_trigl_gl_state_epoch();
    nocturne_trigl_gl_invalidate_state();
    nocturne_trigl_gl_bind_texture(0);
    const int binds = screen.log.count("BindTexture");
    draw(&one);
    CHECK(nocturne_trigl_gl_state_epoch() != epoch);
    CHECK_EQ(screen.log.count("BindTexture"), binds + 1);
}

// A full batch lands and the next one starts, with nothing left out.
NOCTURNE_TEST(a_full_batch_lands_by_itself) {
    const Screen screen;
    NocturneTriglBatch *batch = nocturne_trigl_device_batch();
    const int whole = batch->vertex_capacity;
    // Room for two more rectangles, which is too little to go on with.
    batch->vertex_capacity = 8;
    draw(nullptr);
    CHECK_EQ(screen.log.count("DrawElements"), 1);
    CHECK_EQ(batch->vertex_count, 0);
    // Something else's polygons left it too full to take one.
    draw(nullptr);
    CHECK(nocturne_trigl_batch_add_polygon(batch, 6) != nullptr);
    draw(nullptr);
    CHECK_EQ(screen.log.count("DrawElements"), 4);
    batch->vertex_capacity = whole;
}

NOCTURNE_TEST(without_a_device_nothing_is_drawn) {
    draw(nullptr);
    CHECK(nocturne_trigl_device_batch() == nullptr);
}

// The picture longest undrawn makes room for a new one; letters stay.
NOCTURNE_TEST(the_picture_longest_undrawn_is_let_go) {
    const Screen screen;
    keep_small(1000, 4, 4);
    for (int i = 0; i < kPictures; i++)
        keep((uint64_t)i);
    CHECK(kept(0)); // which makes 1 the longest undrawn
    CHECK_EQ(screen.log.count("DeleteTextures"), 0);
    keep(100);
    CHECK_EQ(screen.log.count("DeleteTextures"), 1);
    CHECK(kept(0));
    CHECK(!kept(1));
    CHECK(kept(100));
    CHECK(kept(1000));
}

// Letters go along a row of the sheet with a pixel between, and on to a row
// below the tallest; all from the one image.
NOCTURNE_TEST(letters_share_a_sheet) {
    const Screen screen;
    const NocturneSpriteImage a = keep_small(1, 1000, 10);
    const NocturneSpriteImage b = keep_small(2, 1000, 20);
    const NocturneSpriteImage c = keep_small(3, 1000, 10);
    CHECK_EQ(a.texture, b.texture);
    CHECK_EQ(a.left, 0);
    CHECK_EQ(b.left, 1001);
    CHECK_EQ(b.top, 0);
    CHECK_EQ(c.left, 0);
    CHECK_EQ(c.top, 21);
    CHECK_EQ(c.texture_width, kSheetSide);
    CHECK_EQ(screen.log.count("TexImage2D"), 1);
    CHECK_EQ(screen.log.count("TexSubImage2D"), 3);
}

// A full sheet is started again, once what was waiting on it is drawn. The
// pictures are not on it and stay.
NOCTURNE_TEST(a_full_sheet_is_started_again) {
    const Screen screen;
    keep(500);
    const NocturneSpriteImage first = keep_small(1, kSheetSide, 1500);
    draw(&first);
    const NocturneSpriteImage second = keep_small(2, 10, 1000);
    CHECK_EQ(screen.log.count("DrawElements"), 1);
    CHECK_EQ(second.top, 0);
    CHECK(!kept(1));
    CHECK(kept(2));
    CHECK(kept(500));
}

// An image the renderer cannot hold is said to be so.
NOCTURNE_TEST(an_image_that_cannot_be_held_is_refused) {
    const Screen screen;
    NocturneSpriteImage image;
    const unsigned pixel = 0xffffffffu;
    CHECK_EQ(nocturne_sprite_keep_small(1, kSheetSide + 1, 1, &pixel, &image), 0);
    CHECK_EQ(nocturne_sprite_keep_small(1, 1, kSheetSide + 1, &pixel, &image), 0);
    gl.GenTextures = no_textures;
    CHECK_EQ(nocturne_sprite_keep(1, 1, 1, &pixel, &image), 0);
    CHECK_EQ(nocturne_sprite_keep_small(1, 1, 1, &pixel, &image), 0);
    CHECK(!kept(1));
}

// A change of mode drops the renderer's images, and these with them.
NOCTURNE_TEST(a_new_mode_forgets_the_images) {
    const Screen screen;
    keep(1);
    keep_small(2, 4, 4);
    CHECK(kept(1));
    CHECK(kept(2));
    CHECK_EQ(nocturne_trigl_device_set_mode(32, 32, 32, nullptr), 1);
    CHECK(!kept(1));
    CHECK(!kept(2));
    CHECK_EQ(keep_small(2, 4, 4).left, 0);
}

NOCTURNE_TEST_MAIN()
