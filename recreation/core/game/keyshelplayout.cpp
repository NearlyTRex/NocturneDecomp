#include "core/game/keyshelplayout.h"

#include "engine/font/bitfont.h"
#include "engine/font/uiscale.h"

#include <cmath>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

// The line and the margin are measured on this glyph.
constexpr int kMeasureChar = 'X';
constexpr int kTitleLines = 4;
constexpr int kTopLines = 6;
constexpr int kLeftCharacters = 4;
constexpr int kBottomLines = 4;
constexpr int kColumnsAcross = 3;
// The scales tried below the screen's are halves, none between 1 and 1.5.
constexpr float kScaleStepsPerUnit = 2.0F;
constexpr float kSmallestStepScale = 1.5F;

SKeysHelpLayout layoutAt(const engine::CBitFont &font, float scale, int width, int height) {
    const int line = font.getCharHeightScaled(kMeasureChar, scale);
    const auto character =
        static_cast<int>(std::lround(static_cast<float>(font.getCharWidth(kMeasureChar)) * scale));
    return {.scale = scale,
            .line = line,
            .left = character * kLeftCharacters,
            .column = width / kColumnsAcross,
            .title = line * kTitleLines,
            .top = line * kTopLines,
            .bottom = height - (line * kBottomLines)};
}

bool fits(const engine::CBitFont &font, const std::vector<std::string> &rows,
          const SKeysHelpLayout &layout) {
    bool inside = true;
    const int columns = layOutKeysHelp(rows, layout, [&](const std::string &row, int x, int) {
        const int right = x + font.getTextWidthScaled(row, layout.scale);
        if (right > x - layout.left + layout.column) {
            inside = false;
        }
    });
    return inside && columns <= kColumnsAcross;
}

// The largest half below the scale, or 1.
float smallerScale(float scale) {
    const float next = std::ceil((scale * kScaleStepsPerUnit) - 1.0F) / kScaleStepsPerUnit;
    return next < kSmallestStepScale ? 1.0F : next;
}

} // namespace

SKeysHelpLayout fitKeysHelp(const engine::CBitFont &font, const std::vector<std::string> &rows,
                            int width, int height) {
    float scale = engine::getUiTextScale(height);
    while (scale > 1.0F && !fits(font, rows, layoutAt(font, scale, width, height))) {
        scale = smallerScale(scale);
    }
    return layoutAt(font, scale, width, height);
}

} // namespace nocturne::core
