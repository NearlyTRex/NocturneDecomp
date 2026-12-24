#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/game/game.h"
#include "core/particle/particle.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <numbers>
#include <optional>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CParticle, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CParticle>);
}

TEST(CParticle, IsConcrete) {
    static_assert(!std::is_abstract_v<CParticle>);
}

TEST(CParticle, Constructors) {
    static_assert(std::is_constructible_v<CParticle>);
}

TEST(CParticle, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CParticle::setup),
                       void (CParticle::*)(const common::CVector3f &,
                                           const std::optional<common::CVector3f> &, CActor &)>);
    static_assert(std::is_same_v<decltype(&CParticle::process), void (CParticle::*)(CActor &)>);
    static_assert(std::is_same_v<decltype(&CParticle::render),
                                 void (CParticle::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CParticle::onCollision),
                                 bool (CParticle::*)(const common::CVector3f &, CActor &)>);
}

// One that bounces, keeping the normal of what it met.
class CBouncing : public CParticle {
public:
    bool onCollision(const common::CVector3f &collision_normal, CActor & /*classes*/) override {
        met = collision_normal;
        return false;
    }

    std::optional<common::CVector3f> met;
};

// Frames a quarter of a second long, in a set whose voxels are solid below a height of 1 and whose
// geometry has no floor until a test gives it one.
class CParticleTest : public ::testing::Test {
protected:
    CParticleTest() {
        classes_.getGame().slamDT(0.25F);
    }

    CTestClasses classes_;
    CActor &actor_ = classes_.get();
};

TEST_F(CParticleTest, ThrownItFallsAThirtySecondAtATimeForFiveSeconds) {
    CParticle particle;
    EXPECT_FALSE(particle.isAlive());
    particle.setup({.x = 1.0F, .y = 10.0F, .z = 2.0F}, common::CVector3f{.x = 4.0F}, actor_);
    EXPECT_EQ(particle.getLifetime(), 5.0F);
    particle.process(actor_);
    EXPECT_TRUE(common::isSameVector(particle.getPosition(), {.x = 2.0F, .y = 8.0F, .z = 2.0F}));
    EXPECT_TRUE(common::isSameVector(particle.getVelocity(), {.x = 4.0F, .y = -8.0F}));
    EXPECT_EQ(particle.getLifetime(), 4.75F);
}

TEST_F(CParticleTest, WithoutAVelocityItIsThrownUpAndOutAtRandom) {
    CTestClasses expected;
    const float pitch = expected.get().getCosmeticFloatFromRange(std::numbers::pi_v<float> / 4.0F,
                                                                 std::numbers::pi_v<float> / 2.0F);
    const float yaw =
        expected.get().getCosmeticFloatFromRange(0.0F, 2.0F * std::numbers::pi_v<float>);
    CParticle particle;
    particle.setup({}, std::nullopt, actor_);
    const common::CVector3f &velocity = particle.getVelocity();
    EXPECT_NEAR(velocity.length(), 10.0F, 1e-4F);
    EXPECT_NEAR(velocity.y, 10.0F * std::sin(pitch), 1e-4F);
    EXPECT_NEAR(velocity.x, 10.0F * std::cos(yaw) * std::cos(pitch), 1e-4F);
    EXPECT_NEAR(velocity.z, 10.0F * std::sin(yaw) * std::cos(pitch), 1e-4F);
}

TEST_F(CParticleTest, OnceItsTimeIsUpItStaysWhereItIs) {
    CParticle particle;
    particle.setup({.y = 10.0F}, common::CVector3f{}, actor_);
    particle.setLifetime(0.1F);
    particle.process(actor_);
    EXPECT_FALSE(particle.isAlive());
    EXPECT_EQ(particle.getLifetime(), 0.0F);
    const common::CVector3f there = particle.getPosition();
    particle.process(actor_);
    EXPECT_TRUE(common::isSameVector(particle.getPosition(), there));
}

// From 1.5 down 3 units, it meets the floor a third of the way, and stops four fifths of the way
// there.
TEST_F(CParticleTest, MeetingTheGeometryItEndsJustShortOfIt) {
    classes_.getSet().getFloor().setHeight(0.5F);
    CParticle particle;
    particle.setup({.y = 1.5F}, common::CVector3f{.y = -4.0F}, actor_);
    particle.process(actor_);
    EXPECT_FALSE(particle.isAlive());
    EXPECT_FLOAT_EQ(particle.getPosition().y, 0.7F);
}

// It keeps seven tenths of its speed, what goes into the floor turned back.
TEST_F(CParticleTest, OneThatDoesntEndThereBounces) {
    classes_.getSet().getFloor().setHeight(0.5F);
    CBouncing particle;
    particle.setup({.y = 1.5F}, common::CVector3f{.x = 10.0F, .y = -4.0F}, actor_);
    particle.process(actor_);
    EXPECT_TRUE(particle.isAlive());
    ASSERT_TRUE(particle.met.has_value());
    EXPECT_TRUE(common::isSameVector(*particle.met, {.y = 1.0F}));
    EXPECT_FLOAT_EQ(particle.getVelocity().x, 7.0F);
    EXPECT_FLOAT_EQ(particle.getVelocity().y, 8.4F);
}

// The step out of a solid voxel asks the geometry too.
TEST_F(CParticleTest, SolidVoxelsWithNoGeometryInTheWayDontStopIt) {
    CBouncing particle;
    particle.setup({.y = -9.0F}, common::CVector3f{.y = 40.0F}, actor_);
    particle.process(actor_);
    EXPECT_EQ(particle.getPosition().y, -1.0F);
    particle.process(actor_);
    EXPECT_EQ(particle.getPosition().y, 5.0F);
    EXPECT_FALSE(particle.met.has_value());
}

// The end of its step is that near the floor that the share of the way there rounds to all of it.
TEST_F(CParticleTest, GeometryAtTheVeryEndOfItsStepIsntMet) {
    classes_.getSet().getFloor().setHeight(std::nextafter(-1.5F, 0.0F));
    CBouncing particle;
    particle.setup({.y = 1.5F}, common::CVector3f{.y = -4.0F}, actor_);
    particle.process(actor_);
    EXPECT_EQ(particle.getPosition().y, -1.5F);
    EXPECT_FALSE(particle.met.has_value());
}

class CTailed : public CParticle {
public:
    using CParticle::getTail;
};

// 0.0175, 0.01225 and 0.008575 seconds back in turn, each step seven tenths the one before.
TEST_F(CParticleTest, ItsTailGoesBackTheWayItCame) {
    CTailed particle;
    particle.setup({.y = 50.0F}, common::CVector3f{.x = 100.0F}, actor_);
    const auto tail = particle.getTail();
    ASSERT_EQ(tail.size(), 3U);
    EXPECT_NEAR(tail[0].position.x, -1.75F, 0.001F);
    EXPECT_NEAR(tail[1].position.x, -2.975F, 0.001F);
    EXPECT_NEAR(tail[2].position.x, -3.8325F, 0.001F);
    EXPECT_LT(tail[2].position.y, 50.0F);
    EXPECT_FLOAT_EQ(tail[0].scale, 0.7F);
    EXPECT_FLOAT_EQ(tail[1].scale, 0.49F);
    EXPECT_FLOAT_EQ(tail[2].scale, 0.343F);
}

TEST_F(CParticleTest, ItCantBeDrawnItself) {
    const CRenderOwnersStandIn owners;
    CParticle particle;
    EXPECT_THAT([&] { particle.render(owners.get()); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("Base class shouldn't render")));
}

} // namespace
} // namespace nocturne::core
