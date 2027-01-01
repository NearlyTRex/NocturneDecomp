#include "core/game/perfoverlay.h"

#include "core/dfont/dfont.h"
#include "core/game/game.h"
#include "core/game/gameaction.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/font/uiscale.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/clock.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <format>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

// Past the places the editor's windows hold.
constexpr int kHeldPlace = 1000;
// From the text to the screen's edges, at 480 lines.
constexpr float kMargin = 4.0F;
// Below this many lines the HUD's font is too large.
constexpr int kSmallFontHeight = 384;
constexpr int kTextColor = 0xf8;
constexpr int kShadowColor = 0;
constexpr int kOpaque = 0xffff;
// The byte setRenderAlpha keeps is its argument's high one.
constexpr int kAlphaByteShift = 8;
constexpr double kMilliseconds = 1000.0;

[[nodiscard]] int toPixels(float size) {
    return static_cast<int>(std::lround(size));
}

} // namespace

CPerfOverlay::CPerfOverlay(SPerfOverlayOwners owners) : owners_(std::move(owners)) {}

// Before the fonts are loaded there is nothing to draw it in. Hidden, the measuring starts again,
// or the time until it is next shown would be one long frame.
void CPerfOverlay::drawOverFrame() {
    CGame &game = owners_.game;
    if (!game.is_binding_key && game.takeAction(EGameAction::PerfStats)) {
        game.perf_stats = game.perf_stats == 0 ? 1 : 0;
        owners_.save_settings();
    }
    engine::CBitFont *const font = owners_.screen.getWindowHeight() < kSmallFontHeight
                                       ? owners_.fonts.getMicroFont()
                                       : owners_.fonts.getSmallEditorFont();
    if (game.perf_stats == 0 || font == nullptr) {
        stats_.reset();
        return;
    }
    stats_.addFrame(static_cast<double>(owners_.clock.getCounter()) /
                    static_cast<double>(owners_.clock.getCounterFrequency()));
    drawLines(*font);
}

void CPerfOverlay::takeOffFrame(double present_seconds) {
    stats_.addPresent(present_seconds);
    if (std::exchange(held_, false)) {
        static_cast<void>(owners_.special.returnArea(kHeldPlace));
    }
    if (!under_.empty()) {
        copyArea(true);
        under_.clear();
    }
}

// Opaque and over the whole screen, whatever the screen under it left set. The frame is the
// renderer's to draw on, or else the rows', which it shares only while they are locked.
void CPerfOverlay::drawLines(engine::CBitFont &font) {
    engine::IScreenDevice &screen = owners_.screen;
    const int width = screen.getWindowWidth();
    const int height = screen.getWindowHeight();
    const common::SFrameStats &stats = stats_.get();
    const std::array<std::string, 4> lines{
        std::format("{:.0f} FPS", stats.frames_per_second),
        std::format("{:.1f} ms avg  {:.1f} max", stats.mean_seconds * kMilliseconds,
                    stats.worst_seconds * kMilliseconds),
        std::format("{:.1f} ms in swap", stats.present_seconds * kMilliseconds),
        std::format("{}x{} {}", width, height,
                    owners_.special.getUseExternalRenderer() ? "hardware" : "software")};
    const float scale = engine::getUiTextScale(height);
    const int margin = toPixels(kMargin * scale);
    const int pitch = font.getCharHeightScaled('X', scale) + toPixels(scale);
    int widest = 0;
    for (const std::string &line : lines) {
        widest = std::max(widest, font.getTextWidthScaled(line, scale));
    }
    const int left = std::max(width - (margin * 2) - widest, 0);
    area_ = {.x = left,
             .y = 0,
             .width = width - left,
             .height = std::min((margin * 2) + (pitch * static_cast<int>(lines.size())), height)};

    const bool on_rows = screen.getSprites() == nullptr;
    const bool locked = on_rows && owners_.special.lockFrame() != 0;
    if (on_rows) {
        copyArea(false);
    } else {
        held_ = owners_.special.holdArea(kHeldPlace, area_);
    }
    const engine::SClipRect clip = owners_.two_d.getClipRect();
    const int alpha = owners_.three_d.getCurrentAlphaValue();
    owners_.two_d.setClipRect({.left = 0, .top = 0, .right = width - 1, .bottom = height - 1});
    static_cast<void>(owners_.three_d.setRenderAlpha(kOpaque));
    int y = margin;
    for (const std::string &line : lines) {
        font.drawTextScaled(line, width - margin - font.getTextWidthScaled(line, scale), y,
                            kTextColor, kShadowColor, scale);
        y += pitch;
    }
    static_cast<void>(owners_.three_d.setRenderAlpha(alpha << kAlphaByteShift));
    owners_.two_d.setClipRect(clip);
    if (locked) {
        static_cast<void>(owners_.special.unlockFrame());
    }
}

void CPerfOverlay::copyArea(bool put_back) {
    const auto pixel_bytes = static_cast<std::size_t>(owners_.screen.getBitsPerPixel() / 8);
    const std::size_t row_bytes = static_cast<std::size_t>(area_.width) * pixel_bytes;
    const std::size_t offset = static_cast<std::size_t>(area_.x) * pixel_bytes;
    const auto rows = static_cast<std::size_t>(area_.height);
    under_.resize(row_bytes * rows);
    const std::span<void *> screen_rows = owners_.screen.getScreenRows();
    for (std::size_t row = 0; row < rows; ++row) {
        std::byte *const on_screen = static_cast<std::byte *>(screen_rows[row]) + offset;
        std::byte *const kept = under_.data() + (row * row_bytes);
        std::memcpy(put_back ? on_screen : kept, put_back ? kept : on_screen, row_bytes);
    }
}

} // namespace nocturne::core
