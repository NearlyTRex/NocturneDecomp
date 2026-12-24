#include "common/math/extendedfloat.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/coronalightentry.h"
#include "core/dcamera/coronaoutline.h"
#include "core/dcamera/dcamera.h"
#include "core/dcamera/demoncamera.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/dlight/demonlight.h"
#include "engine/2d/2d.h"
#include "engine/screendevice.h"
#include "engine/softwareedge.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <numbers>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

constexpr std::size_t kDisplayColumns = SCoronaOutline::kWidth;
constexpr int kFixedShift = 16;
constexpr int kSubpixelShift = 8;
// A flame's corona's light at its centre, falling to none at its radius.
constexpr int kFullCoronaLight = 63;
// The steps from a pixel to the corona's centre, each a sixteenth of the way in 24.8 pixels, and
// how much nearer than the pixel's depth along them the backdrop must be to hide the centre.
constexpr int kOcclusionSteps = 16;
constexpr int kOcclusionStride = 16;
constexpr int kOcclusionTolerance = 0x80;
// screenToWorldCoord's depth where nothing was drawn.
constexpr int kNoDepth = 0x7fffffff;
// The globe's multiplier, 0xffff full, to a level of 64ths.
constexpr int kMultiplierToLevel = 10;
constexpr int kLevelShift = 6;
constexpr int kMaxLight = 0xff;
// A light's reach in its depths' 24.8, and how far behind its shadow map a point still takes its
// beam.
constexpr float kDepthUnit = 256.0F;
constexpr unsigned kShadowTolerance = 0x80;

[[nodiscard]] std::uint8_t addLight(std::uint8_t light, int more) {
    return static_cast<std::uint8_t>(light + more);
}

} // namespace

void CDemonCamera::clearCoronaExtents() {
    SCoronaOutline &outline = owners_.tables.corona_outline;
    for (std::size_t row = 0; std::cmp_less(row, display_height_); ++row) {
        outline.left_extents.at(row) = framebuffer_width_;
        outline.right_extents.at(row) = 0;
    }
}

// The original's display was always 320 wide, which the whole display's outline reaches; here it
// can be narrower.
std::pair<int, int> CDemonCamera::getCoronaRow(std::size_t row) const {
    const SCoronaOutline &outline = owners_.tables.corona_outline;
    return {outline.left_extents.at(row), std::min(outline.right_extents.at(row), display_width_)};
}

engine::CustomScanlineDrawer CDemonCamera::getCoronaRowDrawer() const {
    return
        [&outline = owners_.tables.corona_outline, downscale = owners_.tables.downscale_iterations,
         clip = owners_.two_d.getClipRect()](int scanline_y, const engine::SSoftwareEdge &first,
                                             const engine::SSoftwareEdge &second) {
            renderCoronaDepthScanline(outline, downscale, clip, scanline_y, first, second);
        };
}

void CDemonCamera::outlineCorona(const CDemonGlobe &globe) {
    globe.renderCorona(owners_.renderer, owners_.special, owners_.tables.corona_outline,
                       getCoronaRowDrawer());
}

std::optional<std::int64_t> CDemonCamera::reachByCorona(const CDemonGlobe &globe, std::size_t row,
                                                        std::size_t column) const {
    const auto downscale = static_cast<std::size_t>(owners_.tables.downscale_iterations);
    const std::uint32_t drawn =
        owners_.screen.getZBufferRows()[row << downscale][column << downscale];
    const std::size_t at = (row * kDisplayColumns) + column;
    const auto outline_depth = static_cast<std::uint32_t>(owners_.tables.corona_outline.depths[at]);
    if (drawn >= outline_depth) {
        return std::nullopt;
    }
    const common::CVector3i &world = precomputed_world_[at];
    const common::CVector3i &centre = globe.getPositionScaled();
    const int reach = globe.getLinearRadiusScaled();
    const int x = std::abs(world.x - centre.x);
    const int y = std::abs(world.y - centre.y);
    const int z = std::abs(world.z - centre.z);
    if (x >= reach || y >= reach || z >= reach) {
        return std::nullopt;
    }
    const std::int64_t squared =
        (std::int64_t{x} * x) + (std::int64_t{y} * y) + (std::int64_t{z} * z);
    if (squared >= globe.getQuadraticRadiusScaled()) {
        return std::nullopt;
    }
    return squared;
}

bool CDemonCamera::isCoronaHidden(std::size_t row, std::size_t column,
                                  const common::CVector3i &centre) const {
    const auto downscale = static_cast<std::size_t>(owners_.tables.downscale_iterations);
    const auto drawn = static_cast<std::int32_t>(
        owners_.screen.getZBufferRows()[row << downscale][column << downscale]);
    int depth = drawn == 0 ? kNoDepth : static_cast<int>(std::int64_t{kNoDepth} / drawn);
    const int depth_step = (centre.z - depth) / kOcclusionSteps;
    const int x_step = (centre.x - static_cast<int>(column)) * kOcclusionStride;
    const int y_step = (centre.y - static_cast<int>(row)) * kOcclusionStride;
    int x = static_cast<int>(column) << kSubpixelShift;
    int y = static_cast<int>(row) << kSubpixelShift;
    for (int step = 0; step < kOcclusionSteps; ++step) {
        const auto at = (static_cast<std::size_t>(y >> kSubpixelShift) * kDisplayColumns) +
                        static_cast<std::size_t>(x >> kSubpixelShift);
        if (precomputed_depths_[at] < depth - kOcclusionTolerance) {
            return true;
        }
        depth += depth_step;
        x += x_step;
        y += y_step;
    }
    return false;
}

// Each pixel takes its light times the level over 64, as the original's MMX did four at a time;
// the few at a row's ends it looked up in the camera's table, which past a level of 63 read into
// the next row's. Each pixel's sum wraps on its own, where the MMX carried a pixel's into the
// next of its pair.
// nocedit 0x004517f0
void CDemonCamera::blendCoronaTextureSpan(std::size_t row, int left, int right,
                                          const SCoronaLightEntry &entry,
                                          int intensity_multiplier) {
    const int level = intensity_multiplier >> kMultiplierToLevel;
    std::vector<std::uint8_t> &light = owners_.tables.corona_light;
    for (int x = left; x < right; ++x) {
        const std::size_t at = (row * kDisplayColumns) + static_cast<std::size_t>(x);
        light[at] =
            addLight(light[at], std::min((entry.light[at] * level) >> kLevelShift, kMaxLight));
    }
}

// The original also trimmed the entry's rows to their lit pixels, which the rows' own extents
// then replaced.
void CDemonCamera::cacheFlameCorona(const CDemonGlobe &globe,
                                    const std::optional<common::CVector3i> &centre) {
    SCoronaLightEntry &entry = corona_cache_.emplace_back();
    entry.globe = &globe;
    outlineCorona(globe);
    const int quadratic = globe.getQuadraticRadiusScaled();
    for (std::size_t row = 0; std::cmp_less(row, display_height_); ++row) {
        const auto [left, right] = getCoronaRow(row);
        entry.left_extents.at(row) = left;
        entry.right_extents.at(row) = right;
        if (left == framebuffer_width_) {
            continue;
        }
        for (int x = left; x < right; ++x) {
            const auto column = static_cast<std::size_t>(x);
            const std::optional<std::int64_t> squared = reachByCorona(globe, row, column);
            int light = 0;
            if (squared.has_value() &&
                !(centre.has_value() && isCoronaHidden(row, column, *centre))) {
                light = ((quadratic - static_cast<int>(*squared)) >> kFixedShift) *
                        kFullCoronaLight / (quadratic >> kFixedShift);
            }
            entry.light[(row * kDisplayColumns) + column] = static_cast<std::uint8_t>(light);
        }
        blendCoronaTextureSpan(row, left, right, entry, globe.getIntensityMultiplier());
    }
}

// The original also filled a table of 256 dither levels from the effects' random stream, which
// only the volumetric shafts read.
// deferred: the dither table the beam's volumetric shafts read, drawn off the effects' stream and
//   never the sim's (the decomp's NOCTURNE_AUTHENTIC_RNG), with renderVolumetricLightScanline
// deferred: the pixels lit through a mirror, from where they stood before the mirror's transform,
//   with setupMirrorRendering
// nocedit 0x00450ac0
void CDemonCamera::renderLightCoronas(CDemonLight &light_source) {
    SCoronaOutline &outline = owners_.tables.corona_outline;
    for (std::size_t row = 0; std::cmp_less(row, display_height_); ++row) {
        outline.left_extents.at(row) = display_width_;
        outline.right_extents.at(row) = 0;
    }
    light_source.renderCoronaGeometry();
    const float reach = light_source.getMaxDistance() * kDepthUnit;
    const int depth_shift =
        static_cast<int>(
            std::nearbyint((common::CExtendedFloat(static_cast<float>(std::log(double{reach}))) /
                            common::CExtendedFloat(std::numbers::ln2_v<float>))
                               .toDouble())) -
        1;
    const auto max_depth = static_cast<unsigned>(std::nearbyint(double{reach}));
    const common::CMatrix3x3f &axes = light_source.getRotationMatrix();
    const std::span<const std::uint16_t> shadow = light_source.getShadowDepthBuffer();
    const std::span<const std::uint8_t> beam = light_source.getPrecomputedLightingTextures();
    const auto map_width = static_cast<std::size_t>(light_source.getShadowMapWidth());
    const unsigned mask = light_source.getTextureCoordMask();
    const auto downscale = static_cast<std::size_t>(owners_.tables.downscale_iterations);
    const std::span<std::uint32_t *> depth_rows = owners_.screen.getZBufferRows();
    std::vector<std::uint8_t> &light = owners_.tables.corona_light;
    for (std::size_t row = 0; std::cmp_less(row, display_height_); ++row) {
        const auto [left, right] = getCoronaRow(row);
        if (left == display_width_) {
            continue;
        }
        for (int x = left; x < right; ++x) {
            const auto column = static_cast<std::size_t>(x);
            const std::size_t at = (row * kDisplayColumns) + column;
            const auto outline_depth = static_cast<std::uint32_t>(outline.depths[at]);
            const common::CVector3f &normal = precomputed_normals_[at];
            if (depth_rows[row << downscale][column << downscale] >= outline_depth ||
                ((double{normal.z} * axes.m[2].z) + (double{normal.x} * axes.m[0].z)) +
                        (double{normal.y} * axes.m[1].z) <
                    0.0) {
                continue;
            }
            common::CVector3i world = precomputed_world_[at];
            common::CVector3i screen;
            light_source.worldToScreenWithFrustumCull(&world, &screen);
            if (screen.z < 1) {
                continue;
            }
            const unsigned depth =
                shadow[(static_cast<std::size_t>(screen.y >> kFixedShift) * map_width) +
                       static_cast<std::size_t>(screen.x >> kFixedShift)];
            const auto past_shadow = static_cast<int>(depth + kShadowTolerance);
            if (depth >= max_depth || screen.z >= past_shadow) {
                continue;
            }
            const unsigned texel =
                ((static_cast<unsigned>(screen.y >> light_source.getShadowYShift()) & mask)
                 << static_cast<unsigned>(light_source.getTextureRowShift())) +
                (static_cast<unsigned>(screen.x >> light_source.getShadowXShift()) & mask);
            light[at] = addLight(light[at], static_cast<int>(((max_depth - depth) * beam[texel]) >>
                                                             static_cast<unsigned>(depth_shift)));
        }
    }
    still_fog_due_ = true;
}

// The original also marked a global, which nothing read.
// deferred: a mirror's reflection of the corona, drawn whatever the halos and never cached, with
//   setupMirrorRendering
// nocedit 0x004518f0
void CDemonCamera::renderGlobeCoronas(const CDemonGlobe &globe, bool halos) {
    const EGlobeCorona mode = globe.getCoronaMode();
    if (!halos && mode == EGlobeCorona::kWithHalos) {
        return;
    }
    common::CVector3i position = globe.getPositionScaled();
    common::CVector3i on_screen;
    worldToScreenWithFrustumCull(&position, &on_screen);
    std::optional<common::CVector3i> centre;
    if (mode != EGlobeCorona::kWithHalos && on_screen.x != 0) {
        const int shift = kFixedShift + owners_.tables.downscale_iterations;
        centre = common::CVector3i{
            .x = on_screen.x >> shift, .y = on_screen.y >> shift, .z = on_screen.z};
    }
    clearCoronaExtents();
    if (mode == EGlobeCorona::kFlame) {
        const auto cached = std::ranges::find(corona_cache_, &globe, &SCoronaLightEntry::globe);
        if (cached != corona_cache_.end()) {
            for (std::size_t row = 0; std::cmp_less(row, display_height_); ++row) {
                if (cached->left_extents.at(row) != framebuffer_width_) {
                    blendCoronaTextureSpan(row, cached->left_extents.at(row),
                                           cached->right_extents.at(row), *cached,
                                           globe.getIntensityMultiplier());
                }
            }
            return;
        }
        if (corona_cache_.size() < kMaxCachedCoronas) {
            cacheFlameCorona(globe, centre);
            return;
        }
    }
    outlineCorona(globe);
    std::vector<std::uint8_t> &light = owners_.tables.corona_light;
    const int quadratic = globe.getQuadraticRadiusScaled();
    for (std::size_t row = 0; std::cmp_less(row, display_height_); ++row) {
        const auto [left, right] = getCoronaRow(row);
        if (left == framebuffer_width_) {
            continue;
        }
        for (int x = left; x < right; ++x) {
            const auto column = static_cast<std::size_t>(x);
            const std::optional<std::int64_t> squared = reachByCorona(globe, row, column);
            if (squared.has_value()) {
                const std::size_t at = (row * kDisplayColumns) + column;
                const std::int64_t falloff =
                    std::int64_t{(quadratic - static_cast<int>(*squared)) >> kFixedShift} *
                    globe.getFalloffValue();
                light[at] = addLight(light[at], static_cast<int>(falloff >> kFixedShift));
            }
        }
    }
}

} // namespace nocturne::core
