#include "core/dtrace/dtrace.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

// The sweep's way, and its reach along it from the start to a radius past its end.
TEST(CoreDtraceFunctions, ACylinderReachesARadiusPastItsSweepsEnd) {
    const SIntersectXZCylinder cylinder =
        initIntersectionCylinder(1.0F, 2.0F, 3.0F, 4.0F, 5.0F, 6.0F, 7.0F);
    EXPECT_EQ(cylinder.center_x, 1.0F);
    EXPECT_EQ(cylinder.center_z, 2.0F);
    EXPECT_EQ(cylinder.radius, 5.0F);
    EXPECT_EQ(cylinder.bottom_y, 6.0F);
    EXPECT_EQ(cylinder.top_y, 7.0F);
    EXPECT_FLOAT_EQ(cylinder.normal_x, 0.6F);
    EXPECT_FLOAT_EQ(cylinder.normal_z, 0.8F);
    EXPECT_FLOAT_EQ(cylinder.sweep_slab_near, 11.0F);
    // 11, and 25 along it times (5 / 5 + 1).
    EXPECT_FLOAT_EQ(cylinder.sweep_slab_far, 61.0F);
    EXPECT_EQ(cylinder.closest_t, SIntersectXZCylinder::kNothingMet);
}

TEST(CoreDtraceFunctions, ACylinderThatDoesntMoveReachesNowhere) {
    const SIntersectXZCylinder cylinder =
        initIntersectionCylinder(1.0F, 2.0F, 0.0F, 0.0F, 5.0F, 6.0F, 7.0F);
    EXPECT_EQ(cylinder.sweep_slab_far, cylinder.sweep_slab_near);
    EXPECT_EQ(cylinder.normal_x, 0.0F);
    EXPECT_EQ(cylinder.normal_z, 0.0F);
}

TEST(CoreDtraceFunctions, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&initIntersectionCylinder),
                       SIntersectXZCylinder (*)(float, float, float, float, float, float, float)>);
}

} // namespace
} // namespace nocturne::core
