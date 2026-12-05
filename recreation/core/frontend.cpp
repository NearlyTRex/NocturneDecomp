#include "core/frontend.h"

#include "common/error/error.h"
#include "common/text/ascii.h"
#include "common/text/path.h"
#include "engine/package/gamecontent.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <cmath>
#include <format>

namespace nocturne::core {

std::string getLabel(const engine::SGameContent &content, const support::CNewMsg &messages,
                     std::string_view id) {
    const auto found = content.labels.find(id);
    if (found == content.labels.end()) {
        common::displayErrorAndQuit(std::format("No package gives the label {}", id));
    }
    return std::string(messages.getLocalizedString(found->second));
}

// The original's chapter names are the place in quotes after the chapter's number; a translation
// without the quotes is shown whole.
std::optional<std::string> getChapterPlace(const engine::SGameContent &content,
                                           const support::CNewMsg &messages,
                                           std::string_view mission) {
    const std::string_view stem = common::pathStem(mission);
    for (const engine::SGameStory &story : content.stories) {
        for (const engine::SGameChapter &chapter : story.chapters) {
            if (!common::equalsIgnoringAsciiCase(common::pathStem(chapter.mission), stem)) {
                continue;
            }
            const std::string_view name = messages.getLocalizedString(chapter.name);
            const std::size_t open = name.find('\'');
            const std::size_t close = name.rfind('\'');
            if (open == std::string_view::npos || close == open) {
                return std::string(name);
            }
            return std::string(name.substr(open + 1, close - open - 1));
        }
    }
    return std::nullopt;
}

std::string shortenToLength(std::string_view text, std::size_t length) {
    constexpr std::string_view kShortened = "...";
    if (text.size() <= length) {
        return std::string(text);
    }
    if (length <= kShortened.size()) {
        return std::string(kShortened.substr(0, length));
    }
    std::string_view kept = text.substr(0, length - kShortened.size());
    while (kept.ends_with(' ')) {
        kept.remove_suffix(1);
    }
    return std::format("{}{}", kept, kShortened);
}

std::string_view requireFrontEndStyle(std::string_view part,
                                      const std::optional<std::string> &style,
                                      std::initializer_list<std::string_view> built) {
    if (!style) {
        common::displayErrorAndQuit(std::format("No package names the {}", part));
    }
    if (!std::ranges::contains(built, *style)) {
        common::displayErrorAndQuit(std::format("The {} {} isn't in this build", part, *style));
    }
    return *style;
}

common::SExtent getFrontEndMode(int picked_width, int picked_height, bool accelerated) {
    if (!accelerated || picked_width < kFrontEndLayoutWidth || picked_height < kFrontEndHeight) {
        return {.width = kFrontEndLayoutWidth, .height = kFrontEndHeight};
    }
    return {.width = picked_width, .height = picked_height};
}

bool setFrontEndMode(engine::IScreenDevice &screen, const common::SExtent &mode) {
    return screen.setScreenResolution(mode.width, mode.height, kFrontEndBits) ||
           screen.setScreenResolution(kFrontEndLayoutWidth, kFrontEndHeight, kFrontEndBits);
}

const engine::SStartup &requireStartup(const engine::SGameContent &content) {
    if (!content.startup) {
        common::displayErrorAndQuit("No package gives the startup screen");
    }
    return *content.startup;
}

SStartupPlacement showStartupPicture(const SStartupPictureOwners &owners,
                                     const engine::SStartup &startup, int alpha) {
    const int screen_width = owners.screen.getWindowWidth();
    const int screen_height = owners.screen.getWindowHeight();
    const engine::SStartupPicture &version =
        pickPictureVersion(startup.pictures, screen_width, screen_height);
    owners.special.clearScreen();
    engine::CAlphaBitmap picture(owners.dosio, owners.screen, owners.special);
    picture.load(version.picture, version.width, version.height);
    const SPictureArea area =
        getPictureArea(screen_width, screen_height, startup.fit, version.width, version.height);
    displayInPicture(picture, area,
                     {.x = 0, .y = 0, .width = version.width, .height = version.height}, alpha,
                     owners.upscaler);
    return {.version = &version, .area = area};
}

namespace {

// What is width by height, scaled by the smaller of the two ratios so all of it fits, and
// centred.
SFrontEndLayout fitWhole(int screen_width, int screen_height, int width, int height) {
    const float scale = std::min(static_cast<float>(screen_width) / static_cast<float>(width),
                                 static_cast<float>(screen_height) / static_cast<float>(height));
    SFrontEndLayout layout{.scale = scale > 0.0F ? scale : 1.0F, .left = 0, .top = 0};
    layout.left = std::max((screen_width - layout.getLength(width)) / 2, 0);
    layout.top = std::max((screen_height - layout.getLength(height)) / 2, 0);
    return layout;
}

} // namespace

SFrontEndLayout getFrontEndLayout(int screen_width, int screen_height) {
    return fitWhole(screen_width, screen_height, kFrontEndLayoutWidth, kFrontEndHeight);
}

float getAspectDistance(const engine::SAspect &aspect, int screen_width, int screen_height) {
    if (screen_width <= 0 || screen_height <= 0) {
        return 0.0F;
    }
    return std::abs((static_cast<float>(aspect.width) / static_cast<float>(aspect.height)) -
                    (static_cast<float>(screen_width) / static_cast<float>(screen_height)));
}

void quitWithoutPictureVersions() {
    common::displayErrorAndQuit("A picture gives no version to show");
}

int SFrontEndLayout::getX(int layout_x) const {
    return left + static_cast<int>(std::lround(static_cast<float>(layout_x) * scale));
}

int SFrontEndLayout::getY(int layout_y) const {
    return top + static_cast<int>(std::lround(static_cast<float>(layout_y) * scale));
}

int SFrontEndLayout::getLength(int layout_length) const {
    const auto length = static_cast<int>(std::lround(static_cast<float>(layout_length) * scale));
    return layout_length > 0 ? std::max(length, 1) : length;
}

engine::EBitmapFilter getFrontEndArtFilter(platform::EUpscaler upscaler, float scale) {
    using engine::EBitmapFilter;
    switch (upscaler) {
    case platform::EUpscaler::Nearest:
    case platform::EUpscaler::Xbr:
        return EBitmapFilter::Nearest;
    case platform::EUpscaler::Standard:
        return std::floor(scale) == scale ? EBitmapFilter::Nearest : EBitmapFilter::Smooth;
    default:
        return EBitmapFilter::Smooth;
    }
}

void displayInLayout(engine::CAlphaBitmap &bitmap, const SFrontEndLayout &layout,
                     const common::SViewport &area, int alpha, platform::EUpscaler upscaler) {
    bitmap.displayScaled(layout.getX(area.x), layout.getY(area.y), layout.getLength(area.width),
                         layout.getLength(area.height), alpha,
                         getFrontEndArtFilter(upscaler, layout.scale));
}

namespace {

int scaleLength(int length, float scale) {
    const auto scaled = static_cast<int>(std::lround(static_cast<float>(length) * scale));
    return length > 0 ? std::max(scaled, 1) : scaled;
}

} // namespace

int SPictureArea::getX(int picture_x) const {
    return left + static_cast<int>(std::lround(static_cast<float>(picture_x) * scale_x));
}

int SPictureArea::getY(int picture_y) const {
    return top + static_cast<int>(std::lround(static_cast<float>(picture_y) * scale_y));
}

int SPictureArea::getWidth(int picture_width) const {
    return scaleLength(picture_width, scale_x);
}

int SPictureArea::getHeight(int picture_height) const {
    return scaleLength(picture_height, scale_y);
}

float SPictureArea::getScale(int picture_height) const {
    return scale_y * (static_cast<float>(picture_height) / kFrontEndHeight);
}

SPictureArea getPictureArea(int screen_width, int screen_height, const engine::SPictureFit &fit,
                            int picture_width, int picture_height) {
    if (fit.fit == engine::EPictureFit::Stretch && screen_width > 0 && screen_height > 0) {
        return {.scale_x = static_cast<float>(screen_width) / static_cast<float>(picture_width),
                .scale_y = static_cast<float>(screen_height) / static_cast<float>(picture_height),
                .left = 0,
                .top = 0};
    }
    const SFrontEndLayout layout =
        fitWhole(screen_width, screen_height, picture_width, picture_height);
    SPictureArea area{
        .scale_x = layout.scale, .scale_y = layout.scale, .left = layout.left, .top = layout.top};
    if (fit.anchor == engine::EPictureAnchor::Left) {
        area.left = 0;
    } else if (fit.anchor == engine::EPictureAnchor::Right) {
        area.left = std::max(screen_width - layout.getLength(picture_width), 0);
    }
    return area;
}

SPictureArea getTitleBackdropPicture(const engine::SGameContent &content, int screen_width,
                                     int screen_height) {
    const std::optional<std::string> &style = content.front_end.title_backdrop;
    engine::SPictureFit fit{.fit = engine::EPictureFit::Stretch,
                            .anchor = engine::EPictureAnchor::Centre};
    if (style == kFigureSceneBackdrop && content.figure_scene) {
        fit = content.figure_scene->fit;
    } else if (style == kTiledScrollBackdrop && content.tiled_scroll) {
        fit = content.tiled_scroll->fit;
    }
    return getPictureArea(screen_width, screen_height, fit);
}

engine::EBitmapFilter getPictureArtFilter(platform::EUpscaler upscaler,
                                          const SPictureArea &picture) {
    // Kept where both ways keep them, else mixed.
    using engine::EBitmapFilter;
    return getFrontEndArtFilter(upscaler, picture.scale_x) == EBitmapFilter::Nearest &&
                   getFrontEndArtFilter(upscaler, picture.scale_y) == EBitmapFilter::Nearest
               ? EBitmapFilter::Nearest
               : EBitmapFilter::Smooth;
}

void displayInPicture(engine::CAlphaBitmap &bitmap, const SPictureArea &picture,
                      const common::SViewport &area, int alpha, platform::EUpscaler upscaler) {
    bitmap.displayScaled(picture.getX(area.x), picture.getY(area.y), picture.getWidth(area.width),
                         picture.getHeight(area.height), alpha,
                         getPictureArtFilter(upscaler, picture));
}

} // namespace nocturne::core
