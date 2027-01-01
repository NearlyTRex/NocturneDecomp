#include "common/video/widescreen.h"

#include <algorithm>
#include <cmath>

namespace nocturne::common {
namespace {

constexpr int kAspectWidth = 4;
constexpr int kAspectHeight = 3;

// The 4:3 column a pillarboxed scene fills.
int getColumnWidth(int height) {
    return static_cast<int>(
        std::lround(static_cast<double>(height) * kAspectWidth / kAspectHeight));
}

} // namespace

bool getScreenWide(SExtent screen) {
    return screen.width * kAspectHeight > screen.height * kAspectWidth;
}

float getSceneRowsShown(SExtent screen) {
    return static_cast<float>(kSceneSpace.width) * static_cast<float>(screen.height) /
           static_cast<float>(screen.width);
}

std::optional<SSceneReframe> getSceneReframe(EWidescreen mode, SExtent screen,
                                             std::optional<float> crop_top) {
    if (mode == EWidescreen::Stretch || screen.height <= kSceneSpace.height ||
        !getScreenWide(screen)) {
        return std::nullopt;
    }
    const SViewport whole{.x = 0, .y = 0, .width = screen.width, .height = screen.height};
    if (mode == EWidescreen::Pillarbox) {
        const int column = getColumnWidth(screen.height);
        return SSceneReframe{.source = whole,
                             .destination = {.x = (screen.width - column) / 2,
                                             .y = 0,
                                             .width = column,
                                             .height = screen.height}};
    }
    // In scene rows, then in target rows.
    const float rows = getSceneRowsShown(screen);
    const float travel = static_cast<float>(kSceneSpace.height) - rows;
    const float top = std::clamp(crop_top.value_or(travel * 0.5F), 0.0F, travel);
    const float scale = static_cast<float>(screen.height) / static_cast<float>(kSceneSpace.height);
    return SSceneReframe{.source = {.x = 0,
                                    .y = static_cast<int>(std::lround(top * scale)),
                                    .width = screen.width,
                                    .height = static_cast<int>(std::lround(rows * scale))},
                         .destination = whole};
}

SPoint getScenePointOnScreen(EWidescreen mode, SExtent screen, SPoint scene,
                             std::optional<float> crop_top) {
    if (screen.height <= kSceneSpace.height) {
        return scene;
    }
    const SPoint stretched{.x = (scene.x * screen.width) / kSceneSpace.width,
                           .y = (scene.y * screen.height) / kSceneSpace.height};
    const std::optional<SSceneReframe> reframe = getSceneReframe(mode, screen, crop_top);
    if (!reframe) {
        return stretched;
    }
    const SViewport &source = reframe->source;
    const SViewport &destination = reframe->destination;
    return {.x = destination.x + (((stretched.x - source.x) * destination.width) / source.width),
            .y = destination.y + (((stretched.y - source.y) * destination.height) / source.height)};
}

} // namespace nocturne::common
