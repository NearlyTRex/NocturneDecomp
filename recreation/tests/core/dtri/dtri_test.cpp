#include "common/math/vector3f.h"
#include "core/dtri/demontriangle.h"
#include "core/dtri/dtri.h"

#include <gtest/gtest.h>

#include <array>
#include <type_traits>

namespace nocturne::core {
namespace {

using common::CVector3f;

// A right triangle level at y 2, its legs 4 along x and z from the origin's column.
CDemonTriangle levelTriangle() {
    CDemonTriangle triangle;
    triangle.buildCollision({.y = 2.0F}, {.x = 4.0F, .y = 2.0F}, {.y = 2.0F, .z = 4.0F});
    return triangle;
}

// Up or down through it, whichever its normal points.
CVector3f throughIt(const CDemonTriangle &triangle, float length) {
    return {.y = triangle.normal.y > 0.0F ? length : -length};
}

CVector3f below(const CDemonTriangle &triangle, float x, float z, float distance) {
    return {.x = x, .y = 2.0F - throughIt(triangle, distance).y, .z = z};
}

TEST(CoreDtriFunctions, ARayIsMetWhereItRunsIntoTheTrianglesBack) {
    const CDemonTriangle triangle = levelTriangle();
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, 1.0F, 1.0F, 1.0F),
                                      throughIt(triangle, 4.0F)),
              0.25F);
}

TEST(CoreDtriFunctions, ARayFromItsFrontOrStoppingShortOrOffItMeetsNothing) {
    const CDemonTriangle triangle = levelTriangle();
    const CVector3f across = throughIt(triangle, 4.0F);
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, 1.0F, 1.0F, -1.0F), across), -1.0F);
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, 1.0F, 1.0F, 1.0F),
                                      throughIt(triangle, 0.5F)),
              -1.0F);
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, 3.0F, 3.0F, 1.0F), across), -1.0F);
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, -1.0F, 1.0F, 1.0F), across), -1.0F);
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, 1.0F, -1.0F, 1.0F), across), -1.0F);
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, 1.0F, 1.0F, 1.0F), {.x = 4.0F}),
              -1.0F);
}

TEST(CoreDtriFunctions, ATriangleLeaningOnNoAxisMeetsNothing) {
    CDemonTriangle triangle = levelTriangle();
    triangle.dominant_axis = 3;
    EXPECT_EQ(rayTriangleIntersection(triangle, below(triangle, 1.0F, 1.0F, 1.0F),
                                      throughIt(triangle, 4.0F)),
              -1.0F);
}

TEST(CoreDtriFunctions, ATriangleIsTestedOnTheAxesItsNormalLeavesFree) {
    for (const auto &[first, second, third] :
         {std::array{CVector3f{.x = 2.0F}, CVector3f{.x = 2.0F, .y = 4.0F},
                     CVector3f{.x = 2.0F, .z = 4.0F}},
          std::array{CVector3f{.z = 2.0F}, CVector3f{.x = 4.0F, .z = 2.0F},
                     CVector3f{.y = 4.0F, .z = 2.0F}}}) {
        CDemonTriangle triangle;
        triangle.buildCollision(first, second, third);
        const CVector3f &normal = triangle.normal;
        // Two behind its plane at 2, over the triangle's inside.
        const CVector3f inside{.x = normal.x == 0.0F ? 1.0F : 2.0F - (normal.x * 2.0F),
                               .y = 1.0F,
                               .z = normal.z == 0.0F ? 1.0F : 2.0F - (normal.z * 2.0F)};
        const CVector3f direction{.x = normal.x * 4.0F, .y = 0.0F, .z = normal.z * 4.0F};
        EXPECT_EQ(rayTriangleIntersection(triangle, inside, direction), 0.5F);
    }
}

TEST(CoreDtriFunctions, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&rayMeetsTriangle),
                       float (*)(const STrianglePlane &, const CVector3f &, const CVector3f &,
                                 const CVector3f &, const CVector3f &, const CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&rayTriangleIntersection),
                       float (*)(const CDemonTriangle &, const CVector3f &, const CVector3f &)>);
    static_assert(std::is_same_v<decltype(&cylinderTriangleTest),
                                 void (*)(CDemonTriangle *, SIntersectXZCylinder *)>);
    static_assert(std::is_same_v<decltype(&rayTriangleFloorTest),
                                 int (*)(CDemonTriangle *, CVector3f *, float, float *)>);
}

} // namespace
} // namespace nocturne::core
