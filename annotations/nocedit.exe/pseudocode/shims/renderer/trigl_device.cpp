// =============================================================================
// TRIGL DEVICE — the frame, and the CPU image the engine shares with it
// =============================================================================
//
// See trigl_device.h.

#include "shim_config.h"

#if NOCTURNE_GL_PRESENT

#include "core/debug_log.h"
#include "gl/gl_api.h"
#include "gl/gl_pixels.h"
#include "gl/gl_present.h"
#include "gl/widescreen.h"
#include "renderer/trigl_batch.h"
#include "renderer/trigl_device.h"
#include "renderer/trigl_gl.h"

#include <string.h>
#include <vector>

namespace {

// The engine composites above 480 lines into a buffer of this size and hands it
// over to be stretched, so it is fixed rather than following the mode.
const int kHoldWidth = 640;
const int kHoldHeight = 480;

// One batch's worth of geometry. Indices are 16-bit, so a batch can address
// 65536 vertices; half of that is well past what any run of polygons sharing a
// state reaches, and costs about a megabyte.
const int kBatchVertices = 32768;
const int kBatchIndices = 98304;

struct Device {
    struct CExternalRendererBridge *bridge = nullptr;

    int width = 0;
    int height = 0;
    int bpp = 0;

    // The CPU mirror of the target, and one pointer per row for the engine to
    // address it by. The engine keeps the pointer array it is given, so it is
    // owned here for the life of the mode. Empty while there is no mode.
    std::vector<unsigned char> image;
    int pitch = 0;
    std::vector<void *> scanlines;

    std::vector<unsigned char> hold;
    int hold_pitch = 0;
    std::vector<void *> hold_lines;

    // The array the engine was handed at setVideoMode2 and goes on addressing
    // the frame through. Locking the hold buffer REPLACES its entries with the
    // hold buffer's rows and unlocking puts the frame's back, which is how the
    // engine composites into one buffer and presents from another without
    // knowing it changed.
    void **engine_scanlines = nullptr;
    int engine_scanline_count = 0;

    bool in_scene = false;
    bool frame_locked = false;
    bool open = false;

    // Whether the target holds anything the CPU image does not. Set by drawing
    // and by a clear; cleared once the two agree again.
    //
    // This decides whether locking reads the target back, and getting it wrong
    // is invisible in one direction and fatal in the other. The engine draws its
    // 2D straight into the CPU image — g_ScreenBufferArray points at it and is
    // never repointed — so a lock that reads back unconditionally erases
    // whatever was drawn since the last unlock. A screen with no 3D on it, the
    // pause menu among them, would never appear at all.
    bool target_ahead = false;

    // Whether the hold buffer has been put on the target since the last lock:
    // a camera's scene, as against a screen the engine draws in 2D alone. Only
    // that is reframed for a wider screen (gl/widescreen.h), at the lock, when
    // every draw of the scene has landed and none of the 2D has.
    bool scene_composited = false;

    // Whether geometry has been drawn straight to the target since the last
    // lock, whether the engine's 2D has gone over the frame yet, and whether
    // the frame has been anti-aliased. A screen rendered below the hold
    // buffer's size draws its 3D that way, as does the menu's moon in its
    // overlay; it is anti-aliased like a camera's scene, but only while no 2D
    // is under it to blur, and a frame only once.
    bool geometry_drawn = false;
    bool frame_has_2d = false;
    bool frame_antialiased = false;

    // Whether the engine's scanlines are the hold buffer's, which is then what
    // it draws its 2D into.
    bool hold_locked = false;

    // An overlay pass, and where it places its space.
    bool overlay = false;
    float overlay_scale_x = 1.0f;
    float overlay_scale_y = 1.0f;
    float overlay_x = 0.0f;
    float overlay_y = 0.0f;

    std::vector<NocturneTriglScreenVertex> batch_vertices;
    std::vector<unsigned short> batch_indices;
    NocturneTriglBatch batch;
};

Device g_dev;

// Emptied with its memory returned, which clear() alone does not promise.
template <typename T>
void release(std::vector<T> &storage) {
    std::vector<T>().swap(storage);
}

// The scene composited since the last lock, anti-aliased and reframed for a
// wider screen as the settings ask; once only. Anti-aliasing comes first, at
// the scene's own pixels, before a reframe scales them. Geometry drawn straight
// to the target is anti-aliased too, before the frame's 2D; it is not reframed.
void reframe_scene() {
    const bool scene = g_dev.scene_composited;
    const bool geometry = g_dev.geometry_drawn && !g_dev.frame_has_2d && !g_dev.frame_antialiased;
    g_dev.scene_composited = false;
    g_dev.geometry_drawn = false;
    if (scene || geometry) {
        g_dev.frame_antialiased = true;
        if (nocturne_gl_scene_antialias())
            nocturne_trigl_gl_invalidate_state();
    }
    NocturneReframe reframe;
    if (scene && nocturne_widescreen_reframe(g_dev.width, g_dev.height, &reframe)) {
        nocturne_gl_scene_reframe(reframe.src_x, reframe.src_y, reframe.src_w, reframe.src_h,
                                  reframe.dst_x, reframe.dst_y, reframe.dst_w, reframe.dst_h);
        nocturne_trigl_gl_invalidate_state();
    }
}

void free_mode_storage() {
    release(g_dev.image);
    release(g_dev.scanlines);
    release(g_dev.hold);
    release(g_dev.hold_lines);
    g_dev.engine_scanlines = nullptr;
    g_dev.engine_scanline_count = 0;
}

} // namespace

void nocturne_trigl_device_set_bridge(struct CExternalRendererBridge *bridge) {
    g_dev.bridge = bridge;
}

struct CExternalRendererBridge *nocturne_trigl_device_bridge(void) {
    return g_dev.bridge;
}

int nocturne_trigl_device_open(void) {
    if (g_dev.open)
        return 1;
    if (!nocturne_gl_ensure_active()) {
        DLOG("render", "trigl_device: no GL context");
        return 0;
    }
    if (!nocturne_trigl_gl_init())
        return 0;

    g_dev.batch_vertices.resize((size_t)kBatchVertices);
    g_dev.batch_indices.resize((size_t)kBatchIndices);
    g_dev.batch.vertices = g_dev.batch_vertices.data();
    g_dev.batch.indices = g_dev.batch_indices.data();
    g_dev.batch.vertex_capacity = kBatchVertices;
    g_dev.batch.index_capacity = kBatchIndices;
    nocturne_trigl_batch_reset(&g_dev.batch);

    g_dev.open = true;
    return 1;
}

void nocturne_trigl_device_close(void) {
    nocturne_trigl_gl_shutdown();
    free_mode_storage();
    release(g_dev.batch_vertices);
    release(g_dev.batch_indices);
    g_dev.in_scene = false;
    g_dev.frame_locked = false;
    g_dev.target_ahead = false;
    g_dev.scene_composited = false;
    g_dev.geometry_drawn = false;
    g_dev.frame_has_2d = false;
    g_dev.frame_antialiased = false;
    g_dev.hold_locked = false;
    g_dev.overlay = false;
    g_dev.open = false;
    g_dev.width = g_dev.height = g_dev.bpp = 0;
}

int nocturne_trigl_device_set_mode(int width, int height, int bpp, void **scanlines) {
    if (!g_dev.open || width <= 0 || height <= 0)
        return 0;
    const bool mode_moved =
        (width != g_dev.width) || (height != g_dev.height) || (bpp != g_dev.bpp);
    GLenum format = 0, type = 0;
    if (!nocturne_gl_format_for_bpp(bpp, &format, &type)) {
        DLOG("render", "trigl_device: %d bits per pixel is not a mode this renderer has", bpp);
        return 0;
    }
    if (!nocturne_gl_scene_target_bind(width, height)) {
        DLOG("render", "trigl_device: no scene target at %dx%d", width, height);
        return 0;
    }

    free_mode_storage();
    const int bytes = bpp / 8;
    g_dev.width = width;
    g_dev.height = height;
    g_dev.bpp = bpp;
    g_dev.pitch = width * bytes;
    g_dev.image.assign((size_t)g_dev.pitch * (size_t)height, 0);
    g_dev.scanlines.resize((size_t)height);
    g_dev.hold_pitch = kHoldWidth * bytes;
    g_dev.hold.assign((size_t)g_dev.hold_pitch * (size_t)kHoldHeight, 0);
    g_dev.hold_lines.resize((size_t)kHoldHeight);
    for (int y = 0; y < height; ++y) {
        g_dev.scanlines[(size_t)y] = g_dev.image.data() + (size_t)y * (size_t)g_dev.pitch;
    }
    for (int y = 0; y < kHoldHeight; ++y) {
        g_dev.hold_lines[(size_t)y] = g_dev.hold.data() + (size_t)y * (size_t)g_dev.hold_pitch;
    }
    g_dev.engine_scanlines = scanlines;
    g_dev.engine_scanline_count = height;
    if (scanlines != nullptr) {
        memcpy((void *)scanlines, (const void *)g_dev.scanlines.data(),
               (size_t)height * sizeof(void *));
    }

    nocturne_trigl_gl_set_target_size(width, height);
    nocturne_gl_set_logical_size(width, height);
    // A resolution the engine actually moved to drops the texture cache. The
    // cache is keyed on the engine's name for an image and the dimension it is
    // working at, and neither of those pins the PIXELS: the engine reloads its
    // assets around a resolution change, so a name can come back describing a
    // different image at the same dimension. Serving the resident one then puts
    // somebody else's texture on the geometry.
    //
    // Only when the mode moved. setVideoMode is re-asserted with the mode it
    // already has often enough that dropping the cache every time would
    // re-expand every resident image for nothing.
    if (mode_moved) {
        nocturne_trigl_gl_release_textures();
    }
    DLOG("render", "trigl_device: mode %dx%d at %d bpp%s", width, height, bpp,
         mode_moved ? ", textures dropped" : "");
    return 1;
}

int nocturne_trigl_device_width(void) {
    return g_dev.width;
}
int nocturne_trigl_device_height(void) {
    return g_dev.height;
}
int nocturne_trigl_device_bpp(void) {
    return g_dev.bpp;
}

int nocturne_trigl_device_begin_scene(void) {
    if (!g_dev.open || g_dev.in_scene)
        return 0;
    g_dev.in_scene = true;
    return 1;
}

int nocturne_trigl_device_end_scene(void) {
    if (!g_dev.in_scene)
        return 0;
    nocturne_trigl_device_flush();
    g_dev.in_scene = false;
    return 1;
}

int nocturne_trigl_device_in_scene(void) {
    return g_dev.in_scene ? 1 : 0;
}

void nocturne_trigl_device_flush(void) {
    if (g_dev.batch.index_count <= 0) {
        nocturne_trigl_batch_reset(&g_dev.batch);
        return;
    }
    nocturne_trigl_gl_draw_batch(&g_dev.batch);
    nocturne_trigl_batch_reset(&g_dev.batch);
    g_dev.target_ahead = true;
    g_dev.geometry_drawn = true;
}

void nocturne_trigl_device_set_layer(int layer, float reach) {
    nocturne_trigl_device_flush();
    nocturne_trigl_gl_set_layer(layer, reach);
}

int nocturne_trigl_device_lock_frame(void) {
    if (!g_dev.open || g_dev.image.empty())
        return 0;
    // Geometry has to have landed before the target can be read.
    if (g_dev.in_scene)
        nocturne_trigl_device_end_scene();
    // So do sprites, which are drawn outside a scene.
    nocturne_trigl_device_flush();

    // Nothing has been drawn since the two last agreed, so the CPU image is the
    // newer of the pair and reading the target back would overwrite it.
    if (!g_dev.target_ahead) {
        g_dev.scene_composited = false;
        g_dev.geometry_drawn = false;
        g_dev.frame_locked = true;
        return 1;
    }
    reframe_scene();

    // A depth set_mode accepted, so there is a format for it.
    GLenum format = 0, type = 0;
    nocturne_gl_format_for_bpp(g_dev.bpp, &format, &type);

    // With a scene target bound the frame is in its colour attachment; GL_BACK
    // means the default framebuffer and would read the previous present.
    nocturne_gl_read_pixels(nocturne_gl_scene_target_active() ? GL_COLOR_ATTACHMENT0 : GL_BACK,
                            (GLsizei)g_dev.width, (GLsizei)g_dev.height, format, type,
                            g_dev.image.data(), g_dev.pitch);
    nocturne_gl_flip_rows(g_dev.image.data(), g_dev.pitch, g_dev.height);

    g_dev.target_ahead = false;
    g_dev.frame_locked = true;
    return 1;
}

int nocturne_trigl_device_unlock_frame(void) {
    if (!g_dev.frame_locked)
        return 0;
    g_dev.frame_locked = false;
    // The CPU image is now the composited truth: the 3D read back at lock with
    // the engine's 2D drawn over it. It goes back so the target stays the one
    // place the finished frame lives.
    nocturne_gl_scene_upload(g_dev.image.data(), g_dev.width, g_dev.height, g_dev.pitch, g_dev.bpp);
    nocturne_trigl_gl_invalidate_state();
    g_dev.target_ahead = false;
    g_dev.frame_has_2d = true;
    return 1;
}

int nocturne_trigl_device_frame_locked(void) {
    return g_dev.frame_locked ? 1 : 0;
}

int nocturne_trigl_device_target_ahead(void) {
    return (g_dev.target_ahead && !g_dev.frame_locked && !g_dev.hold_locked && !g_dev.in_scene) ? 1
                                                                                                : 0;
}

void nocturne_trigl_device_begin_sprites(void) {
    nocturne_trigl_device_flush();
    reframe_scene();
    g_dev.frame_has_2d = true;
}

int nocturne_trigl_device_finish_frame(void) {
    if (nocturne_trigl_device_target_ahead() == 0)
        return 0;
    nocturne_trigl_device_flush();
    reframe_scene();
    return 1;
}

void nocturne_trigl_device_settle(void) {
    if (nocturne_trigl_device_target_ahead() == 0)
        return;
    nocturne_trigl_device_lock_frame();
    // Unlocked without an upload: the image is what the target holds.
    g_dev.frame_locked = false;
}

void nocturne_trigl_device_publish(void) {
    // A locked frame goes up when it is unlocked.
    if (g_dev.target_ahead || g_dev.frame_locked || nocturne_trigl_device_lock_frame() == 0)
        return;
    nocturne_trigl_device_unlock_frame();
}

int nocturne_trigl_device_hold_rect(int left, int top, int width, int height) {
    nocturne_trigl_device_flush();
    reframe_scene();
    return nocturne_trigl_gl_hold_color(0, left, g_dev.height - top - height, width, height);
}

int nocturne_trigl_device_return_rect(void) {
    nocturne_trigl_device_flush();
    return nocturne_trigl_gl_return_color(0);
}

// The place after the rectangle's.
int nocturne_trigl_device_hold_frame(int place) {
    nocturne_trigl_device_flush();
    reframe_scene();
    return nocturne_trigl_gl_hold_color(place + 1, 0, 0, g_dev.width, g_dev.height);
}

int nocturne_trigl_device_return_frame(int place) {
    nocturne_trigl_device_flush();
    if (nocturne_trigl_gl_return_color(place + 1) == 0)
        return 0;
    // It was finished when it was held, and there is nothing under it to do.
    g_dev.scene_composited = false;
    g_dev.geometry_drawn = false;
    g_dev.frame_has_2d = true;
    g_dev.target_ahead = true;
    if (g_dev.frame_locked)
        nocturne_trigl_device_lock_frame();
    return 1;
}

void nocturne_trigl_device_drop_frame(int place) {
    nocturne_trigl_gl_release_color(place + 1);
}

int nocturne_trigl_device_begin_overlay(float scale_x, float scale_y, float offset_x,
                                        float offset_y) {
    if (!g_dev.open || g_dev.image.empty())
        return 0;
    nocturne_trigl_device_flush();
    reframe_scene();
    nocturne_trigl_gl_hold_depth(g_dev.width, g_dev.height);
    nocturne_trigl_device_clear_depth();
    g_dev.overlay = true;
    g_dev.overlay_scale_x = scale_x;
    g_dev.overlay_scale_y = scale_y;
    g_dev.overlay_x = offset_x;
    g_dev.overlay_y = offset_y;
    return 1;
}

void nocturne_trigl_device_end_overlay(void) {
    if (!g_dev.overlay)
        return;
    nocturne_trigl_device_flush();
    nocturne_trigl_gl_return_depth(g_dev.width, g_dev.height);
    g_dev.overlay = false;
}

int nocturne_trigl_device_overlay(float *scale_x, float *scale_y, float *offset_x,
                                  float *offset_y) {
    if (!g_dev.overlay)
        return 0;
    *scale_x = g_dev.overlay_scale_x;
    *scale_y = g_dev.overlay_scale_y;
    *offset_x = g_dev.overlay_x;
    *offset_y = g_dev.overlay_y;
    return 1;
}

int nocturne_trigl_device_lock_hold_buffer(void) {
    if (!g_dev.open || g_dev.hold.empty())
        return 0;
    if (g_dev.in_scene)
        nocturne_trigl_device_end_scene();
    if (g_dev.engine_scanlines == nullptr)
        return 0;

    // Never more rows than the engine's array holds. The hold buffer is only
    // reached above 480 lines, so it always fits, but the array's length is the
    // engine's to decide and writing past it lands in whatever global follows.
    int rows = kHoldHeight;
    if (rows > g_dev.engine_scanline_count)
        rows = g_dev.engine_scanline_count;
    memcpy((void *)g_dev.engine_scanlines, (const void *)g_dev.hold_lines.data(),
           (size_t)rows * sizeof(void *));
    g_dev.hold_locked = true;
    return 1;
}

int nocturne_trigl_device_unlock_hold_buffer(void) {
    if (!g_dev.open || g_dev.hold.empty())
        return 0;
    if (g_dev.engine_scanlines != nullptr) {
        memcpy((void *)g_dev.engine_scanlines, (const void *)g_dev.scanlines.data(),
               (size_t)g_dev.engine_scanline_count * sizeof(void *));
    }
    // Drawn across the whole target, which is the stretch the engine's own blit
    // performs from a 640x480 hold buffer to a larger screen.
    nocturne_gl_scene_upload(g_dev.hold.data(), kHoldWidth, kHoldHeight, g_dev.hold_pitch,
                             g_dev.bpp);
    nocturne_trigl_gl_invalidate_state();
    // The target is ahead: this upload came from the hold buffer, so the
    // stretched scene now in the target is content the full-resolution image
    // does not hold. The other two upload sites send g_dev.image itself and
    // leave the pair in agreement, but this one does not, and a lock that
    // skips its readback here keeps a composite the engine has already
    // replaced — including the 2D drawn over it on the previous frame.
    g_dev.target_ahead = true;
    g_dev.scene_composited = true;
    g_dev.hold_locked = false;
    return 1;
}

void nocturne_trigl_device_clear_color(void) {
    nocturne_trigl_device_flush();
    gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    // Colour only: the depth buffer has its own clear, and the engine calls
    // them separately because it often keeps depth across a colour clear.
    gl.Clear(GL_COLOR_BUFFER_BIT);
    // While locked the CPU image is the frame (unlock uploads it over the
    // target), so it has to be cleared too.
    if (g_dev.frame_locked) {
        memset(g_dev.image.data(), 0, g_dev.image.size());
        g_dev.target_ahead = false;
        return;
    }
    g_dev.target_ahead = true;
}

void nocturne_trigl_device_clear_depth(void) {
    nocturne_trigl_device_flush();
    // Depth writes have to be on for a clear to land, and a draw may have left
    // them off.
    nocturne_trigl_gl_enable_depth_write();
    gl.ClearDepth(1.0);
    gl.Clear(GL_DEPTH_BUFFER_BIT);
}

void nocturne_trigl_device_clear_depth_box(int left, int right, int top, int bottom) {
    if (right <= left || bottom <= top)
        return;
    nocturne_trigl_device_flush();
    // Scissor rather than a quad: a clear respects it, and the engine's own
    // box clear is a rectangle fill of the depth surface.
    const int y = g_dev.height - bottom;
    gl.Enable(GL_SCISSOR_TEST);
    gl.Scissor(left, y, right - left, bottom - top);
    nocturne_trigl_gl_enable_depth_write();
    gl.ClearDepth(1.0);
    gl.Clear(GL_DEPTH_BUFFER_BIT);
    gl.Disable(GL_SCISSOR_TEST);
}

void nocturne_trigl_device_present(void) {
    if (g_dev.in_scene)
        nocturne_trigl_device_end_scene();
    nocturne_trigl_device_flush();
    nocturne_gl_present_scene();
    g_dev.frame_has_2d = false;
    g_dev.geometry_drawn = false;
    g_dev.frame_antialiased = false;
    // Presenting draws a quad of its own with depth testing, blending and
    // culling turned off, and does not put them back. The cache has to be told,
    // or it compares the next draw against a state the pipeline no longer holds
    // and skips the call that would restore it.
    nocturne_trigl_gl_invalidate_state();
}

// The batch is reached by the draw entry points, which live beside this.
NocturneTriglBatch *nocturne_trigl_device_batch(void) {
    return g_dev.open ? &g_dev.batch : nullptr;
}

#else // !NOCTURNE_GL_PRESENT

#include "renderer/trigl_batch.h"
#include "renderer/trigl_device.h"

int nocturne_trigl_device_open(void) {
    return 0;
}
void nocturne_trigl_device_close(void) {}
int nocturne_trigl_device_set_mode(int, int, int, void **) {
    return 0;
}
int nocturne_trigl_device_width(void) {
    return 0;
}
int nocturne_trigl_device_height(void) {
    return 0;
}
int nocturne_trigl_device_bpp(void) {
    return 0;
}
int nocturne_trigl_device_begin_scene(void) {
    return 0;
}
int nocturne_trigl_device_end_scene(void) {
    return 0;
}
int nocturne_trigl_device_in_scene(void) {
    return 0;
}
void nocturne_trigl_device_flush(void) {}
void nocturne_trigl_device_set_layer(int, float) {}
int nocturne_trigl_device_lock_frame(void) {
    return 0;
}
int nocturne_trigl_device_unlock_frame(void) {
    return 0;
}
int nocturne_trigl_device_frame_locked(void) {
    return 0;
}
int nocturne_trigl_device_target_ahead(void) {
    return 0;
}
void nocturne_trigl_device_begin_sprites(void) {}
int nocturne_trigl_device_finish_frame(void) {
    return 0;
}
void nocturne_trigl_device_settle(void) {}
void nocturne_trigl_device_publish(void) {}
int nocturne_trigl_device_hold_rect(int, int, int, int) {
    return 0;
}
int nocturne_trigl_device_return_rect(void) {
    return 0;
}
int nocturne_trigl_device_hold_frame(int) {
    return 0;
}
int nocturne_trigl_device_return_frame(int) {
    return 0;
}
void nocturne_trigl_device_drop_frame(int) {}
int nocturne_trigl_device_begin_overlay(float, float, float, float) {
    return 0;
}
void nocturne_trigl_device_end_overlay(void) {}
int nocturne_trigl_device_overlay(float *, float *, float *, float *) {
    return 0;
}
int nocturne_trigl_device_lock_hold_buffer(void) {
    return 0;
}
int nocturne_trigl_device_unlock_hold_buffer(void) {
    return 0;
}
void nocturne_trigl_device_clear_color(void) {}
void nocturne_trigl_device_clear_depth(void) {}
void nocturne_trigl_device_clear_depth_box(int, int, int, int) {}
void nocturne_trigl_device_present(void) {}
void nocturne_trigl_device_set_bridge(struct CExternalRendererBridge *) {}
struct CExternalRendererBridge *nocturne_trigl_device_bridge(void) {
    return nullptr;
}
NocturneTriglBatch *nocturne_trigl_device_batch(void) {
    return nullptr;
}

#endif // NOCTURNE_GL_PRESENT
