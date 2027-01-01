#include "common/image/contentkey.h"
#include "common/math/fixed.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3i.h"
#include "core/color3i.h"
#include "core/frontend.h"
#include "core/moon/moon.h"
#include "core/moon/moon_functions.h"
#include "core/set/demonset.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/package/gamecontent.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/display.h"
#include "platform/renderer.h"
#include "platform/spriterenderer.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

constexpr int kMoonRenderFlags = 0x205;
constexpr int kFullAlpha = 0xffff;
// A quarter turn, as the original stores it.
constexpr float kBatYawOffset = std::bit_cast<float>(0x3fc90fdbU);
constexpr int kTrueColorDepth = 32;
constexpr std::uint32_t kTexelMask = 0xff;
constexpr std::uint32_t kCloudRowShift = 8;
constexpr int kCloudSide = 256;
constexpr std::uint32_t kOpaque = 0xff000000;
// Layout pixels to a texel in each layer.
constexpr std::array<float, 2> kCloudLayerScales = {2.0F, 4.0F};
// Keeps the tile's key off the texture's own.
constexpr std::string_view kCloudTileTag = "cloud tile";

common::CVector3i toVector(const std::array<int, 3> &light) {
    return {.x = light[0], .y = light[1], .z = light[2]};
}

// PADDUSB on one pixel: each byte added, saturating at 0xff.
std::uint32_t addSaturating(std::uint32_t a, std::uint32_t b) {
    std::uint32_t sum = 0;
    for (std::uint32_t shift = 0; shift < 32; shift += 8) {
        const std::uint32_t lane = ((a >> shift) & 0xffU) + ((b >> shift) & 0xffU);
        sum |= std::min(lane, 0xffU) << shift;
    }
    return sum;
}

// The cloud texel under a screen pixel at one layer's scale, which halves it per step.
std::uint8_t cloudTexel(std::span<const std::uint8_t> texels, std::uint32_t x, std::uint32_t y,
                        std::uint32_t scale_shift, std::int32_t scroll_x, std::int32_t scroll_y) {
    const std::uint32_t u =
        ((x >> scale_shift) + static_cast<std::uint32_t>(scroll_x)) & kTexelMask;
    const std::uint32_t v =
        ((y >> scale_shift) + static_cast<std::uint32_t>(scroll_y)) & kTexelMask;
    return texels[(u << kCloudRowShift) + v];
}

} // namespace

// The original also processed the sound queue here, which the audio device pulls on its own
// thread, and left the set lit for the bats; the lighting it found is put back (the decomp's
// NOCTURNE_AUTHENTIC_MENU_LIGHTING). The sky is drawn at the front end's layout: the 3D as
// large against it as at 4:3, with more sky at the sides of a wider screen, the clouds over the
// whole screen at the layout's scale and the logo placed by displayInLayout (the decomp's
// NOCTURNE_AUTHENTIC_MENU). renderBats leaves a bat past its course's last frame undrawn (the
// decomp's NOCTURNE_AUTHENTIC_MENU_BAT_WRAP).
// dropped: processAudio, the audio device pulls the sound queue on its own thread
// The moon and bats are lit by the quick light, the set going back to its spatial lights after.
// nocedit 0x00529ed0
void CMoon::render() {
    const EStyle style = getStyle();
    if (style == EStyle::Figure) {
        renderFigure();
        return;
    }
    if (style == EStyle::Tiled) {
        renderTiled();
        return;
    }
    const engine::SSkyScene &sky = getSky();
    CDemonSet &set = owners_.set;
    const common::CVector3i light_direction = set.getLightDirection();
    const int ambient = set.getAmbientBaseQuick();
    const CColor3i flat_color = set.getFlatColor();
    clearFrame();
    const bool overlay = owners_.special.beginOverlay({});
    set.setQuickLighting(true);
    renderMoon(getSkyProjection());
    renderBats();
    set.setQuickLighting(false);
    if (overlay) {
        owners_.special.endOverlay();
    }
    renderClouds();
    owners_.three_d.setBlendMode(1);
    // The timer runs to its wrap past the frames; past them, the first frame is held.
    int frame = common::truncateToInt(animation_timer_);
    if (frame < 0 || std::cmp_greater_equal(frame, animation_textures_.size())) {
        frame = 0;
    }
    displayInLayout(
        animation_textures_[static_cast<std::size_t>(frame)],
        getFrontEndLayout(owners_.screen.getWindowWidth(), owners_.screen.getWindowHeight()),
        {.x = sky.frame_x, .y = sky.frame_y, .width = sky.frame_width, .height = sky.frame_height},
        sky.frame_alpha, owners_.display.getUpscaler());
    owners_.three_d.setBlendMode(0);
    set.setLightDirection(light_direction);
    set.setAmbientBaseQuick(ambient);
    set.setFlatColor(flat_color.r, flat_color.g, flat_color.b);
}

// The hardware renderer's passes have depth of their own, so only software's is cleared.
void CMoon::clearFrame() {
    owners_.special.clearScreen();
    if (!owners_.special.getUseExternalRenderer()) {
        owners_.special.clearZBufferNative();
    }
}

// The projection is a lens, a larger one drawing larger, and spans the screen's width.
float CMoon::getSkyProjection() const {
    const int width = owners_.screen.getWindowWidth();
    const float layout_width = static_cast<float>(kFrontEndLayoutWidth) *
                               getFrontEndLayout(width, owners_.screen.getWindowHeight()).scale;
    return static_cast<float>(getSky().projection) * layout_width / static_cast<float>(width);
}

// The models stand on the backdrop, so the 3D is scaled and centred with the layout rather than
// widened. In software the screen's own viewport would centre the figures on the screen and
// project them as wide as it is; the layout's place and size keep them on the backdrop, as the
// hardware renderer's pass does.
CMoon::ELayoutScene CMoon::beginLayoutScene(const SPictureArea &picture) {
    if (!owners_.special.getUseExternalRenderer()) {
        if (owners_.screen.getWindowWidth() == kFrontEndLayoutWidth &&
            owners_.screen.getWindowHeight() == kFrontEndHeight) {
            return ELayoutScene::Screen;
        }
        // The viewport's right and bottom are its last pixels. A stretched picture's view keeps
        // the layout's projection, so it stretches with the picture.
        owners_.renderer.pushViewport(picture.left, picture.top,
                                      picture.getWidth(kFrontEndLayoutWidth) - 1,
                                      picture.getHeight(kFrontEndHeight) - 1);
        if (picture.scale_x != picture.scale_y) {
            owners_.renderer.setProjectionShape(kFrontEndLayoutWidth, kFrontEndHeight);
        }
        return ELayoutScene::Viewport;
    }
    owners_.renderer.pushViewport(0, 0, kFrontEndLayoutWidth, kFrontEndHeight);
    if (!owners_.special.beginOverlay({.scale_x = picture.scale_x,
                                       .scale_y = picture.scale_y,
                                       .offset_x = static_cast<float>(picture.left),
                                       .offset_y = static_cast<float>(picture.top)})) {
        owners_.renderer.popViewport();
        return ELayoutScene::Screen;
    }
    return ELayoutScene::Overlay;
}

void CMoon::endLayoutScene(ELayoutScene placed) {
    if (placed == ELayoutScene::Overlay) {
        owners_.special.endOverlay();
        owners_.renderer.popViewport();
    } else if (placed == ELayoutScene::Viewport) {
        owners_.renderer.popViewport();
    }
}

// The original also processed the sound queue here, which the audio device pulls on its own
// thread, and cleared only the screen; the depth is cleared as the sky's is. The lighting it
// found is put back. The original stepped each model a frame per drawing; update steps them by
// time. Without a backdrop, as BW2's, the frames are over the cleared screen. The models are lit
// by the quick light, the set going back to its spatial lights after.
// bw2 0x00502510
// bw1 0x00521e40
void CMoon::renderFigure() {
    const engine::SFigureScene &figure = getFigure();
    CDemonSet &set = owners_.set;
    const common::CVector3i light_direction = set.getLightDirection();
    const int ambient = set.getAmbientBaseQuick();
    const CColor3i flat_color = set.getFlatColor();
    clearFrame();
    const SPictureArea picture = getPictureArea(owners_.screen.getWindowWidth(),
                                                owners_.screen.getWindowHeight(), figure.fit);
    const platform::EUpscaler upscaler = owners_.display.getUpscaler();
    if (!figure.backdrop.empty()) {
        displayInPicture(backdrop_, picture,
                         {.x = 0, .y = 0, .width = kFrontEndLayoutWidth, .height = kFrontEndHeight},
                         figure.backdrop_alpha, upscaler);
    }
    const ELayoutScene placed = beginLayoutScene(picture);
    engine::CDemonRenderer &renderer = owners_.renderer;
    const std::array<double, 3> &origin = figure.camera_origin;
    renderer.setCameraOriginFromScaledPoint({.x = static_cast<float>(origin[0]),
                                             .y = static_cast<float>(origin[1]),
                                             .z = static_cast<float>(origin[2])});
    renderer.setProjectionScale(static_cast<float>(figure.projection));
    common::CMatrix3x3f rotation;
    for (std::size_t row = 0; row < rotation.m.size(); ++row) {
        rotation.m.at(row) = {.x = static_cast<float>(figure.camera_rotation.at(row * 3)),
                              .y = static_cast<float>(figure.camera_rotation.at((row * 3) + 1)),
                              .z = static_cast<float>(figure.camera_rotation.at((row * 3) + 2))};
    }
    renderer.setupCameraAndProjection(rotation);
    renderer.processCameraRelativeVertex({});
    set.setLightDirection(toVector(figure.light));
    set.setFlatColor(figure.flat[0], figure.flat[1], figure.flat[2]);
    set.setAmbientBaseQuick(figure.ambient);
    set.setQuickLighting(true);
    for (std::size_t i = 0; i < figures_.size(); ++i) {
        figures_[i]->prepareForRender(figure_frames_[i], kMoonRenderFlags, renderer, set);
    }
    set.setQuickLighting(false);
    endLayoutScene(placed);
    owners_.three_d.setBlendMode(1);
    // The x87 rounds the timer to the nearest frame, an even one on a tie; past the frames, the
    // first is shown.
    auto frame = static_cast<int>(std::lrint(static_cast<double>(animation_timer_)));
    if (frame < 0 || std::cmp_greater_equal(frame, animation_textures_.size())) {
        frame = 0;
    }
    displayInPicture(animation_textures_[static_cast<std::size_t>(frame)], picture,
                     {.x = figure.frame_x,
                      .y = figure.frame_y,
                      .width = figure.frame_width,
                      .height = figure.frame_height},
                     figure.frame_alpha, upscaler);
    owners_.three_d.setBlendMode(0);
    set.setLightDirection(light_direction);
    set.setAmbientBaseQuick(ambient);
    set.setFlatColor(flat_color.r, flat_color.g, flat_color.b);
}

// The four tiles, the hand and the overlay. BW3 stepped the tiles and the hand's alpha here,
// once a drawing; update steps them by time. The original also set BW1's camera and lit the set
// as it, with nothing to draw in 3D, and left the set lit so.
// bw3 0x004f9670
void CMoon::renderTiled() {
    const engine::STiledScroll &tiled = getTiled();
    owners_.special.clearScreen();
    const SPictureArea picture = getPictureArea(owners_.screen.getWindowWidth(),
                                                owners_.screen.getWindowHeight(), tiled.fit);
    const platform::EUpscaler upscaler = owners_.display.getUpscaler();
    // The first tile's corner is rounded to the screen once and the others kept their distance
    // from it, so the tiles move together a screen pixel at a time and stay edge to edge.
    const auto toScreen = [](double length, float scale) {
        return static_cast<int>(std::lround(length * static_cast<double>(scale)));
    };
    const int left = picture.left + toScreen(tile_columns_[0], picture.scale_x);
    const int top = picture.top + toScreen(tile_rows_[0], picture.scale_y);
    const engine::EBitmapFilter filter = getPictureArtFilter(upscaler, picture);
    // The tiles reach past the picture; BW3's 4:3 screen hid them, so the bars beside a picture
    // keeping its shape do.
    const engine::CAlphaBitmap::SBounds within{
        .left = picture.left,
        .top = picture.top,
        .right = picture.left + picture.getWidth(kFrontEndLayoutWidth),
        .bottom = picture.top + picture.getHeight(kFrontEndHeight)};
    for (const double row : tile_rows_) {
        for (const double column : tile_columns_) {
            backdrop_.displayScaledWithin(
                left + toScreen(column - tile_columns_[0], picture.scale_x),
                top + toScreen(row - tile_rows_[0], picture.scale_y),
                picture.getWidth(kFrontEndLayoutWidth), picture.getHeight(kFrontEndHeight),
                kFullAlpha, filter, within);
        }
    }
    displayInPicture(hand_, picture,
                     {.x = tiled.hand_x,
                      .y = tiled.hand_y,
                      .width = tiled.hand_width,
                      .height = tiled.hand_height},
                     static_cast<int>(std::lround(hand_alpha_)), upscaler);
    displayInPicture(overlay_, picture,
                     {.x = 0, .y = 0, .width = kFrontEndLayoutWidth, .height = kFrontEndHeight},
                     kFullAlpha, upscaler);
}

void CMoon::renderMoon(float projection_scale) {
    const engine::SSkyScene &sky = getSky();
    engine::CDemonRenderer &renderer = owners_.renderer;
    renderer.setCameraOriginFromScaledPoint({});
    renderer.setProjectionScale(projection_scale);
    renderer.setupSceneRendering({});
    const auto swing = static_cast<float>((static_cast<double>(rotation_phase_) - 0.5) * sky.swing);
    renderer.processCameraRelativeVertex(
        {.x = swing, .y = swing, .z = static_cast<float>(sky.depth)});
    owners_.set.setLightDirection(toVector(sky.moon_light));
    owners_.set.setAmbientBaseQuick(sky.moon_ambient);
    owners_.set.setFlatColor(sky.moon_flat, sky.moon_flat, sky.moon_flat);
    moon_.prepareForRender(0, kMoonRenderFlags, renderer, owners_.set);
}

// Each bat's place on its course sets the ambient level the next bat is lit by: brightest at
// the ends, darkest halfway.
void CMoon::renderBats() {
    CDemonSet &set = owners_.set;
    set.setLightDirection(toVector(getSky().bat_light));
    set.setAmbientBaseQuick(getSky().bat_ambient);
    if (!bats_enabled_) {
        return;
    }
    for (const SBat &bat : bats_) {
        if (0.0F > bat.course_position) {
            continue;
        }
        const int length = bat_courses_[static_cast<std::size_t>(bat.course_index)].getLength();
        // The original also drew a bat between its course's last frame and the wrap, at the
        // course's start, so it flashed across the moon.
        if (bat.course_position <= static_cast<float>(length - 1)) {
            renderBat(bat);
        }
        set.setAmbientBaseQuick(getBatAmbient(bat.course_position, length));
    }
}

void CMoon::renderBat(const SBat &bat) {
    engine::CDemonRenderer &renderer = owners_.renderer;
    common::CVector3f position;
    common::CVector3f euler;
    bat_courses_[static_cast<std::size_t>(bat.course_index)].evaluate(bat.course_position, position,
                                                                      euler);
    position.x += bat.random_offset.x;
    position.y += bat.random_offset.y;
    position.z += bat.random_offset.z;
    euler.y += kBatYawOffset;
    renderer.processCameraRelativeVertex(position);
    renderer.applyScaledTransform(euler, nullptr);
    bat_model_.prepareForRender(common::truncateToInt(bat.animation_frame), -1, renderer,
                                owners_.set);
    renderer.matrixPop();
}

// Two layers of the cloud texture added over the frame, the nearer at twice the scale of the
// farther. The original drew them over 640x480 whatever the mode; they cover the whole screen,
// sampled at the layout's scale so they look as they did at 480 lines, and only at 32 bits.
void CMoon::renderClouds() {
    cloud_texture_.initPalette();
    engine::IScreenDevice &screen = owners_.screen;
    if (screen.getBitsPerPixel() != kTrueColorDepth) {
        return;
    }
    if (platform::ISpriteRenderer *const sprites = screen.getSprites()) {
        renderCloudSprites(*sprites);
        return;
    }
    const std::span<const std::uint8_t> texels = cloud_texture_.getRaw();
    const std::span<const std::uint32_t, 256> palette = screen.getHardwarePalette32();
    const std::span<void *> rows = screen.getScreenRows();
    const std::int32_t scroll_x = cloud_scroll_x_ >> 16;
    const std::int32_t scroll_y = cloud_scroll_y_ >> 16;
    const auto width = static_cast<std::uint32_t>(screen.getWindowWidth());
    const auto height = static_cast<std::uint32_t>(screen.getWindowHeight());
    const float scale = getFrontEndLayout(screen.getWindowWidth(), screen.getWindowHeight()).scale;
    // Each screen column's layout column, worked out once for every row.
    std::vector<std::uint32_t> layout_x(width);
    for (std::uint32_t x = 0; x < width; ++x) {
        layout_x[x] = static_cast<std::uint32_t>(static_cast<float>(x) / scale);
    }
    // The layers' sum along a row, worked out only where the texels under it change, every two
    // layout rows; saturated, it adds to the frame as the layers do one after the other.
    std::vector<std::uint32_t> clouds(width);
    std::optional<std::uint32_t> summed_row;
    for (std::uint32_t y = 0; y < height; ++y) {
        const auto layout_y = static_cast<std::uint32_t>(static_cast<float>(y) / scale);
        if (summed_row != layout_y >> 1U) {
            summed_row = layout_y >> 1U;
            for (std::uint32_t x = 0; x < width; ++x) {
                // A texel's top six bits pick one of the palette's first 64 colours.
                const std::uint32_t near =
                    palette[cloudTexel(texels, layout_x[x], layout_y, 1, scroll_x, scroll_y) >> 2U];
                const std::uint32_t far =
                    palette[cloudTexel(texels, layout_x[x], layout_y, 2, scroll_x, scroll_y) >> 2U];
                clouds[x] = addSaturating(near, far);
            }
        }
        std::ranges::transform(std::span(static_cast<std::uint32_t *>(rows[y]), width), clouds,
                               static_cast<std::uint32_t *>(rows[y]), addSaturating);
    }
}

// Each layer as its tile repeated over the screen, moved by the scroll.
void CMoon::renderCloudSprites(platform::ISpriteRenderer &sprites) {
    const platform::SSpriteImage tile = findCloudTile(sprites);
    const auto width = static_cast<float>(owners_.screen.getWindowWidth());
    const auto height = static_cast<float>(owners_.screen.getWindowHeight());
    const float scale =
        getFrontEndLayout(owners_.screen.getWindowWidth(), owners_.screen.getWindowHeight()).scale;
    const auto scroll_x =
        static_cast<float>(static_cast<std::uint32_t>(cloud_scroll_x_ >> 16) & kTexelMask);
    const auto scroll_y =
        static_cast<float>(static_cast<std::uint32_t>(cloud_scroll_y_ >> 16) & kTexelMask);
    for (const float layer_scale : kCloudLayerScales) {
        const float texel = scale * layer_scale;
        const float side = texel * static_cast<float>(kCloudSide);
        const auto columns = static_cast<int>(std::ceil((width + (scroll_x * texel)) / side));
        const auto rows = static_cast<int>(std::ceil((height + (scroll_y * texel)) / side));
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                sprites.drawSprite({.x = (static_cast<float>(column) * side) - (scroll_x * texel),
                                    .y = (static_cast<float>(row) * side) - (scroll_y * texel),
                                    .width = side,
                                    .height = side,
                                    .blend = platform::ESpriteBlend::Add},
                                   tile);
            }
        }
    }
}

// The texture lies on its side: a texel's place across the screen picks its row.
platform::SSpriteImage CMoon::findCloudTile(platform::ISpriteRenderer &sprites) {
    const std::uint64_t key = common::getContentKey(std::as_bytes(std::span(kCloudTileTag)),
                                                    cloud_texture_.getContentKey());
    if (const std::optional<platform::SSpriteImage> kept = sprites.findImage(key)) {
        return *kept;
    }
    const std::span<const std::uint8_t> texels = cloud_texture_.getRaw();
    const std::span<const std::uint32_t, 256> palette = owners_.screen.getHardwarePalette32();
    std::vector<std::uint32_t> pixels;
    pixels.reserve(texels.size());
    for (std::uint32_t y = 0; std::cmp_less(y, kCloudSide); ++y) {
        for (std::uint32_t x = 0; std::cmp_less(x, kCloudSide); ++x) {
            pixels.push_back(palette[cloudTexel(texels, x, y, 0, 0, 0) >> 2U] | kOpaque);
        }
    }
    return sprites.keepImage(key, {.width = kCloudSide, .height = kCloudSide}, pixels);
}

} // namespace nocturne::core
