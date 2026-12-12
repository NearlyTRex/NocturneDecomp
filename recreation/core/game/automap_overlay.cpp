#include "core/game/automapshapes.h"
#include "core/game/automaptext.h"
#include "engine/2d/2d.h"
#include "engine/font/bitfont.h"
#include "engine/font/uiscale.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iterator>
#include <numeric>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

// A row of text is as tall as this glyph.
constexpr int kMeasureChar = 'X';

// A size at the 480-line screen, at a scale.
[[nodiscard]] int scaleSize(int size, float scale) {
    return static_cast<int>(std::lround(static_cast<float>(size) * scale));
}

// The blocks' width on one row, gap apart.
[[nodiscard]] int getRowWidth(std::span<const int> widths, int gap) {
    if (widths.empty()) {
        return 0;
    }
    return std::accumulate(widths.begin(), widths.end(), 0) +
           (gap * static_cast<int>(widths.size() - 1));
}

struct SSwatch {
    engine::EAutomapShape shape;
    int colour;
    int radius;
};

// The class's marker, which the manifest's reader made sure it has.
[[nodiscard]] SSwatch getMarkerSwatch(const engine::SAutomapLook &look,
                                      std::string_view class_name) {
    const auto found =
        std::ranges::find(look.markers, class_name, &engine::SAutomapMarker::class_name);
    const engine::SAutomapMarker &marker =
        look.markers.at(static_cast<std::size_t>(std::distance(look.markers.begin(), found)));
    return {.shape = marker.shape, .colour = marker.colour, .radius = marker.radius};
}

// What a key item's swatch draws as: the very marker it explains, so the two can't drift apart.
// The hero's own is a ring of its colour, reaching as far as its halo.
[[nodiscard]] SSwatch getSwatch(const engine::SAutomapLook &look,
                                const engine::SAutomapLegendItem &item) {
    const engine::SAutomapDoorLook &doors = look.doors;
    const engine::SAutomapPickupLook &pickups = look.pickups;
    switch (item.swatch) {
    case engine::EAutomapSwatch::kPlayer:
        return {.shape = engine::EAutomapShape::kRing,
                .colour = look.player_colour,
                .radius = look.player_radius};
    case engine::EAutomapSwatch::kItem:
        return {.shape = engine::EAutomapShape::kDiamond,
                .colour = pickups.item_colour,
                .radius = pickups.item_radius};
    case engine::EAutomapSwatch::kChest:
        return {.shape = engine::EAutomapShape::kChest,
                .colour = pickups.chest_colour,
                .radius = pickups.chest_radius};
    case engine::EAutomapSwatch::kDoorOpen:
        return {.shape = engine::EAutomapShape::kBox,
                .colour = doors.open_colour,
                .radius = doors.radius};
    case engine::EAutomapSwatch::kDoorFree:
        return {.shape = engine::EAutomapShape::kBox,
                .colour = doors.free_colour,
                .radius = doors.radius};
    case engine::EAutomapSwatch::kDoorOneWay:
        return {.shape = engine::EAutomapShape::kBox,
                .colour = doors.one_way_colour,
                .radius = doors.radius};
    case engine::EAutomapSwatch::kDoorLocked:
        return {.shape = engine::EAutomapShape::kBox,
                .colour = doors.locked_colour,
                .radius = doors.radius};
    default:
        return getMarkerSwatch(look, item.class_name);
    }
}

} // namespace

// The heading is drawn at the HUD's scale, as a few words fit any screen; the key and the help
// line each at the largest that keeps them on one row.
CAutomapOverlay::CAutomapOverlay(engine::C2d &two_d, const engine::SAutomapLook &look,
                                 const SAutomapText &text, int width, int height)
    : two_d_(two_d), look_(look), text_(text), width_(width), room_(width - (look.margin * 2)),
      top_band_(look.margin), bottom_band_(look.margin) {
    if (text.font == nullptr) {
        return;
    }
    hud_scale_ = engine::getUiTextScale(height);
    const int padding = scaleSize(look.text.padding, hud_scale_);
    heading_height_ = getTextHeight(hud_scale_);
    legend_scale_ = getFittingScale(hud_scale_, room_, [this](float scale) {
        return getRowWidth(getLegendWidths(scale), scaleSize(look_.text.item_gap, scale));
    });
    legend_rows_ = flowRows(getLegendWidths(legend_scale_),
                            scaleSize(look.text.item_gap, legend_scale_), room_);
    legend_row_height_ = getTextHeight(legend_scale_);
    for (std::size_t item = 0; item < text.legend.size(); ++item) {
        legend_row_height_ =
            std::max(legend_row_height_, (getSwatchReach(item, legend_scale_) * 2) + 1);
    }
    for (std::size_t control = 0; control < text.help.size(); ++control) {
        for (SAutomapHelpRun &run : getHelpRuns(text.help[control])) {
            runs_.push_back({.run = std::move(run), .control = control});
        }
    }
    help_scale_ = getFittingScale(hud_scale_, room_, [this](float scale) {
        return getRowWidth(getControlWidths(scale), scaleSize(look_.text.control_gap, scale));
    });
    help_rows_ = flowRows(getControlWidths(help_scale_),
                          scaleSize(look.text.control_gap, help_scale_), room_);
    help_row_height_ = getTextHeight(help_scale_);
    top_band_ =
        std::max(look.margin,
                 std::max(heading_height_, legend_rows_.rows * legend_row_height_) + (padding * 2));
    if (help_rows_.rows > 0) {
        bottom_band_ = std::max(look.margin, (help_rows_.rows * help_row_height_) + (padding * 2));
    }
}

int CAutomapOverlay::getTopBand() const {
    return top_band_;
}

int CAutomapOverlay::getBottomBand() const {
    return bottom_band_;
}

void CAutomapOverlay::draw(std::string_view heading, bool legend_shown, int bottom_band_top) const {
    if (text_.font == nullptr) {
        return;
    }
    if (legend_shown) {
        drawLegend();
    } else {
        engine::CBitFont &font = *text_.font;
        const int left = std::max(0, (room_ - font.getTextWidthScaled(heading, hud_scale_)) / 2);
        font.drawTextScaled(heading, look_.margin + left, (top_band_ - heading_height_) / 2,
                            matchColour(two_d_, look_.text.colour, 1.0F),
                            engine::CBitFont::kNoShadow, hud_scale_);
    }
    drawHelp(bottom_band_top);
}

int CAutomapOverlay::getTextHeight(float scale) const {
    return text_.font->getCharHeightScaled(kMeasureChar, scale);
}

int CAutomapOverlay::getSwatchReach(std::size_t item, float scale) const {
    const SSwatch swatch = getSwatch(look_, look_.legend.at(item));
    return getMarkerReach(swatch.shape, scaleSize(swatch.radius, scale),
                          scaleSize(look_.ring_halo, scale));
}

// Its swatch, a gap, then its label.
int CAutomapOverlay::getLegendItemWidth(std::size_t item, float scale) const {
    return (getSwatchReach(item, scale) * 2) + 1 + scaleSize(look_.text.swatch_gap, scale) +
           text_.font->getTextWidthScaled(text_.legend.at(item), scale);
}

std::vector<int> CAutomapOverlay::getLegendWidths(float scale) const {
    std::vector<int> widths;
    widths.reserve(text_.legend.size());
    for (std::size_t item = 0; item < text_.legend.size(); ++item) {
        widths.push_back(getLegendItemWidth(item, scale));
    }
    return widths;
}

std::vector<int> CAutomapOverlay::getControlWidths(float scale) const {
    std::vector<int> widths(text_.help.size(), 0);
    for (const SRun &run : runs_) {
        widths.at(run.control) += text_.font->getTextWidthScaled(run.run.text, scale);
    }
    return widths;
}

// Clipped to the band, above the map's window.
void CAutomapOverlay::drawLegend() const {
    engine::CBitFont &font = *text_.font;
    const int colour = matchColour(two_d_, look_.text.colour, 1.0F);
    const int halo = matchColour(two_d_, look_.halo_colour, 1.0F);
    const engine::SClipRect band{
        .left = look_.margin, .top = 0, .right = width_ - look_.margin, .bottom = top_band_};
    const int text_height = getTextHeight(legend_scale_);
    const int top = (top_band_ - (legend_rows_.rows * legend_row_height_)) / 2;
    for (std::size_t item = 0; item < text_.legend.size(); ++item) {
        const SSwatch swatch = getSwatch(look_, look_.legend.at(item));
        const int reach = getSwatchReach(item, legend_scale_);
        const int row_top = top + (legend_rows_.row.at(item) * legend_row_height_);
        const int left = look_.margin + legend_rows_.x.at(item);
        drawMarker(two_d_, swatch.shape,
                   {.colour = matchColour(two_d_, swatch.colour, 1.0F), .halo = halo}, left + reach,
                   row_top + (legend_row_height_ / 2), scaleSize(swatch.radius, legend_scale_),
                   scaleSize(look_.ring_halo, legend_scale_), band);
        font.drawTextScaled(text_.legend.at(item),
                            left + (reach * 2) + 1 +
                                scaleSize(look_.text.swatch_gap, legend_scale_),
                            row_top + ((legend_row_height_ - text_height) / 2), colour,
                            engine::CBitFont::kNoShadow, legend_scale_);
    }
}

// The labels faded and the binding names in the text's colour, so what the player looks for
// stands out.
void CAutomapOverlay::drawHelp(int bottom_band_top) const {
    engine::CBitFont &font = *text_.font;
    const int name_colour = matchColour(two_d_, look_.text.colour, 1.0F);
    const int label_colour = matchColour(two_d_, look_.text.faded_colour, 1.0F);
    const int top = bottom_band_top + ((bottom_band_ - (help_rows_.rows * help_row_height_)) / 2);
    std::vector<int> pens(text_.help.size(), 0);
    for (const SRun &run : runs_) {
        int &pen = pens.at(run.control);
        font.drawTextScaled(run.run.text, look_.margin + help_rows_.x.at(run.control) + pen,
                            top + (help_rows_.row.at(run.control) * help_row_height_),
                            run.run.is_name ? name_colour : label_colour,
                            engine::CBitFont::kNoShadow, help_scale_);
        pen += font.getTextWidthScaled(run.run.text, help_scale_);
    }
}

} // namespace nocturne::core
