#include "common/math/distance.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"

#include <gtest/gtest.h>

namespace nocturne::common {
namespace {

TEST(ExtendedDistanceSquared, IsTheSumOfTheGapsSquares) {
    const CVector3f from{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    const CVector3f to{.x = 4.0F, .y = 6.0F, .z = 15.0F};
    EXPECT_EQ(extendedDistanceSquared(from, to), CExtendedFloat(169.0));
}

// 2^64 + 1 needs a 65th bit, so it rounds back to 2^64 before z's square is added; y's and z's
// squares added first would keep the 2.
TEST(ExtendedDistanceSquared, AddsXsSquareToYsBeforeZs) {
    constexpr float kTwoTo32 = 4294967296.0F;
    const CVector3f from{.x = kTwoTo32, .y = 1.0F, .z = 1.0F};
    EXPECT_EQ(extendedDistanceSquared(from, CVector3f{}), CExtendedFloat(0x1p64));
}

// 2^48 + 1, which a float would round to 2^48.
TEST(ExtendedDistanceSquared, KeepsTheX87sPrecision) {
    const CVector3f from{.x = 16777215.0F, .y = 1.0F};
    const CVector3f to{.x = -1.0F};
    EXPECT_EQ(extendedDistanceSquared(from, to), CExtendedFloat(0x1p48 + 1.0));
}

} // namespace
} // namespace nocturne::common
