#pragma once

#include "common/math/vector3f.h"

namespace nocturne::core {

// The set's geometry, as a ray meets it.
class IRayGeometry {
public:
    virtual ~IRayGeometry() = default;

    // How far along the ray, 0 to 1, it first meets the geometry, the facing normal and the
    // ground type going out where it does; -1 where it meets nothing.
    [[nodiscard]] virtual float rayVoxelIntersection(const common::CVector3f &ray_start,
                                                     const common::CVector3f &ray_end,
                                                     common::CVector3f *out_normal,
                                                     int *out_ground_type) const = 0;
};

} // namespace nocturne::core
