#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/box/boundingbox3d.h"
#include "core/cloth/cloth_functions.h"
#include "core/dcamera/demoncamera.h"
#include "core/dlight/demonlight.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/projectedvertex.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace nocturne::core {
namespace {

using common::CVector3f;
using common::CVector3i;

// The level a point takes from a light when no surface normal says how it faces it: two thirds.
constexpr int kUnfacedLevel = 0xaaaa;
// 24.8 world positions to world units, and back.
constexpr double kWorldToFixed = 256.0;
// A unit direction's length in the 16.16 the normals are dotted in.
constexpr double kUnitDirection = 65536.0;
// How far behind the light's shadow map a point may be and still be lit, in its depth's units.
constexpr int kShadowBias = 0x90;
// The beam's 0 to 255 texels in 16.16, so 64 is a quarter.
constexpr int kBeamLevelShift = 10;
// One shadow-map pixel in the 16.16 screen positions, and the two pixels a step back over it.
constexpr int kMapPixel = 0x10000;
constexpr int kScreenFractionBits = 16;
// A transformed corner with this bit in its screen x is past a side of the view, the low byte
// saying which sides.
constexpr std::uint32_t kClippedBit = 0x80000000U;
constexpr std::uint32_t kClipSides = 0xffU;

// The value as a float, as the x87 stores it.
[[nodiscard]] double storedAsFloat(double value) {
    return static_cast<double>(static_cast<float>(value));
}

// The direction from the light to the point, 65536 long by the rough reciprocal square root: each
// offset stored as a float, the squares summed with two of them taking the unstored offset, as the
// x87 kept it, and each component rounded to nearest.
[[nodiscard]] CVector3i directionFromLight(const CVector3i &world_pos, const CVector3f &light) {
    const auto offset = [](int fixed, float light_axis) {
        return storedAsFloat(static_cast<double>(fixed) / kWorldToFixed) -
               static_cast<double>(light_axis);
    };
    const double x = offset(world_pos.x, light.x);
    const double y = offset(world_pos.y, light.y);
    const double z = offset(world_pos.z, light.z);
    const double stored_x = storedAsFloat(x);
    const double stored_y = storedAsFloat(y);
    const double stored_z = storedAsFloat(z);
    const double length_squared = ((y * stored_y) + (stored_x * stored_x)) + (z * stored_z);
    const auto scale = static_cast<double>(fastInvSqrt(static_cast<float>(length_squared)));
    const auto component = [scale](double stored) {
        return static_cast<int>(std::nearbyint(storedAsFloat(stored * scale) * kUnitDirection));
    };
    return {.x = component(stored_x), .y = component(stored_y), .z = component(stored_z)};
}

} // namespace

// deferred: the level at a point without the beam's antialiasing, the light's depth map alone
//   lighting it less with its distance out to the light's reach, with CWeapon::updateLighting,
//   CLightGun::updateBeamLight, CLightGun::process and CShotgun::process, which turn the
//   flashlight's antialiasing off
// nocedit 0x0044e790
int CDemonCamera::sampleLightingAntialiased(const CVector3i &world_pos, CDemonLight &light_source,
                                            int intensity) {
    CVector3i point = world_pos;
    CVector3i screen;
    light_source.worldToScreenWithFrustumCull(&point, &screen);
    if (screen.z < 1) {
        return 0;
    }
    const std::span<const std::uint16_t> depths = light_source.getShadowDepthBuffer();
    const std::span<const std::uint8_t> beam = light_source.getPrecomputedLightingTextures();
    const int width = light_source.getShadowMapWidth();
    const unsigned mask = light_source.getTextureCoordMask();
    const auto row_shift = static_cast<unsigned>(light_source.getTextureRowShift());
    const int x_shift = light_source.getShadowXShift();
    const int y_shift = light_source.getShadowYShift();
    const auto sample = [&](int x, int y) {
        const int index = (x >> kScreenFractionBits) + (width * (y >> kScreenFractionBits));
        const auto entry = static_cast<std::size_t>(index);
        if (screen.z >= int{depths[entry]} + kShadowBias) {
            return 0;
        }
        const unsigned texel = ((static_cast<unsigned>(y >> y_shift) & mask) << row_shift) +
                               (static_cast<unsigned>(x >> x_shift) & mask);
        return common::fixedMultiply(int{beam[texel]} << kBeamLevelShift, intensity);
    };
    // The original stepped the point a pixel right, two back, then a pixel down and right and two
    // up, testing each step against the map's edges as it went.
    int sum = sample(screen.x, screen.y);
    int count = 1;
    int x = common::wrappingAdd(screen.x, kMapPixel);
    if ((x >> kScreenFractionBits) < width) {
        sum = common::wrappingAdd(sum, sample(x, screen.y));
        ++count;
    }
    x = common::wrappingSubtract(x, 2 * kMapPixel);
    if ((x >> kScreenFractionBits) > 0) {
        sum = common::wrappingAdd(sum, sample(x, screen.y));
        ++count;
    }
    x = common::wrappingAdd(x, kMapPixel);
    int y = common::wrappingAdd(screen.y, kMapPixel);
    if ((y >> kScreenFractionBits) < light_source.getShadowMapHeight()) {
        sum = common::wrappingAdd(sum, sample(x, y));
        ++count;
    }
    y = common::wrappingSubtract(y, 2 * kMapPixel);
    if (y > 0) {
        sum = common::wrappingAdd(sum, sample(x, y));
        ++count;
    }
    return sum / count;
}

// nocedit 0x0044edf0
int CDemonCamera::calculateAttenuatedDirectionalLight(
    const CVector3i &world_pos, CDemonLight &light_source,
    const std::optional<CVector3i> &surface_normal) {
    int intensity = kUnfacedLevel;
    if (surface_normal) {
        const CVector3i direction = directionFromLight(world_pos, light_source.getPosition());
        const int facing = common::wrappingAdd(
            common::wrappingAdd(common::fixedMultiply(direction.z, surface_normal->z),
                                common::fixedMultiply(direction.x, surface_normal->x)),
            common::fixedMultiply(direction.y, surface_normal->y));
        if (facing >= 0) {
            return 0;
        }
        intensity = common::wrappingSubtract(0, facing);
    }
    return sampleLightingAntialiased(world_pos, light_source, intensity);
}

// The corners are drawn through this camera's transform from where the box stands relative to
// it, turned by the box's orientation; the scene's projection takes them to the screen. The
// original used the renderer's last eight vertices for them.
// nocedit 0x00452180
bool CDemonCamera::isBoundingBoxVisible(const CVector3f &position, const CVector3f &orientation,
                                        const CBoundingBox3D &box) {
    engine::CDemonRenderer &renderer = owners_.renderer;
    renderer.matrixPush();
    const CVector3f &eye = getPosition();
    const auto relative = [](float from, float to) {
        return common::truncateToInt((static_cast<double>(from) - static_cast<double>(to)) *
                                     kWorldToFixed);
    };
    renderer.setTransform(source_matrix_, {.x = relative(eye.x, position.x),
                                           .y = relative(eye.y, position.y),
                                           .z = relative(eye.z, position.z)});
    renderer.applyScaledTransform(orientation, nullptr);
    std::uint32_t common_sides = ~0U;
    for (const float x : {box.min.x, box.max.x}) {
        for (const float y : {box.min.y, box.max.y}) {
            for (const float z : {box.min.z, box.max.z}) {
                platform::SProjectedVertex corner{};
                owners_.special.transformAndProjectPoint(
                    corner, CVector3f{.x = x, .y = y, .z = z}.toFixed8());
                common_sides &= static_cast<std::uint32_t>(corner.screen_x);
            }
        }
    }
    renderer.matrixPop();
    renderer.matrixPop();
    return (common_sides & kClippedBit) == 0 || (common_sides & kClipSides) == 0;
}

} // namespace nocturne::core
