#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/fire/bullethole.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <cstdlib>
#include <numbers>
#include <set>
#include <type_traits>

namespace nocturne::core {
namespace {

constexpr float kNear = 1e-4F;
constexpr float kQuarterTurn = std::numbers::pi_v<float> / 2.0F;

void expectNear(const common::CVector3f &actual, const common::CVector3f &expected) {
    EXPECT_NEAR(actual.x, expected.x, kNear);
    EXPECT_NEAR(actual.y, expected.y, kNear);
    EXPECT_NEAR(actual.z, expected.z, kNear);
}

void place(CDemonActor &actor, common::CVector3f position, common::CVector3f turn) {
    actor.setPositionAndOrientation(&position, &turn);
}

TEST(CBulletHole, IsConcrete) {
    static_assert(!std::is_abstract_v<CBulletHole>);
}

TEST(CBulletHole, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CBulletHole::init),
                       void (CBulletHole::*)(const common::CVector3f &, const common::CVector3f &,
                                             CDemonActor *, CActor &)>);
    static_assert(std::is_same_v<decltype(&CBulletHole::process), void (CBulletHole::*)()>);
    static_assert(
        std::is_same_v<decltype(&CBulletHole::setupRenderState),
                       void (*)(engine::CDemonRenderer &, platform::SMRGLTextureBasic &, int)>);
    static_assert(std::is_same_v<decltype(&CBulletHole::render),
                                 void (CBulletHole::*)(const SActorRenderOwners &, bool) const>);
}

class CBulletHoleTest : public ::testing::Test {
protected:
    CTestClasses classes_;
    CBulletHole hole_;
};

TEST_F(CBulletHoleTest, ItIsATenthOffTheWallFacingOut) {
    EXPECT_FALSE(hole_.isActive());
    hole_.init({.x = 1.0F, .y = 2.0F, .z = 3.0F}, {.x = 1.0F}, nullptr, classes_.get());
    EXPECT_TRUE(hole_.isActive());
    expectNear(hole_.getPosition(), {.x = 1.1F, .y = 2.0F, .z = 3.0F});
    expectNear(hole_.getEulerAngles(), {.y = kQuarterTurn});
    const common::CVector3f there = hole_.getPosition();
    hole_.process();
    EXPECT_TRUE(common::isSameVector(hole_.getPosition(), there));
}

TEST_F(CBulletHoleTest, InAFloorItFacesUp) {
    hole_.init({}, {.y = 1.0F}, nullptr, classes_.get());
    expectNear(hole_.getEulerAngles(), {.x = -kQuarterTurn});
}

TEST_F(CBulletHoleTest, ItsPictureIsOneOfFour) {
    CTestClasses expected;
    const int picture = expected.get().getCosmeticInt(0, 3);
    hole_.init({}, {.x = 1.0F}, nullptr, classes_.get());
    EXPECT_EQ(hole_.getTextureIndex(), picture);
}

// It stays where it was shot, then goes where the actor does, turned a quarter as it is.
TEST_F(CBulletHoleTest, InAnActorItMovesWithIt) {
    CTestActor door{kTestBaseType};
    place(door, {.x = 10.0F}, {.y = 0.5F});
    hole_.init({.x = 9.0F, .y = 2.0F, .z = 0.5F}, {.z = 1.0F}, &door, classes_.get());
    hole_.process();
    expectNear(hole_.getPosition(), {.x = 9.0F, .y = 2.0F, .z = 0.6F});
    common::CVector3f in_world;
    common::CVector3f in_door = hole_.getNormalInActor();
    door.transformVector(&in_world, &in_door);
    expectNear(in_world, {.z = 1.0F});
    expectNear(hole_.getEulerAngles(), {.y = -0.5F});
    place(door, {.x = 15.0F, .y = 1.0F}, {.y = 0.5F});
    hole_.process();
    expectNear(hole_.getPosition(), {.x = 14.0F, .y = 3.0F, .z = 0.6F});
}

TEST_F(CBulletHoleTest, ItGoesWithTheActorItIsIn) {
    CTestActor door{kTestBaseType};
    const CTestActor other{kTestBaseType};
    hole_.init({}, {.z = 1.0F}, &door, classes_.get());
    hole_.forgetActor(other);
    EXPECT_TRUE(hole_.isActive());
    EXPECT_TRUE(hole_.isInActor());
    hole_.forgetActor(door);
    EXPECT_FALSE(hole_.isActive());
    EXPECT_FALSE(hole_.isInActor());
    hole_.process();
}

TEST_F(CBulletHoleTest, MadeAgainItIsDueInTheBackdropAgain) {
    hole_.init({}, {.z = 1.0F}, nullptr, classes_.get());
    EXPECT_FALSE(hole_.isInBackdrop());
    hole_.markInBackdrop();
    EXPECT_TRUE(hole_.isInBackdrop());
    hole_.init({}, {.z = 1.0F}, nullptr, classes_.get());
    EXPECT_FALSE(hole_.isInBackdrop());
}

// A hole in a wall in view, facing the camera.
class CBulletHoleRenderTest : public CFireRenderFixture {
protected:
    static constexpr int kBlendedFlags = 0x267;
    static constexpr common::CVector3f kTowardCamera{.z = -1.0F};

    CBulletHoleRenderTest() {
        givenTexture("BHOLE.RAW");
        CBulletHole::setupRenderState(demon_renderer_, texture_, 0x8000);
        hole_.init(kInView, kTowardCamera, nullptr, classes_.get());
    }

    platform::SMRGLTextureBasic texture_{.texture_name = "BHOLE.RAW"};
    CBulletHole hole_;
};

TEST_F(CBulletHoleRenderTest, InTheSetItIsAWhiteSquareOnTheWall) {
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    hole_.render(render_owners_, false);
    ASSERT_EQ(drawn_.size(), 1U);
    const SDrawnPolygon &drawn = drawn_.front();
    EXPECT_EQ(drawn.texture, "BHOLE.RAW");
    EXPECT_EQ(drawn.render_flags, kBlendedFlags);
    EXPECT_EQ(drawn.alpha, 0x80);
    EXPECT_EQ(std::abs(getWidth(drawn)), 88);
    for (const platform::SRenderVertex &corner : drawn.corners) {
        EXPECT_NEAR(corner.projected_vertex.transformed_z, 486, 1);
        EXPECT_EQ(corner.r, kFull);
        EXPECT_EQ(corner.g, kFull);
        EXPECT_EQ(corner.b, kFull);
    }
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
}

// Its frame is black, so it is too.
TEST_F(CBulletHoleRenderTest, TintedItTakesTheBackdropsColour) {
    camera_.init(kPixels);
    hole_.render(render_owners_, true);
    ASSERT_EQ(drawn_.size(), 1U);
    for (const platform::SRenderVertex &corner : drawn_.front().corners) {
        EXPECT_EQ(corner.r, 0);
        EXPECT_EQ(corner.g, 0);
        EXPECT_EQ(corner.b, 0);
    }
}

// The four are two by two, half the texture each.
TEST_F(CBulletHoleRenderTest, EachOfTheFourPicturesIsAQuarterOfTheTexture) {
    std::set<int> seen;
    for (int hole = 0; hole < 64; ++hole) {
        hole_.init(kInView, kTowardCamera, nullptr, classes_.get());
        drawn_.clear();
        hole_.render(render_owners_, false);
        ASSERT_EQ(drawn_.size(), 1U);
        const int picture = hole_.getTextureIndex();
        seen.insert(picture);
        const int left = picture % 2 == 0 ? 0 : 0x800000;
        const int top = picture < 2 ? 0 : 0x800000;
        EXPECT_EQ(drawn_.front().corners.at(0).u, left + 0x80000);
        EXPECT_EQ(drawn_.front().corners.at(0).v, top + 0x780000);
        EXPECT_EQ(drawn_.front().corners.at(2).u, left + 0x780000);
        EXPECT_EQ(drawn_.front().corners.at(2).v, top + 0x80000);
    }
    EXPECT_EQ(seen.size(), 4U);
}

// It goes where the actor does, and is lit there.
TEST_F(CBulletHoleRenderTest, InAnActorItIsLitWithTheActor) {
    set_.setQuickLighting(true);
    set_.setLightDirection({});
    set_.setAmbientBaseQuick(0x4000);
    CTestActor door{kTestBaseType};
    place(door, {.z = 3.0F}, {});
    hole_.init(kInView, kTowardCamera, &door, classes_.get());
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    hole_.render(render_owners_, true);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_NEAR(drawn_.front().corners.at(0).projected_vertex.transformed_z, 486, 1);
    EXPECT_GT(drawn_.front().corners.at(0).r, 0);
    EXPECT_LT(drawn_.front().corners.at(0).r, kFull);
    EXPECT_EQ(drawn_.front().corners.at(3).r, drawn_.front().corners.at(0).r);
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
    place(door, {.z = 4.0F}, {});
    hole_.render(render_owners_, true);
    EXPECT_NEAR(drawn_.back().corners.at(0).projected_vertex.transformed_z, 742, 1);
}

} // namespace
} // namespace nocturne::core
