#include "core/spline/spline.h"

#include "common/math/vector3f.h"

#include <array>

namespace nocturne::core {

// unverified: the sums in double, not run against the original's code
// nocedit 0x005b90a0
// nocturne 0x00533ce0
// bw1 0x00583d60
// bw2 0x00561310
// bw3 0x00567630
SSplineBasis computeSplineBasis(float t, float tension) {
    const double at = t;
    const double squared = at * at;
    const double cubed = squared * at;
    const double bend = (1.0 - static_cast<double>(tension)) * 0.5;
    return {
        .point = {static_cast<float>((-bend * cubed) + (2.0 * bend * squared) - (bend * at)),
                  static_cast<float>(((bend - 3.0) * squared) + ((2.0 - bend) * cubed) + 1.0),
                  static_cast<float>(((3.0 - (2.0 * bend)) * squared) + ((bend - 2.0) * cubed) +
                                     (bend * at)),
                  static_cast<float>((bend * cubed) - (bend * squared))},
        .tangent = {static_cast<float>((4.0 * bend * at) - (3.0 * bend * squared) - bend),
                    static_cast<float>((2.0 * (bend - 3.0) * at) + (3.0 * (2.0 - bend) * squared)),
                    static_cast<float>((3.0 * (bend - 2.0) * squared) +
                                       (2.0 * (3.0 - (2.0 * bend)) * at) + bend),
                    static_cast<float>((3.0 * bend * squared) - (2.0 * bend * at))}};
}

// nocedit 0x005b92d0
// nocturne 0x00533f10
// bw1 0x00583f90
// bw2 0x00561540
// bw3 0x00567860
common::CVector3f evaluateSplinePoint3D(const SSplineBasis &basis,
                                        const std::array<common::CVector3f, 4> &points) {
    const auto &weights = basis.point;
    const auto along = [&weights](double p0, double p1, double p2, double p3) {
        return static_cast<float>((p0 * weights[0]) + (p1 * weights[1]) + (p2 * weights[2]) +
                                  (p3 * weights[3]));
    };
    return {.x = along(points[0].x, points[1].x, points[2].x, points[3].x),
            .y = along(points[0].y, points[1].y, points[2].y, points[3].y),
            .z = along(points[0].z, points[1].z, points[2].z, points[3].z)};
}

} // namespace nocturne::core
