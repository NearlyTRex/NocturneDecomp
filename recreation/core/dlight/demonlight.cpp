#include "core/dlight/demonlight.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/dcamera.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfilter/demonfilter.h"
#include "core/dlight/dlight.h"
#include "engine/drender/demonrenderer.h"
#include "engine/polygonstate.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

// What a filter buffer holds: a 256 by 256 filter.
constexpr std::size_t kFilterBufferSize = 0x10000;
// The shadow shifts start at 8, the 24.8 fraction, before the map's and the filter's sizes.
constexpr int kShadowShiftBase = 8;
constexpr int kFullFilterWidth = 0x100;
constexpr unsigned kBlendShift = 16;
constexpr int kFractionMask = 0xff;
constexpr int kFractionBits = 8;
constexpr float kGlobalFilterScale = 7.0F;
constexpr float kPlayerFilterScale = 3.0F;
constexpr std::size_t kBitsPerByte = 8;
constexpr int kBitsPerByteInt = 8;
constexpr unsigned kBitInByteMask = 7;
// Nothing is drawn at the far depth; a depth is the world's in 24.8.
constexpr std::uint16_t kFarShadowDepth = 0xffff;
constexpr float kDepthToWorld = 1.0F / 256.0F;
// A projected point's 16.16, rounded on an odd column or row of the camera's display.
constexpr int kScreenFractionBits = 16;
constexpr int kOddColumnRounding = 0x4000;
constexpr int kOddRowRounding = 0x8000;
// Half a depth, in the rasteriser's 24.8 of the 24.8 depth.
constexpr int kKeptMapDepthBias = 0x8000;
// The beam's corona is a cone from the light to a rim of 16 corners at its reach, its width the
// lens's at the focal length, and a cap over the rim.
constexpr std::size_t kRimCorners = 16;
constexpr int kCapFanTriangles = 14;
constexpr double kTwoPi = 6.2831853070000001;
constexpr double kRimStep = 1.0 / 16.0;
constexpr double kLensWidth = 18.0;
constexpr auto kToLensWidth = static_cast<float>(1.0 / 18.0);
constexpr int kUnitNormal = 0xffff;
constexpr double kOne248 = 256.0;

[[nodiscard]] int toFixed248(float value) {
    return static_cast<int>(std::nearbyint(double{value} * kOne248));
}

[[nodiscard]] int log2Floor(int value) {
    int shift = 0;
    for (; value > 1; value >>= 1) {
        ++shift;
    }
    return shift;
}

} // namespace

// deferred: the volumetric beam off, with the light's scene rendering
// nocedit 0x004726a0
CDemonLight::CDemonLight(const SDemonLightOwners &owners, int shadow_map_width,
                         int shadow_map_height)
    : CDemonCamera(owners.camera), global_filters_(owners.global_filters),
      player_filters_(owners.player_filters), shadow_map_width_(shadow_map_width),
      shadow_map_height_(shadow_map_height) {
    setMaxDistance(kDefaultMaxDistance);
}

// nocedit 0x00472760
CDemonLight::~CDemonLight() = default;

// The original left 16 bytes and 512 spare past the shadow map to align it.
// nocedit 0x004727c0
// bw1 0x00462590
// bw2 0x00449d90
// bw3 0x0045c2a0
void CDemonLight::init() {
    free();
    const std::size_t texels =
        static_cast<std::size_t>(shadow_map_width_) * static_cast<std::size_t>(shadow_map_height_);
    shadow_depth_buffer_.assign(texels, 0);
    lightmap_visibility_bits_.assign(texels / kBitsPerByte, 0);
    applyFilter(pickFilter(global_filters_, kGlobalFilterScale), 0, 0, 0);
}

// The original went on pointing the beam at the filter buffer it had freed.
// nocedit 0x004728b0
// bw1 0x00462670
// bw2 0x00449e70
// bw3 0x0045c380
void CDemonLight::free() {
    shadow_depth_buffer_.clear();
    freeMasterZBuffer();
    lightmap_visibility_bits_.clear();
    filter_buffer_.clear();
    precomputed_lighting_textures_ = {};
}

// nocedit 0x00474720
// bw1 0x00463de0
// bw2 0x0044b5b0
// bw3 0x0045daf0
void CDemonLight::allocateFilter() {
    filter_buffer_.assign(kFilterBufferSize, 0);
}

// nocedit 0x00474770
void CDemonLight::applyFilter(const CDemonFilter &filter, int filter_index, int filter_pos_x,
                              int filter_pos_y) {
    precomputed_lighting_textures_ = filter.getData();
    texture_width_ = filter.getSize();
    texture_height_ = filter.getCount();
    texture_row_shift_ = log2Floor(texture_width_);
    texture_col_shift_ = texture_row_shift_;
    int shift = kShadowShiftBase + log2Floor(shadow_map_width_);
    for (int width = texture_width_; width < kFullFilterWidth; width *= 2) {
        ++shift;
    }
    shadow_x_shift_ = shift - filter_index;
    shadow_y_shift_ = shift - filter_index;
    texture_coord_mask_ = static_cast<unsigned>(texture_width_ - 1);
    if (!filter_buffer_.empty()) {
        blendFilterIntoBuffer(filter.getData(), filter_pos_x, filter_pos_y);
        precomputed_lighting_textures_ = filter_buffer_;
    }
    filter_name_ = filter.getName();
}

// Each texel is the bilinear blend of the four it falls between, in 256ths, wrapping at the
// filter's edges.
void CDemonLight::blendFilterIntoBuffer(std::span<const std::uint8_t> levels, int filter_pos_x,
                                        int filter_pos_y) {
    const int column_mask = texture_width_ - 1;
    const int row_mask = texture_height_ - 1;
    const unsigned fraction_x = static_cast<unsigned>(filter_pos_x) & kFractionMask;
    const unsigned fraction_y = static_cast<unsigned>(filter_pos_y) & kFractionMask;
    const int start_x = filter_pos_x >> kFractionBits;
    const int start_y = filter_pos_y >> kFractionBits;
    const auto level = [&levels](int row, int column) -> unsigned {
        return levels[static_cast<std::size_t>(row) + static_cast<std::size_t>(column)];
    };
    std::size_t out = 0;
    for (int y = 0; y < texture_height_; ++y) {
        const int top = ((start_y + y) & row_mask) * texture_width_;
        const int bottom = ((start_y + y + 1) & row_mask) * texture_width_;
        for (int x = 0; x < texture_width_; ++x, ++out) {
            const int left = (start_x + x) & column_mask;
            const int right = (start_x + x + 1) & column_mask;
            const unsigned lower = (level(bottom, right) * fraction_x) +
                                   (level(bottom, left) * (kFractionMask - fraction_x));
            const unsigned upper = (level(top, right) * fraction_x) +
                                   ((kFractionMask - fraction_x) * level(top, left));
            filter_buffer_[out] = static_cast<std::uint8_t>(
                ((fraction_y * lower) + ((kFractionMask - fraction_y) * upper)) >> kBlendShift);
        }
    }
}

// nocedit 0x004765e0
void CDemonLight::setVolumetricIntensity(float intensity) {
    volumetric_intensity_ = intensity;
    if (shadow_map_width_ > kMaxGlobalFilterWidth) {
        applyFilter(pickFilter(player_filters_, kPlayerFilterScale), 0, 0, 0);
        return;
    }
    applyFilter(pickFilter(global_filters_, kGlobalFilterScale), 0, 0, 0);
}

// The original read past the filters for an intensity above one or below zero.
const CDemonFilter &CDemonLight::pickFilter(std::span<const CDemonFilter> filters,
                                            float scale) const {
    const int index = common::truncateToInt(static_cast<double>(volumetric_intensity_) *
                                            static_cast<double>(scale));
    return filters[static_cast<std::size_t>(
        std::clamp(index, 0, static_cast<int>(filters.size()) - 1))];
}

bool CDemonLight::isLightEnabled() const {
    return light_enabled_;
}

void CDemonLight::setLightEnabled(bool light_enabled) {
    light_enabled_ = light_enabled;
}

bool CDemonLight::isAntialiasingEnabled() const {
    return antialiasing_enabled_;
}

void CDemonLight::setAntialiasingEnabled(bool antialiasing_enabled) {
    antialiasing_enabled_ = antialiasing_enabled;
}

int CDemonLight::getShadowBoundsMode() const {
    return shadow_bounds_mode_;
}

void CDemonLight::setShadowBoundsMode(int shadow_bounds_mode) {
    shadow_bounds_mode_ = shadow_bounds_mode;
}

int CDemonLight::getShadowMapWidth() const {
    return shadow_map_width_;
}

int CDemonLight::getShadowMapHeight() const {
    return shadow_map_height_;
}

std::span<const std::uint16_t> CDemonLight::getShadowDepthBuffer() const {
    return shadow_depth_buffer_;
}

std::span<const std::uint8_t> CDemonLight::getLightmapVisibilityBits() const {
    return lightmap_visibility_bits_;
}

std::span<const std::uint8_t> CDemonLight::getPrecomputedLightingTextures() const {
    return precomputed_lighting_textures_;
}

int CDemonLight::getTextureWidth() const {
    return texture_width_;
}

int CDemonLight::getTextureHeight() const {
    return texture_height_;
}

int CDemonLight::getTextureRowShift() const {
    return texture_row_shift_;
}

int CDemonLight::getTextureColShift() const {
    return texture_col_shift_;
}

unsigned CDemonLight::getTextureCoordMask() const {
    return texture_coord_mask_;
}

int CDemonLight::getShadowXShift() const {
    return shadow_x_shift_;
}

int CDemonLight::getShadowYShift() const {
    return shadow_y_shift_;
}

const std::string &CDemonLight::getFilterName() const {
    return filter_name_;
}

int CDemonLight::getTransformScaleFactor() const {
    return transform_scale_factor_;
}

void CDemonLight::setTransformScaleFactor(int transform_scale_factor) {
    transform_scale_factor_ = transform_scale_factor;
}

float CDemonLight::getVolumetricIntensity() const {
    return volumetric_intensity_;
}

bool CDemonLight::hasFilterBuffer() const {
    return !filter_buffer_.empty();
}

// A scene that keeps the map draws the actors into it, each depth pushed back by a half so an
// actor doesn't shadow its own lit side; the push stays on every draw until a scene clears its
// map, as the original's global did.
// nocedit 0x00472a80
void CDemonLight::beginScene(int skip_clear_buffers) {
    if (isSceneOpen()) {
        common::displayErrorAndQuit("CDemonLight::beginScene - Scene already open");
    }
    setSceneOpen(true, skip_clear_buffers != 0);
    setSceneCamera(skip_clear_buffers);
    const SDemonCameraOwners &owners = getOwners();
    engine::CDemonRenderer &renderer = owners.renderer;
    renderer.pushViewport(0, 0, shadow_map_width_ - 1, shadow_map_height_ - 1);
    forgetDirtyRects();
    renderer.setCameraOriginFromScaledPoint(getPosition());
    renderer.setProjectionScale(getFocalLength());
    renderer.setupCameraAndProjection(getRotationMatrix());
    renderer.scaleTransformY(transform_scale_factor_);
    if (skip_clear_buffers == 0) {
        std::ranges::fill(shadow_depth_buffer_, kFarShadowDepth);
    }
    const std::span<void *> rows = owners.screen.getScreenRows();
    const auto height = static_cast<std::size_t>(shadow_map_height_);
    const auto width = static_cast<std::size_t>(shadow_map_width_);
    saved_screen_rows_.assign(rows.begin(), rows.begin() + static_cast<std::ptrdiff_t>(height));
    for (std::size_t row = 0; row < height; ++row) {
        rows[row] = shadow_depth_buffer_.data() + (row * width);
    }
    updateTransformMatrices();
    renderer.setShadowPass(1);
    renderer.setRasterizerDepthBias(skip_clear_buffers == 0 ? 0 : kKeptMapDepthBias);
}

// nocedit 0x00472d30
void CDemonLight::endScene(int /*restore_viewport_state*/) {
    if (!isSceneOpen()) {
        common::displayErrorAndQuit("CDemonLight::endScene - Scene not open");
    }
    if (!getSkipClearBuffers()) {
        std::uint16_t farthest = 0;
        for (const std::uint16_t depth : shadow_depth_buffer_) {
            if (depth != kFarShadowDepth) {
                farthest = std::max(farthest, depth);
            }
        }
        setMaxDistance(static_cast<float>(farthest) * kDepthToWorld);
    }
    const SDemonCameraOwners &owners = getOwners();
    owners.renderer.setShadowPass(0);
    owners.renderer.popViewport();
    std::ranges::copy(saved_screen_rows_, owners.screen.getScreenRows().begin());
    resetSceneCamera();
    setSceneOpen(false, getSkipClearBuffers());
}

// nocedit 0x004735c0
void CDemonLight::clearCircularShadowMapEdges() {
    if (shadow_bounds_mode_ == 0) {
        return;
    }
    const int width = shadow_map_width_;
    const int height = shadow_map_height_;
    const int radius_squared = (width * height) / 4;
    const auto clear = [this, width](int x, int y) {
        shadow_depth_buffer_[(static_cast<std::size_t>(width) * static_cast<std::size_t>(y)) +
                             static_cast<std::size_t>(x)] = 0;
    };
    for (int y = 0; y < height / 2; ++y) {
        for (int x = 0; x < width / 2; ++x) {
            const int across = (width / 2) - x;
            const int down = (height / 2) - y;
            if ((across * across) + (down * down) > radius_squared) {
                clear(x, y);
                clear(width - 1 - x, y);
                clear(width - 1 - x, height - 1 - y);
                clear(x, height - 1 - y);
            }
        }
    }
}

// The original also gave the rim a light of none and the tip a whole one, which only the rows'
// ends' light read, which nothing did; its tip is a global nothing sets, so the light's own place.
// Its cap's fan begins with a triangle of no area and leaves out the one between the rim's last
// two corners and its first.
// deferred: the beam's volumetric shafts, with halos on and the set's fog thick enough, with
//   renderExternalVolumetricShafts
// unverified: the rim's corners' last bit, which the original took from the x87's FCOS and FSIN
//   of the extended angle where this takes double's, by running it in the machine-code oracle
// nocedit 0x004736c0
void CDemonLight::renderCoronaGeometry() {
    const SDemonCameraOwners &owners = getOwners();
    engine::CDemonRenderer &renderer = owners.renderer;
    const common::CVector3f &place = getPosition();
    renderer.processCameraRelativeVertex(place);
    renderer.applyScaledTransform(getRotationMatrix().getEulerAngles(), nullptr);
    const float max_distance = getMaxDistance();
    const double spread =
        (common::CExtendedFloat(kLensWidth) / common::CExtendedFloat(getFocalLength()) *
         common::CExtendedFloat(max_distance))
            .toFloat();
    const int reach = toFixed248(max_distance);
    const std::span<platform::SRenderVertex> vertices = renderer.getVertexBuffer();
    for (std::size_t corner = 0; corner < kRimCorners; ++corner) {
        const double angle = static_cast<double>(corner) * kTwoPi * kRimStep;
        owners.special.transformAndProjectPoint(
            vertices[corner].projected_vertex,
            {.x = toFixed248(static_cast<float>(std::cos(angle) * spread)),
             .y = toFixed248(static_cast<float>(std::sin(angle) * spread)),
             .z = reach});
    }
    owners.special.transformAndProjectPoint(vertices[kRimCorners].projected_vertex, {});
    renderer.setRenderingState(true);
    common::CVector3f eye;
    renderer.getCameraOriginWorld(&eye);
    const common::CVector3f local = getRotationMatrix().transformVectorTranspose(
        {.x = eye.x - place.x, .y = eye.y - place.y, .z = eye.z - place.z});
    const float lens = getFocalLength();
    const float across = (common::CExtendedFloat(lens) * common::CExtendedFloat(kToLensWidth) *
                          common::CExtendedFloat(local.x))
                             .toFloat();
    const float down = (common::CExtendedFloat(kToLensWidth) * common::CExtendedFloat(lens) *
                        common::CExtendedFloat(local.y))
                           .toFloat();
    const bool inside = across < local.z && -local.z < across && down < local.z &&
                        -local.z < down && local.z < max_distance;
    const engine::CustomScanlineDrawer draw_row = getCoronaRowDrawer();
    if (inside) {
        initializeCoronaBuffers(owners.tables.corona_outline);
    } else {
        for (int corner = 0; std::cmp_less(corner, kRimCorners); ++corner) {
            const int next = std::cmp_equal(corner, kRimCorners - 1) ? 0 : corner + 1;
            renderer.renderCustomScanline(
                {.surface_normal = {},
                 .vertex_indices = {next, corner, static_cast<int>(kRimCorners)}},
                draw_row);
        }
    }
    for (int corner = 0; corner < kCapFanTriangles; ++corner) {
        renderer.renderCustomScanline(
            {.surface_normal = {.a = 0, .b = 0, .c = kUnitNormal, .d = reach},
             .vertex_indices = {0, corner, corner + 1}},
            draw_row);
    }
    renderer.matrixPop();
    renderer.setRenderingState(false);
}

// nocedit 0x00473270
std::optional<std::size_t>
CDemonLight::projectLightAndMarkVisibility(const common::CVector3i &projected_coord, bool x_odd,
                                           bool y_odd) {
    if (projected_coord.z <= 0) {
        return std::nullopt;
    }
    const int rounding = (x_odd ? kOddColumnRounding : 0) | (y_odd ? kOddRowRounding : 0);
    const int x = common::wrappingAdd(projected_coord.x, rounding) >> kScreenFractionBits;
    const int y = common::wrappingAdd(projected_coord.y, rounding) >> kScreenFractionBits;
    if (shadow_bounds_mode_ == 0) {
        if (x < 0 || x >= shadow_map_width_ || y < 0 || y >= shadow_map_height_) {
            return std::nullopt;
        }
    } else {
        const int centre = shadow_map_width_ / 2;
        if (((y - centre) * (y - centre)) + ((x - centre) * (x - centre)) > centre * centre) {
            return std::nullopt;
        }
    }
    const int row_start = shadow_map_width_ * y;
    lightmap_visibility_bits_[static_cast<std::size_t>(row_start / kBitsPerByteInt) +
                              static_cast<std::size_t>(x / kBitsPerByteInt)] |=
        static_cast<std::uint8_t>(1U << (static_cast<unsigned>(x) & kBitInByteMask));
    return static_cast<std::size_t>(x + row_start);
}

// nocedit 0x00475fc0
void CDemonLight::initializeVisibilityBuffer() {
    std::ranges::fill(lightmap_visibility_bits_, 0);
}

// The visibility bits a row past the map's end would read are taken as unseen, where the
// original read on past them.
// nocedit 0x00476000
bool CDemonLight::testShadowMapRegion(const CRect &rect) const {
    const int first = rect.x_min / kBitsPerByteInt;
    const int last = rect.x_max / kBitsPerByteInt;
    const int row_bytes = shadow_map_width_ / kBitsPerByteInt;
    int row_start = (rect.y_min * shadow_map_width_) / kBitsPerByteInt;
    for (int y = rect.y_min; y <= rect.y_max; ++y) {
        for (int column = first; column <= last; ++column) {
            const int at = row_start + column;
            if (at >= 0 && std::cmp_less(at, lightmap_visibility_bits_.size()) &&
                lightmap_visibility_bits_[static_cast<std::size_t>(at)] != 0) {
                return true;
            }
        }
        row_start += row_bytes;
    }
    return false;
}

// The original's check that the light had none looked at a buffer only the camera fills, so a
// light's master depths are taken afresh.
// nocedit 0x004729d0
void CDemonLight::allocMasterZBuffer() {
    getRestoreMemory(getOwners().tables, shadow_depth_buffer_.size());
    master_zbuffer_ = shadow_depth_buffer_;
}

// nocedit 0x00472a50
void CDemonLight::freeMasterZBuffer() {
    master_zbuffer_.clear();
}

std::span<const std::uint16_t> CDemonLight::getMasterZBuffer() const {
    return master_zbuffer_;
}

// The original also saved and restored the rows as the scene began them, which beginScene keeps.
// nocedit 0x00472e40
void CDemonLight::beginBackgroundScene() {
    if (!isSceneOpen()) {
        common::displayErrorAndQuit("CDemonLight::beginBackgroundScene - Scene not open");
    }
    SCameraTables &tables = getOwners().tables;
    ++tables.background_scene_depth;
    if (tables.background_scene_depth != 1) {
        return;
    }
    const std::span<void *> rows = getOwners().screen.getScreenRows();
    const auto height = static_cast<std::size_t>(shadow_map_height_);
    saved_background_rows_.assign(rows.begin(), rows.begin() + static_cast<std::ptrdiff_t>(height));
    if (master_zbuffer_.empty()) {
        common::displayErrorAndQuit("CDemonLight::beginBackgroundScene - No master Z buffer");
    }
    const auto width = static_cast<std::size_t>(shadow_map_width_);
    for (std::size_t row = 0; row < height; ++row) {
        rows[row] = master_zbuffer_.data() + (row * width);
    }
    getOwners().renderer.setShadowPass(1);
}

// nocedit 0x00472f30
void CDemonLight::endBackgroundScene() {
    SCameraTables &tables = getOwners().tables;
    --tables.background_scene_depth;
    if (tables.background_scene_depth != 0) {
        return;
    }
    std::ranges::copy(saved_background_rows_, getOwners().screen.getScreenRows().begin());
    getOwners().renderer.setShadowPass(0);
}

// The original's test that the rectangle met the light's viewport always passed for the whole
// map, the one rectangle it was given. Its copy went to 8-byte boundaries.
// nocedit 0x00472c70
void CDemonLight::blitZBuffer(const CRect &source_rect) {
    const auto width = static_cast<std::size_t>(shadow_map_width_);
    const std::size_t count = static_cast<std::size_t>(source_rect.x_max - source_rect.x_min) + 1;
    for (int y = source_rect.y_min; y <= source_rect.y_max; ++y) {
        const std::size_t from =
            (static_cast<std::size_t>(y) * width) + static_cast<std::size_t>(source_rect.x_min);
        std::copy_n(master_zbuffer_.begin() + static_cast<std::ptrdiff_t>(from), count,
                    shadow_depth_buffer_.begin() + static_cast<std::ptrdiff_t>(from));
    }
}

// The original merged each row's rectangles into spans before copying them, which puts back the
// same depths.
// nocedit 0x00472f80
void CDemonLight::restoreDirtyRegions() {
    if (getSkipClearBuffers()) {
        if (master_zbuffer_.empty()) {
            common::displayErrorAndQuit("CDemonLight::blitZBuffer - No master Z buffer");
        }
        if (getDirtyRectsOverflowed()) {
            blitZBuffer({.x_min = 0,
                         .x_max = shadow_map_width_ - 1,
                         .y_min = 0,
                         .y_max = shadow_map_height_ - 1});
        } else {
            for (const CRect &rect : getDirtyRects()) {
                const CRect inside{.x_min = std::max(rect.x_min, 0),
                                   .x_max = std::min(rect.x_max, shadow_map_width_ - 1),
                                   .y_min = std::max(rect.y_min, 0),
                                   .y_max = std::min(rect.y_max, shadow_map_height_ - 1)};
                if (inside.x_min <= inside.x_max) {
                    blitZBuffer(inside);
                }
            }
        }
    }
    forgetDirtyRects();
}

std::span<SLightMapPixel> CDemonLight::getLightMap() const {
    return light_map_;
}

void CDemonLight::setLightMap(std::span<SLightMapPixel> light_map) {
    light_map_ = light_map;
}

std::span<int, CDemonLight::kDisplayRows> CDemonLight::getLeftExtents() {
    return left_extents_;
}

std::span<const int, CDemonLight::kDisplayRows> CDemonLight::getLeftExtents() const {
    return left_extents_;
}

std::span<int, CDemonLight::kDisplayRows> CDemonLight::getRightExtents() {
    return right_extents_;
}

std::span<const int, CDemonLight::kDisplayRows> CDemonLight::getRightExtents() const {
    return right_extents_;
}

} // namespace nocturne::core
