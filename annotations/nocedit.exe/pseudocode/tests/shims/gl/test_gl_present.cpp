// =============================================================================
// GL PRESENT — the context, the scene target, and every frame onto the window
// =============================================================================
//
// The presenter owns the GL context. Each frame it puts the game's CPU image,
// or the scene the renderer drew into its own target, onto the window,
// letterboxed to the game's aspect, and swaps; between frames the renderer
// draws into a target that keeps its contents as DirectDraw surface memory did.
// What matters is that the context comes up or says why not, that a frame
// lands where the letterbox says and the next frame's drawing finds its target
// bound again, that a seed mid-frame leaves the pipeline as it found it, and
// that a click on the window means the same point in the game. SDL and the
// driver are stood in for (sdl_gl_support.h, the renderer's gl_recorder.h).

#include "gl/antialias.h"
#include "gl/gl_api.h"
#include "gl/gl_present.h"
#include "gl/gl_version.h"
#include "gl/upscaler.h"
#include "nocturne_test.h"
#include "sdl_gl_support.h"
#include "shims/renderer/gl_recorder.h"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

extern SDL_Window *g_sdlWindow;

namespace {

using sdl_gl::stand;

// A fresh presenter, with SDL answering as `stand` was left.
void fresh() {
    nocturne_gl_shutdown();
    nocturne_gl_set_logical_size(0, 0);
    stand.reset();
    g_sdlWindow = nullptr;
}

// Up, on the stand's window, with the recorder's log cleared.
gl_recorder::State &up() {
    fresh();
    CHECK_EQ(nocturne_gl_init(sdl_gl::window()), 1);
    return gl_recorder::state();
}

// The last Viewport set: width, height, x, y.
struct Viewport {
    unsigned w, h, x, y;
};
Viewport last_viewport(const gl_recorder::State &s) {
    const gl_recorder::Call &c = s.calls[(size_t)s.index_of_last("Viewport")];
    return {c.a, c.b, c.c, c.d};
}

// The viewport the quad was drawn into.
Viewport quad_viewport(const gl_recorder::State &s) {
    const int draw = s.index_of_last("DrawArrays");
    Viewport v = {0, 0, 0, 0};
    for (int i = 0; i < draw; ++i) {
        const gl_recorder::Call &c = s.calls[(size_t)i];
        if (c.name == "Viewport")
            v = {c.a, c.b, c.c, c.d};
    }
    return v;
}

// The filter last set on a texture: GL_NEAREST or GL_LINEAR.
unsigned last_min_filter(const gl_recorder::State &s) {
    unsigned filter = 0;
    for (const gl_recorder::Call &c : s.calls) {
        if (c.name == "TexParameteri" && c.a == GL_TEXTURE_MIN_FILTER)
            filter = c.b;
    }
    return filter;
}

std::vector<unsigned char> frame(int width, int height, int bpp) {
    return std::vector<unsigned char>((size_t)width * height * (bpp / 8), 0x40);
}

void present(int width, int height, int bpp = 32) {
    std::vector<unsigned char> pixels = frame(width, height, bpp);
    nocturne_gl_present_framebuffer(pixels.data(), width, height, width * (bpp / 8), bpp);
}

GLenum APIENTRY incomplete(GLenum) {
    return GL_FRAMEBUFFER_UNSUPPORTED;
}

// Every blit's rectangles and filter, which the recorder does not keep.
struct Blit {
    GLint src[4];
    GLint dst[4];
    GLenum filter;
};
std::vector<Blit> s_blits;
void APIENTRY capture_blit(GLint sx0, GLint sy0, GLint sx1, GLint sy1, GLint dx0, GLint dy0,
                           GLint dx1, GLint dy1, GLbitfield, GLenum filter) {
    s_blits.push_back(Blit{{sx0, sy0, sx1, sy1}, {dx0, dy0, dx1, dy1}, filter});
}

// Up with a scene target of `width` x `height`, blits captured from here.
gl_recorder::State &up_with_target(int width, int height) {
    gl_recorder::State &s = up();
    CHECK_EQ(nocturne_gl_scene_target_bind(width, height), 1);
    s_blits.clear();
    gl.BlitFramebuffer = capture_blit;
    s.calls.clear();
    return s;
}
void APIENTRY no_texture(GLsizei n, GLuint *out) {
    for (GLsizei i = 0; i < n; ++i)
        out[i] = 0;
}

} // namespace

// -----------------------------------------------------------------------------
// The context
// -----------------------------------------------------------------------------

// Up on the window, with adaptive vsync, and the version the 3D API line
// shows; asked again for the same window, nothing more is made.
NOCTURNE_TEST(the_context_comes_up_on_the_window) {
    up();
    CHECK_EQ(nocturne_gl_is_active(), 1);
    CHECK_EQ(stand.contexts, 1);
    CHECK_EQ((int)stand.intervals.size(), 1);
    CHECK_EQ(stand.intervals[0], -1);
    CHECK_EQ(std::string(nocturne_gl_version_short()), std::string("4.6"));
    CHECK_EQ(nocturne_gl_init(sdl_gl::window()), 1);
    CHECK_EQ(stand.contexts, 1);
}

// Without adaptive vsync, plain vsync.
NOCTURNE_TEST(without_adaptive_vsync_it_is_plain_vsync) {
    fresh();
    stand.adaptive_vsync = false;
    CHECK_EQ(nocturne_gl_init(sdl_gl::window()), 1);
    CHECK_EQ((int)stand.intervals.size(), 2);
    CHECK_EQ(stand.intervals[1], 1);
}

// Vsync off is no interval; turned on or off while presenting, the next swap
// takes it, and only a change asks again.
NOCTURNE_TEST(vsync_follows_the_setting_at_each_swap) {
    fresh();
    stand.vsync = 0;
    CHECK_EQ(nocturne_gl_init(sdl_gl::window()), 1);
    CHECK_EQ((int)stand.intervals.size(), 1);
    CHECK_EQ(stand.intervals[0], 0);
    nocturne_gl_set_logical_size(640, 480);
    present(640, 480);
    CHECK_EQ((int)stand.intervals.size(), 1);
    stand.vsync = 1;
    present(640, 480);
    CHECK_EQ((int)stand.intervals.size(), 2);
    CHECK_EQ(stand.intervals[1], -1);
    stand.vsync = 1;
}

// No context, one that will not be made current, or no entry points: no GL,
// and nothing left behind.
NOCTURNE_TEST(a_context_that_cannot_be_had_is_no_gl) {
    for (int failure = 0; failure < 3; ++failure) {
        fresh();
        stand.create_fails = failure == 0;
        stand.make_current_fails = failure == 1;
        stand.load_fails = failure == 2;
        CHECK_EQ(nocturne_gl_init(sdl_gl::window()), 0);
        CHECK_EQ(nocturne_gl_is_active(), 0);
        CHECK_EQ(stand.contexts, 0);
    }
}

// The version is GL_VERSION's major.minor, after an ES context's prefix;
// nothing when there is no version or it does not start with one.
NOCTURNE_TEST(the_version_is_major_and_minor) {
    struct Case {
        const char *gl_version;
        const char *shown;
    };
    const Case cases[] = {
        {"4.6.0 NVIDIA 595.84", "4.6"},
        {"3.3", "3.3"},
        {"OpenGL ES 3.2 Mesa 24.0", "3.2"},
        {"1234567890.1234567890", "1234567890.1234"},
        {"Mesa 3.3", ""},
        {nullptr, ""},
    };
    for (const Case &c : cases) {
        fresh();
        stand.version = c.gl_version;
        nocturne_gl_init(sdl_gl::window());
        CHECK_AT(std::string(nocturne_gl_version_short()) == c.shown, c.shown);
    }
}

// The renderer's first use brings the context up on the game's window, when
// there is one.
NOCTURNE_TEST(first_use_brings_the_context_up_on_the_window) {
    fresh();
    CHECK_EQ(nocturne_gl_ensure_active(), 0);
    g_sdlWindow = sdl_gl::window();
    CHECK_EQ(nocturne_gl_ensure_active(), 1);
    CHECK_EQ(nocturne_gl_ensure_active(), 1);
    CHECK_EQ(stand.contexts, 1);
}

// -----------------------------------------------------------------------------
// The scene target
// -----------------------------------------------------------------------------

// Made at the size asked for, cleared once, then bound as it is; made again at
// a new size, the old one let go.
NOCTURNE_TEST(the_scene_target_is_made_once_per_size) {
    fresh();
    CHECK_EQ(nocturne_gl_scene_target_bind(640, 480), 0); // no context
    CHECK_EQ(nocturne_gl_scene_target_active(), 0);
    CHECK_EQ(nocturne_gl_scene_fbo(), 0u);
    gl_recorder::State &s = up();
    CHECK_EQ(nocturne_gl_scene_target_bind(0, 480), 0);
    CHECK_EQ(nocturne_gl_scene_target_bind(640, 0), 0);
    CHECK_EQ(nocturne_gl_scene_target_active(), 0);

    CHECK_EQ(nocturne_gl_scene_target_bind(640, 480), 1);
    CHECK_EQ(nocturne_gl_scene_target_active(), 1);
    const unsigned fbo = nocturne_gl_scene_fbo();
    CHECK(fbo != 0);
    CHECK_EQ(s.count("Clear"), 1);
    CHECK_EQ(nocturne_gl_scene_target_bind(640, 480), 1);
    CHECK_EQ(s.count("GenFramebuffers"), 1);
    CHECK_EQ(s.calls.back().name, std::string("BindFramebuffer"));
    CHECK_EQ(s.calls.back().a, fbo);

    CHECK_EQ(nocturne_gl_scene_target_bind(800, 600), 1);
    CHECK_EQ(s.count("DeleteFramebuffers"), 1);
    CHECK_EQ(s.count("GenFramebuffers"), 2);
    CHECK_EQ(nocturne_gl_scene_target_bind(800, 500), 1); // the height alone
    CHECK_EQ(s.count("GenFramebuffers"), 3);
}

// A target the driver will not complete is none, and nothing is left bound.
NOCTURNE_TEST(an_incomplete_scene_target_is_none) {
    gl_recorder::State &s = up();
    gl.CheckFramebufferStatus = incomplete;
    CHECK_EQ(nocturne_gl_scene_target_bind(640, 480), 0);
    CHECK_EQ(nocturne_gl_scene_target_active(), 0);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("BindFramebuffer")].a, 0u);
    CHECK_EQ(s.count("DeleteFramebuffers"), 1);
}

// Shut down, the context and the target go; up again, a new target is made
// rather than the old one's name bound.
NOCTURNE_TEST(shutting_down_lets_the_scene_target_go) {
    up();
    nocturne_gl_scene_target_bind(640, 480);
    nocturne_gl_shutdown();
    CHECK_EQ(stand.contexts, 0);
    CHECK_EQ(nocturne_gl_is_active(), 0);
    CHECK_EQ(std::string(nocturne_gl_version_short()), std::string(""));
    CHECK_EQ(nocturne_gl_init(sdl_gl::window()), 1);
    gl_recorder::State &s = gl_recorder::state();
    CHECK_EQ(nocturne_gl_scene_target_bind(640, 480), 1);
    CHECK_EQ(s.count("GenFramebuffers"), 1);
}

// -----------------------------------------------------------------------------
// Presenting
// -----------------------------------------------------------------------------

// The frame fills the window at a whole multiple, sampled nearest, and is
// swapped; at a fractional scale it is letterboxed and sampled linear.
NOCTURNE_TEST(a_frame_is_letterboxed_onto_the_window_and_swapped) {
    gl_recorder::State &s = up();
    stand.drawable_width = 1280;
    stand.drawable_height = 960;
    nocturne_gl_set_logical_size(640, 480);
    present(640, 480);
    CHECK_EQ(stand.swaps, 1);
    Viewport v = quad_viewport(s);
    CHECK_EQ(v.w, 1280u);
    CHECK_EQ(v.h, 960u);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_NEAREST);

    stand.drawable_width = 1920;
    stand.drawable_height = 1080;
    present(640, 480);
    v = quad_viewport(s);
    CHECK_EQ(v.w, 1440u);
    CHECK_EQ(v.h, 1080u);
    CHECK_EQ(v.x, 240u);
    CHECK_EQ(v.y, 0u);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_LINEAR);
    CHECK_EQ(s.count("GenTextures"), 1); // the same texture, re-used

    // A window taller than the game has its bars above and below.
    stand.drawable_width = 640;
    stand.drawable_height = 960;
    present(640, 480);
    v = quad_viewport(s);
    CHECK_EQ(v.w, 640u);
    CHECK_EQ(v.h, 480u);
    CHECK_EQ(v.y, 240u);
}

// A picture keeps its own shape on a wide game: a 4:3 movie in a 16:9 mode is
// pillarboxed where a frame would be stretched to the mode.
NOCTURNE_TEST(a_picture_keeps_its_own_shape) {
    gl_recorder::State &s = up();
    stand.drawable_width = 1920;
    stand.drawable_height = 1080;
    nocturne_gl_set_logical_size(1920, 1080);
    present(320, 240);
    Viewport v = quad_viewport(s);
    CHECK_EQ(v.w, 1920u);
    std::vector<unsigned char> pixels = frame(320, 240, 24);
    nocturne_gl_present_picture(pixels.data(), 320, 240, 320 * 3, 24);
    v = quad_viewport(s);
    CHECK_EQ(v.w, 1440u);
    CHECK_EQ(v.h, 1080u);
    CHECK_EQ(v.x, 240u);
    CHECK_EQ(stand.swaps, 2);
}

// Each frame waits out the frame limit just before its swap.
NOCTURNE_TEST(each_frame_waits_for_the_frame_limit_before_its_swap) {
    up();
    present(640, 480);
    present(640, 480);
    CHECK(stand.limit_waits == std::vector<int>({0, 1}));
    CHECK_EQ(stand.swaps, 2);
}

// Each finished frame is offered for a screenshot before its swap.
NOCTURNE_TEST(each_frame_is_offered_for_a_screenshot_before_its_swap) {
    up();
    present(640, 480);
    present(640, 480);
    CHECK(stand.screenshots == std::vector<int>({0, 1}));
}

// The time inside each swap is added up, and a shutdown does not take it back.
NOCTURNE_TEST(the_time_in_the_swap_is_added_up) {
    up();
    const unsigned long long before = nocturne_gl_swap_ticks();
    stand.swap_cost = 7;
    present(640, 480);
    present(640, 480);
    CHECK_EQ(nocturne_gl_swap_ticks() - before, 14ull);
    nocturne_gl_shutdown();
    CHECK_EQ(nocturne_gl_swap_ticks() - before, 14ull);
}

// With no game size set the frame's own decides; a minimised window, with no
// drawable, is presented 1:1.
NOCTURNE_TEST(a_frame_with_no_game_size_is_its_own_size) {
    gl_recorder::State &s = up();
    stand.drawable_width = 640;
    stand.drawable_height = 480;
    present(320, 240);
    Viewport v = quad_viewport(s);
    CHECK_EQ(v.w, 640u);
    stand.drawable_width = 0;
    stand.drawable_height = 0;
    present(320, 240);
    v = quad_viewport(s);
    CHECK_EQ(v.w, 320u);
}

// The frame texture follows the frame: another size or depth re-specifies it,
// a pitch wider than the row is honoured, and every depth the shims draw at
// is taken.
NOCTURNE_TEST(the_frame_texture_follows_the_frame) {
    gl_recorder::State &s = up();
    present(640, 480, 32);
    present(320, 240, 32);
    present(320, 200, 32); // the height alone
    present(320, 240, 16);
    present(320, 240, 24);
    CHECK_EQ(s.count("TexImage2D"), 5);
    CHECK_EQ(s.count("GenTextures"), 1);
    std::vector<unsigned char> wide((size_t)400 * 4 * 240);
    nocturne_gl_present_framebuffer(wide.data(), 320, 240, 400 * 4, 32);
    nocturne_gl_present_framebuffer(wide.data(), 320, 240, 0, 32);
    CHECK_EQ(stand.swaps, 7);
}

// Nothing to show, or no context, presents nothing; a depth the presenter
// cannot take, or a texture the driver will not make, is not drawn.
NOCTURNE_TEST(a_frame_that_cannot_be_shown_is_not) {
    fresh();
    present(640, 480);
    CHECK_EQ(stand.swaps, 0);
    up();
    nocturne_gl_present_framebuffer(nullptr, 640, 480, 0, 32);
    std::vector<unsigned char> pixels = frame(4, 4, 32);
    nocturne_gl_present_framebuffer(pixels.data(), 0, 4, 0, 32);
    nocturne_gl_present_framebuffer(pixels.data(), 4, 0, 0, 32);
    for (int i = 0; i < 300; ++i)
        nocturne_gl_present_framebuffer(pixels.data(), 4, 4, 4, 8);
    gl.GenTextures = no_texture;
    nocturne_gl_present_framebuffer(pixels.data(), 4, 4, 16, 32);
    CHECK_EQ(stand.swaps, 0);
}

// With no quad to draw with the frame is still swapped, black, and the log
// says so at intervals rather than every frame.
NOCTURNE_TEST(without_the_quad_a_frame_is_swapped_undrawn) {
    gl_recorder::State &s = up();
    gl.CreateShader = nullptr;
    for (int i = 0; i < 600; ++i)
        present(4, 4);
    CHECK_EQ(stand.swaps, 600);
    CHECK_EQ(s.count("DrawArrays"), 0);
}

// With a scene target the window is drawn to and the target bound again for
// the next frame's drawing.
NOCTURNE_TEST(after_a_frame_the_scene_target_is_bound_again) {
    gl_recorder::State &s = up();
    nocturne_gl_scene_target_bind(640, 480);
    const unsigned fbo = nocturne_gl_scene_fbo();
    present(640, 480);
    CHECK_EQ(s.value_at("BindFramebuffer", s.index_of_last("DrawArrays")), 0u);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("BindFramebuffer")].a, fbo);
    Viewport v = last_viewport(s);
    CHECK_EQ(v.w, 640u);
}

// The scene the renderer drew is put on the window bottom-up, at its own size
// when the game has set none; with no target there is nothing to put.
NOCTURNE_TEST(the_scene_is_presented_from_its_target) {
    gl_recorder::State &s = up();
    nocturne_gl_present_scene();
    CHECK_EQ(stand.swaps, 0);
    nocturne_gl_scene_target_bind(320, 240);
    nocturne_gl_present_scene();
    CHECK_EQ(stand.swaps, 1);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("DrawArrays")].b, 4u); // bottom-up
    CHECK_EQ(quad_viewport(s).w, 640u);
    fresh();
    nocturne_gl_present_scene();
    CHECK_EQ(stand.swaps, 0);
}

// Seeding the scene target mid-frame draws the image into it and puts back
// every piece of pipeline state it touched, on or off as it was.
NOCTURNE_TEST(a_seed_leaves_the_pipeline_as_it_was) {
    for (int on = 0; on <= 1; ++on) {
        gl_recorder::State &s = up();
        nocturne_gl_scene_target_bind(640, 480);
        const unsigned fbo = nocturne_gl_scene_fbo();
        for (GLenum cap : {GL_DEPTH_TEST, GL_BLEND, GL_CULL_FACE, GL_SCISSOR_TEST}) {
            if (on)
                gl.Enable(cap);
            else
                gl.Disable(cap);
        }
        gl.DepthMask(on ? GL_TRUE : GL_FALSE);
        gl.Viewport(10, 20, 300, 200);
        gl.BindTexture(GL_TEXTURE_2D, 77);
        std::vector<unsigned char> pixels = frame(640, 480, 32);
        nocturne_gl_scene_upload(pixels.data(), 640, 480, 640 * 4, 32);
        CHECK_EQ(s.value_at("BindFramebuffer", s.index_of_last("DrawArrays")), fbo);
        CHECK_EQ(s.depth_test, on);
        CHECK_EQ(s.blend, on);
        CHECK_EQ(s.cull, on);
        CHECK_EQ(s.scissor, on);
        CHECK_EQ(s.depth_write, on);
        CHECK_EQ(s.bound_texture[0], 77u);
        const Viewport v = last_viewport(s);
        CHECK_EQ(v.x, 10u);
        CHECK_EQ(v.w, 300u);
        CHECK_EQ(stand.swaps, 0);
    }
}

// A seed with no target, nothing, or what cannot be uploaded seeds nothing;
// with no quad it says so at intervals.
NOCTURNE_TEST(a_seed_that_cannot_be_made_is_not) {
    fresh();
    std::vector<unsigned char> pixels = frame(4, 4, 32);
    nocturne_gl_scene_upload(pixels.data(), 4, 4, 16, 32);
    gl_recorder::State &s = up();
    nocturne_gl_scene_upload(pixels.data(), 4, 4, 16, 32); // no target yet
    nocturne_gl_scene_target_bind(4, 4);
    nocturne_gl_scene_upload(nullptr, 4, 4, 16, 32);
    nocturne_gl_scene_upload(pixels.data(), 0, 4, 16, 32);
    nocturne_gl_scene_upload(pixels.data(), 4, 0, 16, 32);
    for (int i = 0; i < 300; ++i)
        nocturne_gl_scene_upload(pixels.data(), 4, 4, 4, 8);
    CHECK_EQ(s.count("TexSubImage2D"), 0);
    gl.GenTextures = no_texture;
    nocturne_gl_scene_upload(pixels.data(), 4, 4, 16, 32);
    CHECK_EQ(s.count("TexSubImage2D"), 0);

    up();
    nocturne_gl_scene_target_bind(4, 4);
    gl.CreateShader = nullptr;
    for (int i = 0; i < 600; ++i)
        nocturne_gl_scene_upload(pixels.data(), 4, 4, 16, 32);
    CHECK_EQ(gl_recorder::state().count("DrawArrays"), 0);
}

// -----------------------------------------------------------------------------
// Reframing the scene
// -----------------------------------------------------------------------------

// Without a context or a scene target there is nothing to reframe.
NOCTURNE_TEST(a_reframe_needs_a_scene_target) {
    fresh();
    CHECK_EQ(nocturne_gl_scene_reframe(0, 0, 4, 4, 0, 0, 4, 4), 0);
    gl_recorder::State &s = up();
    CHECK_EQ(nocturne_gl_scene_reframe(0, 0, 4, 4, 0, 0, 4, 4), 0);
    CHECK_EQ(s.count("BlitFramebuffer"), 0);
}

// The target is copied whole, cleared to black, and the region drawn back
// over the destination, both counted from the top as the target's rows run
// from the bottom; the scene target is bound after.
NOCTURNE_TEST(a_reframe_copies_clears_and_draws_the_region_back) {
    gl_recorder::State &s = up_with_target(1280, 720);
    const unsigned fbo = nocturne_gl_scene_fbo();
    CHECK_EQ(nocturne_gl_scene_reframe(0, 180, 1280, 540, 0, 0, 1280, 720), 1);
    CHECK_EQ(s.count("GenFramebuffers"), 1);
    CHECK_EQ(s.count("Clear"), 1);
    CHECK_EQ((int)s_blits.size(), 2);
    const Blit &copy = s_blits[0];
    CHECK_EQ(copy.src[2], 1280);
    CHECK_EQ(copy.src[3], 720);
    CHECK_EQ(copy.dst[3], 720);
    CHECK_EQ(copy.filter, (GLenum)GL_NEAREST);
    const Blit &back = s_blits[1];
    CHECK_EQ(back.src[1], 0);
    CHECK_EQ(back.src[3], 540);
    CHECK_EQ(back.dst[1], 0);
    CHECK_EQ(back.dst[3], 720);
    CHECK_EQ(back.filter, (GLenum)GL_LINEAR);
    CHECK_EQ(s.calls.back().name, std::string("BindFramebuffer"));
    CHECK_EQ(s.calls.back().a, fbo);
    CHECK_EQ(s.scissor, 0);

    // A column to the side.
    s_blits.clear();
    CHECK_EQ(nocturne_gl_scene_reframe(0, 0, 1280, 720, 160, 0, 960, 720), 1);
    CHECK_EQ(s_blits[1].dst[0], 160);
    CHECK_EQ(s_blits[1].dst[2], 1120);
    CHECK_EQ(s.count("GenFramebuffers"), 1); // the copy is kept
}

// A scissor left on is off for the blits, which it would clip, and on again
// after.
NOCTURNE_TEST(a_reframe_puts_the_scissor_back) {
    gl_recorder::State &s = up_with_target(1280, 720);
    gl.Enable(GL_SCISSOR_TEST);
    s.calls.clear();
    CHECK_EQ(nocturne_gl_scene_reframe(0, 0, 1280, 720, 0, 0, 1280, 720), 1);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("Disable")].a, (unsigned)GL_SCISSOR_TEST);
    CHECK(s.index_of_last("Disable") < s.index_of_last("Clear"));
    CHECK_EQ(s.calls.back().name, std::string("Enable"));
    CHECK_EQ(s.scissor, 1);
}

// The copy follows the scene target's size.
NOCTURNE_TEST(a_reframe_copy_follows_the_target) {
    gl_recorder::State &s = up_with_target(1280, 720);
    nocturne_gl_scene_reframe(0, 0, 1280, 720, 0, 0, 1280, 720);
    nocturne_gl_scene_target_bind(1600, 900);
    s.calls.clear();
    CHECK_EQ(nocturne_gl_scene_reframe(0, 0, 1600, 900, 0, 0, 1600, 900), 1);
    CHECK_EQ(s.count("DeleteFramebuffers"), 1);
    CHECK_EQ(s.count("GenFramebuffers"), 1);
    CHECK_EQ(s_blits.back().dst[3], 900);

    // The height alone.
    nocturne_gl_scene_target_bind(1600, 1000);
    s.calls.clear();
    CHECK_EQ(nocturne_gl_scene_reframe(0, 0, 1600, 1000, 0, 0, 1600, 1000), 1);
    CHECK_EQ(s.count("GenFramebuffers"), 1);
}

// A copy the driver will not complete is let go, nothing is drawn, and the
// scene target is bound as it was.
NOCTURNE_TEST(a_reframe_without_a_copy_changes_nothing) {
    gl_recorder::State &s = up_with_target(1280, 720);
    const unsigned fbo = nocturne_gl_scene_fbo();
    gl.CheckFramebufferStatus = incomplete;
    CHECK_EQ(nocturne_gl_scene_reframe(0, 0, 1280, 720, 0, 0, 1280, 720), 0);
    CHECK_EQ((int)s_blits.size(), 0);
    CHECK_EQ(s.count("Clear"), 0);
    CHECK_EQ(s.count("DeleteFramebuffers"), 1);
    CHECK_EQ(s.calls.back().a, fbo);
}

// -----------------------------------------------------------------------------
// Reading back, and the mouse
// -----------------------------------------------------------------------------

// The window is read back at its own size, from the window rather than the
// scene target, which is bound again after.
NOCTURNE_TEST(the_window_is_read_back_at_its_size) {
    fresh();
    unsigned char *rgb = nullptr;
    int w = 0, h = 0;
    CHECK_EQ(nocturne_gl_read_front(&rgb, &w, &h), -1);
    gl_recorder::State &s = up();
    stand.drawable_width = 8;
    stand.drawable_height = 6;
    CHECK_EQ(nocturne_gl_read_front(&rgb, &w, &h), 0);
    CHECK_EQ(w, 8);
    CHECK_EQ(h, 6);
    free(rgb);
    nocturne_gl_scene_target_bind(8, 6);
    const unsigned fbo = nocturne_gl_scene_fbo();
    CHECK_EQ(nocturne_gl_read_front(&rgb, &w, &h), 0);
    free(rgb);
    CHECK_EQ(s.value_at("BindFramebuffer", s.index_of_last("ReadPixels")), 0u);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("BindFramebuffer")].a, fbo);
    stand.drawable_width = 0;
    CHECK_EQ(nocturne_gl_read_front(&rgb, &w, &h), -1);
    stand.drawable_width = 8;
    stand.drawable_height = 0;
    CHECK_EQ(nocturne_gl_read_front(&rgb, &w, &h), -1);
}

// A point on the window is the point in the game under it: through the window
// to drawable scale, the letterbox, and the game's size; one on a bar is the
// nearest edge.
NOCTURNE_TEST(a_point_on_the_window_is_the_point_in_the_game) {
    int x = -1, y = -1;
    fresh();
    nocturne_gl_window_to_logical(100, 50, &x, &y); // no context: as given
    CHECK_EQ(x, 100);
    CHECK_EQ(y, 50);

    up();
    nocturne_gl_set_logical_size(640, 480);
    stand.window_width = 960; // a HiDPI drawable of twice the window
    stand.window_height = 540;
    stand.drawable_width = 1920;
    stand.drawable_height = 1080;
    nocturne_gl_window_to_logical(480, 270, &x, &y); // the middle
    CHECK_EQ(x, 320);
    CHECK_EQ(y, 240);
    nocturne_gl_window_to_logical(10, 270, &x, &y); // the left bar
    CHECK_EQ(x, 0);
    nocturne_gl_window_to_logical(950, 600, &x, &y); // past the right and bottom
    CHECK_EQ(x, 639);
    CHECK_EQ(y, 479);
    nocturne_gl_window_to_logical(480, -5, &x, &y);
    CHECK_EQ(y, 0);

    // With no game size set, the drawable is the game.
    nocturne_gl_set_logical_size(0, 0);
    nocturne_gl_window_to_logical(480, 270, &x, &y);
    CHECK_EQ(x, 960);
    CHECK_EQ(y, 540);

    // A window or drawable of nothing has no mapping: as given.
    for (int empty = 0; empty < 4; ++empty) {
        stand.window_width = empty == 0 ? 0 : 960;
        stand.window_height = empty == 1 ? 0 : 540;
        stand.drawable_width = empty == 2 ? 0 : 1920;
        stand.drawable_height = empty == 3 ? 0 : 1080;
        nocturne_gl_window_to_logical(7, 9, &x, &y);
        CHECK_EQ(x, 7);
        CHECK_EQ(y, 9);
    }
}

// A point in the game is the window point in the middle of that game pixel,
// which maps back onto it: past the letterbox, at the HiDPI scale. Without a
// context or a window it is as given.
NOCTURNE_TEST(a_point_in_the_game_is_the_window_point_that_maps_back_to_it) {
    int x = -1, y = -1;
    fresh();
    nocturne_gl_logical_to_window(100, 50, &x, &y);
    CHECK_EQ(x, 100);
    CHECK_EQ(y, 50);

    up();
    nocturne_gl_set_logical_size(640, 480);
    stand.window_width = 960;
    stand.window_height = 540;
    stand.drawable_width = 1920;
    stand.drawable_height = 1080;
    const int points[][2] = {{320, 240}, {0, 0}, {639, 479}, {317, 101}};
    for (const auto &p : points) {
        nocturne_gl_logical_to_window(p[0], p[1], &x, &y);
        int back_x = -1, back_y = -1;
        nocturne_gl_window_to_logical(x, y, &back_x, &back_y);
        CHECK_EQ(back_x, p[0]);
        CHECK_EQ(back_y, p[1]);
    }
    nocturne_gl_logical_to_window(320, 240, &x, &y); // the middle
    CHECK_EQ(x, 480);
    CHECK_EQ(y, 270);

    // With no game size set, the drawable is the game.
    nocturne_gl_set_logical_size(0, 0);
    nocturne_gl_logical_to_window(960, 540, &x, &y);
    CHECK_EQ(x, 480);
    CHECK_EQ(y, 270);

    for (int empty = 0; empty < 4; ++empty) {
        stand.window_width = empty == 0 ? 0 : 960;
        stand.window_height = empty == 1 ? 0 : 540;
        stand.drawable_width = empty == 2 ? 0 : 1920;
        stand.drawable_height = empty == 3 ? 0 : 1080;
        nocturne_gl_logical_to_window(7, 9, &x, &y);
        CHECK_EQ(x, 7);
        CHECK_EQ(y, 9);
    }
}

// -----------------------------------------------------------------------------
// The upscaler
// -----------------------------------------------------------------------------
//
// Last, since the choice is read once and kept: everything above presents
// through the standard filter, as the ini it finds names none.

// Under FSR a frame that is enlarged, in either direction, is drawn through
// FSR: sampled linear even at a whole multiple, told the frame's size and the
// sharpness. One shown at its own size or smaller takes the standard path. The
// other filters are reached the same way; xBR's own sampling is below.
NOCTURNE_TEST(under_fsr_an_enlarged_frame_is_drawn_through_fsr) {
    std::error_code ec;
    const std::filesystem::path dir =
        std::filesystem::temp_directory_path(ec) / "nocturne_gl_present_test";
    std::filesystem::remove_all(dir, ec);
    std::filesystem::create_directories(dir, ec);
    std::filesystem::current_path(dir, ec);

    gl_recorder::State &s = up();
    CHECK_EQ(nocturne_upscaler_cycle(1), NOCTURNE_UPSCALER_NEAREST);
    CHECK_EQ(nocturne_upscaler_cycle(1), NOCTURNE_UPSCALER_SMOOTH);
    CHECK_EQ(nocturne_upscaler_cycle(1), NOCTURNE_UPSCALER_FSR);
    nocturne_gl_set_logical_size(640, 480);
    stand.drawable_width = 1280;
    stand.drawable_height = 960;
    present(640, 480);
    CHECK_EQ(s.count("Uniform2f"), 1);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("Uniform2f")].b, 640u);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("Uniform2f")].c, 480u);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("Uniform1f")].b, 500u); // 50%
    CHECK_EQ(last_min_filter(s), (unsigned)GL_LINEAR);

    // A frame shorter than the game's picture is enlarged in height alone.
    stand.drawable_width = 640;
    stand.drawable_height = 480;
    present(640, 400);
    CHECK_EQ(s.count("Uniform2f"), 2);

    // At its own size, or shrunk, the standard path.
    present(640, 480);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_NEAREST);
    stand.drawable_width = 320;
    stand.drawable_height = 240;
    present(640, 480);
    CHECK_EQ(s.count("Uniform2f"), 2);

    // The scene the renderer drew, bottom-up.
    nocturne_gl_scene_target_bind(320, 240);
    stand.drawable_width = 1280;
    stand.drawable_height = 960;
    nocturne_gl_present_scene();
    CHECK_EQ(s.count("Uniform2f"), 3);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("DrawArrays")].b, 4u);
}

// xBR reads its frame unfiltered, so it is set to nearest even where the
// standard path would blend.
NOCTURNE_TEST(xbr_reads_its_frame_unfiltered) {
    gl_recorder::State &s = up();
    CHECK_EQ(nocturne_upscaler_cycle(-1), NOCTURNE_UPSCALER_SMOOTH);
    CHECK_EQ(nocturne_upscaler_cycle(-1), NOCTURNE_UPSCALER_NEAREST);
    CHECK_EQ(nocturne_upscaler_cycle(-1), NOCTURNE_UPSCALER_STANDARD);
    CHECK_EQ(nocturne_upscaler_cycle(-1), NOCTURNE_UPSCALER_XBR);
    nocturne_gl_set_logical_size(640, 480);
    stand.drawable_width = 1000;
    stand.drawable_height = 750;
    present(640, 480);
    CHECK_EQ(s.count("Uniform2f"), 1);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_NEAREST);
}

// When the upscaler cannot be had the frame is drawn the standard way, filter
// and all.
NOCTURNE_TEST(without_its_upscaler_a_frame_takes_the_standard_path) {
    gl_recorder::State &s = up();
    gl.Uniform2f = nullptr;
    nocturne_gl_set_logical_size(640, 480);
    stand.drawable_width = 1280;
    stand.drawable_height = 960;
    present(640, 480);
    CHECK_EQ(stand.swaps, 1);
    CHECK_EQ(s.count("DrawArrays"), 1);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_NEAREST);
}

// Nearest is nearest even at a fractional scale, and Smooth bilinear even at a
// whole multiple; neither has a program.
NOCTURNE_TEST(nearest_and_smooth_are_one_filter_at_any_scale) {
    gl_recorder::State &s = up();
    CHECK_EQ(nocturne_upscaler_cycle(1), NOCTURNE_UPSCALER_STANDARD);
    CHECK_EQ(nocturne_upscaler_cycle(1), NOCTURNE_UPSCALER_NEAREST);
    nocturne_gl_set_logical_size(640, 480);
    stand.drawable_width = 1000;
    stand.drawable_height = 750;
    present(640, 480);
    CHECK_EQ(s.count("Uniform2f"), 0);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_NEAREST);

    CHECK_EQ(nocturne_upscaler_cycle(1), NOCTURNE_UPSCALER_SMOOTH);
    stand.drawable_width = 1280;
    stand.drawable_height = 960;
    present(640, 480);
    CHECK_EQ(s.count("Uniform2f"), 0);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_LINEAR);
    CHECK_EQ(nocturne_upscaler_cycle(-1), NOCTURNE_UPSCALER_NEAREST);
    CHECK_EQ(nocturne_upscaler_cycle(-1), NOCTURNE_UPSCALER_STANDARD);
}

// -----------------------------------------------------------------------------
// Anti-aliasing the scene
// -----------------------------------------------------------------------------
//
// Last, as the upscaler is, since the choice is read once and kept.

// Off, as the ini names nothing, the scene is left as it is; FXAA with no
// context or no scene target leaves nothing to work on.
NOCTURNE_TEST(a_scene_is_antialiased_only_when_asked_and_there_is_one) {
    fresh();
    CHECK_EQ(nocturne_gl_scene_antialias(), 0);
    gl_recorder::State &s = up_with_target(1280, 720);
    CHECK_EQ(nocturne_gl_scene_antialias(), 0);
    CHECK_EQ((int)s_blits.size(), 0);
    CHECK_EQ(s.count("DrawArrays"), 0);

    CHECK_EQ(nocturne_antialias_cycle(1), NOCTURNE_ANTIALIAS_FXAA);
    up();
    CHECK_EQ(nocturne_gl_scene_antialias(), 0);
    CHECK_EQ(s.count("DrawArrays"), 0);
}

// Under FXAA the scene is copied whole and drawn back over its target through
// the pass, bottom-up and bilinear at the target's size, with nothing the
// renderer had on in the way; what it had is put back after, the target bound.
NOCTURNE_TEST(fxaa_copies_the_scene_and_draws_it_back_through_its_pass) {
    gl_recorder::State &s = up_with_target(1280, 720);
    const unsigned fbo = nocturne_gl_scene_fbo();
    gl.Enable(GL_SCISSOR_TEST);
    gl.Enable(GL_DEPTH_TEST);
    gl.Enable(GL_BLEND);
    gl.Enable(GL_CULL_FACE);
    gl.DepthMask(GL_FALSE);
    gl.Viewport(10, 20, 30, 40);
    s.calls.clear();
    CHECK_EQ(nocturne_gl_scene_antialias(), 1);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("DepthMask")].a, (unsigned)GL_FALSE);
    CHECK_EQ((int)s_blits.size(), 1);
    CHECK_EQ(s_blits[0].src[2], 1280);
    CHECK_EQ(s_blits[0].dst[3], 720);
    CHECK_EQ(s_blits[0].filter, (GLenum)GL_NEAREST);
    CHECK_EQ(s.count("DrawArrays"), 1);
    const gl_recorder::Call &draw = s.calls[(size_t)s.index_of_last("DrawArrays")];
    CHECK_EQ(draw.b, 4u); // bottom-up
    CHECK_EQ(draw.depth_test, 0);
    CHECK_EQ(draw.blend, 0);
    CHECK_EQ(last_min_filter(s), (unsigned)GL_LINEAR);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("Uniform2f")].b, 1280u);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("Uniform2f")].c, 720u);
    const Viewport pass = quad_viewport(s);
    CHECK_EQ(pass.w, 1280u);
    CHECK_EQ(pass.h, 720u);
    const Viewport after = last_viewport(s);
    CHECK_EQ(after.w, 30u);
    CHECK_EQ(after.x, 10u);
    CHECK_EQ(s.scissor, 1);
    CHECK_EQ(s.depth_test, 1);
    CHECK_EQ(s.blend, 1);
    CHECK_EQ(s.cull, 1);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("BindFramebuffer")].a, fbo);
}

// A copy the driver will not complete, or a pass that cannot be built, leaves
// the scene as it was, the target bound.
NOCTURNE_TEST(fxaa_without_a_copy_or_its_pass_changes_nothing) {
    gl_recorder::State &s = up_with_target(1280, 720);
    const unsigned fbo = nocturne_gl_scene_fbo();
    gl.CheckFramebufferStatus = incomplete;
    CHECK_EQ(nocturne_gl_scene_antialias(), 0);
    CHECK_EQ((int)s_blits.size(), 0);
    CHECK_EQ(s.count("DrawArrays"), 0);
    CHECK_EQ(s.calls[(size_t)s.index_of_last("BindFramebuffer")].a, fbo);

    gl_recorder::State &t = up_with_target(1280, 720);
    gl.Uniform2f = nullptr;
    CHECK_EQ(nocturne_gl_scene_antialias(), 0);
    CHECK_EQ(t.count("DrawArrays"), 0);
    CHECK_EQ(t.calls[(size_t)t.index_of_last("BindFramebuffer")].a, nocturne_gl_scene_fbo());
}

NOCTURNE_TEST_MAIN()
