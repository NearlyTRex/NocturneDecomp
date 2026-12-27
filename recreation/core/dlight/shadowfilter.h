#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "engine/2d/2d.h"

#include <cstddef>
#include <cstdint>
#include <span>

namespace nocturne::core {

// How much of a light reaches a point, by the shadow map entries round it rather than the one it
// falls on, each compared with the depth the point's own surface has there: shadow edges are soft
// and ground the light grazes doesn't shade itself (the decomp's
// NOCTURNE_AUTHENTIC_SHADOW_FILTER). Points are as worldToScreenWithFrustumCull projects them into
// the map; normals are the backdrop's, which point into the surface, all 0 where there is none.
class CShadowFilter {
public:
    // All of the light.
    static constexpr int kWhole = 256;

    // The light's transform and projection, and its map, width entries a row.
    CShadowFilter(const common::CMatrix3x3i &transform, const engine::SProjectionParams &projection,
                  std::span<const std::uint16_t> shadow_map, int width, int height);

    // The share of the beam reaching a point inside the map, up to kWhole, fading out where it
    // only grazes the surface. An entry at max_depth or past it has nothing drawn in it, and is
    // dark.
    [[nodiscard]] int getBeamShare(const common::CVector3i &point, const common::CVector3f &normal,
                                   int max_depth) const;
    // How much nearer the surface may come over the entries dimToLitShare compares.
    [[nodiscard]] int getSlope(const common::CVector3i &point,
                               const common::CVector3f &normal) const;
    // The level by the share of the entries round the one given that are no nearer than depth.
    [[nodiscard]] int dimToLitShare(std::size_t entry, unsigned depth, int level) const;

private:
    // A surface as the light sees it. The reciprocal of a plane's depth is linear over the map: x
    // and y are its change an entry along, as a share of its value at the point.
    struct SSurface {
        float x = 0.0F;
        float y = 0.0F;
        float cosine = 1.0F;
    };

    [[nodiscard]] SSurface getSurface(const common::CVector3i &point,
                                      const common::CVector3f &normal) const;

    // The transform's axes over the square of the length the lens scales them by.
    common::CVector3f across_;
    common::CVector3f down_;
    common::CVector3f ahead_;
    engine::SProjectionParams projection_;
    std::span<const std::uint16_t> shadow_map_;
    int width_;
    int height_;
};

} // namespace nocturne::core
