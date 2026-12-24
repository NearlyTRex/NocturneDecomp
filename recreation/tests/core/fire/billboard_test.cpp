#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3i.h"
#include "core/color3i.h"
#include "core/fire/billboard.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/firerenderfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using common::CVector3i;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

class CBillboardTest : public CFireRenderFixture {};

// Unturned the camera looks along z, so the way back to it is against z.
TEST_F(CBillboardTest, ItsNormalPointsBackToTheCamera) {
    EXPECT_EQ(getBillboardView(render_owners_).normal, (CVector3i{.z = -0x10000}));
}

TEST_F(CBillboardTest, ItTurnsWithTheCameraWithoutLeaning) {
    common::CMatrix3x3f turned;
    turned.buildRotationMatrix({.x = 0.25F, .y = 0.5F, .z = 0.125F});
    demon_renderer_.setupCameraAndProjection(turned);
    camera_.setRotationMatrix(turned);
    const SBillboardView view = getBillboardView(render_owners_);
    const CVector3i camera = demon_renderer_.getCameraRotationFixed();
    ASSERT_NE(camera.y, 0);
    EXPECT_EQ(view.angles, (CVector3i{.x = camera.x, .z = camera.z}));
    EXPECT_NEAR(view.normal.x, turned.m[0].z * -65536.0F, 1.0F);
    EXPECT_NEAR(view.normal.y, turned.m[1].z * -65536.0F, 1.0F);
    EXPECT_NEAR(view.normal.z, turned.m[2].z * -65536.0F, 1.0F);
}

TEST_F(CBillboardTest, OutsideASceneThereIsNoCamera) {
    EXPECT_EQ(&getSceneCamera(render_owners_), &camera_);
    set_parts_.tables.scene_camera = nullptr;
    EXPECT_THAT([this] { static_cast<void>(getSceneCamera(render_owners_)); },
                ThrowsMessage<common::CFatalError>(StrEq("A billboard is drawn outside a scene")));
}

TEST_F(CBillboardTest, APointIsVisibleWithNothingInFrontOfIt) {
    EXPECT_TRUE(isPointVisible(render_owners_, kInView));
    EXPECT_FALSE(isPointVisible(render_owners_, {.z = -2.0F}));
    hideEverything();
    EXPECT_FALSE(isPointVisible(render_owners_, kInView));
}

TEST_F(CBillboardTest, APointIsOnTheScreenWhateverIsInFrontOfIt) {
    hideEverything();
    EXPECT_TRUE(isPointOnScreen(render_owners_, kInView));
    EXPECT_FALSE(isPointOnScreen(render_owners_, {.z = -2.0F}));
}

TEST_F(CBillboardTest, TheFogTakesItsShareOfTheLight) {
    camera_.fog = 0x4000;
    EXPECT_EQ(getShareThroughFog(render_owners_, kInView), 0xbfff);
    ASSERT_EQ(camera_.fogged_at.size(), 1U);
    EXPECT_EQ(camera_.fogged_at.front().z, 2.0F);
}

// Its corners go round from the bottom left, the bottom of its texture along the bottom.
TEST_F(CBillboardTest, ItIsASquareOfThePictureGiven) {
    demon_renderer_.processCameraRelativeVertex(kInView);
    placeBillboard(render_owners_, 0.5F, {.left = 1, .right = 2, .top = 3, .bottom = 4});
    const std::vector<CVector3i> places{{.x = -128, .y = -128, .z = 512},
                                        {.x = 128, .y = -128, .z = 512},
                                        {.x = 128, .y = 128, .z = 512},
                                        {.x = -128, .y = 128, .z = 512}};
    const std::vector<std::pair<int, int>> pictures{{1, 4}, {2, 4}, {2, 3}, {1, 3}};
    for (std::size_t i = 0; i < places.size(); ++i) {
        const platform::SRenderVertex &corner = vertex_buffer_[i];
        EXPECT_EQ(corner.projected_vertex.transformed_x, places[i].x);
        EXPECT_EQ(corner.projected_vertex.transformed_y, places[i].y);
        EXPECT_EQ(corner.projected_vertex.transformed_z, places[i].z);
        EXPECT_EQ(std::pair(corner.u, corner.v), pictures[i]);
    }
}

TEST_F(CBillboardTest, MostShowAllOfTheTextureButItsBorder) {
    placeBillboard(render_owners_, 0.5F);
    EXPECT_EQ(vertex_buffer_[0].u, 0x80000);
    EXPECT_EQ(vertex_buffer_[0].v, 0xf80000);
    EXPECT_EQ(vertex_buffer_[2].u, 0xf80000);
    EXPECT_EQ(vertex_buffer_[2].v, 0x80000);
}

TEST_F(CBillboardTest, OnTheGroundItLiesFlat) {
    demon_renderer_.processCameraRelativeVertex({.y = -1.0F, .z = 4.0F});
    placeGroundSquare(render_owners_, 0.5F);
    const std::vector<CVector3i> places{{.x = -128, .y = -256, .z = 896},
                                        {.x = 128, .y = -256, .z = 896},
                                        {.x = 128, .y = -256, .z = 1152},
                                        {.x = -128, .y = -256, .z = 1152}};
    for (std::size_t i = 0; i < places.size(); ++i) {
        EXPECT_EQ(vertex_buffer_[i].projected_vertex.transformed_x, places[i].x);
        EXPECT_EQ(vertex_buffer_[i].projected_vertex.transformed_y, places[i].y);
        EXPECT_EQ(vertex_buffer_[i].projected_vertex.transformed_z, places[i].z);
    }
    EXPECT_EQ(vertex_buffer_[0].v, 0xf80000);
    EXPECT_EQ(vertex_buffer_[2].v, 0x80000);
}

TEST_F(CBillboardTest, OneColourGoesToItsFourCorners) {
    vertex_buffer_[4].r = 7;
    colorBillboard(render_owners_, {.r = 1, .g = 2, .b = 3});
    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(vertex_buffer_[i].r, 1);
        EXPECT_EQ(vertex_buffer_[i].g, 2);
        EXPECT_EQ(vertex_buffer_[i].b, 3);
    }
    EXPECT_EQ(vertex_buffer_[4].r, 7);
}

TEST(GetBillboardPrimitive, IsTheFirstFourCorners) {
    const platform::SMRGLHeaderPrimitive primitive =
        getBillboardPrimitive({.x = 1, .y = 2, .z = 3});
    EXPECT_THAT(primitive.vertex_indices, ::testing::ElementsAre(0, 1, 2, 3));
    EXPECT_EQ(primitive.surface_normal.a, 1);
    EXPECT_EQ(primitive.surface_normal.b, 2);
    EXPECT_EQ(primitive.surface_normal.c, 3);
    EXPECT_EQ(primitive.surface_normal.d, 0);
}

} // namespace
} // namespace nocturne::core
