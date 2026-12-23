#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/actor.h"
#include "core/fire/spark.h"
#include "core/game/game.h"
#include "engine/3d/3d.h"
#include "platform/mrgltexturebasic.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CSpark, DerivesFromCParticle) {
    static_assert(std::is_base_of_v<CParticle, CSpark>);
}

TEST(CSpark, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CSpark>);
}

TEST(CSpark, IsConcrete) {
    static_assert(!std::is_abstract_v<CSpark>);
}

TEST(CSpark, Constructors) {
    static_assert(std::is_constructible_v<CSpark>);
}

TEST(CSpark, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CSpark::process), void (CSpark::*)(CActor &)>);
    static_assert(
        std::is_same_v<decltype(&CSpark::render), void (CSpark::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CSpark::onCollision),
                                 bool (CSpark::*)(const common::CVector3f &, CActor &)>);
}

// Frames a quarter of a second long, high over the ground.
class CSparkTest : public ::testing::Test {
protected:
    CSparkTest() {
        classes_.getGame().slamDT(0.25F);
        spark_.setup({.y = 100.0F}, common::CVector3f{}, classes_.get());
    }

    void light(const SSparkBurn &burn) {
        spark_.light(burn, texture_, classes_.get());
    }

    platform::SMRGLTextureBasic texture_;
    CTestClasses classes_;
    CSpark spark_;
};

TEST_F(CSparkTest, ItStartsAtThreeQuartersOfItsBrightnessOrMore) {
    EXPECT_EQ(spark_.getTexture(), nullptr);
    light({.intensity_target = 0, .intensity_scale = 0x20000, .fade_rate = 0x10000});
    EXPECT_GE(spark_.getIntensity(), 0x18000);
    EXPECT_LE(spark_.getIntensity(), 0x20000);
    EXPECT_EQ(spark_.getTexture(), &texture_);
}

// Its first frame leaves it as bright as it was lit.
TEST_F(CSparkTest, ItBurnsDownFrameByFrameToNothing) {
    light({.intensity_target = 0x20000, .intensity_scale = 0x10000, .fade_rate = 0x10000});
    const int lit = spark_.getIntensity();
    spark_.process(classes_.get());
    EXPECT_EQ(spark_.getIntensity(), lit);
    spark_.process(classes_.get());
    EXPECT_EQ(spark_.getIntensity(), lit - 0x8000);
    EXPECT_TRUE(spark_.isAlive());
    spark_.process(classes_.get());
    EXPECT_EQ(spark_.getIntensity(), 0);
    EXPECT_FALSE(spark_.isAlive());
}

// At half the game's time it falls for an eighth of a second.
TEST_F(CSparkTest, ItMovesByItsOwnTime) {
    light({.intensity_target = 0, .intensity_scale = 0x10000, .fade_rate = 0x8000});
    spark_.process(classes_.get());
    EXPECT_EQ(spark_.getVelocity().y, -4.0F);
    EXPECT_EQ(spark_.getPosition().y, 99.5F);
    EXPECT_EQ(classes_.getGame().getDeltaTimeFloat(), 0.25F);
}

TEST_F(CSparkTest, ItBouncesOffWhatItMeets) {
    EXPECT_FALSE(spark_.onCollision({.y = 1.0F}, classes_.get()));
}

// A spark flying across the view at ten units a second.
class CSparkRenderTest : public CFireRenderFixture {
protected:
    static constexpr int kVertexAlphaFlags = 0x367;

    CSparkRenderTest() {
        givenTexture("SPARK.RAW");
        spark_.setup(kInView, common::CVector3f{.x = 10.0F}, classes_.get());
    }

    void light() {
        spark_.light({.intensity_target = 0, .intensity_scale = 0x10000, .fade_rate = 0x10000},
                     texture_, classes_.get());
    }

    // The middle of the square, in the eye's space.
    [[nodiscard]] static common::CVector3i getMiddle(const SDrawnPolygon &polygon) {
        const platform::SProjectedVertex &from = polygon.corners.at(0).projected_vertex;
        const platform::SProjectedVertex &to = polygon.corners.at(2).projected_vertex;
        return {.x = (from.transformed_x + to.transformed_x) / 2,
                .y = (from.transformed_y + to.transformed_y) / 2,
                .z = 0};
    }

    platform::SMRGLTextureBasic texture_{.texture_name = "SPARK.RAW"};
    CSpark spark_;
};

// Eight tenths of a unit across, each square after it seven tenths the one before.
TEST_F(CSparkRenderTest, ItGlowsWithAShrinkingTail) {
    light();
    spark_.render(render_owners_);
    ASSERT_EQ(drawn_.size(), 4U);
    for (const SDrawnPolygon &square : drawn_) {
        EXPECT_EQ(square.texture, "SPARK.RAW");
        EXPECT_EQ(square.render_flags, kVertexAlphaFlags);
        EXPECT_EQ(square.blend_mode, engine::C3d::kAdditiveBlend);
        EXPECT_EQ(square.corners.front().r, kFull);
    }
    EXPECT_NEAR(getWidth(drawn_[0]), 204, 2);
    EXPECT_NEAR(getWidth(drawn_[1]), 143, 2);
    EXPECT_NEAR(getWidth(drawn_[2]), 100, 2);
    EXPECT_NEAR(getWidth(drawn_[3]), 70, 2);
    EXPECT_EQ(three_d_.getBlendMode(), engine::C3d::kMixedBlend);
}

// 0.0175, 0.01225 and 0.008575 seconds back in turn, by when it was rising faster.
TEST_F(CSparkRenderTest, ItsTailIsWhereItWas) {
    light();
    spark_.render(render_owners_);
    ASSERT_EQ(drawn_.size(), 4U);
    EXPECT_EQ(getMiddle(drawn_[0]).x, 0);
    EXPECT_NEAR(getMiddle(drawn_[1]).x, -45, 2);
    EXPECT_NEAR(getMiddle(drawn_[2]).x, -76, 2);
    EXPECT_NEAR(getMiddle(drawn_[3]).x, -98, 2);
    EXPECT_NEAR(getMiddle(drawn_[3]).y, -9, 2);
}

TEST_F(CSparkRenderTest, TheFogDimsAllOfItAsMuchAsItsHead) {
    light();
    camera_.fog = 0x8000;
    spark_.render(render_owners_);
    ASSERT_EQ(drawn_.size(), 4U);
    const int dimmed = common::fixedMultiply(spark_.getIntensity(), 0x7fff);
    for (const SDrawnPolygon &square : drawn_) {
        EXPECT_EQ(square.corners.at(3).a, dimmed);
    }
    for (const common::CVector3f &at : camera_.fogged_at) {
        EXPECT_TRUE(common::isSameVector(at, kInView));
    }
}

TEST_F(CSparkRenderTest, UnlitOrWithItsMiddleHiddenNoneOfItShows) {
    spark_.render(render_owners_);
    light();
    hideEverything();
    spark_.render(render_owners_);
    EXPECT_TRUE(drawn_.empty());
}

} // namespace
} // namespace nocturne::core
