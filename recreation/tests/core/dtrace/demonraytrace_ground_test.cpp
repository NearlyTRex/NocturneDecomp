#include "common/math/vector3f.h"
#include "core/dcube/demoncube.h"
#include "core/dtrace/demonraytrace.h"
#include "core/dtrace/dtrace.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/engine/podfixture.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

namespace nocturne::core {
namespace {

using common::CVector3f;

// A floor facing down, as a floor's back face does, at the height under the triangle from the
// origin's column 8 along x and 24 along z, of the ground type.
SGeoTriangle floorAt(std::int32_t first_vertex, float height, std::uint8_t ground_type) {
    return {.indices = {first_vertex, first_vertex + 1, first_vertex + 2},
            .normal = {.x = 0, .y = -1, .z = 0},
            .plane_distance = height,
            .dominant_axis = 1,
            .ground_type = ground_type};
}

std::vector<CVector3f> floorCorners(float height) {
    return {{.x = 0, .y = height, .z = 0},
            {.x = 8, .y = height, .z = 0},
            {.x = 0, .y = height, .z = 24}};
}

// The lower cube's floors: at 1, of type 6, at 2, of type 5, and at 0.5, of type 7.
SGeoCube lowerCube() {
    SGeoCube cube;
    for (const float height : {1.0F, 2.0F, 0.5F}) {
        const std::vector<CVector3f> corners = floorCorners(height);
        cube.vertices.insert(cube.vertices.end(), corners.begin(), corners.end());
    }
    cube.vertex_count = 9;
    cube.triangles = {floorAt(0, 1.0F, 6), floorAt(3, 2.0F, 5), floorAt(6, 0.5F, 7)};
    cube.triangle_count = 3;
    return cube;
}

// The upper cube's floor, at 20, of type 9.
SGeoCube upperCube() {
    SGeoCube cube;
    cube.vertices = floorCorners(20.0F);
    cube.vertex_count = 3;
    cube.triangles = {floorAt(0, 20.0F, 9)};
    cube.triangle_count = 1;
    return cube;
}

// A grid of one column of two cubes, each 8 by 16 by 24.
class CDemonRaytraceGroundTest : public engine::CPodFixture {
protected:
    CDemonRaytraceGroundTest() {
        givenFile("data\\set.geo", geoFile(4, {.x = 1, .y = 2, .z = 1}, {lowerCube(), upperCube()},
                                           {.x = 8.0F, .y = 32.0F, .z = 24.0F}));
        EXPECT_TRUE(raytrace_.loadAndSyncWithGeoFile("set.geo"));
    }

    CDemonRaytrace raytrace_{dosio_};
};

TEST_F(CDemonRaytraceGroundTest, ACubeStandsACylinderOnItsHighestFloorUnderItOfThatFloorsType) {
    const CDemonCube &cube = *raytrace_.getCubeAt(0, 0, 0);
    float height = -1e30F;
    CVector3f normal;
    std::uint32_t material = 0;
    EXPECT_TRUE(
        cube.testCylinderGroundCollision({.x = 2, .y = 7, .z = 4}, 0.5F, height, normal, material));
    EXPECT_EQ(height, 2.0F);
    EXPECT_TRUE(normal.equals({.x = 0, .y = 1, .z = 0}));
    EXPECT_EQ(material, 5U);
}

TEST_F(CDemonRaytraceGroundTest, ACubeWithNoFloorUnderTheCylinderLeavesItsGround) {
    const CDemonCube &cube = *raytrace_.getCubeAt(0, 0, 0);
    float height = -1e30F;
    CVector3f normal{.x = 3};
    std::uint32_t material = 4;
    EXPECT_FALSE(cube.testCylinderGroundCollision({.x = 7, .y = 7, .z = 20}, 0.5F, height, normal,
                                                  material));
    EXPECT_EQ(height, -1e30F);
    EXPECT_EQ(normal.x, 3.0F);
    EXPECT_EQ(material, 4U);
}

// Searched from 2 above the point down to 10 below, the floor at 20 is in the upper cube.
TEST_F(CDemonRaytraceGroundTest, TheCylinderStandsOnTheFirstFloorFromTheTop) {
    const CDemonRaytrace::SGround ground =
        raytrace_.cylinderGroundCheck({.x = 2, .y = 22, .z = 4}, 0.5F);
    EXPECT_EQ(ground.height, 20.0F);
    EXPECT_TRUE(ground.normal.equals({.x = 0, .y = 1, .z = 0}));
    EXPECT_EQ(ground.ground_type, 9);
}

// The search starts in the upper cube, whose floor is above the cylinder.
TEST_F(CDemonRaytraceGroundTest, AFloorAboveTheCylinderIsPassedForTheOneBelow) {
    const CDemonRaytrace::SGround ground =
        raytrace_.cylinderGroundCheck({.x = 2, .y = 15, .z = 4}, 0.5F);
    EXPECT_EQ(ground.height, 2.0F);
    EXPECT_EQ(ground.ground_type, 5);
}

TEST_F(CDemonRaytraceGroundTest, WithNoFloorUnderItTheCylinderStandsTenBelowOnLevelGround) {
    for (const CVector3f &point :
         {CVector3f{.x = 7, .y = 5, .z = 20}, CVector3f{.x = -20, .y = 5, .z = 4}}) {
        const CDemonRaytrace::SGround ground = raytrace_.cylinderGroundCheck(point, 0.5F);
        EXPECT_EQ(ground.height, -5.0F);
        EXPECT_TRUE(ground.normal.equals({.x = 0, .y = 1, .z = 0}));
        EXPECT_EQ(ground.ground_type, 1);
    }
}

TEST_F(CDemonRaytraceGroundTest, TheGroundStraightDownIsTheFirstFloorFromTheTop) {
    const CDemonRaytrace::SGround upper = raytrace_.getGroundHeight({.x = 2, .y = 22, .z = 4});
    EXPECT_FLOAT_EQ(upper.height, 20.0F);
    EXPECT_TRUE(upper.normal.equals({.x = 0, .y = 1, .z = 0}));
    EXPECT_EQ(upper.ground_type, 9);
    const CDemonRaytrace::SGround lower = raytrace_.getGroundHeight({.x = 2, .y = 5, .z = 4});
    EXPECT_FLOAT_EQ(lower.height, 2.0F);
    EXPECT_EQ(lower.ground_type, 5);
}

TEST_F(CDemonRaytraceGroundTest, WithNoFloorStraightDownTheGroundIsTenBelowAndLevel) {
    for (const CVector3f &point :
         {CVector3f{.x = 7, .y = 5, .z = 20}, CVector3f{.x = -20, .y = 5, .z = 4}}) {
        const CDemonRaytrace::SGround ground = raytrace_.getGroundHeight(point);
        EXPECT_EQ(ground.height, -5.0F);
        EXPECT_TRUE(ground.normal.equals({.x = 0, .y = 1, .z = 0}));
        EXPECT_EQ(ground.ground_type, 1);
    }
}

// A grid of one cube, 8 by 16 by 24, with a wall across x 5 facing along x, as the sweep meets
// a wall's back face.
class CDemonRaytraceSweepTest : public engine::CPodFixture {
protected:
    CDemonRaytraceSweepTest() {
        SGeoCube cube;
        cube.vertices = {
            {.x = 5, .y = 0, .z = 2}, {.x = 5, .y = 0, .z = 22}, {.x = 5, .y = 15, .z = 12}};
        cube.vertex_count = 3;
        cube.triangles = {{.indices = {0, 1, 2},
                           .normal = {.x = 1, .y = 0, .z = 0},
                           .plane_distance = 5.0F,
                           .dominant_axis = 0}};
        cube.triangle_count = 1;
        givenFile("data\\set.geo", geoFile(4, {.x = 1, .y = 1, .z = 1}, {cube},
                                           {.x = 8.0F, .y = 16.0F, .z = 24.0F}));
        EXPECT_TRUE(raytrace_.loadAndSyncWithGeoFile("set.geo"));
    }

    CDemonRaytrace raytrace_{dosio_};
};

// The sweep reaches past the grid, whose cells beyond it hold nothing, and meets the wall where
// it crosses the cylinder's top.
TEST_F(CDemonRaytraceSweepTest, ASweptCylinderMeetsTheWallsInTheCubesItPasses) {
    SIntersectXZCylinder cylinder =
        initIntersectionCylinder(1.0F, 12.0F, 10.0F, 0.0F, 1.0F, 1.0F, 3.0F);
    raytrace_.testCylinderCollision(cylinder);
    EXPECT_FLOAT_EQ(cylinder.closest_t, 0.3F);
    EXPECT_FLOAT_EQ(cylinder.push_normal.x, -1.0F);
}

TEST_F(CDemonRaytraceSweepTest, ASweepAwayFromTheWallMeetsNothing) {
    SIntersectXZCylinder cylinder =
        initIntersectionCylinder(1.0F, 12.0F, -10.0F, -1.0F, 1.0F, 1.0F, 3.0F);
    raytrace_.testCylinderCollision(cylinder);
    EXPECT_EQ(cylinder.closest_t, SIntersectXZCylinder::kNothingMet);
}

} // namespace
} // namespace nocturne::core
