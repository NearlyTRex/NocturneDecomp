// =============================================================================
// GL PRESENT — OpenGL context ownership and the 2D framebuffer blit
// =============================================================================
//
// See gl_present.h for why the context lives here rather than inside an
// SDL_Renderer.

#include "gl/gl_present.h"

#include "core/debug_log.h"
#include "gl/gl_version.h"
#include "shim_config.h"

#include <SDL.h>

#if NOCTURNE_GL_PRESENT

#include "game/screenshot.h"
#include "gl/antialias.h"
#include "gl/display_settings.h"
#include "gl/frame_limit.h"
#include "gl/gl_api.h"
#include "gl/gl_blit.h"
#include "gl/gl_pixels.h"
#include "gl/upscale_shaders.h"
#include "gl/upscaler.h"

#include <cmath>
#include <stdlib.h>
#include <string.h>

// The process-wide window, created by the CreateWindowExA shim (user32.cpp).
extern SDL_Window *g_sdlWindow;

namespace {

// Outside the state below, which a shutdown resets: a reader takes differences.
Uint64 s_swap_ticks = 0;

struct GLPresentState {
    SDL_Window *window = nullptr;
    SDL_GLContext context = nullptr;
    GLuint framebuffer_texture = 0;
    int texture_width = 0;
    int texture_height = 0;
    GLenum texture_format = 0; // GL_RGB / GL_BGRA
    GLenum texture_type = 0;   // GL_UNSIGNED_BYTE / GL_UNSIGNED_SHORT_5_6_5
    int logical_width = 0;
    int logical_height = 0;
    bool active = false;
    int vsync = -1; // the [Graphics] vsync the swap interval was last set for

    // Scene target. A DirectDraw back buffer and its Z buffer are persistent
    // memory that the renderer DLL clears only when it chooses; GL's default
    // framebuffer loses both on every SwapWindow. Everything the DLL draws goes
    // here instead, and this is blitted to the window at present time.
    GLuint scene_fbo = 0;
    GLuint scene_color = 0;
    GLuint scene_depth = 0;
    int scene_width = 0;
    int scene_height = 0;

    // A colour-only copy of the scene target, for reframing it in place: a blit
    // cannot read and write overlapping parts of one framebuffer.
    GLuint scratch_fbo = 0;
    GLuint scratch_color = 0;
    int scratch_width = 0;
    int scratch_height = 0;
};

GLPresentState g_gl;

// Adaptive vsync where available, plain vsync otherwise, or none, as
// [Graphics] vsync says; asked each swap, so the Options line takes at once.
void apply_vsync() {
    const int vsync = nocturne_vsync_get();
    if (vsync == g_gl.vsync)
        return;
    g_gl.vsync = vsync;
    if (vsync == 0)
        SDL_GL_SetSwapInterval(0);
    else if (SDL_GL_SetSwapInterval(-1) != 0)
        SDL_GL_SetSwapInterval(1);
}

// Leading "major.minor" of GL_VERSION, cached at context creation. Empty until
// then, and read by nocturne_gl_version_short() for the 3D API menu line.
char g_gl_version_short[16] = "";

// Binds `texture` and fully re-specifies its sampling state. The renderer DLL's
// D3DTSS_MINFILTER/MIPFILTER handling calls glTexParameteri against whatever
// texture happens to be bound, and the frame textures stay bound between
// frames. A mipmap MIN_FILTER on a texture with no mipmap chain makes it
// *incomplete*, and GL then behaves as if texturing were disabled — the quad
// comes out in the primary colour (white). Filters are cheap; do not rely on
// them surviving a frame of someone else's state changes.
void set_sampling(GLuint texture, GLint filter) {
    gl.BindTexture(GL_TEXTURE_2D, texture);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

// (Re)allocate the streaming texture when the resolution or format changes.
// GL_NEAREST keeps the integer up-scale crisp, matching SDL_RenderSetIntegerScale.
bool ensure_texture(int width, int height, GLenum format, GLenum type) {
    if (g_gl.framebuffer_texture != 0 && g_gl.texture_width == width &&
        g_gl.texture_height == height && g_gl.texture_format == format &&
        g_gl.texture_type == type) {
        return true;
    }

    if (g_gl.framebuffer_texture == 0) {
        gl.GenTextures(1, &g_gl.framebuffer_texture);
        if (g_gl.framebuffer_texture == 0)
            return false;
    }

    set_sampling(g_gl.framebuffer_texture, GL_NEAREST);
    gl.TexImage2D(GL_TEXTURE_2D, 0, NOCTURNE_GL_INTERNAL_FOR(format), width, height, 0, format,
                  type, nullptr);

    g_gl.texture_width = width;
    g_gl.texture_height = height;
    g_gl.texture_format = format;
    g_gl.texture_type = type;
    return true;
}

// Largest scale of the logical size that fits the drawable, aspect preserved
// and centered — the letterbox SDL_RenderSetLogicalSize produced.
//
// The scale is fractional, not whole-number. Integer-only scaling is the
// crisper choice when the window is a whole multiple of the game resolution,
// but it wastes most of the screen as soon as it is not: 640x480 inside a
// 1920x1080 fullscreen drawable clamps to 2x = 1280x960, leaving thick bars on
// every side, and 640x480 inside an 800x600 window clamps to 1x — the same
// picture it started at, just with a bigger black border. Since the window can
// now be any size (fullscreen, borderless, or a resolution the user picked),
// filling it matters more than exact pixel multiples.
//
// The logical size is never empty: it is the frame's own, or the drawable's,
// when none is set. Then a drawable of a pixel or more gives a quad of a pixel
// or more, since the smaller of the two scales keeps both sides at least 1.
void compute_viewport(int drawable_w, int drawable_h, int logical_w, int logical_h, int *out_x,
                      int *out_y, int *out_w, int *out_h) {
    double scale_x = (double)drawable_w / (double)logical_w;
    double scale_y = (double)drawable_h / (double)logical_h;
    double scale = (scale_x < scale_y) ? scale_x : scale_y;
    // Deliberately NOT clamped to >= 1 here. The window can now be smaller
    // than the render (picking 512x384 while the menu still renders at
    // 640x480), and forcing 1:1 in that case shows the middle of the frame
    // with everything past the window edge cut off, rather than the whole
    // frame shrunk to fit. A drawable of nothing, as a minimised window has,
    // presents at 1:1 into it.
    if (scale <= 0.0)
        scale = 1.0;
    *out_w = (int)std::lround(logical_w * scale);
    *out_h = (int)std::lround(logical_h * scale);
    *out_x = (drawable_w - *out_w) / 2;
    *out_y = (drawable_h - *out_h) / 2;
}

// 1 when the presented quad is an exact whole multiple of the logical size, so
// the caller can keep GL_NEAREST (crisp, no resampling). At a fractional scale
// nearest-neighbour makes pixel sizes visibly uneven, so linear is the better
// pick there.
int viewport_is_integer_scale(int vp_w, int logical_w) {
    return vp_w % logical_w == 0;
}

// The leading "major.minor" of GL_VERSION, which an ES context prefixes with
// "OpenGL ES ".
void cache_version_short(const char *ver) {
    g_gl_version_short[0] = '\0';
    if (ver == nullptr)
        return;
    static const char kEsPrefix[] = "OpenGL ES ";
    if (strncmp(ver, kEsPrefix, sizeof(kEsPrefix) - 1) == 0)
        ver += sizeof(kEsPrefix) - 1;
    size_t n = 0;
    while (ver[n] != '\0' && n + 1 < sizeof(g_gl_version_short) &&
           (ver[n] == '.' || (ver[n] >= '0' && ver[n] <= '9'))) {
        ++n;
    }
    // Keep only major.minor: GL_VERSION is "4.6.0 NVIDIA 595.84" and the
    // trailing ".0" and driver build add nothing here.
    size_t dots = 0, cut = n;
    for (size_t i = 0; i < n; ++i) {
        if (ver[i] == '.' && ++dots == 2) {
            cut = i;
            break;
        }
    }
    memcpy(g_gl_version_short, ver, cut);
    g_gl_version_short[cut] = '\0';
}

} // namespace

// Always given the game's one window: ddraw's SetDisplayMode and ensure_active
// both pass it. So a context that is up is up on it.
extern "C" int nocturne_gl_init(SDL_Window *window) {
    if (g_gl.active) {
        return 1;
    }

    // Core profile, 3.3: every draw this build makes goes through a program of
    // its own, so the fixed-function half of a compatibility context has no
    // caller. 3.3 is the floor the renderer needs — GLSL 150, vertex array
    // objects, instanced-free indexed drawing — and asking for exactly it keeps
    // the driver from handing back something older on a machine that could do
    // better.
#if NOCTURNE_GLES
    // ES 3.0 is the same feature floor: GLSL ES 300, vertex array objects,
    // framebuffer blits (gl/gl_api.h).
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#else
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
#endif
#if defined(__APPLE__) && !NOCTURNE_GLES
    // macOS hands out a core profile only to a forward-compatible request, and
    // answers 3.3 with its 4.1 context.
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
#endif
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    g_gl.context = SDL_GL_CreateContext(window);
    if (g_gl.context == nullptr) {
        DLOG("render", "gl_present: SDL_GL_CreateContext failed: %s", SDL_GetError());
        return 0;
    }
    if (SDL_GL_MakeCurrent(window, g_gl.context) != 0) {
        DLOG("render", "gl_present: SDL_GL_MakeCurrent failed: %s", SDL_GetError());
        SDL_GL_DeleteContext(g_gl.context);
        g_gl.context = nullptr;
        return 0;
    }

    // Entry points resolve only once a context is current.
    if (!nocturne_gl_load_api()) {
        SDL_GL_DeleteContext(g_gl.context);
        g_gl.context = nullptr;
        return 0;
    }

    g_gl.vsync = -1;
    apply_vsync();

    g_gl.window = window;
    g_gl.active = true;

    // Cache the leading "major.minor" for the Graphics Options 3D API line.
    // Captured here rather than queried on demand because the menu can be drawn
    // with no context current, and glGetString would then return null.
    cache_version_short((const char *)gl.GetString(GL_VERSION));

    DLOG("render", "gl_present: context up — GL_VERSION=%s GL_RENDERER=%s",
         (const char *)gl.GetString(GL_VERSION), (const char *)gl.GetString(GL_RENDERER));
    return 1;
}

extern "C" const char *nocturne_gl_version_short(void) {
    return g_gl_version_short;
}

extern "C" int nocturne_gl_is_active(void) {
    return g_gl.active ? 1 : 0;
}

// Create (or resize) the persistent scene target and make it current. Returns 0
// if the driver will not complete one, in which case callers keep using the
// default framebuffer and the old non-persistent behaviour. The framebuffer
// entry points are ones gl_api requires, so an active context has them.
extern "C" int nocturne_gl_scene_target_bind(int width, int height) {
    if (!g_gl.active || width <= 0 || height <= 0)
        return 0;

    if (g_gl.scene_fbo != 0 && g_gl.scene_width == width && g_gl.scene_height == height) {
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
        return 1;
    }

    if (g_gl.scene_fbo != 0) {
        gl.DeleteFramebuffers(1, &g_gl.scene_fbo);
        gl.DeleteTextures(1, &g_gl.scene_color);
        gl.DeleteRenderbuffers(1, &g_gl.scene_depth);
        g_gl.scene_fbo = g_gl.scene_color = g_gl.scene_depth = 0;
    }

    gl.GenTextures(1, &g_gl.scene_color);
    gl.BindTexture(GL_TEXTURE_2D, g_gl.scene_color);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
#if NOCTURNE_GLES
    // Rendered to, never uploaded to, so the format has no pixels to describe;
    // RGBA8 is the one ES guarantees is renderable, and a BGRA texture is not.
    gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
#else
    gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_BGRA, GL_UNSIGNED_BYTE, nullptr);
#endif

    gl.GenRenderbuffers(1, &g_gl.scene_depth);
    gl.BindRenderbuffer(GL_RENDERBUFFER, g_gl.scene_depth);
    gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
    gl.BindRenderbuffer(GL_RENDERBUFFER, 0);

    gl.GenFramebuffers(1, &g_gl.scene_fbo);
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_gl.scene_color,
                            0);
    gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER,
                               g_gl.scene_depth);

    if (gl.CheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        DLOG("render", "gl_present: scene FBO incomplete (%dx%d) — falling back", width, height);
        gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
        gl.DeleteFramebuffers(1, &g_gl.scene_fbo);
        gl.DeleteTextures(1, &g_gl.scene_color);
        gl.DeleteRenderbuffers(1, &g_gl.scene_depth);
        g_gl.scene_fbo = g_gl.scene_color = g_gl.scene_depth = 0;
        return 0;
    }

    g_gl.scene_width = width;
    g_gl.scene_height = height;
    // Start from a known state; from here on the contents persist exactly like
    // DirectDraw surface memory, cleared only when the DLL asks.
    gl.Viewport(0, 0, width, height);
    gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gl.ClearDepth(1.0);
    gl.DepthMask(GL_TRUE);
    gl.Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    DLOG("render", "gl_present: scene FBO %dx%d ready", width, height);
    return 1;
}

extern "C" int nocturne_gl_scene_target_active(void) {
    return (g_gl.active && g_gl.scene_fbo != 0) ? 1 : 0;
}

namespace {

void drop_scratch() {
    gl.DeleteFramebuffers(1, &g_gl.scratch_fbo);
    gl.DeleteTextures(1, &g_gl.scratch_color);
    g_gl.scratch_fbo = g_gl.scratch_color = 0;
    g_gl.scratch_width = g_gl.scratch_height = 0;
}

// The scratch copy at the scene target's size, made or remade as that moves.
// Leaves the scratch bound; 0 when the driver will not complete one.
bool ensure_scratch() {
    if (g_gl.scratch_fbo != 0 && g_gl.scratch_width == g_gl.scene_width &&
        g_gl.scratch_height == g_gl.scene_height) {
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scratch_fbo);
        return true;
    }
    if (g_gl.scratch_fbo != 0)
        drop_scratch();
    gl.GenTextures(1, &g_gl.scratch_color);
    set_sampling(g_gl.scratch_color, GL_NEAREST);
#if NOCTURNE_GLES
    gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_gl.scene_width, g_gl.scene_height, 0, GL_RGBA,
                  GL_UNSIGNED_BYTE, nullptr);
#else
    gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_gl.scene_width, g_gl.scene_height, 0, GL_BGRA,
                  GL_UNSIGNED_BYTE, nullptr);
#endif
    gl.GenFramebuffers(1, &g_gl.scratch_fbo);
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scratch_fbo);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_gl.scratch_color,
                            0);
    if (gl.CheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        DLOG("render", "gl_present: reframe copy incomplete (%dx%d)", g_gl.scene_width,
             g_gl.scene_height);
        drop_scratch();
        return false;
    }
    g_gl.scratch_width = g_gl.scene_width;
    g_gl.scratch_height = g_gl.scene_height;
    return true;
}

} // namespace

extern "C" int nocturne_gl_scene_reframe(int src_x, int src_y, int src_w, int src_h, int dst_x,
                                         int dst_y, int dst_w, int dst_h) {
    if (!g_gl.active || g_gl.scene_fbo == 0)
        return 0;
    // A blit is clipped by the scissor; the renderer may have left one on.
    GLint prev_scissor = 0;
    gl.GetIntegerv(GL_SCISSOR_TEST, &prev_scissor);
    gl.Disable(GL_SCISSOR_TEST);

    const int width = g_gl.scene_width;
    const int height = g_gl.scene_height;
    const bool copied = ensure_scratch();
    if (copied) {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_gl.scene_fbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_gl.scratch_fbo);
        gl.BlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT,
                           GL_NEAREST);

        // What the region leaves uncovered is black.
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
        gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        gl.Clear(GL_COLOR_BUFFER_BIT);

        // The rectangles count rows from the top; the target's rows run from the
        // bottom, as a render target's do.
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_gl.scratch_fbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_gl.scene_fbo);
        gl.BlitFramebuffer(src_x, height - (src_y + src_h), src_x + src_w, height - src_y, dst_x,
                           height - (dst_y + dst_h), dst_x + dst_w, height - dst_y,
                           GL_COLOR_BUFFER_BIT, GL_LINEAR);
    }
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
    if (prev_scissor)
        gl.Enable(GL_SCISSOR_TEST);
    return copied ? 1 : 0;
}

extern "C" int nocturne_gl_scene_antialias(void) {
    const int mode = nocturne_antialias_get();
    if (!g_gl.active || g_gl.scene_fbo == 0 || mode == NOCTURNE_ANTIALIAS_OFF)
        return 0;
    // Mid-frame, as the seed is: anything left changed lands on the renderer's
    // next draw, so what this changes is read first and put back.
    GLint prev_depth_test = 0, prev_depth_mask = 0, prev_blend = 0;
    GLint prev_cull = 0, prev_scissor = 0, prev_texture = 0;
    GLint prev_viewport[4] = {0, 0, 0, 0};
    gl.GetIntegerv(GL_DEPTH_TEST, &prev_depth_test);
    gl.GetIntegerv(GL_DEPTH_WRITEMASK, &prev_depth_mask);
    gl.GetIntegerv(GL_BLEND, &prev_blend);
    gl.GetIntegerv(GL_CULL_FACE, &prev_cull);
    gl.GetIntegerv(GL_SCISSOR_TEST, &prev_scissor);
    gl.GetIntegerv(GL_TEXTURE_BINDING_2D, &prev_texture);
    gl.GetIntegerv(GL_VIEWPORT, prev_viewport);
    gl.Disable(GL_SCISSOR_TEST);

    const int width = g_gl.scene_width;
    const int height = g_gl.scene_height;
    int drawn = 0;
    if (ensure_scratch()) {
        // The pass reads the scene from the copy and writes it back over the
        // target, both render targets, so the quad samples bottom-up.
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_gl.scene_fbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_gl.scratch_fbo);
        gl.BlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT,
                           GL_NEAREST);
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
        gl.Viewport(0, 0, width, height);
        gl.Disable(GL_DEPTH_TEST);
        gl.DepthMask(GL_FALSE);
        gl.Disable(GL_BLEND);
        gl.Disable(GL_CULL_FACE);
        set_sampling(g_gl.scratch_color, GL_LINEAR);
        // A pass that cannot be built is logged once, by gl_blit, and draws
        // nothing; the copy only read the scene, so it is left as it was.
        drawn = nocturne_gl_blit_quad_antialiased(mode, g_gl.scratch_color, 1, width, height);
        if (prev_depth_test)
            gl.Enable(GL_DEPTH_TEST);
        if (prev_blend)
            gl.Enable(GL_BLEND);
        if (prev_cull)
            gl.Enable(GL_CULL_FACE);
        gl.DepthMask(prev_depth_mask ? GL_TRUE : GL_FALSE);
    }
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
    gl.BindTexture(GL_TEXTURE_2D, (GLuint)prev_texture);
    gl.Viewport(prev_viewport[0], prev_viewport[1], prev_viewport[2], prev_viewport[3]);
    if (prev_scissor)
        gl.Enable(GL_SCISSOR_TEST);
    return drawn;
}

extern "C" unsigned int nocturne_gl_scene_fbo(void) {
    return (g_gl.active) ? (unsigned int)g_gl.scene_fbo : 0u;
}

extern "C" int nocturne_gl_ensure_active(void) {
    // The renderer DLL's APIDLLinit runs during startup, well before the engine
    // sets a display mode — so the context ddraw.cpp's SetDisplayMode would have
    // created does not exist yet, and every DirectDrawCreate in the DLL fails.
    // On Windows that ordering is fine: DirectDraw is available from process
    // start. Here the GL context IS our DirectDraw, so bring it up on first use.
    //
    // The window is already up by then (nocedit creates it before loading the
    // renderer), and the HWND the engine passes around IS the SDL_Window, so
    // there is exactly one window to attach to.
    if (g_gl.active)
        return 1;
    if (g_sdlWindow == nullptr)
        return 0;
    return nocturne_gl_init(g_sdlWindow);
}

extern "C" void nocturne_gl_set_logical_size(int width, int height) {
    g_gl.logical_width = width;
    g_gl.logical_height = height;
}

namespace {

// Uploads a CPU image into the frame texture. Its pitch is not necessarily
// width*bytes-per-pixel, so GL is told the real stride rather than the rows
// being repacked on the CPU.
void upload_frame(const void *pixels, int width, int height, int pitch, int bpp, GLenum format,
                  GLenum type) {
    const int bytes_per_pixel = bpp / 8;
    gl.PixelStorei(GL_UNPACK_ALIGNMENT, 1);
    gl.PixelStorei(GL_UNPACK_ROW_LENGTH, (pitch > 0) ? pitch / bytes_per_pixel : width);
    gl.BindTexture(GL_TEXTURE_2D, g_gl.framebuffer_texture);
    gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, format, type, pixels);
    gl.PixelStorei(GL_UNPACK_ROW_LENGTH, 0);
}

// Back to the persistent scene target, when there is one, for the next
// frame's 3D.
void restore_scene_target() {
    if (g_gl.scene_fbo != 0) {
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
        gl.Viewport(0, 0, g_gl.scene_width, g_gl.scene_height);
    }
}

// Draws `texture` to the WINDOW, letterboxed to the logical size (or, with no
// logical size set, `fallback_w` x `fallback_h`), swaps, and goes back to the
// scene target. `flipped` samples it bottom-up, as a render target is drawn;
// `own_shape` letterboxes it to its own size instead of the logical one.
void present_to_window(GLuint texture, int fallback_w, int fallback_h, bool flipped,
                       bool own_shape) {
    // When a scene FBO is in use it is still bound at this point (the DLL
    // renders into it), so switch to the default framebuffer for the blit.
    if (g_gl.scene_fbo != 0) {
        gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    int drawable_w = 0, drawable_h = 0;
    SDL_GL_GetDrawableSize(g_gl.window, &drawable_w, &drawable_h);

    const int set_w = own_shape ? 0 : g_gl.logical_width;
    const int set_h = own_shape ? 0 : g_gl.logical_height;
    const int logical_w = (set_w > 0) ? set_w : fallback_w;
    const int logical_h = (set_h > 0) ? set_h : fallback_h;
    int vp_x = 0, vp_y = 0, vp_w = 0, vp_h = 0;
    compute_viewport(drawable_w, drawable_h, logical_w, logical_h, &vp_x, &vp_y, &vp_w, &vp_h);

    // Letterbox bars stay black; the quad covers the rest.
    gl.Viewport(0, 0, drawable_w, drawable_h);
    gl.Disable(GL_SCISSOR_TEST);
    gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gl.Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    gl.Viewport(vp_x, vp_y, vp_w, vp_h);

    // An opaque full-frame blit: no depth, no blend, no culling.
    gl.Disable(GL_DEPTH_TEST);
    gl.Disable(GL_BLEND);
    gl.Disable(GL_CULL_FACE);
    // Standard: nearest keeps whole-multiple scaling crisp; at a fractional
    // scale it makes pixel sizes visibly uneven (some source pixels land on 1
    // screen pixel, their neighbours on 2), so blend instead. Nearest and Smooth
    // take one or the other at any scale.
    const int upscaler = nocturne_upscaler_get();
    GLint standard_filter = viewport_is_integer_scale(vp_w, logical_w) ? GL_NEAREST : GL_LINEAR;
    if (upscaler == NOCTURNE_UPSCALER_NEAREST)
        standard_filter = GL_NEAREST;
    if (upscaler == NOCTURNE_UPSCALER_SMOOTH)
        standard_filter = GL_LINEAR;

    // An upscaler only enlarges: the texture is `fallback_w` x `fallback_h`, and
    // a picture shown at that size or smaller takes the standard filter. Each
    // reads the texture filtered as it asks; one that cannot be had puts the
    // standard filter back.
    int drawn = 0;
    if (nocturne_upscale_fragment_source(upscaler) != nullptr &&
        (vp_w > fallback_w || vp_h > fallback_h)) {
        set_sampling(texture, nocturne_upscale_wants_nearest(upscaler) ? GL_NEAREST : GL_LINEAR);
        drawn = nocturne_gl_blit_quad_upscaled(
            upscaler, texture, flipped ? 1 : 0, fallback_w, fallback_h,
            (float)nocturne_upscaler_sharpness_get() / (float)NOCTURNE_UPSCALER_SHARPNESS_MAX);
    }

    // Every frame reaches the screen through this one quad — software mode
    // included, since nothing else draws there. A failure here is a black window
    // and it says so, rather than being carried by a second path that would hide
    // a program that stopped building.
    if (!drawn) {
        set_sampling(texture, standard_filter);
        drawn = flipped ? nocturne_gl_blit_quad_flipped(texture) : nocturne_gl_blit_quad(texture);
    }
    if (!drawn) {
        DLOG_RL("render", 1, 600, "gl_present: present quad unavailable — frame not drawn");
    }

#if !NOCTURNE_AUTHENTIC_HOTKEYS
    nocturne_screenshot_on_present();
#endif
    apply_vsync();
    nocturne_frame_limit_wait();
    const Uint64 swap_start = SDL_GetPerformanceCounter();
    SDL_GL_SwapWindow(g_gl.window);
    s_swap_ticks += SDL_GetPerformanceCounter() - swap_start;
    restore_scene_target();
}

void present_frame(const void *pixels, int width, int height, int pitch, int bpp, bool own_shape) {
    if (!g_gl.active || pixels == nullptr || width <= 0 || height <= 0)
        return;

    GLenum format = 0, type = 0;
    if (!nocturne_gl_format_for_bpp(bpp, &format, &type)) {
        DLOG_RL("render", 4, 300, "gl_present: unsupported bpp=%d", bpp);
        return;
    }
    if (!ensure_texture(width, height, format, type))
        return;

    upload_frame(pixels, width, height, pitch, bpp, format, type);
    present_to_window(g_gl.framebuffer_texture, width, height, false, own_shape);
}

} // namespace

extern "C" void nocturne_gl_present_framebuffer(const void *pixels, int width, int height,
                                                int pitch, int bpp) {
    present_frame(pixels, width, height, pitch, bpp, false);
}

extern "C" void nocturne_gl_present_picture(const void *pixels, int width, int height, int pitch,
                                            int bpp) {
    present_frame(pixels, width, height, pitch, bpp, true);
}

extern "C" void nocturne_gl_scene_upload(const void *pixels, int width, int height, int pitch,
                                         int bpp) {
    if (!g_gl.active || g_gl.scene_fbo == 0)
        return;
    if (pixels == nullptr || width <= 0 || height <= 0)
        return;

    GLenum format = 0, type = 0;
    if (!nocturne_gl_format_for_bpp(bpp, &format, &type)) {
        DLOG_RL("render", 4, 300, "gl_present: scene upload unsupported bpp=%d", bpp);
        return;
    }

    // This runs MID-FRAME: after the engine's CPU write, before the renderer's
    // draws. Unlike the present path, which runs at the frame boundary where the
    // renderer re-states its pipeline anyway, anything left changed here lands
    // directly on the actor draws. So read back exactly what this function is
    // about to change, and put it back at the end — read before the frame
    // texture is made or re-made, which binds it.
    GLint prev_depth_test = 0, prev_depth_mask = 0, prev_blend = 0;
    GLint prev_cull = 0, prev_scissor = 0, prev_texture = 0;
    GLint prev_viewport[4] = {0, 0, 0, 0};
    GLint prev_unpack_alignment = 4;
    gl.GetIntegerv(GL_DEPTH_TEST, &prev_depth_test);
    gl.GetIntegerv(GL_DEPTH_WRITEMASK, &prev_depth_mask);
    gl.GetIntegerv(GL_BLEND, &prev_blend);
    gl.GetIntegerv(GL_CULL_FACE, &prev_cull);
    gl.GetIntegerv(GL_SCISSOR_TEST, &prev_scissor);
    gl.GetIntegerv(GL_TEXTURE_BINDING_2D, &prev_texture);
    gl.GetIntegerv(GL_VIEWPORT, prev_viewport);
    gl.GetIntegerv(GL_UNPACK_ALIGNMENT, &prev_unpack_alignment);

    if (!ensure_texture(width, height, format, type))
        return;
    upload_frame(pixels, width, height, pitch, bpp, format, type);

    gl.BindFramebuffer(GL_FRAMEBUFFER, g_gl.scene_fbo);
    gl.Viewport(0, 0, g_gl.scene_width, g_gl.scene_height);
    gl.Disable(GL_SCISSOR_TEST);

    gl.Disable(GL_DEPTH_TEST);
    gl.DepthMask(GL_FALSE);
    gl.Disable(GL_BLEND);
    gl.Disable(GL_CULL_FACE);

    // Same incomplete-texture trap as the present path (see set_sampling).
    set_sampling(g_gl.framebuffer_texture, GL_NEAREST);

    // Same quad as the present path. gl_blit puts back the program and the
    // vertex array itself — without that, the renderer's very next draw would
    // inherit them.
    if (!nocturne_gl_blit_quad(g_gl.framebuffer_texture)) {
        DLOG_RL("render", 1, 600, "gl_present: scene seed quad unavailable — target not seeded");
    }

    // The scene target stays bound: seeding it is this function's purpose and the
    // renderer's draws follow it there.
    gl.PixelStorei(GL_UNPACK_ALIGNMENT, prev_unpack_alignment);
    gl.BindTexture(GL_TEXTURE_2D, (GLuint)prev_texture);
    gl.Viewport(prev_viewport[0], prev_viewport[1], prev_viewport[2], prev_viewport[3]);
    if (prev_scissor)
        gl.Enable(GL_SCISSOR_TEST);
    else
        gl.Disable(GL_SCISSOR_TEST);
    if (prev_depth_test)
        gl.Enable(GL_DEPTH_TEST);
    else
        gl.Disable(GL_DEPTH_TEST);
    if (prev_blend)
        gl.Enable(GL_BLEND);
    else
        gl.Disable(GL_BLEND);
    if (prev_cull)
        gl.Enable(GL_CULL_FACE);
    else
        gl.Disable(GL_CULL_FACE);
    gl.DepthMask(prev_depth_mask ? GL_TRUE : GL_FALSE);
}

extern "C" void nocturne_gl_present_scene(void) {
    // The colour texture is made and dropped with the framebuffer.
    if (!g_gl.active || g_gl.scene_fbo == 0)
        return;

    // A render target is drawn bottom-up, unlike an uploaded CPU image, so the
    // quad samples it the other way round.
    present_to_window(g_gl.scene_color, g_gl.scene_width, g_gl.scene_height, true, false);
}

extern "C" int nocturne_gl_read_front(unsigned char **out_rgb, int *out_width, int *out_height) {
    if (!g_gl.active)
        return -1;

    int drawable_w = 0, drawable_h = 0;
    SDL_GL_GetDrawableSize(g_gl.window, &drawable_w, &drawable_h);
    if (drawable_w <= 0 || drawable_h <= 0)
        return -1;

    // malloc, since the caller frees it; a frame's worth is not refused.
    const size_t row_bytes = (size_t)drawable_w * 3;
    unsigned char *buf = (unsigned char *)malloc(row_bytes * (size_t)drawable_h);

    // This must read the WINDOW. Between presents the scene FBO is bound, and
    // reading that instead returns the 640x480 scene target padded into a
    // drawable-sized buffer — a dump that looks like the frame squashed into one
    // corner. Bind the default framebuffer for the read and restore after.
    if (g_gl.scene_fbo != 0) {
        gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    // The swap already happened, so the finished frame is in the back buffer we
    // just drew rather than the front one on a double-buffered setup.
    nocturne_gl_read_pixels(GL_BACK, drawable_w, drawable_h, GL_RGB, GL_UNSIGNED_BYTE, buf,
                            (int)row_bytes);

    restore_scene_target();

    // GL's origin is bottom-left; PPM (and every caller here) wants top-down.
    nocturne_gl_flip_rows(buf, (int)row_bytes, drawable_h);

    *out_rgb = buf;
    *out_width = drawable_w;
    *out_height = drawable_h;
    return 0;
}

extern "C" void nocturne_gl_window_to_logical(int window_x, int window_y, int *out_x, int *out_y) {
    *out_x = window_x;
    *out_y = window_y;
    // An active context always has its window.
    if (!g_gl.active)
        return;

    int win_w = 0, win_h = 0, drawable_w = 0, drawable_h = 0;
    SDL_GetWindowSize(g_gl.window, &win_w, &win_h);
    SDL_GL_GetDrawableSize(g_gl.window, &drawable_w, &drawable_h);
    if (win_w <= 0 || win_h <= 0 || drawable_w <= 0 || drawable_h <= 0)
        return;

    const int logical_w = (g_gl.logical_width > 0) ? g_gl.logical_width : drawable_w;
    const int logical_h = (g_gl.logical_height > 0) ? g_gl.logical_height : drawable_h;

    // SDL reports mouse in window units; the viewport is in drawable units, and
    // the two differ under HiDPI.
    const double px = (double)window_x * (double)drawable_w / (double)win_w;
    const double py = (double)window_y * (double)drawable_h / (double)win_h;

    int vp_x = 0, vp_y = 0, vp_w = 0, vp_h = 0;
    compute_viewport(drawable_w, drawable_h, logical_w, logical_h, &vp_x, &vp_y, &vp_w, &vp_h);

    double lx = (px - (double)vp_x) * (double)logical_w / (double)vp_w;
    double ly = (py - (double)vp_y) * (double)logical_h / (double)vp_h;

    // Clamp into the render area so a click on a letterbox bar still resolves to
    // the nearest edge pixel rather than a negative or out-of-range coordinate.
    if (lx < 0.0)
        lx = 0.0;
    if (ly < 0.0)
        ly = 0.0;
    if (lx > (double)(logical_w - 1))
        lx = (double)(logical_w - 1);
    if (ly > (double)(logical_h - 1))
        ly = (double)(logical_h - 1);

    *out_x = (int)lx;
    *out_y = (int)ly;
}

extern "C" void nocturne_gl_logical_to_window(int logical_x, int logical_y, int *out_x,
                                              int *out_y) {
    *out_x = logical_x;
    *out_y = logical_y;
    if (!g_gl.active)
        return;

    int win_w = 0, win_h = 0, drawable_w = 0, drawable_h = 0;
    SDL_GetWindowSize(g_gl.window, &win_w, &win_h);
    SDL_GL_GetDrawableSize(g_gl.window, &drawable_w, &drawable_h);
    if (win_w <= 0 || win_h <= 0 || drawable_w <= 0 || drawable_h <= 0)
        return;

    const int logical_w = (g_gl.logical_width > 0) ? g_gl.logical_width : drawable_w;
    const int logical_h = (g_gl.logical_height > 0) ? g_gl.logical_height : drawable_h;

    int vp_x = 0, vp_y = 0, vp_w = 0, vp_h = 0;
    compute_viewport(drawable_w, drawable_h, logical_w, logical_h, &vp_x, &vp_y, &vp_w, &vp_h);

    // The middle of the game's pixel, so the window point maps back onto it.
    const double px = (double)vp_x + ((double)logical_x + 0.5) * (double)vp_w / (double)logical_w;
    const double py = (double)vp_y + ((double)logical_y + 0.5) * (double)vp_h / (double)logical_h;
    *out_x = (int)(px * (double)win_w / (double)drawable_w);
    *out_y = (int)(py * (double)win_h / (double)drawable_h);
}

// The scene target goes with everything else: its names are the old context's,
// and one left behind would be bound again as if it were the new one's. GL
// ignores the name 0, so what was never made needs no check.
extern "C" void nocturne_gl_shutdown(void) {
    if (!g_gl.active)
        return;
    nocturne_gl_blit_shutdown();
    gl.DeleteTextures(1, &g_gl.framebuffer_texture);
    gl.DeleteFramebuffers(1, &g_gl.scene_fbo);
    gl.DeleteTextures(1, &g_gl.scene_color);
    gl.DeleteRenderbuffers(1, &g_gl.scene_depth);
    drop_scratch();
    SDL_GL_DeleteContext(g_gl.context);
    g_gl = GLPresentState();
    g_gl_version_short[0] = '\0';
}

extern "C" unsigned long long nocturne_gl_swap_ticks(void) {
    return s_swap_ticks;
}

#else // !NOCTURNE_GL_PRESENT

extern "C" int nocturne_gl_init(SDL_Window *w) {
    (void)w;
    return 0;
}
extern "C" int nocturne_gl_is_active(void) {
    return 0;
}
extern "C" int nocturne_gl_scene_target_bind(int w, int h) {
    (void)w;
    (void)h;
    return 0;
}
extern "C" int nocturne_gl_scene_target_active(void) {
    return 0;
}
extern "C" unsigned int nocturne_gl_scene_fbo(void) {
    return 0u;
}
extern "C" int nocturne_gl_ensure_active(void) {
    return 0;
}
extern "C" void nocturne_gl_present_scene(void) {}
extern "C" void nocturne_gl_scene_upload(const void *, int, int, int, int) {}
extern "C" int nocturne_gl_scene_reframe(int, int, int, int, int, int, int, int) {
    return 0;
}
extern "C" int nocturne_gl_scene_antialias(void) {
    return 0;
}
extern "C" void nocturne_gl_set_logical_size(int w, int h) {
    (void)w;
    (void)h;
}
extern "C" void nocturne_gl_present_framebuffer(const void *p, int w, int h, int pitch, int bpp) {
    (void)p;
    (void)w;
    (void)h;
    (void)pitch;
    (void)bpp;
}
extern "C" void nocturne_gl_present_picture(const void *p, int w, int h, int pitch, int bpp) {
    (void)p;
    (void)w;
    (void)h;
    (void)pitch;
    (void)bpp;
}
extern "C" void nocturne_gl_window_to_logical(int wx, int wy, int *ox, int *oy) {
    *ox = wx;
    *oy = wy;
}
extern "C" void nocturne_gl_logical_to_window(int lx, int ly, int *ox, int *oy) {
    *ox = lx;
    *oy = ly;
}
extern "C" int nocturne_gl_read_front(unsigned char **rgb, int *w, int *h) {
    (void)rgb;
    (void)w;
    (void)h;
    return -1;
}
extern "C" void nocturne_gl_shutdown(void) {}
extern "C" unsigned long long nocturne_gl_swap_ticks(void) {
    return 0;
}

#endif // NOCTURNE_GL_PRESENT
