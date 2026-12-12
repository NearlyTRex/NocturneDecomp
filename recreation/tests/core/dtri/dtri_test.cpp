#include "common/math/vector3f.h"
#include "core/dtrace/dtrace.h"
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

// A cylinder of the radius at the origin, from 0 up to 2, swept 10 along x.
SIntersectXZCylinder sweptRight(float radius = 1.0F) {
    return initIntersectionCylinder(0.0F, 0.0F, 10.0F, 0.0F, radius, 0.0F, 2.0F);
}

void setEdge(SIntersectXZCylinder &cylinder, float x1, float z1, float x2, float z2) {
    cylinder.edge_x1 = x1;
    cylinder.edge_z1 = z1;
    cylinder.edge_x2 = x2;
    cylinder.edge_z2 = z2;
}

// The edge across x 5 is met when the circle's leading point reaches it, 4 along the sweep of
// 10, whichever way the edge runs.
TEST(CoreDtriFunctions, ASweptCircleMeetsAnEdgeAcrossItsWay) {
    for (const float from : {-3.0F, 3.0F}) {
        SIntersectXZCylinder cylinder = sweptRight();
        setEdge(cylinder, 5.0F, from, 5.0F, -from);
        ASSERT_TRUE(cylinderEdgeIntersection(cylinder));
        EXPECT_FLOAT_EQ(cylinder.param_t, 0.4F);
        EXPECT_FLOAT_EQ(cylinder.intersect_x, 5.0F);
        EXPECT_FLOAT_EQ(cylinder.intersect_z, 0.0F);
        EXPECT_FLOAT_EQ(cylinder.param_clamped, 0.5F);
    }
}

// An edge running more across x than along z is measured along x.
TEST(CoreDtriFunctions, AShallowEdgeIsMeasuredAlongX) {
    SIntersectXZCylinder cylinder = sweptRight();
    setEdge(cylinder, 3.0F, -1.0F, 9.0F, 1.0F);
    ASSERT_TRUE(cylinderEdgeIntersection(cylinder));
    EXPECT_NEAR(cylinder.param_clamped, (cylinder.intersect_x - 3.0F) / 6.0F, 1e-6F);
    EXPECT_GT(cylinder.param_clamped, 0.0F);
}

// The circle already over the edge meets it at once.
TEST(CoreDtriFunctions, ACircleAlreadyOverTheEdgeMeetsItAtOnce) {
    SIntersectXZCylinder cylinder = sweptRight();
    setEdge(cylinder, 0.5F, -3.0F, 0.5F, 3.0F);
    ASSERT_TRUE(cylinderEdgeIntersection(cylinder));
    EXPECT_EQ(cylinder.param_t, 0.0F);
}

// Past either end of the edge, the end is met as a point where the rim first passes over it.
TEST(CoreDtriFunctions, PastAnEdgesEndTheEndIsMetAsAPoint) {
    SIntersectXZCylinder before_it = sweptRight(2.5F);
    setEdge(before_it, 5.0F, 2.0F, 5.0F, 5.0F);
    ASSERT_TRUE(cylinderEdgeIntersection(before_it));
    EXPECT_EQ(before_it.param_clamped, 0.0F);
    EXPECT_FLOAT_EQ(before_it.param_t, 0.35F);
    EXPECT_EQ(before_it.intersect_z, 2.0F);
    SIntersectXZCylinder after_it = sweptRight(2.5F);
    setEdge(after_it, 5.0F, -5.0F, 5.0F, -2.0F);
    ASSERT_TRUE(cylinderEdgeIntersection(after_it));
    EXPECT_EQ(after_it.param_clamped, 1.0F);
    EXPECT_FLOAT_EQ(after_it.param_t, 0.35F);
    EXPECT_EQ(after_it.intersect_z, -2.0F);
}

// An end the rim misses, reaches only past the sweep's end or had passed over at its start, or
// meets no nearer than the nearest met, isn't met.
TEST(CoreDtriFunctions, AnEndTheRimDoesntReachInTheSweepIsNotMet) {
    SIntersectXZCylinder missed = sweptRight();
    setEdge(missed, 5.0F, 2.0F, 5.0F, 5.0F);
    EXPECT_FALSE(cylinderEdgeIntersection(missed));
    SIntersectXZCylinder too_far = sweptRight(2.5F);
    setEdge(too_far, 12.0F, 2.0F, 12.0F, 5.0F);
    EXPECT_FALSE(cylinderEdgeIntersection(too_far));
    EXPECT_GT(too_far.param_t, 1.0F);
    SIntersectXZCylinder behind = sweptRight(2.5F);
    setEdge(behind, 1.0F, 1.0F, 1.0F, 4.0F);
    EXPECT_FALSE(cylinderEdgeIntersection(behind));
    EXPECT_LT(behind.param_t, 0.0F);
    SIntersectXZCylinder nearer = sweptRight(2.5F);
    nearer.closest_t = 0.3F;
    setEdge(nearer, 5.0F, 2.0F, 5.0F, 5.0F);
    EXPECT_FALSE(cylinderEdgeIntersection(nearer));
}

// An edge of no length, one the sweep runs along or away from, one out of the sweep's reach or
// met no nearer than the nearest, isn't met.
TEST(CoreDtriFunctions, AnEdgeOutOfTheSweepsWayIsNotMet) {
    const auto meets = [](float x1, float z1, float x2, float z2, float closest) {
        SIntersectXZCylinder cylinder = sweptRight();
        cylinder.closest_t = closest;
        setEdge(cylinder, x1, z1, x2, z2);
        return cylinderEdgeIntersection(cylinder);
    };
    constexpr float kNothing = SIntersectXZCylinder::kNothingMet;
    EXPECT_FALSE(meets(5.0F, 1.0F, 5.0F, 1.0F, kNothing));
    EXPECT_FALSE(meets(5.0F, 1.0F, 8.0F, 1.0F, kNothing));
    EXPECT_FALSE(meets(-5.0F, -3.0F, -5.0F, 3.0F, kNothing));
    EXPECT_FALSE(meets(50.0F, -3.0F, 50.0F, 3.0F, kNothing));
    EXPECT_FALSE(meets(5.0F, -3.0F, 5.0F, 3.0F, 0.2F));
}

// A centre on the edge's line, rounding to just behind it, is taken as past it.
TEST(CoreDtriFunctions, ACentreRoundingToBehindTheEdgeIsNotMet) {
    SIntersectXZCylinder cylinder =
        initIntersectionCylinder(1.4F, 1.8F, -10.0F, 5.0F, 1.0F, 0.0F, 2.0F);
    setEdge(cylinder, 1.0F, 1.0F, 2.0F, 3.0F);
    EXPECT_FALSE(cylinderEdgeIntersection(cylinder));
    EXPECT_EQ(cylinder.intersect_x, 0.0F);
}

// Where the edge is crossed must be between the cylinder's bottom and top; the cylinder is then
// pushed back from it.
TEST(CoreDtriFunctions, AnEdgeIsMetOnlyBetweenTheCylindersBottomAndTop) {
    SIntersectXZCylinder cylinder = sweptRight();
    ASSERT_TRUE(cylinderEdgeTestWithHeight(cylinder, {.x = 5.0F, .y = 1.0F, .z = -3.0F},
                                           {.x = 5.0F, .y = 1.0F, .z = 3.0F}));
    EXPECT_FLOAT_EQ(cylinder.closest_t, 0.4F);
    EXPECT_FLOAT_EQ(cylinder.push_normal.x, -1.0F);
    EXPECT_EQ(cylinder.push_normal.y, 0.0F);
    EXPECT_FLOAT_EQ(cylinder.push_normal.z, 0.0F);
    for (const float height : {5.0F, -1.0F}) {
        SIntersectXZCylinder out_of_reach = sweptRight();
        EXPECT_FALSE(cylinderEdgeTestWithHeight(out_of_reach, {.x = 5.0F, .y = height, .z = -3.0F},
                                                {.x = 5.0F, .y = height, .z = 3.0F}));
        EXPECT_EQ(out_of_reach.closest_t, SIntersectXZCylinder::kNothingMet);
    }
    SIntersectXZCylinder missed = sweptRight();
    EXPECT_FALSE(cylinderEdgeTestWithHeight(missed, {.x = 50.0F, .y = 1.0F, .z = -3.0F},
                                            {.x = 50.0F, .y = 1.0F, .z = 3.0F}));
}

constexpr CVector3f kAcross{.x = 1.0F};

// A wall across x 5, from below the cylinder to above it.
constexpr std::array<CVector3f, 3> kTallWall{CVector3f{.x = 5.0F, .y = -5.0F, .z = -5.0F},
                                             CVector3f{.x = 5.0F, .y = -5.0F, .z = 5.0F},
                                             CVector3f{.x = 5.0F, .y = 15.0F}};

// A wall facing up or level is met where it crosses the top, one facing down where it crosses
// the bottom; each pushes the cylinder back the way it came.
TEST(CoreDtriFunctions, AWallIsMetWhereItCrossesTheCylindersTopOrBottom) {
    for (const CVector3f &normal : {kAcross, CVector3f{.x = 0.8F, .y = -0.6F}}) {
        SIntersectXZCylinder cylinder = sweptRight();
        EXPECT_TRUE(sweptCylinderMeetsTriangle(normal, kTallWall, cylinder));
        EXPECT_FLOAT_EQ(cylinder.closest_t, 0.4F);
        EXPECT_FLOAT_EQ(cylinder.push_normal.x, -1.0F);
    }
}

// A wall wholly between the bottom and the top is met by its edges from the corner nearest the
// sweep, an edge of no length passed over.
TEST(CoreDtriFunctions, AWallWithinTheCylindersHeightIsMetByItsEdges) {
    SIntersectXZCylinder cylinder = sweptRight();
    EXPECT_TRUE(sweptCylinderMeetsTriangle(kAcross,
                                           {CVector3f{.x = 5.0F, .y = 0.5F, .z = -3.0F},
                                            CVector3f{.x = 5.0F, .y = 1.5F},
                                            CVector3f{.x = 5.0F, .y = 0.5F, .z = 3.0F}},
                                           cylinder));
    EXPECT_FLOAT_EQ(cylinder.closest_t, 0.4F);
    SIntersectXZCylinder upright = sweptRight();
    EXPECT_TRUE(sweptCylinderMeetsTriangle(kAcross,
                                           {CVector3f{.x = 5.0F, .y = 0.5F},
                                            CVector3f{.x = 5.0F, .y = 1.5F},
                                            CVector3f{.x = 5.0F, .y = 0.5F, .z = 3.0F}},
                                           upright));
    EXPECT_FLOAT_EQ(upright.closest_t, 0.4F);
    // Out of the sweep's way, sloping back from it, so ordered the other way along it.
    SIntersectXZCylinder clear = sweptRight();
    EXPECT_FALSE(sweptCylinderMeetsTriangle(kAcross,
                                            {CVector3f{.x = 9.0F, .y = 0.5F, .z = 20.0F},
                                             CVector3f{.x = 8.0F, .y = 1.5F, .z = 21.0F},
                                             CVector3f{.x = 7.0F, .y = 0.5F, .z = 22.0F}},
                                            clear));
}

// Off to the side, the wall's slice across the top misses, and its edges are tried.
// Facing up, only the slice across the top is tried before the edges.
TEST(CoreDtriFunctions, AWallWhoseSliceMissesIsTriedByItsEdges) {
    for (const CVector3f &normal : {kAcross, CVector3f{.x = 0.8F, .y = 0.6F}}) {
        SIntersectXZCylinder cylinder = sweptRight();
        EXPECT_FALSE(sweptCylinderMeetsTriangle(normal,
                                                {CVector3f{.x = 5.0F, .y = -5.0F, .z = 20.0F},
                                                 CVector3f{.x = 5.0F, .y = -5.0F, .z = 30.0F},
                                                 CVector3f{.x = 5.0F, .y = 15.0F, .z = 25.0F}},
                                                cylinder));
    }
}

// One facing away from the sweep, behind it or past its reach, or wholly above or below the
// cylinder, isn't met.
TEST(CoreDtriFunctions, ATriangleOutOfTheSweepIsNotMet) {
    const auto meets = [](const CVector3f &normal, float x, float low, float high) {
        SIntersectXZCylinder cylinder = sweptRight();
        return sweptCylinderMeetsTriangle(normal,
                                          {CVector3f{.x = x, .y = low, .z = -5.0F},
                                           CVector3f{.x = x, .y = low, .z = 5.0F},
                                           CVector3f{.x = x, .y = high}},
                                          cylinder);
    };
    EXPECT_FALSE(meets({.x = -1.0F}, 5.0F, -5.0F, 15.0F));
    EXPECT_FALSE(meets(kAcross, -5.0F, -5.0F, 15.0F));
    EXPECT_FALSE(meets(kAcross, 50.0F, -5.0F, 15.0F));
    EXPECT_FALSE(meets(kAcross, 5.0F, 3.0F, 15.0F));
    EXPECT_FALSE(meets(kAcross, 5.0F, -15.0F, -5.0F));
}

TEST(CoreDtriFunctions, ACollisionTriangleIsMetAsItsCornersAndNormal) {
    CDemonTriangle triangle;
    triangle.vertex1 = kTallWall[0];
    triangle.vertex2 = kTallWall[1];
    triangle.vertex3 = kTallWall[2];
    triangle.normal = kAcross;
    SIntersectXZCylinder cylinder = sweptRight();
    cylinderTriangleTest(triangle, cylinder);
    EXPECT_FLOAT_EQ(cylinder.closest_t, 0.4F);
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
                                 void (*)(const CDemonTriangle &, SIntersectXZCylinder &)>);
    static_assert(
        std::is_same_v<decltype(&rayTriangleFloorTest),
                       bool (*)(const CDemonTriangle &, const CVector3f &, float, float &)>);
}

} // namespace
} // namespace nocturne::core
