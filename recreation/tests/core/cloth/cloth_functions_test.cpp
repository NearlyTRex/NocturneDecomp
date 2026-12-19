#include "common/math/vector3f.h"
#include "core/cloth/cloth.h"
#include "core/cloth/cloth_functions.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/pose.h"
#include "platform/inputface.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "platform/trianglepackedindices.h"
#include "tests/mocks/common/required.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::FieldsAre;

TEST(CoreClothFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&fastInvSqrt), float (*)(float)>);
    static_assert(std::is_same_v<decltype(&pushOutOfBone),
                                 std::optional<common::CVector3f> (*)(const SClothBone &,
                                                                      const common::CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&skinVertex), common::CVector3f (*)(const SVert &, const SPose &)>);
    static_assert(std::is_same_v<decltype(&mainBone), int (*)(const SVert &)>);
    static_assert(std::is_same_v<decltype(&makeBodyTriangle),
                                 std::optional<SBodyTriangle> (*)(const common::CVector3f &,
                                                                  const common::CVector3f &,
                                                                  const common::CVector3f &)>);
    static_assert(std::is_same_v<decltype(&bodyTrianglesOn),
                                 std::vector<SBodyTriangle> (*)(const SLodMesh &, const SPose &,
                                                                std::span<const int>)>);
    static_assert(
        std::is_same_v<decltype(&closestOnTriangle),
                       common::CVector3f (*)(const common::CVector3f &, const SBodyTriangle &)>);
    static_assert(
        std::is_same_v<decltype(&pushOffTriangles),
                       std::optional<SBodyPush> (*)(const common::CVector3f &,
                                                    std::span<const SBodyTriangle>, float, float)>);
    static_assert(std::is_same_v<decltype(&stopMovingAgainst),
                                 common::CVector3f (*)(const common::CVector3f &,
                                                       const common::CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&pullNearer), void (*)(std::span<platform::SRenderVertex>, int)>);
}

// --- a bone ------------------------------------------------------------------

// Two units across, one up, four long.
SClothBone wideBone() {
    SClothBone bone;
    bone.radius1 = 2.0F;
    bone.radius2 = 1.0F;
    bone.inv_radius1 = 0.5F;
    bone.inv_radius2 = 1.0F;
    bone.child_distance = 4.0F;
    return bone;
}

void expectPushedTo(const common::CVector3f &from, const common::CVector3f &to) {
    const std::optional<common::CVector3f> pushed = pushOutOfBone(wideBone(), from);
    ASSERT_TRUE(pushed.has_value());
    EXPECT_FLOAT_EQ(pushed->x, to.x);
    EXPECT_FLOAT_EQ(pushed->y, to.y);
    EXPECT_FLOAT_EQ(pushed->z, to.z);
}

TEST(CoreClothFunctions, APointInsideABoneIsPushedOutOntoItsSurface) {
    expectPushedTo({.x = 1.0F, .z = 2.0F}, {.x = 2.0F, .z = 2.0F});
    expectPushedTo({.y = 0.5F, .z = 1.0F}, {.y = 1.0F, .z = 1.0F});
}

// The original put a point at (0.5, 0.5) on the surface at its angle, (1.41, 0.71), sliding it
// round the bone. It goes out along its own line instead.
TEST(CoreClothFunctions, APointGoesStraightOutFromTheAxis) {
    const std::optional<common::CVector3f> pushed =
        pushOutOfBone(wideBone(), {.x = 0.5F, .y = 0.5F, .z = 1.0F});
    ASSERT_TRUE(pushed.has_value());
    EXPECT_FLOAT_EQ(pushed->x, pushed->y);
    EXPECT_NEAR((pushed->x * pushed->x / 4.0F) + (pushed->y * pushed->y), 1.0F, 1e-6F);
    EXPECT_EQ(pushed->z, 1.0F);
}

// One right on the axis has no way out, and goes across.
TEST(CoreClothFunctions, APointOnABonesAxisIsPushedAcross) {
    expectPushedTo({.z = 1.0F}, {.x = 2.0F, .z = 1.0F});
}

TEST(CoreClothFunctions, APointOnOutsideOrPastABoneStays) {
    const SClothBone bone = wideBone();
    EXPECT_FALSE(pushOutOfBone(bone, {.x = 2.0F, .z = 2.0F}));
    EXPECT_FALSE(pushOutOfBone(bone, {.x = 2.0F, .y = 0.5F, .z = 2.0F}));
    EXPECT_FALSE(pushOutOfBone(bone, {.x = 1.0F, .z = 4.5F}));
    EXPECT_FALSE(pushOutOfBone(bone, {.x = 1.0F, .z = -0.1F}));
    const float nan = std::numeric_limits<float>::quiet_NaN();
    EXPECT_FALSE(pushOutOfBone(bone, {.x = nan, .z = 2.0F}));
    EXPECT_FALSE(pushOutOfBone(bone, {.z = nan}));
}

// --- the body ----------------------------------------------------------------

// Bone 3's matrix swaps x and z and lifts by 1, so a vertex lands where it should only if the
// matrix is read as transformVector3x4 reads it; bone 9's leaves it where it is.
SPose bodyPose() {
    SPose pose;
    pose.bone_model_matrices[3].m = {
        {{0.0F, 0.0F, 1.0F, 0.0F}, {0.0F, 1.0F, 0.0F, 1.0F}, {1.0F, 0.0F, 0.0F, 0.0F}}};
    pose.bone_model_matrices[9].m = {
        {{1.0F, 0.0F, 0.0F, 0.0F}, {0.0F, 1.0F, 0.0F, 0.0F}, {0.0F, 0.0F, 1.0F, 0.0F}}};
    return pose;
}

TEST(CoreClothFunctions, ABodyVertexIsWhereItsBonesTakeIt) {
    SVert vertex;
    vertex.num_bone_influences = 2;
    vertex.bone_indices = {3, 9, 0};
    vertex.bone_weights = {0.25F, 0.75F, 0.0F};
    vertex.bone_offsets = {common::CVector3f{.x = 3.0F, .y = 1.0F, .z = 2.0F},
                           common::CVector3f{.x = 2.0F, .y = 2.0F, .z = 3.0F}, common::CVector3f{}};
    EXPECT_THAT(skinVertex(vertex, bodyPose()), FieldsAre(2.0F, 2.0F, 3.0F));
}

TEST(CoreClothFunctions, ABodyVertexMostlyFollowsItsHeaviestBone) {
    SVert vertex;
    vertex.num_bone_influences = 3;
    vertex.bone_indices = {3, 9, 5};
    vertex.bone_weights = {0.3F, 0.5F, 0.2F};
    EXPECT_EQ(mainBone(vertex), 9);
    vertex.bone_weights = {0.5F, 0.3F, 0.2F};
    EXPECT_EQ(mainBone(vertex), 3);
    vertex.num_bone_influences = 0;
    EXPECT_EQ(mainBone(vertex), 3);
}

// A floor of body facing up, at y = 0, over x and z from 0 to 1, cut along its diagonal.
SBodyTriangle floorTriangle() {
    const std::optional<SBodyTriangle> triangle = makeBodyTriangle({}, {.z = 1.0F}, {.x = 1.0F});
    return common::required(triangle, "floor");
}

SBodyTriangle otherFloorTriangle() {
    const std::optional<SBodyTriangle> triangle =
        makeBodyTriangle({.x = 1.0F}, {.z = 1.0F}, {.x = 1.0F, .z = 1.0F});
    return common::required(triangle, "the floor's other half");
}

SVert onBone(int bone, const common::CVector3f &offset) {
    SVert vertex;
    vertex.num_bone_influences = 1;
    vertex.bone_indices[0] = static_cast<std::uint8_t>(bone);
    vertex.bone_weights[0] = 1.0F;
    vertex.bone_offsets[0] = offset;
    return vertex;
}

platform::SInputFace face(int a, int b, int c) {
    platform::SInputFace f;
    f.vertex_indices = {.vertex_index_0 = static_cast<std::uint16_t>(a),
                        .vertex_index_1 = static_cast<std::uint16_t>(b),
                        .vertex_index_2 = static_cast<std::uint16_t>(c)};
    return f;
}

// Of a floor on bone 9, a hand on bone 3, a triangle of no area and three naming a vertex there
// isn't, cloth on bones 7 and 9 is kept off the floor alone, where the pose has it.
TEST(CoreClothFunctions, ClothIsKeptOffTheBodyOnItsOwnBones) {
    SLodMesh mesh;
    mesh.vertices = {onBone(9, {}),
                     onBone(9, {.z = 1.0F}),
                     onBone(9, {.x = 1.0F}),
                     onBone(3, {.x = 1.0F, .y = -0.5F}),
                     onBone(3, {.x = 1.0F, .y = -0.5F, .z = 1.0F}),
                     onBone(3, {.y = -0.5F})};
    mesh.faces = {face(0, 1, 2), face(3, 4, 5), face(0, 0, 1), face(9, 0, 1),
                  face(0, 9, 1), face(0, 1, 9), face(0, 1, 3)};
    const std::array<int, 2> bones = {7, 9};
    const std::vector<SBodyTriangle> triangles = bodyTrianglesOn(mesh, bodyPose(), bones);
    ASSERT_EQ(triangles.size(), 2U);
    EXPECT_THAT(triangles[0].normal, FieldsAre(0.0F, 1.0F, 0.0F));
    // The hand's corner, where bone 3 takes it.
    EXPECT_THAT(triangles[1].corners[2], FieldsAre(0.0F, 0.5F, 1.0F));
}

TEST(CoreClothFunctions, ABodyTriangleFacesOutOfItsWinding) {
    const SBodyTriangle triangle = floorTriangle();
    EXPECT_THAT(triangle.normal, FieldsAre(0.0F, 1.0F, 0.0F));
    EXPECT_FLOAT_EQ(triangle.centre.x, 1.0F / 3.0F);
    EXPECT_FLOAT_EQ(triangle.centre.z, 1.0F / 3.0F);
    EXPECT_FLOAT_EQ(triangle.radius, std::sqrt(5.0F) / 3.0F);
    EXPECT_FALSE(makeBodyTriangle({}, {.x = 1.0F}, {.x = 2.0F}));
}

void expectNearest(const common::CVector3f &point, const common::CVector3f &nearest) {
    const common::CVector3f q = closestOnTriangle(point, floorTriangle());
    EXPECT_NEAR(q.x, nearest.x, 1e-6F);
    EXPECT_NEAR(q.y, nearest.y, 1e-6F);
    EXPECT_NEAR(q.z, nearest.z, 1e-6F);
}

TEST(CoreClothFunctions, ThePointOfATriangleNearestAPoint) {
    expectNearest({.x = 0.2F, .y = -0.5F, .z = 0.2F}, {.x = 0.2F, .z = 0.2F});
    expectNearest({.x = -0.5F, .y = 1.0F, .z = -0.5F}, {});
    expectNearest({.x = -0.3F, .z = 0.5F}, {.z = 0.5F});
    expectNearest({.x = 0.5F, .z = -0.3F}, {.x = 0.5F});
    expectNearest({.x = 0.8F, .y = 0.1F, .z = 0.8F}, {.x = 0.5F, .z = 0.5F});
    expectNearest({.x = 2.0F, .z = -0.5F}, {.x = 1.0F});
}

TEST(CoreClothFunctions, APointALittleInsideTheBodyIsPutJustOutsideIt) {
    const std::array<SBodyTriangle, 2> floor = {floorTriangle(), otherFloorTriangle()};
    const std::optional<SBodyPush> pushed =
        pushOffTriangles({.x = 0.2F, .y = -0.05F, .z = 0.2F}, floor, 0.1F, 0.02F);
    ASSERT_TRUE(pushed.has_value());
    EXPECT_NEAR(pushed->position.y, 0.02F, 1e-6F);
    EXPECT_EQ(pushed->position.x, 0.2F);
    EXPECT_THAT(pushed->normal, FieldsAre(0.0F, 1.0F, 0.0F));
    // Outside it but nearer than the clearance, it goes out to the clearance.
    const std::optional<SBodyPush> close =
        pushOffTriangles({.x = 0.6F, .y = 0.01F, .z = 0.6F}, floor, 0.1F, 0.02F);
    ASSERT_TRUE(close.has_value());
    EXPECT_NEAR(close->position.y, 0.02F, 1e-6F);
}

TEST(CoreClothFunctions, APointDeepInClearOrFarFromTheBodyStays) {
    const std::array<SBodyTriangle, 2> floor = {floorTriangle(), otherFloorTriangle()};
    EXPECT_FALSE(pushOffTriangles({.x = 0.2F, .y = -0.15F, .z = 0.2F}, floor, 0.1F, 0.02F));
    EXPECT_FALSE(pushOffTriangles({.x = 0.2F, .y = 0.05F, .z = 0.2F}, floor, 0.1F, 0.02F));
    EXPECT_FALSE(pushOffTriangles({.x = 50.0F}, floor, 0.1F, 0.02F));
    EXPECT_FALSE(pushOffTriangles({.x = 0.2F, .y = -0.05F, .z = 0.2F}, {}, 0.1F, 0.02F));
}

TEST(CoreClothFunctions, APointPushedOutStopsMovingIntoTheBody) {
    const common::CVector3f up = {.y = 1.0F};
    EXPECT_THAT(stopMovingAgainst({.x = 1.0F, .y = -5.0F, .z = 2.0F}, up),
                FieldsAre(1.0F, 0.0F, 2.0F));
    EXPECT_THAT(stopMovingAgainst({.y = 3.0F}, up), FieldsAre(0.0F, 3.0F, 0.0F));
}

// --- drawn nearer -------------------------------------------------------------

platform::SRenderVertex projected(int depth, int screen_x) {
    platform::SRenderVertex vertex;
    vertex.projected_vertex.transformed_z = depth;
    vertex.projected_vertex.inv_z = 0x7fffffff / depth;
    vertex.projected_vertex.screen_x = screen_x;
    return vertex;
}

TEST(CoreClothFunctions, ClothIsDrawnNearerWhereItIsOnScreen) {
    constexpr int kOnScreen = 100 << 16;
    std::array<platform::SRenderVertex, 3> vertices = {
        projected(2560, kOnScreen), projected(2560, platform::SProjectedVertex::kClipNear),
        projected(20, kOnScreen)};
    pullNearer(vertices, 28);
    EXPECT_EQ(vertices[0].projected_vertex.transformed_z, 2532);
    EXPECT_EQ(vertices[0].projected_vertex.inv_z, 0x7fffffff / 2532);
    EXPECT_EQ(vertices[0].projected_vertex.screen_x, kOnScreen);
    // A clipped vertex has no reciprocal of its own to keep in step.
    EXPECT_EQ(vertices[1].projected_vertex.transformed_z, 2532);
    EXPECT_EQ(vertices[1].projected_vertex.inv_z, 0x7fffffff / 2560);
    // One all but touching the viewer keeps its depth, or it would pass the viewer.
    EXPECT_EQ(vertices[2].projected_vertex.transformed_z, 20);
}

// Along its line of sight: a vertex just inside the screen's left and bottom edges, where the
// clipper tests x and y against the depth, stays inside them, and one outside stays outside.
TEST(CoreClothFunctions, ClothDrawnNearerStaysOnItsSideOfTheScreenEdges) {
    constexpr int kOnScreen = 0;
    std::array<platform::SRenderVertex, 2> vertices = {
        projected(2560, kOnScreen), projected(2560, platform::SProjectedVertex::kClipNear)};
    vertices[0].projected_vertex.transformed_x = -2559;
    vertices[0].projected_vertex.transformed_y = -2560;
    vertices[1].projected_vertex.transformed_x = 2600;
    vertices[1].projected_vertex.transformed_y = 1280;
    pullNearer(vertices, 28);
    const platform::SProjectedVertex &inside = vertices[0].projected_vertex;
    EXPECT_EQ(inside.transformed_z, 2532);
    EXPECT_EQ(inside.transformed_x, -2531);
    EXPECT_EQ(inside.transformed_y, -2532);
    EXPECT_LE(-inside.transformed_z, inside.transformed_x);
    const platform::SProjectedVertex &outside = vertices[1].projected_vertex;
    EXPECT_EQ(outside.transformed_x, 2571);
    EXPECT_EQ(outside.transformed_y, 1266);
    EXPECT_GT(outside.transformed_x, outside.transformed_z);
}

TEST(CoreClothFunctions, TheReciprocalSquareRootIsExactAtPowersOfFour) {
    EXPECT_EQ(fastInvSqrt(1.0F), 1.0F);
    EXPECT_EQ(fastInvSqrt(4.0F), 0.5F);
    EXPECT_EQ(fastInvSqrt(0.25F), 2.0F);
}

// 0x40000000 halved is 0x20000000, leaving 0x3f400000.
TEST(CoreClothFunctions, BetweenThemItIsOnlyRough) {
    EXPECT_EQ(fastInvSqrt(2.0F), 0.75F);
}

} // namespace
} // namespace nocturne::core
