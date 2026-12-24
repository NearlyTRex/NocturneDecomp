#include "common/error/fatalerror.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3i.h"
#include "common/render/renderstate.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/rect.h"
#include "core/set/demonset.h"
#include "engine/2d/2d.h"
#include "platform/inputface.h"
#include "platform/mrglprimitivequad.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/setparts.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

using common::CVector3i;
using platform::SMRGLPrimitiveQuad;

constexpr int kOne = 0x10000;
constexpr common::CMatrix3x3i kIdentity{
    .m = {CVector3i{.x = kOne}, CVector3i{.y = kOne}, CVector3i{.z = kOne}}};

SMRGLPrimitiveQuad over(const std::vector<int> &indices) {
    SMRGLPrimitiveQuad poly;
    for (const int index : indices) {
        poly.vertices.push_back({.vertex_index = index});
    }
    return poly;
}

platform::SInputFace triangle(std::uint16_t first, std::uint16_t second, std::uint16_t third) {
    return {.vertex_indices = {
                .vertex_index_0 = first, .vertex_index_1 = second, .vertex_index_2 = third}};
}

class CDemonSetLightTest : public engine::CDemonRendererFixture {
protected:
    CDemonSetLightTest() {
        giveTheCamera(kIdentity);
        // The quick light from in front at half strength, no ambient, white.
        set_.setQuickLighting(true);
        set_.setLightDirection({.z = -kOne / 2});
        set_.setAmbientBaseQuick(0);
    }

    void giveTheCamera(const common::CMatrix3x3i &transform) {
        matrix_.setTransformMatrix(transform);
        matrix_.invertTransformMatrix();
    }

    // Corners 0 to 3 of a square in the plane z = 0, wound to face +z, the light's way.
    void placeTheSquare() {
        const std::vector<CVector3i> corners{
            {.x = 0, .y = 0}, {.x = 64, .y = 0}, {.x = 64, .y = 64}, {.x = 0, .y = 64}};
        for (std::size_t i = 0; i < corners.size(); ++i) {
            vertex_buffer_[i].projected_vertex = {.transformed_x = corners[i].x,
                                                  .transformed_y = corners[i].y};
        }
    }

    // Untextured, a polygon goes to the geometry clip only with face capture on, and otherwise to
    // the hardware renderer.
    bool faceCaptureIsOn() {
        const std::size_t before = geometry_clips_.size();
        demon_renderer_.renderTexturedPoly(over({0, 1, 2}), 0);
        return geometry_clips_.size() > before;
    }

    CSetParts set_parts_{dosio_};
    CDemonSet set_{set_parts_.owners(demon_renderer_, three_d_, matrix_, special_, two_d_, screen_,
                                     raw_input_)};
};

TEST_F(CDemonSetLightTest, RotatingPutsTheVerticesInEyeSpaceAndOnTheScreen) {
    startRenderer();
    const std::vector<CVector3i> vertices{{.x = 10, .y = 20, .z = 100}};
    set_.rotateVerticies(vertices);
    EXPECT_EQ(vertex_buffer_[0].projected_vertex.transformed_x, 10);
    EXPECT_EQ(vertex_buffer_[0].projected_vertex.transformed_z, 100);
    EXPECT_GE(vertex_buffer_[0].projected_vertex.screen_x, 0);
    EXPECT_FALSE(faceCaptureIsOn());
}

// A 640 by 480 view centred at (320, 240), y running down the screen, in 16.16, and the scene
// camera keeping its buffers.
class CDemonSetScreenBoundsTest : public CDemonSetLightTest {
protected:
    CDemonSetScreenBoundsTest() {
        two_d_.setProjection({.half_width_fixed = 320 << 16,
                              .neg_half_height_fixed = -240 << 16,
                              .center_x_fixed = 320 << 16,
                              .center_y_fixed = 240 << 16});
        set_parts_.tables.kept_camera = set_parts_.camera.get();
    }

    void onScreen(std::size_t index, int x, int y) {
        vertex_buffer_[index].projected_vertex = {.screen_x = x << 16, .screen_y = y << 16};
    }

    // Out of view, with its eye space coordinates.
    void offScreen(std::size_t index, int x, int y, int z) {
        vertex_buffer_[index].projected_vertex = {.transformed_x = x,
                                                  .transformed_y = y,
                                                  .transformed_z = z,
                                                  .screen_x =
                                                      platform::SProjectedVertex::kClipLeft};
    }

    [[nodiscard]] std::span<const CRect> marked() const {
        return set_parts_.camera->getDirtyRects();
    }
};

// The box the vertices in view reach, in whole pixels.
TEST_F(CDemonSetScreenBoundsTest, TheVerticesInViewMarkTheBoxTheyReach) {
    onScreen(0, 100, 300);
    onScreen(1, 200, 50);
    onScreen(2, 900, 900);
    set_.pushScreenBoundsToCamera(2);
    EXPECT_THAT(marked(), ::testing::ElementsAre(
                              CRect{.x_min = 100, .x_max = 200, .y_min = 50, .y_max = 300}));
}

// A vertex out of view reaches where it projects along an axis it is in view on, and the view's
// edge on a side it is past.
TEST_F(CDemonSetScreenBoundsTest, AVertexOutOfViewReachesTheEdgeItIsPast) {
    // Half way right, past the top.
    offScreen(0, 50, 200, 100);
    set_.pushScreenBoundsToCamera(1);
    // Past the left, at the middle; then past the right and the bottom.
    offScreen(1, -150, 0, 100);
    offScreen(2, 150, -150, 100);
    set_.pushScreenBoundsToCamera(3);
    EXPECT_THAT(marked(),
                ::testing::ElementsAre(CRect{.x_min = 480, .x_max = 480, .y_min = 0, .y_max = 0},
                                       CRect{.x_min = 0, .x_max = 640, .y_min = 0, .y_max = 480}));
}

// With no vertex the box is inside out, which marks nothing; without a camera keeping its
// buffers nothing is marked at all.
TEST_F(CDemonSetScreenBoundsTest, NoVertexMarksAnEmptyBox) {
    set_.pushScreenBoundsToCamera(0);
    EXPECT_THAT(marked(),
                ::testing::ElementsAre(CRect{.x_min = 640, .x_max = 0, .y_min = 480, .y_max = 0}));
    set_parts_.tables.kept_camera = nullptr;
    set_.pushScreenBoundsToCamera(1);
    EXPECT_EQ(marked().size(), 1U);
}

// Rotating marks the box the vertices reach.
TEST_F(CDemonSetScreenBoundsTest, RotatingMarksTheVerticesBox) {
    startRenderer();
    const std::vector<CVector3i> vertices{{.x = 0, .y = 0, .z = 100}};
    set_.rotateVerticies(vertices);
    const int x = vertex_buffer_[0].projected_vertex.screen_x >> 16;
    const int y = vertex_buffer_[0].projected_vertex.screen_y >> 16;
    EXPECT_THAT(marked(),
                ::testing::ElementsAre(CRect{.x_min = x, .x_max = x, .y_min = y, .y_max = y}));
}

TEST_F(CDemonSetLightTest, AVertexOutOfViewLeavesFaceCaptureOn) {
    startRenderer();
    demon_renderer_.enableFaceCapture(false);
    const std::vector<CVector3i> vertices{{.z = -5}, {.z = 100}};
    set_.rotateVerticies(vertices);
    EXPECT_TRUE(faceCaptureIsOn());
}

TEST_F(CDemonSetLightTest, MoreVerticesThanTheBufferHoldsAreFatal) {
    const std::vector<CVector3i> vertices(vertex_buffer_.size() + 1);
    EXPECT_THROW(set_.rotateVerticies(vertices), common::CFatalError);
    EXPECT_THROW(set_.lightVerticies(static_cast<int>(vertices.size()), {}, vertices),
                 common::CFatalError);
}

// Toward the light at half strength is half lit; away from it, unlit.
TEST_F(CDemonSetLightTest, GivenNormalsEachVertexIsLitByItsOwn) {
    const std::vector<CVector3i> normals{{.z = kOne}, {.z = -kOne}};
    vertex_buffer_[0].a = 7;
    set_.lightVerticies(2, {}, normals);
    EXPECT_EQ(vertex_buffer_[0].r, kOne / 2);
    EXPECT_EQ(vertex_buffer_[0].b, kOne / 2);
    EXPECT_EQ(vertex_buffer_[0].a, 0);
    EXPECT_EQ(vertex_buffer_[1].r, 0);
}

TEST_F(CDemonSetLightTest, InFullLightEachVertexIsWhiteWhateverItFaces) {
    const std::vector<CVector3i> normals{{.z = -kOne}};
    set_.setFullLight(true);
    set_.lightVerticies(1, {}, normals);
    EXPECT_EQ(vertex_buffer_[0].r, 0xffff);
    set_.setFullLight(false);
    set_.lightVerticies(1, {}, normals);
    EXPECT_EQ(vertex_buffer_[0].r, 0);
}

// The shadow pass draws only depths, so the colours stay as they were.
TEST_F(CDemonSetLightTest, TheShadowPassLeavesTheColoursAlone) {
    const std::vector<CVector3i> normals{{.z = kOne}};
    vertex_buffer_[0].r = 3;
    vertex_buffer_[0].a = 7;
    demon_renderer_.setShadowPass(1);
    set_.lightVerticies(1, {}, normals);
    demon_renderer_.setShadowPass(0);
    EXPECT_EQ(vertex_buffer_[0].r, 3);
    EXPECT_EQ(vertex_buffer_[0].a, 7);
}

TEST_F(CDemonSetLightTest, WithoutNormalsOrFacesTheQuickLightIsFatal) {
    EXPECT_THROW(set_.lightVerticies(1, {}, {}), common::CFatalError);
    EXPECT_NO_THROW(set_.lightVerticies(0, {}, {}));
}

// From nocedit's own code: the first vertex's normal is 30233.77 along x before a bare FISTP rounds
// it to nearest, and the third, on only a degenerate face, has none.
TEST_F(CDemonSetLightTest, FaceNormalsRoundToTheNearestWhole) {
    const std::vector<CVector3i> corners{{.x = -61, .y = -62, .z = 62},
                                         {.x = -37, .y = -45, .z = 22},
                                         {.x = 1, .y = -53, .z = -35},
                                         {.x = -59, .y = -53, .z = -2}};
    for (std::size_t i = 0; i < corners.size(); ++i) {
        vertex_buffer_[i].projected_vertex = {.transformed_x = corners[i].x,
                                              .transformed_y = corners[i].y,
                                              .transformed_z = corners[i].z};
    }
    set_.setLightDirection({.x = -kOne});
    const std::vector<SMRGLPrimitiveQuad> polys{over({0, 0, 2}), over({0, 3, 1})};
    set_.lightVerticies(4, polys, {});
    EXPECT_EQ(vertex_buffer_[0].r, 30234);
    EXPECT_EQ(vertex_buffer_[1].r, 30234);
    EXPECT_EQ(vertex_buffer_[2].r, 0);
    EXPECT_EQ(vertex_buffer_[3].r, 30234);
}

// The rough square roots leave the faces' normals near, not at, unit length.
TEST_F(CDemonSetLightTest, WithoutNormalsTheFacesGiveThem) {
    placeTheSquare();
    set_.setAmbientBaseQuick(100);
    const std::vector<SMRGLPrimitiveQuad> polys{over({0, 1, 2, 3})};
    set_.lightVerticies(5, polys, {});
    constexpr int kHalfLit = 100 + (kOne / 2);
    constexpr int kTolerance = kOne / 16;
    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_NEAR(vertex_buffer_[i].r, kHalfLit, kTolerance) << i;
    }
    EXPECT_EQ(vertex_buffer_[4].r, 100);
}

TEST_F(CDemonSetLightTest, AFaceWoundTheOtherWayIsUnlit) {
    placeTheSquare();
    const std::vector<SMRGLPrimitiveQuad> polys{over({0, 2, 1})};
    set_.lightVerticies(3, polys, {});
    EXPECT_EQ(vertex_buffer_[0].r, 0);
}

// Only a quad's fourth corner shares its normal; past four, the first three alone do.
TEST_F(CDemonSetLightTest, APolygonOfFiveCornersLightsItsFirstThree) {
    placeTheSquare();
    vertex_buffer_[4].projected_vertex = {.transformed_x = -10, .transformed_y = 30};
    const std::vector<SMRGLPrimitiveQuad> polys{over({0, 1, 2, 3, 4})};
    set_.lightVerticies(5, polys, {});
    EXPECT_GT(vertex_buffer_[2].r, 0);
    EXPECT_EQ(vertex_buffer_[3].r, 0);
    EXPECT_EQ(vertex_buffer_[4].r, 0);
}

// A triangle list lights each corner by its faces' normals, as the quads do.
TEST_F(CDemonSetLightTest, ATriangleListLightsItsCorners) {
    placeTheSquare();
    set_.setAmbientBaseQuick(100);
    const std::vector<platform::SInputFace> faces{triangle(0, 1, 2), triangle(0, 2, 3)};
    set_.lightVerticies(5, faces);
    constexpr int kHalfLit = 100 + (kOne / 2);
    constexpr int kTolerance = kOne / 16;
    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_NEAR(vertex_buffer_[i].r, kHalfLit, kTolerance) << i;
    }
    EXPECT_EQ(vertex_buffer_[4].r, 100);
}

TEST_F(CDemonSetLightTest, ATriangleListInTheShadowPassLeavesTheColoursAlone) {
    placeTheSquare();
    vertex_buffer_[0].r = 3;
    const std::vector<platform::SInputFace> faces{triangle(0, 1, 2)};
    demon_renderer_.setShadowPass(1);
    set_.lightVerticies(3, faces);
    demon_renderer_.setShadowPass(0);
    EXPECT_EQ(vertex_buffer_[0].r, 3);
}

TEST_F(CDemonSetLightTest, AnEmptyTriangleListIsFatalOnlyWithVertices) {
    EXPECT_THROW(set_.lightVerticies(1, std::span<const platform::SInputFace>{}),
                 common::CFatalError);
    EXPECT_NO_THROW(set_.lightVerticies(0, std::span<const platform::SInputFace>{}));
}

TEST_F(CDemonSetLightTest, MoreThan4000TrianglesAreFatal) {
    const std::vector<platform::SInputFace> faces(4001);
    EXPECT_THAT([&] { set_.lightVerticies(1, faces); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("Too many normals on this packed tri list")));
}

// Turned half round, the camera sees the square's back: its world normal faces away.
TEST_F(CDemonSetLightTest, TheFacesAreTakenInWorldSpace) {
    giveTheCamera({.m = {CVector3i{.x = -kOne}, CVector3i{.y = kOne}, CVector3i{.z = -kOne}}});
    placeTheSquare();
    const std::vector<SMRGLPrimitiveQuad> polys{over({0, 1, 2})};
    set_.lightVerticies(3, polys, {});
    EXPECT_EQ(vertex_buffer_[0].r, 0);
}

// The spatial lights, with no spotlight shown: the coronas' glow 0x7fff, the side facing the
// camera's side of the set taking 0x1000 more, each level itself through the gamma, and the
// frame's fog 5.
class CDemonSetSpatialLightTest : public CDemonSetLightTest {
protected:
    CDemonSetSpatialLightTest() {
        set_.setQuickLighting(false);
        set_.setGamma(kOne);
        set_parts_.camera->setEffectIntensity(0.5F);
        set_parts_.tables.perspective_reciprocal = 5;
    }

    static constexpr int kGlow = 0x7fff;
    static constexpr int kFacingGlow = kGlow + 0x1000;
};

// The normal is turned by the model's transform into the eye and back out by the camera's: a
// model turned half round faces the other way in the world.
TEST_F(CDemonSetSpatialLightTest, TheNormalsAreTurnedIntoTheWorld) {
    const std::vector<CVector3i> normals{{.x = kOne}};
    set_.lightVerticies(1, {}, normals);
    EXPECT_EQ(vertex_buffer_[0].r, kFacingGlow);
    EXPECT_EQ(vertex_buffer_[0].a, 5);
    matrix_.setTransformMatrix(
        {.m = {CVector3i{.x = -kOne}, CVector3i{.y = kOne}, CVector3i{.z = -kOne}}});
    set_.lightVerticies(1, {}, normals);
    EXPECT_EQ(vertex_buffer_[0].r, kGlow);
}

// Without normals or faces the spatial lights still light, by their levels alone; with
// directional lighting off the normals and faces are left out.
TEST_F(CDemonSetSpatialLightTest, WithoutNormalsTheLevelsAloneLight) {
    set_.lightVerticies(1, {}, {});
    EXPECT_EQ(vertex_buffer_[0].g, kGlow);
    EXPECT_EQ(vertex_buffer_[0].a, 5);
    const std::vector<CVector3i> normals{{.x = kOne}};
    set_.setDisableDirectionalLighting(true);
    set_.lightVerticies(1, {}, normals);
    EXPECT_EQ(vertex_buffer_[0].r, kGlow);
    placeTheSquare();
    const std::vector<platform::SInputFace> faces{triangle(0, 1, 2)};
    vertex_buffer_[0].r = 0;
    set_.lightVerticies(3, faces);
    EXPECT_EQ(vertex_buffer_[0].r, kGlow);
    set_.setDisableDirectionalLighting(false);
    set_.lightVerticies(1, {}, normals);
    EXPECT_EQ(vertex_buffer_[0].r, kFacingGlow);
}

// Until a gamma is set every level is black.
TEST_F(CDemonSetSpatialLightTest, WithoutAGammaEveryLevelIsBlack) {
    CDemonSet set{set_parts_.owners(demon_renderer_, three_d_, matrix_, special_, two_d_, screen_,
                                    raw_input_)};
    set.lightVerticies(1, {}, {});
    EXPECT_EQ(vertex_buffer_[0].r, 0);
}

// The vertex at the start is lit, and the rest of the count take its colour.
TEST_F(CDemonSetSpatialLightTest, ComputingTheLightingGivesTheRestTheFirstsColour) {
    vertex_buffer_[1].r = 3;
    set_.computeLighting({}, CVector3i{.x = kOne}, 2, 3);
    EXPECT_EQ(vertex_buffer_[1].r, 3);
    EXPECT_EQ(vertex_buffer_[2].r, kFacingGlow);
    EXPECT_EQ(vertex_buffer_[3].g, kFacingGlow);
    EXPECT_EQ(vertex_buffer_[4].b, kFacingGlow);
}

// With no light shown no level is added.
TEST_F(CDemonSetSpatialLightTest, WithNoSpotlightShownNoLevelIsAdded) {
    EXPECT_EQ(set_.calculateSpatialLighting({}, std::nullopt), 0);
    set_.setLightingParameters(std::nullopt);
    EXPECT_EQ(set_.calculateSpatialLighting({}, CVector3i{.z = kOne}), 0);
    EXPECT_TRUE(set_.getLitOmniLights().empty());
}

} // namespace
} // namespace nocturne::core
