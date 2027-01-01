// =============================================================================
// PERF OVERLAY — see perf_overlay.h
// =============================================================================

#include "debug/perf_overlay.h"

#include "shim_config.h"

#if !NOCTURNE_AUTHENTIC_HOTKEYS

#include "core/ini_setting.h"
#include "core/screen_sprites.h"
#include "core/ui_scale.h"
#include "gl/gl_present.h"
#include "nocturne.h"
#include "renderer/trigl_device.h"

#include <SDL.h>
#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <vector>

namespace {

// How long each published figure averages over.
const double kWindowSeconds = 0.5;

// Gap between the text and the screen edges, in 640x480 pixels.
const int kMargin = 4;

const int kLines = 4;
const int kOpaque = 0xffff;

// Only 32-bit pixels are kept and put back, less the byte with no colour in it,
// which the hardware renderer need not hand back as it was.
const int kPatchDepth = 32;
const uint kColourMask = 0xffffff;

const char kIniSection[] = "Debug";
const char kIniKey[] = "perfStats";

bool s_shown;

Uint64 s_last; // counter at the previous call, 0 before the first
Uint64 s_window_start;
int s_window_frames;
double s_window_worst; // seconds
unsigned long long s_window_swap_start;

// What is on screen, refreshed once per window.
double s_fps;
double s_mean_ms;
double s_worst_ms;
double s_swap_ms;

void reset(Uint64 now) {
    s_last = now;
    s_window_start = now;
    s_window_frames = 0;
    s_window_worst = 0.0;
    s_window_swap_start = nocturne_gl_swap_ticks();
}

void sample(void) {
    const Uint64 now = SDL_GetPerformanceCounter();
    const double freq = (double)SDL_GetPerformanceFrequency();
    if (s_last == 0) {
        reset(now);
        return;
    }

    const double frame = (double)(now - s_last) / freq;
    s_last = now;
    s_window_frames++;
    if (frame > s_window_worst)
        s_window_worst = frame;

    const double elapsed = (double)(now - s_window_start) / freq;
    if (elapsed >= kWindowSeconds) {
        s_fps = (double)s_window_frames / elapsed;
        s_mean_ms = elapsed * 1000.0 / (double)s_window_frames;
        s_worst_ms = s_window_worst * 1000.0;
        const unsigned long long swap = nocturne_gl_swap_ticks();
        s_swap_ms = (double)(swap - s_window_swap_start) * 1000.0 / freq / (double)s_window_frames;
        s_window_swap_start = swap;
        s_window_start = now;
        s_window_frames = 0;
        s_window_worst = 0.0;
    }
}

// Text at full strength over the whole screen, whatever the screen it is drawn
// over left set, and that put back.
class DrawState {
public:
    DrawState() : alpha_(g_CurrentAlphaValue) {
        engine_3d_c_setRenderAlpha_FUN_00406d80(kOpaque);
        nocturne_ui_push_screen_clip();
    }
    ~DrawState() {
        nocturne_ui_pop_clip();
        engine_3d_c_setRenderAlpha_FUN_00406d80(alpha_ << 8);
    }
    DrawState(const DrawState &) = delete;
    DrawState &operator=(const DrawState &) = delete;

private:
    int alpha_;
};

// The pixels the readout was last drawn over, and what it left there. Screens
// that show one picture for many frames would otherwise gather readouts, and a
// dialog opened in the game takes the frame, readout and all, as its backdrop.
class Patch {
public:
    // From `left` to the screen's right edge, `height` rows from its top.
    void begin(int left, int height) {
        left_ = left;
        width_ = (g_BitsPerPixel == kPatchDepth) ? g_WindowWidth - left_ : 0;
        height_ = height;
        copy(&under_);
    }
    void end() {
        copy(&painted_);
    }

    // Puts back each row still as the readout left it.
    void remove() const {
        if (left_ + width_ > g_WindowWidth || height_ > g_WindowHeight)
            return;
        for (int y = 0; y < height_; y++) {
            const size_t at = (size_t)y * (size_t)width_;
            uint *pixels = row(y);
            if (std::equal(pixels, pixels + width_, painted_.begin() + (std::ptrdiff_t)at,
                           [](uint a, uint b) { return ((a ^ b) & kColourMask) == 0; }))
                std::copy_n(under_.begin() + (std::ptrdiff_t)at, width_, pixels);
        }
    }

private:
    uint *row(int y) const {
        return (uint *)g_ScreenBufferArray[y] + left_;
    }
    void copy(std::vector<uint> *out) const {
        out->clear();
        for (int y = 0; y < height_; y++)
            out->insert(out->end(), row(y), row(y) + width_);
    }

    int left_ = 0;
    int width_ = 0;
    int height_ = 0;
    std::vector<uint> under_;
    std::vector<uint> painted_;
};

Patch s_patch;
bool s_on_frame; // the frame as it stands has the readout

// Which has the pixels under the readout: s_patch, or the renderer, where the
// frame is on its target.
enum Holder { HOLDER_PATCH, HOLDER_RENDERER, HOLDER_NONE };
Holder s_holder = HOLDER_NONE;

// Whether drawing now shows in the frame about to be: one on the renderer's
// target, or one copied from g_ScreenBufferArray, but not one already flipped
// or that the renderer was handed.
bool frame_is_ours(void) {
    if (nocturne_screen_on_target() != 0)
        return true;
    return g_BitsPerPixel == kPatchDepth &&
           (g_UseExternalRenderer != 0 ? g_ExternalFrameLocked : g_FlipPending) == 0;
}

// F7 outside CGame::processHotkeys, which takes it first in the game. The
// mission editor and script debug have the key for themselves.
void poll_key(void) {
    if (g_CDemonMissionPtr->is_in_editor == 0 && g_CGamePtr->subtitle_system_enabled == 0 &&
        (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr, DIK_F7) != 0)
        nocturne_perf_overlay_toggle();
}

// The HUD's own choice of font, so the readout sits with the rest of it. None
// until the game has loaded its fonts.
CBitFont *overlay_font(void) {
    return (g_WindowHeight < 384) ? g_MicroFont : g_SmallEditorFont;
}

void draw(CBitFont *font) {
    char lines[kLines][64];
    snprintf(lines[0], sizeof(lines[0]), "%.0f FPS", s_fps);
    snprintf(lines[1], sizeof(lines[1]), "%.1f ms avg  %.1f max", s_mean_ms, s_worst_ms);
    snprintf(lines[2], sizeof(lines[2]), "%.1f ms in swap", s_swap_ms);
    snprintf(lines[3], sizeof(lines[3]), "%dx%d %s", g_WindowWidth, g_WindowHeight,
             (g_UseExternalRenderer != 0) ? "hardware" : "software");

    const int ui = nocturne_ui_scale();
    const int margin = kMargin * ui;
    const int pitch = nocturne_ui_char_height(font, 'X', ui) + ui;
    int widths[kLines];
    for (int i = 0; i < kLines; i++)
        widths[i] = nocturne_ui_text_width(font, lines[i], ui);
    const int widest = *std::max_element(widths, widths + kLines);

    const DrawState state;
    const int left = std::max(g_WindowWidth - margin * 2 - widest, 0);
    const int height = std::min(margin * 2 + pitch * kLines, g_WindowHeight);
    const bool on_target = nocturne_screen_on_target() != 0;
    s_holder = HOLDER_PATCH;
    if (!on_target)
        s_patch.begin(left, height);
    else if (nocturne_trigl_device_hold_rect(left, 0, g_WindowWidth - left, height) != 0)
        s_holder = HOLDER_RENDERER;
    else
        s_holder = HOLDER_NONE;
    for (int i = 0; i < kLines; i++)
        nocturne_ui_draw_text(font, lines[i], g_WindowWidth - margin - widths[i],
                              margin + pitch * i, 0xf8, 0, ui);
    if (!on_target)
        s_patch.end();
    s_on_frame = true;
}

} // namespace

extern "C" void nocturne_perf_overlay_load(void) {
    s_shown = nocturne_ini_get_int(kIniSection, kIniKey, 0) != 0;
}

extern "C" int nocturne_perf_overlay_toggle(void) {
    s_shown = !s_shown;
    nocturne_ini_set_int(kIniSection, kIniKey, s_shown ? 1 : 0);
    return s_shown ? 1 : 0;
}

extern "C" void nocturne_perf_overlay_render(void) {
    if (!s_shown) {
        // Restart the measurement when shown again, rather than reporting the
        // gap while it was hidden as one long frame.
        s_last = 0;
        return;
    }
    sample();
    CBitFont *font = overlay_font();
    if (font != (CBitFont *)0)
        draw(font);
}

extern "C" void nocturne_perf_overlay_before_present(void) {
    CBitFont *font = overlay_font();
    if (font == (CBitFont *)0)
        return;
    poll_key();
    if (s_on_frame || !frame_is_ours())
        return;
    if (!s_shown) {
        s_last = 0;
        return;
    }
    sample();
    draw(font);
}

extern "C" void nocturne_perf_overlay_take_off(void) {
    if (s_on_frame && s_holder == HOLDER_PATCH)
        s_patch.remove();
    if (s_on_frame && s_holder == HOLDER_RENDERER)
        nocturne_trigl_device_return_rect();
    s_on_frame = false;
}

#else

extern "C" void nocturne_perf_overlay_load(void) {}

extern "C" int nocturne_perf_overlay_toggle(void) {
    return 0;
}

extern "C" void nocturne_perf_overlay_render(void) {}

extern "C" void nocturne_perf_overlay_before_present(void) {}

extern "C" void nocturne_perf_overlay_take_off(void) {}

#endif
