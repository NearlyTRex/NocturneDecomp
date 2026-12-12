#include "core/dtrace/dtrace.h"

#include <cmath>

namespace nocturne::core {

// The reach runs from the start to a radius past the sweep's end. A cylinder that doesn't move
// reaches nowhere, where the original's divided by its length of 0, as nothing it tests then
// reads.
// unverified: worked in floats where the original kept the x87's precision, against a
//   machine-code oracle
// nocedit 0x00496b90
// nocturne 0x00468a20
// bw1 0x0048c230
// bw2 0x00473d40
// bw3 0x00474db0
SIntersectXZCylinder initIntersectionCylinder(float start_x, float start_z, float dir_x,
                                              float dir_z, float radius, float bottom_y,
                                              float top_y) {
    SIntersectXZCylinder cylinder;
    cylinder.center_x = start_x;
    cylinder.center_z = start_z;
    cylinder.dir_x = dir_x;
    cylinder.dir_z = dir_z;
    cylinder.radius = radius;
    cylinder.bottom_y = bottom_y;
    cylinder.top_y = top_y;
    const float length = std::sqrt((dir_z * dir_z) + (dir_x * dir_x));
    cylinder.sweep_slab_near = (start_z * dir_z) + (start_x * dir_x);
    cylinder.sweep_slab_far = cylinder.sweep_slab_near;
    if (length > 0.0F) {
        const float reach = (radius / length) + 1.0F;
        cylinder.sweep_slab_far =
            (reach * dir_z * dir_z) + (reach * dir_x * dir_x) + cylinder.sweep_slab_near;
        cylinder.normal_x = dir_x * (1.0F / length);
        cylinder.normal_z = dir_z * (1.0F / length);
    }
    return cylinder;
}

} // namespace nocturne::core
