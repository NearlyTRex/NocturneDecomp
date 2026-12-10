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

// Each edge from x -2 to 2 crosses the unit circle a quarter and three quarters along.
TEST(CoreDtriFunctions, AnEdgeCrossingTheCircleRaisesTheHeightToItsHighestCrossing) {
    float height = 0.0F;
    EXPECT_TRUE(rayEdgeHeightTest({.x = -2.0F}, {.x = 2.0F, .y = 4.0F}, 1.0F, height));
    EXPECT_EQ(height, 3.0F);
}

TEST(CoreDtriFunctions, AnEdgeCrossingTheCircleNoHigherThanTheHeightLeavesIt) {
    float height = 10.0F;
    EXPECT_FALSE(rayEdgeHeightTest({.x = -2.0F}, {.x = 2.0F, .y = 4.0F}, 1.0F, height));
    EXPECT_EQ(height, 10.0F);
}

TEST(CoreDtriFunctions, AnEdgeWithinOrClearOfTheCircleOrStraightDownCrossesNothing) {
    float height = 0.0F;
    EXPECT_FALSE(rayEdgeHeightTest({.x = -0.5F}, {.x = 0.5F, .y = 1.0F}, 1.0F, height));
    EXPECT_FALSE(rayEdgeHeightTest({.x = -2.0F, .z = 5.0F}, {.x = 2.0F, .z = 5.0F}, 1.0F, height));
    EXPECT_FALSE(rayEdgeHeightTest({.x = 0.5F, .y = 4.0F}, {.x = 0.5F}, 1.0F, height));
    EXPECT_EQ(height, 0.0F);
}

// The triangle with the corners, its normal turned down as a floor's back face is.
CDemonTriangle floorTriangle(const CVector3f &first, const CVector3f &second,
                             const CVector3f &third) {
    CDemonTriangle triangle;
    triangle.buildCollision(first, second, third);
    if (triangle.normal.y > 0.0F) {
        triangle.buildCollision(first, third, second);
    }
    return triangle;
}

// Level at y 0, about the origin, wide enough that a small circle in it meets no edge.
CDemonTriangle wideLevelFloor() {
    return floorTriangle({.x = -10.0F, .z = -10.0F}, {.x = 10.0F, .z = -10.0F}, {.z = 10.0F});
}

// The far below a cylinder no ground has been found under yet.
constexpr float kNoGround = -1e30F;

TEST(CoreDtriFunctions, ALevelFloorStraightBelowTheCylinderIsStoodOn) {
    float height = kNoGround;
    EXPECT_TRUE(rayTriangleFloorTest(wideLevelFloor(), {.y = 1.0F}, 0.5F, height));
    EXPECT_EQ(height, 0.0F);
}

TEST(CoreDtriFunctions, ALevelFloorBesideTheCylinderIsNotStoodOn) {
    float height = kNoGround;
    EXPECT_FALSE(rayTriangleFloorTest(wideLevelFloor(), {.x = 30.0F, .y = 1.0F}, 0.5F, height));
    EXPECT_EQ(height, kNoGround);
}

TEST(CoreDtriFunctions, AFloorsCornerWithinTheCircleIsStoodOn) {
    float height = kNoGround;
    EXPECT_TRUE(rayTriangleFloorTest(wideLevelFloor(), {.x = -10.2F, .y = 1.0F, .z = -10.0F}, 0.5F,
                                     height));
    EXPECT_EQ(height, 0.0F);
}

// Its middle off the floor, the cylinder stands on the edge it straddles.
// Each middle is a fifth outside one of the three edges.
TEST(CoreDtriFunctions, AFloorsEdgeCrossingTheCircleIsStoodOn) {
    for (const CVector3f &middle :
         {CVector3f{.y = 1.0F, .z = -10.2F}, CVector3f{.x = 5.179F, .y = 1.0F, .z = 0.089F},
          CVector3f{.x = -5.179F, .y = 1.0F, .z = 0.089F}}) {
        float height = kNoGround;
        EXPECT_TRUE(rayTriangleFloorTest(wideLevelFloor(), middle, 0.5F, height)) << middle.x;
        EXPECT_EQ(height, 0.0F);
    }
}

TEST(CoreDtriFunctions, AFloorAboveTheCylinderOrNoHigherThanTheGroundFoundIsNotStoodOn) {
    float height = kNoGround;
    EXPECT_FALSE(rayTriangleFloorTest(wideLevelFloor(), {.y = -1.0F}, 0.5F, height));
    height = 5.0F;
    EXPECT_FALSE(rayTriangleFloorTest(wideLevelFloor(), {.y = 1.0F}, 0.5F, height));
    EXPECT_EQ(height, 5.0F);
}

TEST(CoreDtriFunctions, AWallIsNeverStoodOn) {
    CDemonTriangle wall;
    wall.buildCollision({}, {.y = 4.0F}, {.z = 4.0F});
    float height = kNoGround;
    EXPECT_FALSE(rayTriangleFloorTest(wall, {.x = 0.1F, .y = 5.0F, .z = 1.0F}, 1.0F, height));
}

// Rising a half along x: met straight down from the circle's edge its normal leans to, x 1.
CDemonTriangle slopedFloor() {
    return floorTriangle({.x = -10.0F, .y = -5.0F, .z = -10.0F},
                         {.x = 10.0F, .y = 5.0F, .z = -10.0F}, {.z = 10.0F});
}

TEST(CoreDtriFunctions, ASlopedFloorIsStoodOnWhereTheCirclesEdgeMeetsIt) {
    const CDemonTriangle floor = slopedFloor();
    ASSERT_GT(floor.normal.x, 0.0F);
    float height = kNoGround;
    EXPECT_TRUE(rayTriangleFloorTest(floor, {.y = 10.0F}, 1.0F, height));
    EXPECT_NEAR(height, 0.5F, 1e-5F);
}

TEST(CoreDtriFunctions, ASlopedFloorNoHigherThereThanTheGroundFoundOrOffItIsNotStoodOn) {
    float height = 1.0F;
    EXPECT_FALSE(rayTriangleFloorTest(slopedFloor(), {.y = 10.0F}, 1.0F, height));
    EXPECT_EQ(height, 1.0F);
    height = kNoGround;
    EXPECT_FALSE(rayTriangleFloorTest(slopedFloor(), {.x = 40.0F, .y = 30.0F}, 1.0F, height));
}

// The corners are sorted however they come: the highest, 10, is stood on.
TEST(CoreDtriFunctions, TheHighestCornerIsFoundWhicheverOrderTheyCome) {
    const STrianglePlane plane{.normal = {.y = -1.0F}, .plane_distance = 0.0F, .dominant_axis = 1};
    float height = kNoGround;
    EXPECT_TRUE(floorUnderCylinder(
        plane, {CVector3f{.x = 5.0F}, CVector3f{.x = -5.0F, .y = 5.0F}, CVector3f{.y = 10.0F}},
        {.y = 20.0F}, 1.0F, height));
    EXPECT_EQ(height, 10.0F);
}

TEST(CoreDtriFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&rayEdgeHeightTest),
                                 bool (*)(const CVector3f &, const CVector3f &, float, float &)>);
    static_assert(std::is_same_v<decltype(&floorUnderCylinder),
                                 bool (*)(const STrianglePlane &, const std::array<CVector3f, 3> &,
                                          const CVector3f &, float, float &)>);
    static_assert(
        std::is_same_v<decltype(&rayMeetsTriangle),
                       float (*)(const STrianglePlane &, const CVector3f &, const CVector3f &,
                                 const CVector3f &, const CVector3f &, const CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&rayTriangleIntersection),
                       float (*)(const CDemonTriangle &, const CVector3f &, const CVector3f &)>);
    static_assert(std::is_same_v<decltype(&cylinderTriangleTest),
                                 void (*)(CDemonTriangle *, SIntersectXZCylinder *)>);
    static_assert(
        std::is_same_v<decltype(&rayTriangleFloorTest),
                       bool (*)(const CDemonTriangle &, const CVector3f &, float, float &)>);
}

} // namespace
} // namespace nocturne::core
