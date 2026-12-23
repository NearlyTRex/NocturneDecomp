#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/fire/shell.h"
#include "core/game/game.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <numbers>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;
using ::testing::StrEq;

TEST(CShell, DerivesFromCParticle) {
    static_assert(std::is_base_of_v<CParticle, CShell>);
}

TEST(CShell, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CShell>);
}

TEST(CShell, IsConcrete) {
    static_assert(!std::is_abstract_v<CShell>);
}

TEST(CShell, Constructors) {
    static_assert(std::is_constructible_v<CShell>);
}

TEST(CShell, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CShell::process), void (CShell::*)(CActor &)>);
    static_assert(
        std::is_same_v<decltype(&CShell::render), void (CShell::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CShell::onCollision),
                                 bool (CShell::*)(const common::CVector3f &, CActor &)>);
}

// Frames a quarter of a second long, the shells high over the ground.
class CShellTest : public ::testing::Test {
protected:
    CShellTest() {
        classes_.getGame().slamDT(0.25F);
        eject(shell_);
    }

    void eject(CShell &shell) {
        shell.setup({.y = 100.0F}, kTurned, {.x = 4.0F}, classes_.getKeyFramedModel(), sounds_,
                    classes_.get());
    }

    void land(CShell &shell) {
        EXPECT_FALSE(shell.onCollision({.y = 1.0F}, classes_.get()));
    }

    static constexpr common::CVector3f kTurned{.x = 0.5F, .y = 1.0F, .z = 1.5F};

    CTestClasses classes_;
    CShell::LandingSounds sounds_{};
    CShell shell_;
};

TEST_F(CShellTest, ItTumblesThroughTheAirForThreeSeconds) {
    CTestClasses expected;
    const float pitch = expected.get().getCosmeticFloatFromRange(-2.0F * std::numbers::pi_v<float>,
                                                                 2.0F * std::numbers::pi_v<float>);
    const float yaw = expected.get().getCosmeticFloatFromRange(-std::numbers::pi_v<float>,
                                                               std::numbers::pi_v<float>);
    EXPECT_EQ(shell_.getLifetime(), 3.0F);
    EXPECT_TRUE(common::isSameVector(shell_.getEulerAngles(), kTurned));
    shell_.process(classes_.get());
    EXPECT_EQ(shell_.getPosition().x, 1.0F);
    EXPECT_FLOAT_EQ(shell_.getEulerAngles().x, 0.5F + (0.25F * pitch));
    EXPECT_FLOAT_EQ(shell_.getEulerAngles().y, 1.0F + (0.25F * yaw));
    EXPECT_EQ(shell_.getEulerAngles().z, 1.5F);
}

TEST_F(CShellTest, OnceItsTimeIsUpItLiesStill) {
    shell_.setLifetime(0.0F);
    shell_.process(classes_.get());
    EXPECT_TRUE(common::isSameVector(shell_.getEulerAngles(), kTurned));
}

TEST_F(CShellTest, BounceByBounceItStopsTurning) {
    for (int bounce = 0; bounce < 5; ++bounce) {
        land(shell_);
    }
    shell_.process(classes_.get());
    EXPECT_TRUE(common::isSameVector(shell_.getEulerAngles(), kTurned));
}

TEST_F(CShellTest, OnlyItsFirstLandingIsHeard) {
    EXPECT_CALL(classes_.getSounds(), playActorSound(nullptr, StrEq("44-sh?c @ .2"), _))
        .WillOnce(Return(7U));
    land(shell_);
    land(shell_);
    EXPECT_EQ(sounds_[0], 7U);
}

class CShotgunShellTest : public engine::CPodFixture {};

// Its model's name, in either case, is what tells one.
TEST_F(CShotgunShellTest, ItSoundsLikeOne) {
    givenFile("models\\SHELL.KFM", "/\n5\n;\n3,1,0,0,1\n;\n1\n;\n0,0,0\n256,0,0\n0,256,0\n"
                                   ";\n0,3, 0,0,0, 1,0,0, 2,0,0\n");
    CKeyFramedModel model{dosio_};
    model.load("SHELL.KFM");
    CTestClasses classes;
    CShell::LandingSounds sounds{};
    CShell shell;
    shell.setup({}, {}, {}, model, sounds, classes.get());
    EXPECT_CALL(classes.getSounds(), playActorSound(nullptr, StrEq("sh-sh?c @ .15"), _));
    EXPECT_FALSE(shell.onCollision({.y = 1.0F}, classes.get()));
}

TEST_F(CShellTest, NoMoreThanThreeAreHeardAtOnce) {
    sounds_ = {1U, 2U, 3U};
    ON_CALL(classes_.getSounds(), isSoundPlaying).WillByDefault(Return(true));
    EXPECT_CALL(classes_.getSounds(), playActorSound).Times(0);
    land(shell_);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getSounds());
    CShell next;
    eject(next);
    ON_CALL(classes_.getSounds(), isSoundPlaying).WillByDefault(Return(true));
    ON_CALL(classes_.getSounds(), isSoundPlaying(2U)).WillByDefault(Return(false));
    EXPECT_CALL(classes_.getSounds(), playActorSound).WillOnce(Return(9U));
    land(next);
    EXPECT_EQ(sounds_, (CShell::LandingSounds{1U, 9U, 3U}));
}

// A shell of the one-frame model, in view.
class CShellRenderTest : public CFireRenderFixture {
protected:
    CShellRenderTest() {
        eject({});
    }

    void eject(const common::CVector3f &euler_angles) {
        shell_.setup(kInView, euler_angles, {}, classes_.getKeyFramedModel(), sounds_,
                     classes_.get());
    }

    CShell::LandingSounds sounds_{};
    CShell shell_;
};

TEST_F(CShellRenderTest, ItIsItsModelTurnedAsItIs) {
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    shell_.render(render_owners_);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_EQ(drawn_.front().texture, "SKIN.RAW");
    EXPECT_EQ(vertex_buffer_[1].projected_vertex.transformed_x, 256);
    EXPECT_EQ(vertex_buffer_[1].projected_vertex.transformed_z, 512);
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
    eject({.z = std::numbers::pi_v<float> / 2.0F});
    shell_.render(render_owners_);
    EXPECT_NEAR(vertex_buffer_[1].projected_vertex.transformed_x, 0, 1);
    EXPECT_NEAR(std::abs(vertex_buffer_[1].projected_vertex.transformed_y), 256, 1);
}

TEST_F(CShellRenderTest, ItIsFoggedWhereItIsButInALightsMap) {
    shell_.render(render_owners_);
    ASSERT_EQ(camera_.fogged_at.size(), 1U);
    EXPECT_TRUE(common::isSameVector(camera_.fogged_at.front(), kInView));
    pixels_.fill(0xffffffffU);
    demon_renderer_.setShadowPass(1);
    vertex_buffer_[1].projected_vertex.transformed_x = 0;
    shell_.render(render_owners_);
    EXPECT_EQ(camera_.fogged_at.size(), 1U);
    EXPECT_EQ(vertex_buffer_[1].projected_vertex.transformed_x, 256);
}

TEST_F(CShellRenderTest, OnceItsTimeIsUpOrWithItsMiddleHiddenNoneOfItShows) {
    shell_.setLifetime(0.0F);
    shell_.render(render_owners_);
    eject({});
    hideEverything();
    shell_.render(render_owners_);
    EXPECT_TRUE(drawn_.empty());
}

} // namespace
} // namespace nocturne::core
