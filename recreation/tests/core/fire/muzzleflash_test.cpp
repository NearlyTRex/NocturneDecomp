#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fire/muzzleflash.h"
#include "engine/3d/3d.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <numbers>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CMuzzleFlash, IsConcrete) {
    static_assert(!std::is_abstract_v<CMuzzleFlash>);
}

TEST(CMuzzleFlash, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CMuzzleFlash::init),
                                 void (CMuzzleFlash::*)(const common::CVector3f &,
                                                        const common::CMatrix3x3f &, IActorSet &)>);
    static_assert(
        std::is_same_v<decltype(&CMuzzleFlash::process), void (CMuzzleFlash::*)(IFireEffects &)>);
    static_assert(
        std::is_same_v<decltype(&CMuzzleFlash::render),
                       void (CMuzzleFlash::*)(const SActorRenderOwners &, CKeyFramedModelInstance &,
                                              CActor &) const>);
}

class CMuzzleFlashTest : public ::testing::Test {
protected:
    CMuzzleFlashTest() {
        turn_.buildRotationMatrix({.x = 0.25F, .y = 0.5F, .z = 0.0F});
    }

    static constexpr common::CVector3f kMuzzle{.x = 1.0F, .y = 2.0F, .z = 3.0F};

    CFakeActorSet set_;
    common::CMatrix3x3f turn_;
    ::testing::StrictMock<MockFireEffects> effects_;
    CMuzzleFlash flash_;
};

TEST_F(CMuzzleFlashTest, ItLightsTheSetFromTheMuzzle) {
    flash_.init(kMuzzle, turn_, set_);
    ASSERT_EQ(set_.getCoronaGlobes().size(), 1U);
    const CDemonGlobe &light = *set_.getCoronaGlobes().front();
    EXPECT_TRUE(common::isSameVector(light.getPosition(), kMuzzle));
    EXPECT_EQ(light.getCoronaMode(), EGlobeCorona::kWithHalos);
    EXPECT_TRUE(common::isSameVector(flash_.getPosition(), kMuzzle));
    EXPECT_NEAR(flash_.getRotation().x, 0.25F, 1e-5F);
    EXPECT_NEAR(flash_.getRotation().y, 0.5F, 1e-5F);
}

TEST_F(CMuzzleFlashTest, ItLastsTwoFramesTheLastStartingWithAPuffOfSmoke) {
    EXPECT_FALSE(flash_.isLit());
    flash_.process(effects_);
    flash_.init(kMuzzle, turn_, set_);
    EXPECT_TRUE(flash_.isLit());
    EXPECT_FALSE(flash_.isInLastFrame());
    EXPECT_CALL(effects_, createDefaultSmoke(::testing::Truly(
                              [](const common::CVector3f &at) { return at.equals(kMuzzle); })));
    flash_.process(effects_);
    EXPECT_TRUE(flash_.isInLastFrame());
    flash_.process(effects_);
    EXPECT_FALSE(flash_.isLit());
    flash_.process(effects_);
}

TEST_F(CMuzzleFlashTest, PutOutItLeavesNoSmoke) {
    flash_.init(kMuzzle, turn_, set_);
    flash_.putOut();
    EXPECT_FALSE(flash_.isLit());
    flash_.process(effects_);
}

// A flash in view of the one-frame model, along the way the camera looks.
class CMuzzleFlashRenderTest : public CFireRenderFixture {
protected:
    static constexpr int kModelFlags = 0x63;

    CMuzzleFlashRenderTest() {
        common::CMatrix3x3f unturned;
        unturned.buildRotationMatrix({});
        flash_.init(kInView, unturned, globes_);
        model_.setModelName("gunflash.kfm");
        static_cast<void>(model_.preCache());
    }

    CFakeActorSet globes_;
    CKeyFramedModelInstance model_{classes_.getKeyFramedModels()};
    CMuzzleFlash flash_;
};

// Turned about the barrel at random, then a quarter and an eighth of a turn on from there.
TEST_F(CMuzzleFlashRenderTest, ThreeOfItsModelCrossGlowingInFullLight) {
    CTestClasses expected;
    const float turn =
        expected.get().getCosmeticFloatFromRange(0.0F, 2.0F * std::numbers::pi_v<float>);
    const int alpha = (expected.get().getCosmeticRand() & 0x3fff) + 0x1800;
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    flash_.render(render_owners_, model_, classes_.get());
    ASSERT_EQ(drawn_.size(), 3U);
    for (const SDrawnPolygon &polygon : drawn_) {
        EXPECT_EQ(polygon.render_flags, kModelFlags);
        EXPECT_EQ(polygon.blend_mode, engine::C3d::kAdditiveBlend);
        EXPECT_EQ(polygon.alpha, alpha >> 8);
        EXPECT_EQ(polygon.corners.front().r, kFull);
    }
    // Where the model's corner a unit along x comes to.
    const auto expect_turned = [&](const SDrawnPolygon &polygon, float by) {
        const platform::SProjectedVertex &along = polygon.corners.at(2).projected_vertex;
        EXPECT_NEAR(along.transformed_x, 256.0F * std::cos(turn + by), 3.0F);
        EXPECT_NEAR(along.transformed_y, 256.0F * std::sin(turn + by), 3.0F);
    };
    expect_turned(drawn_[0], 0.0F);
    expect_turned(drawn_[1], std::numbers::pi_v<float> / 2.0F);
    expect_turned(drawn_[2], std::numbers::pi_v<float> / 4.0F);
    EXPECT_EQ(three_d_.getBlendMode(), engine::C3d::kMixedBlend);
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
}

// What is drawn after it is lit by the lights again.
TEST_F(CMuzzleFlashRenderTest, TheFullLightIsItsAlone) {
    set_.setQuickLighting(true);
    set_.setLightDirection({});
    set_.setAmbientBaseQuick(0x4000);
    flash_.render(render_owners_, model_, classes_.get());
    model_.prepareForRendering(0.0F, kModelFlags, demon_renderer_, set_);
    ASSERT_EQ(drawn_.size(), 4U);
    EXPECT_LT(drawn_.back().corners.front().r, kFull);
}

TEST_F(CMuzzleFlashRenderTest, ItsLastFrameLeavesOnlyTheSmoke) {
    ::testing::NiceMock<MockFireEffects> effects;
    flash_.process(effects);
    flash_.render(render_owners_, model_, classes_.get());
    EXPECT_TRUE(drawn_.empty());
}

} // namespace
} // namespace nocturne::core
