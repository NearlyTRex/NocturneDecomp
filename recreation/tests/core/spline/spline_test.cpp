#include "common/math/vector3f.h"
#include "core/spline/spline.h"
#include "tests/mocks/common/vector3fequal.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::FloatEq;

constexpr std::array<common::CVector3f, 4> kPoints{{
    {.x = 0.0F, .y = 1.0F, .z = 2.0F},
    {.x = 1.0F, .y = 3.0F, .z = -2.0F},
    {.x = 3.0F, .y = 5.0F, .z = 4.0F},
    {.x = 7.0F, .y = 0.0F, .z = 6.0F},
}};

TEST(CoreSplineFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&computeSplineBasis), SSplineBasis (*)(float, float)>);
    static_assert(std::is_same_v<decltype(&evaluateSplinePoint3D),
                                 common::CVector3f (*)(const SSplineBasis &,
                                                       const std::array<common::CVector3f, 4> &)>);
    static_assert(std::is_same_v<decltype(&evaluateSplineTangent3D),
                                 common::CVector3f *(*)(float *, common::CVector3f *,
                                                        common::CVector3f *, common::CVector3f *,
                                                        common::CVector3f *, common::CVector3f *)>);
}

TEST(CoreSplineFunctions, TheCurveGoesFromTheSecondPointToTheThird) {
    EXPECT_TRUE(common::isSameVector(evaluateSplinePoint3D(computeSplineBasis(0.0F, 0.0F), kPoints),
                                     kPoints[1]));
    EXPECT_TRUE(common::isSameVector(evaluateSplinePoint3D(computeSplineBasis(1.0F, 0.0F), kPoints),
                                     kPoints[2]));
}

// Halfway at no tension, the middle points count nine sixteenths and the outer ones take away one.
TEST(CoreSplineFunctions, TheOuterPointsBendTheCurveBetween) {
    const SSplineBasis basis = computeSplineBasis(0.5F, 0.0F);
    EXPECT_THAT(basis.point, ElementsAre(-0.0625F, 0.5625F, 0.5625F, -0.0625F));
    EXPECT_FLOAT_EQ(evaluateSplinePoint3D(basis, kPoints).x, 1.8125F);
}

// Leaving the second point, it heads the way from the first to the third at half that length.
TEST(CoreSplineFunctions, TheTangentsHeadAlongTheNeighbours) {
    EXPECT_THAT(computeSplineBasis(0.0F, 0.0F).tangent,
                ElementsAre(FloatEq(-0.5F), FloatEq(0.0F), FloatEq(0.5F), FloatEq(0.0F)));
    EXPECT_THAT(computeSplineBasis(1.0F, 0.0F).tangent,
                ElementsAre(FloatEq(0.0F), FloatEq(-0.5F), FloatEq(0.0F), FloatEq(0.5F)));
}

TEST(CoreSplineFunctions, AtFullTensionTheOuterPointsCountForNothing) {
    EXPECT_THAT(computeSplineBasis(0.5F, 1.0F).point,
                ElementsAre(FloatEq(0.0F), FloatEq(0.5F), FloatEq(0.5F), FloatEq(0.0F)));
}

} // namespace
} // namespace nocturne::core
