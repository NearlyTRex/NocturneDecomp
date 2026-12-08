#include "core/hero/hero_functions.h"

#include "common/math/distance.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/hero/hero.h"
#include "core/location.h"

#include <algorithm>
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

} // namespace nocturne::core
