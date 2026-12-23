#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/fire/bullethole.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <numbers>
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
        std::is_same_v<decltype(&CBulletHole::setupRenderState), void (CBulletHole::*)()>);
    static_assert(std::is_same_v<decltype(&CBulletHole::render), void (CBulletHole::*)()>);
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
    hole_.forgetActor(door);
    EXPECT_FALSE(hole_.isActive());
    hole_.process();
}

} // namespace
} // namespace nocturne::core
