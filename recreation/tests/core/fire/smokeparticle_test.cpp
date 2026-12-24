#include "common/error/fatalerror.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/dcamera/fog.h"
#include "core/fire/smokeparticle.h"
#include "core/game/game.h"
#include "platform/mrgltexturebasic.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <format>
#include <span>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CSmokeParticle, IsConcrete) {
    static_assert(!std::is_abstract_v<CSmokeParticle>);
}

TEST(CSmokeParticle, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CSmokeParticle::reset), void (CSmokeParticle::*)()>);
    static_assert(
        std::is_same_v<decltype(&CSmokeParticle::init),
                       void (CSmokeParticle::*)(const common::CVector3f &, float,
                                                const common::CVector3f &, int, CActor &)>);
    static_assert(
        std::is_same_v<decltype(&CSmokeParticle::process), void (CSmokeParticle::*)(CActor &)>);
    static_assert(
        std::is_same_v<decltype(&CSmokeParticle::render),
                       void (CSmokeParticle::*)(const SActorRenderOwners &,
                                                std::span<platform::SMRGLTextureBasic,
                                                          CSmokeParticle::kFrameCount>) const>);
}

class CSmokeParticleTest : public ::testing::Test {
protected:
    CTestClasses classes_;
    CSmokeParticle smoke_;
};

TEST_F(CSmokeParticleTest, MadeItStartsWhereItWasPut) {
    EXPECT_FALSE(smoke_.isActive());
    smoke_.init({.x = 1.0F, .y = 2.0F, .z = 3.0F}, 0.6F, {}, 0x4000, classes_.get());
    EXPECT_TRUE(smoke_.isActive());
    EXPECT_TRUE(common::isSameVector(smoke_.getPosition(), {.x = 1.0F, .y = 2.0F, .z = 3.0F}));
    EXPECT_EQ(smoke_.getAge(), 0.0F);
    EXPECT_EQ(smoke_.getAlphaValue(), 0x4000);
    smoke_.reset();
    EXPECT_FALSE(smoke_.isActive());
}

// It wanders by up to a unit a second each way, on the wind and on the fog's drift.
TEST_F(CSmokeParticleTest, ItRisesAndDrifts) {
    CTestClasses expected;
    const float rise = expected.get().getCosmeticFloatFromRange(0.95F, 1.05F);
    const float wander_x = expected.get().getCosmeticFloatFromRange(-1.0F, 1.0F);
    const float wander_z = expected.get().getCosmeticFloatFromRange(-1.0F, 1.0F);
    SFog fog;
    fog.scroll = {.x = 1.0F, .y = 2.0F, .z = 3.0F};
    classes_.getSet().setActiveFog(fog);
    classes_.getGame().slamDT(0.5F);
    smoke_.init({}, 0.6F, {.x = 10.0F, .y = 20.0F, .z = 30.0F}, 0xffff, classes_.get());
    smoke_.process(classes_.get());
    EXPECT_EQ(smoke_.getAge(), 15.0F);
    EXPECT_FLOAT_EQ(smoke_.getPosition().x, 5.5F + (0.5F * wander_x));
    EXPECT_FLOAT_EQ(smoke_.getPosition().y, 11.0F + (0.5F * 0.6F * rise));
    EXPECT_FLOAT_EQ(smoke_.getPosition().z, 16.5F + (0.5F * wander_z));
}

TEST_F(CSmokeParticleTest, AtItsLastAgeItIsGone) {
    classes_.getGame().slamDT(1.0F);
    smoke_.init({}, 0.6F, {}, 0xffff, classes_.get());
    smoke_.process(classes_.get());
    EXPECT_TRUE(smoke_.isActive());
    const common::CVector3f there = smoke_.getPosition();
    smoke_.process(classes_.get());
    EXPECT_FALSE(smoke_.isActive());
    EXPECT_TRUE(common::isSameVector(smoke_.getPosition(), there));
}

// Smoke half solid, half a unit across each way from its middle, whose frames are named by age.
class CSmokeParticleRenderTest : public CFireRenderFixture {
protected:
    static constexpr int kBlendedFlags = 0x267;

    CSmokeParticleRenderTest() {
        for (std::size_t frame = 0; frame < frames_.size(); ++frame) {
            frames_.at(frame).texture_name = std::format("SMOKE{}.RAW", frame);
            givenTexture(frames_.at(frame).texture_name);
        }
        smoke_.init(kInView, 0.5F, {}, 0x8000, classes_.get());
    }

    void age(float seconds) {
        classes_.getGame().slamDT(seconds);
        smoke_.process(classes_.get());
    }

    std::array<platform::SMRGLTextureBasic, CSmokeParticle::kFrameCount> frames_;
    CSmokeParticle smoke_;
};

TEST_F(CSmokeParticleRenderTest, ItIsASquareTowardTheCameraOfItsAgesFrame) {
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    smoke_.render(render_owners_, frames_);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_EQ(drawn_.front().texture, "SMOKE0.RAW");
    EXPECT_EQ(drawn_.front().render_flags, kBlendedFlags);
    EXPECT_EQ(getWidth(drawn_.front()), 256);
    age(0.05F);
    smoke_.render(render_owners_, frames_);
    ASSERT_EQ(drawn_.size(), 2U);
    EXPECT_EQ(drawn_.back().texture, "SMOKE1.RAW");
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
}

TEST_F(CSmokeParticleRenderTest, TheFogThinsIt) {
    smoke_.render(render_owners_, frames_);
    camera_.fog = 0x8000;
    smoke_.render(render_owners_, frames_);
    ASSERT_EQ(drawn_.size(), 2U);
    EXPECT_EQ(drawn_[0].alpha, 0x7f);
    EXPECT_EQ(drawn_[1].alpha, 0x3f);
}

// All of it by the light where its middle is.
TEST_F(CSmokeParticleRenderTest, ItIsLitWhereItIs) {
    set_.setQuickLighting(true);
    set_.setLightDirection({});
    set_.setAmbientBaseQuick(0x4000);
    smoke_.render(render_owners_, frames_);
    set_.setAmbientBaseQuick(0x8000);
    smoke_.render(render_owners_, frames_);
    ASSERT_EQ(drawn_.size(), 2U);
    EXPECT_LT(drawn_[0].corners[0].r, drawn_[1].corners[0].r);
    EXPECT_EQ(drawn_[1].corners[3].r, drawn_[1].corners[0].r);
}

TEST_F(CSmokeParticleRenderTest, WithItsMiddleHiddenNoneOfItShows) {
    hideEverything();
    smoke_.render(render_owners_, frames_);
    EXPECT_TRUE(drawn_.empty());
}

TEST_F(CSmokeParticleRenderTest, AnAgeWithNoFrameIsFatal) {
    smoke_.init({.z = 50.0F}, 0.5F, {}, 0x8000, classes_.get());
    age(1.5F);
    ASSERT_GE(smoke_.getAge(), CSmokeParticle::kLastAge);
    EXPECT_THAT([this] { smoke_.render(render_owners_, frames_); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CSmokeParticle::render - Frame out of range")));
}

} // namespace
} // namespace nocturne::core
