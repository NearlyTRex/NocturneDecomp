#include "core/dcamera/demoncamera.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/random/watcomrandom.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/fog.h"
#include "core/dcamera/foggrid.h"
#include "core/dcamera/gammacurve.h"
#include "engine/drender/demonrenderer.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

// The widest display the scene is drawn at before it is scaled up.
constexpr int kMaxDisplayWidth = 320;
constexpr int kAspectWidth = 4;
constexpr int kAspectHeight = 3;
constexpr int kGammaOne = 0x10000;
constexpr int kLevelCount = 256;
constexpr int kMaxLevel = 255;
constexpr double kLevelFraction = 1.0 / kMaxLevel;
constexpr double kFixed16 = 65536.0;
constexpr float kFixed8 = 256.0F;
constexpr float kWorldPerFixed8 = 1.0F / kFixed8;
// A ray's gathered fog is 2.14; a level of it, 0 to 255, is the top byte of the fog's 0 to 0xffff.
constexpr unsigned kFogFractionBits = 14;
constexpr unsigned kLevelToFogShift = 8;
constexpr double kFullIntensity = 65535.0;
// Each fog density is averaged with its six neighbours.
constexpr unsigned kFogNeighbourhood = 7;
constexpr std::size_t kFogMask = SFogGrid::kSize - 1;
// A background scene draws 32-bit pixels, red above green above blue.
constexpr int kBackgroundBitsPerPixel = 32;
constexpr int kRedBitPosition = 16;
constexpr int kGreenBitPosition = 8;
constexpr int kBlueBitPosition = 0;

[[nodiscard]] std::uint32_t repeatLevel(int level) {
    const auto byte = static_cast<std::uint32_t>(level) & 0xffU;
    return byte | (byte << 8U) | (byte << 16U) | (byte << 24U);
}

// Filled x by y by z with the CRT stream's low bytes, then smoothed in place in the same order,
// so each density averages neighbours already smoothed with ones not yet. The draws are cosmetic,
// off the CRT stream and never the sim's (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x0044bba0
void generateFogGrid(SFogGrid &fog, common::CWatcomRandom &crt_random) {
    for (std::size_t x = 0; x < SFogGrid::kSize; ++x) {
        for (std::size_t y = 0; y < SFogGrid::kSize; ++y) {
            for (SFogGrid::Plane &plane : fog.planes) {
                plane[y][x] = static_cast<std::uint8_t>(crt_random.rand());
            }
        }
    }
    for (std::size_t x = 0; x < SFogGrid::kSize; ++x) {
        for (std::size_t y = 0; y < SFogGrid::kSize; ++y) {
            for (std::size_t z = 0; z < SFogGrid::kSize; ++z) {
                SFogGrid::Plane &plane = fog.planes[z];
                const unsigned sum = plane[y][(x + 1) & kFogMask] + plane[y][(x - 1) & kFogMask] +
                                     plane[(y + 1) & kFogMask][x] + plane[(y - 1) & kFogMask][x] +
                                     plane[y][x] + fog.planes[(z - 1) & kFogMask][y][x] +
                                     fog.planes[(z + 1) & kFogMask][y][x];
                plane[y][x] = static_cast<std::uint8_t>(sum / kFogNeighbourhood);
            }
        }
    }
    resetFogSamplingOffset(fog);
}

} // namespace

// The original read outside the palette for an index past its ends.
int CDemonCamera::paletteLevel(int index) const {
    const auto entry = static_cast<std::size_t>(std::clamp(index, 0, kMaxLevel));
    return static_cast<int>(owners_.tables.lightmap_palette[entry] & 0xffU);
}

void CDemonCamera::passFogColor() const {
    const CColor3i &index = owners_.tables.fog_color_index;
    static_cast<void>(owners_.special.setFogColor(paletteLevel(index.r), paletteLevel(index.g),
                                                  paletteLevel(index.b)));
}

// deferred: the scene not yet open, with beginScene and endScene
// nocedit 0x0044c030
CDemonCamera::CDemonCamera(const SDemonCameraOwners &owners) : owners_(owners) {}

// nocedit 0x0044c090
CDemonCamera::~CDemonCamera() = default;

// nocedit 0x0044c0f0
void CDemonCamera::initLookupTable() {
    generateGammaPalette(kGammaOne);
    init(owners_.screen.getWindowHeight());
    generateFogGrid();
    for (std::size_t a = 0; a < SCameraTables::kLookupSize; ++a) {
        for (std::size_t b = 0; b < SCameraTables::kLookupSize; ++b) {
            owners_.tables.lookup_table[(a * SCameraTables::kLookupSize) + b] =
                static_cast<std::uint8_t>((a * b) / SCameraTables::kLookupSize);
        }
    }
}

// The original left 4 KB spare past each buffer, and 16 bytes to align it.
// nocedit 0x0044c190
// bw1 0x0044cc30
// bw2 0x0043b570
// bw3 0x00448d70
void CDemonCamera::init(int screen_height) {
    free();
    owners_.tables.screen_width = (screen_height * kAspectWidth) / kAspectHeight;
    owners_.tables.screen_height = screen_height;
    framebuffer_height_ = std::min(screen_height, kMaxFramebufferHeight);
    framebuffer_width_ = (framebuffer_height_ * kAspectWidth) / kAspectHeight;
    scale_factor_ = 1;
    display_width_ = framebuffer_width_;
    display_height_ = framebuffer_height_;
    owners_.tables.downscale_iterations = 0;
    while (display_width_ > kMaxDisplayWidth) {
        display_width_ /= 2;
        display_height_ /= 2;
        ++owners_.tables.downscale_iterations;
        scale_factor_ *= 2;
    }
    const std::size_t pixels = static_cast<std::size_t>(framebuffer_width_) *
                               static_cast<std::size_t>(framebuffer_height_);
    framebuffer_.assign(pixels, 0);
    zbuffer_.assign(pixels, 0);
}

// nocedit 0x0044c360
// bw1 0x0044cdf0
// bw2 0x0043b730
// bw3 0x00448f30
void CDemonCamera::free() {
    framebuffer_.clear();
    zbuffer_.clear();
    forgetDirtyRects();
}

void CDemonCamera::forgetDirtyRects() {
    dirty_rects_.clear();
    dirty_rects_overflowed_ = false;
}

// nocedit 0x004529a0
void CDemonCamera::generateFogGrid() {
    core::generateFogGrid(owners_.tables.fog_grid, owners_.crt_random);
}

// nocedit 0x004528e0
void CDemonCamera::setEffectIntensity(float intensity) {
    corona_blend_factor_ = common::truncateToInt(static_cast<double>(intensity) * kFullIntensity);
}

// nocedit 0x00453640
void CDemonCamera::initCameraFog(const SFog &fog_config) {
    owners_.tables.fog_color_index = fog_config.color_index;
    passFogColor();
    SFogGrid &grid = owners_.tables.fog_grid;
    grid.scroll_vector = {
        .x = common::truncateToInt(static_cast<double>(fog_config.scroll.x) * kFixed16),
        .y = common::truncateToInt(static_cast<double>(fog_config.scroll.y) * kFixed16),
        .z = common::truncateToInt(static_cast<double>(fog_config.scroll.z) * kFixed16)};
    grid.height_threshold = common::truncateToInt(fog_config.height_threshold * kFixed8);
    grid.density_multiplier =
        common::truncateToInt(static_cast<double>(fog_config.density_multiplier) * kFixed16);
}

// Checked against nocedit's own code for every gamma from 0x8000 to 0x10000; only a gamma of one
// differs, where the original's table is not the identity.
// nocedit 0x00453bd0
void CDemonCamera::generateGammaPalette(int gamma_value) {
    const float exponent = gammaExponent(gamma_value);
    for (int level = 0; level < kLevelCount; ++level) {
        owners_.tables.lightmap_palette[static_cast<std::size_t>(level)] = repeatLevel(
            applyGammaCurve(static_cast<double>(level) * kLevelFraction, exponent, kMaxLevel));
    }
    passFogColor();
}

const std::string &CDemonCamera::getCameraName() const {
    return camera_name_;
}

// The viewport is the camera's frame (the decomp's windowed fix), where the original took the
// screen's size.
// deferred: the camera shake's attack, sustain and decay and the screen's jitter, which stay
//   still until a shake starts, with initCameraShake
// deferred: each frame's console trace of the shake's stage, completed with its level and a
//   newline, with initCameraShake (the decomp's NOCTURNE_AUTHENTIC_CAMERA_SHAKE_TRACE)
// The original also kept the frame as the scene's viewport, which only told restoreZBufferRect
// whether a rectangle met the frame.
// nocedit 0x0044c430
void CDemonCamera::beginScene(int skip_clear_buffers) {
    if (scene_open_) {
        common::displayErrorAndQuit("CDemonCamera::beginScene - Scene already open!");
    }
    scene_open_ = true;
    setSceneCamera(skip_clear_buffers);
    skip_clear_buffers_ = skip_clear_buffers != 0;
    engine::CDemonRenderer &renderer = owners_.renderer;
    renderer.pushViewport(0, 0, framebuffer_width_ - 1, framebuffer_height_ - 1);
    forgetDirtyRects();
    renderer.setCameraOriginFromScaledPoint(getPosition());
    renderer.setProjectionScale(getFocalLength());
    renderer.setupCameraAndProjection(getRotationMatrix());
    if (skip_clear_buffers == 0) {
        clearSceneBuffers();
    }
    updateTransformMatrices();
}

void CDemonCamera::clearSceneBuffers() {
    engine::CSpecial &special = owners_.special;
    if (special.getUseDirect3D()) {
        static_cast<void>(special.beginScene());
    }
    special.clearScreen();
    special.clearZBufferNative();
    if (special.getUseExternalRenderer()) {
        static_cast<void>(special.clear());
        static_cast<void>(special.clearZBuffer());
    }
}

bool CDemonCamera::isSceneOpen() const {
    return scene_open_;
}

// nocedit 0x0044cb80
void CDemonCamera::endScene(int skip_zbuffer_copy) {
    if (!scene_open_) {
        common::displayErrorAndQuit("CDemonCamera::endScene - Scene not open!");
    }
    scene_open_ = false;
    engine::CSpecial &special = owners_.special;
    if (special.getUseDirect3D()) {
        static_cast<void>(special.endScene());
    }
    if (!skip_clear_buffers_ && skip_zbuffer_copy == 0) {
        if (special.getUseExternalRenderer()) {
            static_cast<void>(special.masterZBuffer(0));
        }
        saveZBufferScanlines();
    }
    owners_.renderer.popViewport();
    resetSceneCamera();
}

// nocedit 0x0044c3e0
void CDemonCamera::setSceneCamera(int skip_clear_buffers) {
    owners_.tables.scene_camera = this;
    owners_.tables.kept_camera = skip_clear_buffers != 0 ? this : nullptr;
}

// The original also set the fog's colour as the blends' solid colour, which the composite works
// out again before it blends.
// nocedit 0x004537d0
void CDemonCamera::setupPerspectiveAndFog(common::CVector3f *position,
                                          platform::SProjectedVertex *projected_vertex) {
    SCameraTables &tables = owners_.tables;
    if (position == nullptr || tables.background_scene_depth != 0) {
        tables.perspective_reciprocal = 0;
        return;
    }
    common::CVector3i world_position = position->toFixed8();
    tables.perspective_reciprocal = getFogValueAtPosition(&world_position, projected_vertex);
}

// The fog gathered from the camera to the place, as a level 0 to 255 in the top byte. The ray's
// length is worked out in floats, squared and summed at the x87's precision. The original gave
// 0xffff past level 255, which the most fog a ray gathers only just reaches.
// nocedit 0x00453700
// nocturne 0x004475a0
// bw1 0x00454360
// bw2 0x00442cb0
// bw3 0x004504b0
int CDemonCamera::getFogValueAtPosition(common::CVector3i *world_position,
                                        platform::SProjectedVertex * /*projected_vertex*/) {
    const common::CVector3i &place = *world_position;
    const auto toWorld = [](int from, int to) {
        return common::CExtendedFloat(static_cast<float>(common::wrappingSubtract(to, from)) *
                                      kWorldPerFixed8);
    };
    const common::CExtendedFloat x = toWorld(camera_origin_.x, place.x);
    const common::CExtendedFloat y = toWorld(camera_origin_.y, place.y);
    const common::CExtendedFloat z = toWorld(camera_origin_.z, place.z);
    const common::CExtendedFloat distance = (((y * y) + (x * x)) + (z * z)).sqrt();
    const int ray_length =
        (distance * common::CExtendedFloat(static_cast<double>(kFixed8))).truncateToInt();
    const std::uint32_t gathered =
        sampleFogAlongRay(owners_.tables.fog_grid, camera_origin_, place, ray_length);
    const std::uint32_t level =
        (gathered * static_cast<std::uint32_t>(kMaxLevel)) >> kFogFractionBits;
    return static_cast<int>(level << kLevelToFogShift);
}

// nocedit 0x0044c410
void CDemonCamera::resetSceneCamera() {
    owners_.tables.kept_camera = nullptr;
    owners_.tables.scene_camera = nullptr;
}

// nocedit 0x0044c740
void CDemonCamera::pushRect(const CRect &rect) {
    if (dirty_rects_.size() >= kMaxDirtyRects) {
        dirty_rects_overflowed_ = true;
        return;
    }
    dirty_rects_.push_back(rect);
}

// The original merged each row's rectangles into spans before copying them, which copies the
// same depths. Its copy went to 8-byte boundaries, a depth or so past a rectangle's sides, and
// copied a few even for a rectangle wholly past the frame's right.
// nocedit 0x0044c860
void CDemonCamera::restoreZBufferRectArray() {
    if (owners_.special.getUseExternalRenderer()) {
        static_cast<void>(owners_.special.restoreZBuffer(
            0, 0, 0, owners_.screen.getWindowWidth() - 1, owners_.screen.getWindowHeight() - 1));
        return;
    }
    if (dirty_rects_overflowed_) {
        restoreDepths({.x_min = 0,
                       .x_max = framebuffer_width_ - 1,
                       .y_min = 0,
                       .y_max = framebuffer_height_ - 1});
        return;
    }
    for (const CRect &rect : dirty_rects_) {
        restoreDepths({.x_min = std::max(rect.x_min, 0),
                       .x_max = std::min(rect.x_max, framebuffer_width_ - 1),
                       .y_min = std::max(rect.y_min, 0),
                       .y_max = std::min(rect.y_max, framebuffer_height_ - 1)});
    }
}

// The original's restoreZBufferRect, which restoreZBufferRectArray gave the whole frame; its test
// that the rectangle met the scene's viewport always passed there.
// nocedit 0x0044c780
void CDemonCamera::restoreDepths(const CRect &rect) {
    if (rect.x_min > rect.x_max) {
        return;
    }
    const std::span<std::uint32_t *> depth_rows = owners_.screen.getZBufferRows();
    const auto width = static_cast<std::size_t>(framebuffer_width_);
    const std::size_t count = static_cast<std::size_t>(rect.x_max - rect.x_min) + 1;
    for (int row = rect.y_min; row <= rect.y_max; ++row) {
        const std::size_t from =
            (static_cast<std::size_t>(row) * width) + static_cast<std::size_t>(rect.x_min);
        std::copy_n(zbuffer_.begin() + static_cast<std::ptrdiff_t>(from), count,
                    depth_rows[static_cast<std::size_t>(row)] + rect.x_min);
    }
}

// nocedit 0x004511c0
void CDemonCamera::lockAndRenderToBuffer(int frame_time) {
    engine::CSpecial &special = owners_.special;
    const bool held = owners_.screen.getWindowHeight() > kMaxFramebufferHeight;
    if (!held) {
        static_cast<void>(special.lockFrame());
    } else if (special.lockHoldBuffer() == 0) {
        common::displayErrorAndQuit(
            "Unable to lock hold buffer.   Please set 640x480 as your resolution.");
    }
    compositeLightmapToFramebuffer(frame_time);
    if (held) {
        static_cast<void>(special.unlockHoldBuffer());
    } else {
        static_cast<void>(special.unlockFrame());
    }
    if (special.getUseDirect3D()) {
        static_cast<void>(special.beginScene());
    }
}

const SDemonCameraOwners &CDemonCamera::getOwners() const {
    return owners_;
}

void CDemonCamera::setSceneOpen(bool open, bool skip_clear_buffers) {
    scene_open_ = open;
    skip_clear_buffers_ = skip_clear_buffers;
}

bool CDemonCamera::getSkipClearBuffers() const {
    return skip_clear_buffers_;
}

std::span<const CRect> CDemonCamera::getDirtyRects() const {
    return dirty_rects_;
}

bool CDemonCamera::getDirtyRectsOverflowed() const {
    return dirty_rects_overflowed_;
}

// nocedit 0x00454450
void CDemonCamera::saveZBufferScanlines() {
    const std::span<std::uint32_t *> depth_rows = owners_.screen.getZBufferRows();
    const auto width = static_cast<std::size_t>(framebuffer_width_);
    for (std::size_t row = 0; std::cmp_less(row, framebuffer_height_); ++row) {
        std::copy_n(depth_rows[row], width,
                    zbuffer_.begin() + static_cast<std::ptrdiff_t>(row * width));
    }
}

// nocedit 0x004544a0
void CDemonCamera::restoreZBufferScanlines() {
    const std::span<std::uint32_t *> depth_rows = owners_.screen.getZBufferRows();
    const auto width = static_cast<std::size_t>(framebuffer_width_);
    for (std::size_t row = 0; std::cmp_less(row, framebuffer_height_); ++row) {
        std::copy_n(zbuffer_.begin() + static_cast<std::ptrdiff_t>(row * width), width,
                    depth_rows[row]);
    }
}

// The screen's rows are kept as many as it has, where the original kept the window's height of
// them.
// deferred: the projection as the background scene sets it, and the renderer's camera and
//   viewport, with testVisibility
// nocedit 0x0044cc70
void CDemonCamera::beginBackgroundScene() {
    if (!scene_open_) {
        common::displayErrorAndQuit("CDemonCamera::beginBackgroundScene - Scene not open");
    }
    SCameraTables &tables = owners_.tables;
    ++tables.background_scene_depth;
    if (tables.background_scene_depth != 1) {
        return;
    }
    engine::IScreenDevice &screen = owners_.screen;
    const std::span<void *> rows = screen.getScreenRows();
    engine::SColorChannels &channels = screen.getColorChannels();
    tables.background_save = {.bits_per_pixel = screen.getBitsPerPixel(),
                              .use_external_renderer = owners_.special.getUseExternalRenderer(),
                              .screen_rows = {rows.begin(), rows.end()},
                              .channels = channels};
    screen.setBitsPerPixel(kBackgroundBitsPerPixel);
    owners_.special.setUseExternalRenderer(false);
    channels.red.bit_position = kRedBitPosition;
    channels.green.bit_position = kGreenBitPosition;
    channels.blue.bit_position = kBlueBitPosition;
    const auto width = static_cast<std::size_t>(framebuffer_width_);
    for (std::size_t row = 0; std::cmp_less(row, framebuffer_height_); ++row) {
        rows[row] = framebuffer_.data() + (row * width);
    }
    owners_.renderer.pushViewport(0, 0, framebuffer_width_ - 1, framebuffer_height_ - 1);
}

// No caller asks for the depths back, so the original's copy of them into the camera's buffer,
// which read each row from a frame's width in, and its hand-over to the hardware renderer are
// left out.
// deferred: the projection as the background scene leaves it, with testVisibility
// nocedit 0x0044cdf0
void CDemonCamera::endBackgroundScene(int /*restore_zbuffer*/) {
    SCameraTables &tables = owners_.tables;
    --tables.background_scene_depth;
    if (tables.background_scene_depth != 0) {
        return;
    }
    owners_.renderer.popViewport();
    engine::IScreenDevice &screen = owners_.screen;
    const SBackgroundSave &saved = tables.background_save;
    screen.setBitsPerPixel(saved.bits_per_pixel);
    owners_.special.setUseExternalRenderer(saved.use_external_renderer);
    std::ranges::copy(saved.screen_rows, screen.getScreenRows().begin());
    screen.getColorChannels() = saved.channels;
}

void CDemonCamera::setCameraName(std::string_view camera_name) {
    camera_name_ = camera_name;
}

float CDemonCamera::getMaxDistance() const {
    return max_distance_;
}

void CDemonCamera::setMaxDistance(float max_distance) {
    max_distance_ = max_distance;
}

int CDemonCamera::getFramebufferWidth() const {
    return framebuffer_width_;
}

int CDemonCamera::getFramebufferHeight() const {
    return framebuffer_height_;
}

int CDemonCamera::getScaleFactor() const {
    return scale_factor_;
}

int CDemonCamera::getDisplayWidth() const {
    return display_width_;
}

int CDemonCamera::getDisplayHeight() const {
    return display_height_;
}

std::span<const std::uint32_t> CDemonCamera::getFramebuffer() const {
    return framebuffer_;
}

std::span<const std::uint32_t> CDemonCamera::getZBuffer() const {
    return zbuffer_;
}

int CDemonCamera::getCoronaBlendFactor() const {
    return corona_blend_factor_;
}

} // namespace nocturne::core
