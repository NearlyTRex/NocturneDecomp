#include "common/math/distance.h"

namespace nocturne::common {

CExtendedFloat extendedDistanceSquared(const CVector3f &from, const CVector3f &to) {
    const auto square = [](float a, float b) {
        const CExtendedFloat gap = CExtendedFloat(a) - CExtendedFloat(b);
        return gap * gap;
    };
    return (square(from.x, to.x) + square(from.y, to.y)) + square(from.z, to.z);
}

} // namespace nocturne::common
