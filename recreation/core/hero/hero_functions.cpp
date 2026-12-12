#include "core/hero/hero_functions.h"

#include "common/math/distance.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/hero/hero.h"
#include "core/location.h"

#include <algorithm>
#include <cmath>
#include <span>

namespace nocturne::core {

// The radius's square is stored as a float; each distance's is held at the x87's precision.
// nocedit 0x004f2220
bool isAnyHeroWithinRadius(std::span<CHero *const> heroes, const common::CVector3f &point,
                           float radius) {
    const common::CExtendedFloat reach(radius * radius);
    return std::ranges::any_of(heroes, [&](const CHero *hero) {
        return hero != nullptr &&
               common::extendedDistanceSquared(hero->getLocation().position, point) < reach;
    });
}

// The height apart is held at the x87's precision; the distances across are stored as floats and
// their squares summed at its precision, against the radius's square stored as a float.
// nocedit 0x004f22a0
// nocturne 0x004b4630
// bw1 0x004ea770
// bw2 0x004ce180
// bw3 0x004d23f0
bool isAnyHeroWithinCylinder(std::span<CHero *const> heroes, const common::CVector3f &point,
                             float horizontal_radius, float vertical_tolerance) {
    const common::CExtendedFloat reach(horizontal_radius * horizontal_radius);
    return std::ranges::any_of(heroes, [&](const CHero *hero) {
        if (hero == nullptr) {
            return false;
        }
        const common::CVector3f &at = hero->getLocation().position;
        const float across = at.x - point.x;
        const float down = at.z - point.z;
        const common::CExtendedFloat across_squared =
            common::CExtendedFloat(across) * common::CExtendedFloat(across);
        const common::CExtendedFloat down_squared =
            common::CExtendedFloat(down) * common::CExtendedFloat(down);
        return std::fabs(static_cast<double>(at.y) - static_cast<double>(point.y)) <=
                   static_cast<double>(vertical_tolerance) &&
               across_squared + down_squared < reach;
    });
}

} // namespace nocturne::core
