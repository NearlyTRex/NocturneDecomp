#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/render/renderstate.h"
#include "core/dfont/dfont.h"
#include "core/frontend.h"
#include "core/level/levelloader.h"
#include "core/set/demonset.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/font/bitfont.h"
#include "engine/matrix/matrix.h"
#include "engine/package/gamecontent.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/display.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/renderer.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace nocturne::core {
namespace {

// The light turns half way round the moon over the frames, from a half turn to none.
constexpr int kHalfTurn = 0x8000;
constexpr int kTexelEdge = 0x1000000;
constexpr int kOpaqueAlpha = 0xffff;
// Blended by the corners' alpha, over the moon's depth without testing or writing it.
constexpr std::uint32_t kGlowFlags = common::kRenderTextured | common::kRenderBlend |
                                     common::kRenderSmooth | common::kRenderSourceAlpha |
                                     common::kRenderVertexAlpha | common::kRenderVertexColor;
constexpr int kMoonFlags = 0x205;
constexpr int kBlack = 0;
// The status box's layout, which the screen's size scales.
constexpr int kStatusLayoutWidth = 640;
constexpr int kStatusLayoutHeight = 480;

struct SGlowCorner {
    common::CVector3i position;
    int u = 0;
    int v = 0;
};

// A square of half_size either side of the moon's centre.
std::array<SGlowCorner, 4> getGlowCorners(int half_size) {
    return {{
        {.position = {.x = half_size, .y = half_size}, .u = kTexelEdge, .v = 0},
        {.position = {.x = -half_size, .y = half_size}, .u = 0, .v = 0},
        {.position = {.x = -half_size, .y = -half_size}, .u = 0, .v = kTexelEdge},
        {.position = {.x = half_size, .y = -half_size}, .u = kTexelEdge, .v = kTexelEdge},
    }};
}
// The corner whose alpha fades in; the others stay clear.
constexpr std::size_t kFadingCorner = 1;

} // namespace

// BW2's progress bar is drawn before the frame counts on, and its moon never is: the original
// set the moon's camera up for nothing. BW3's icon is drawn after, with no status line. The moon
// is lit by the quick light, the set going back to its spatial lights after. The hardware
// renderer draws both in a pass of its own (the decomp's NOCTURNE_AUTHENTIC_MENU).
// bw3 0x004e0000
// bw2 0x004e1600
// nocedit 0x00504160
void CLevelLoader::update(std::string_view text, bool clear_screen) {
    if (!enabled_) {
        return;
    }
    const int window_width = owners_.screen.getWindowWidth();
    const int window_height = owners_.screen.getWindowHeight();
    if (clear_screen) {
        owners_.two_d.fillRectColor(0, 0, window_width - 1, window_height - 1, kBlack);
    }
    const EIndicator indicator = getIndicator();
    if (indicator == EIndicator::Moon) {
        if (use_custom_viewport_) {
            owners_.renderer.pushViewport(viewport_x_, viewport_y_, viewport_width_,
                                          viewport_height_);
        }
        renderMoon();
        if (use_custom_viewport_) {
            owners_.renderer.popViewport();
        }
        current_frame_ = std::min(current_frame_ + 1, total_frames_);
        if (!use_custom_viewport_) {
            drawStatus(getMoonIndicator().status, text, window_width, window_height);
        }
    } else if (indicator == EIndicator::ProgressBar) {
        drawProgressBar(window_width);
        current_frame_ = std::min(current_frame_ + 1, total_frames_);
        if (!use_custom_viewport_) {
            drawStatus(getProgressBarIndicator().status, text, window_width, window_height);
        }
    } else {
        current_frame_ = std::min(current_frame_ + 1, total_frames_);
        drawIcon();
    }
    owners_.screen.swapBuffers();
}

// BW3's took the frames done over all of them in whole numbers, so its icon sat at the start's
// alpha until the last update; it fades between the two as loading goes on. BW3 drew it only at
// 480 lines; it is placed on the picture's version shown, as the screen shows it.
void CLevelLoader::drawIcon() {
    if (!has_icon_) {
        return;
    }
    const engine::SIconIndicator &icon = getIconIndicator();
    const int alpha = icon.alpha_start + (((icon.alpha_end - icon.alpha_start) * current_frame_) /
                                          std::max(total_frames_, 1));
    displayInPicture(icon_, icon_picture_, icon_place_, alpha, owners_.display.getUpscaler());
}

// Across the screen's top, the frame, then the trough a pixel in, then the bar from a pixel
// further in, as far across as the frames done are of all of them; its rows scale with the
// layout, the original's at 480 lines.
void CLevelLoader::drawProgressBar(int window_width) {
    const engine::SProgressBarIndicator &bar = getProgressBarIndicator();
    const SFrontEndLayout layout =
        getFrontEndLayout(window_width, owners_.screen.getWindowHeight());
    const int inset = layout.getLength(1);
    const int bottom = layout.getLength(bar.height);
    owners_.two_d.fillRectColor(0, 0, window_width, bottom, bar.frame_colour);
    owners_.two_d.fillRectColor(inset, inset, window_width - inset, bottom - inset,
                                bar.trough_colour);
    const float done = total_frames_ > 0
                           ? static_cast<float>(current_frame_) / static_cast<float>(total_frames_)
                           : 0.0F;
    const int reach =
        static_cast<int>(std::lround(static_cast<float>(window_width - (2 * inset)) * done));
    owners_.two_d.fillRectColor(2 * inset, 2 * inset, reach, bottom - (2 * inset), bar.bar_colour);
}

void CLevelLoader::renderMoon() {
    const engine::SMoonIndicator &look = getMoonIndicator();
    engine::CDemonRenderer &renderer = owners_.renderer;
    renderer.setCameraOriginFromScaledPoint({});
    renderer.setProjectionScale(
        static_cast<float>(use_custom_viewport_ ? look.window_projection : look.full_projection));
    renderer.setupSceneRendering({});
    renderer.processCameraRelativeVertex(
        {.x = 0.0F, .y = 0.0F, .z = static_cast<float>(look.depth)});
    const int angle = kHalfTurn - ((current_frame_ << 15) / total_frames_);
    CDemonSet &set = owners_.set;
    set.setLightDirection(
        {.x = common::fixedMultiply(owners_.matrix.interpolatedSin(angle), look.light_reach),
         .y = -look.light_reach,
         .z = common::fixedMultiply(owners_.matrix.interpolatedCos(angle), look.light_reach)});
    set.setAmbientBaseQuick(look.ambient);
    set.setFlatColor(color_.r, color_.g, color_.b);
    set.setQuickLighting(true);
    // Where the hardware renderer draws the screen, the pass opens the scene the moon goes in.
    const bool overlay = owners_.special.beginOverlay({});
    renderGlow();
    moon_.prepareForRender(0, kMoonFlags, renderer, set);
    if (overlay) {
        owners_.special.endOverlay();
    }
    set.setQuickLighting(false);
}

// A square of the glow texture in front of the moon, faded in by one corner's alpha.
void CLevelLoader::renderGlow() {
    engine::CDemonRenderer &renderer = owners_.renderer;
    const std::span<platform::SRenderVertex> buffer = renderer.getVertexBuffer();
    const int fade = std::min((current_frame_ * kOpaqueAlpha) / total_frames_, kOpaqueAlpha);
    const std::array<SGlowCorner, 4> corners = getGlowCorners(getMoonIndicator().glow_half_size);
    for (std::size_t i = 0; i < corners.size(); ++i) {
        platform::SRenderVertex &vertex = buffer[i];
        owners_.special.transformAndProjectPoint(vertex.projected_vertex, corners[i].position);
        vertex.u = corners[i].u;
        vertex.v = corners[i].v;
        vertex.a = i == kFadingCorner ? fade : 0;
        vertex.r = color_.r;
        vertex.g = color_.g;
        vertex.b = color_.b;
    }
    renderer.setBlendMode(engine::C3d::kAdditiveBlend);
    renderer.captureTexture(glow_texture_);
    renderer.renderTexturedDirect({.surface_normal = {}, .vertex_indices = {0, 1, 2, 3}},
                                  static_cast<int>(kGlowFlags));
    renderer.setBlendMode(engine::C3d::kMixedBlend);
}

// The look's box, the text centred in it, both placed in proportion to a 640x480 screen.
void CLevelLoader::drawStatus(const engine::SLoadingStatus &look, std::string_view text,
                              int window_width, int window_height) {
    const int left = (window_width * look.status_box[0]) / kStatusLayoutWidth;
    const int top = (window_height * look.status_box[1]) / kStatusLayoutHeight;
    const int width = (window_width * look.status_box[2]) / kStatusLayoutWidth;
    const int height = (window_height * look.status_box[3]) / kStatusLayoutHeight;
    owners_.two_d.fillRectColor(left - 1, top - 1, width + 1 + left, top + height + 1,
                                look.status_box_colour);
    if (text.empty()) {
        return;
    }
    engine::CBitFont &font = owners_.fonts.findFont(look.status_font);
    font.drawText(text, (left + (width / 2)) - (font.getTextWidth(text) / 2),
                  (top + (height / 2)) - (font.getMaxCharHeight() / 2), look.status_colour,
                  engine::CBitFont::kNoShadow);
}

} // namespace nocturne::core
