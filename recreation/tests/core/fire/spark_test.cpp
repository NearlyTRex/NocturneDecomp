#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/fire/spark.h"
#include "core/game/game.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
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
    static_assert(std::is_same_v<decltype(&CSpark::render), void (CSpark::*)()>);
    static_assert(std::is_same_v<decltype(&CSpark::onCollision),
                                 bool (CSpark::*)(const common::CVector3f &, CActor &)>);
    static_assert(std::is_same_v<decltype(&CSpark::setupRenderState), void (CSpark::*)()>);
}

// Frames a quarter of a second long, high over the ground.
class CSparkTest : public ::testing::Test {
protected:
    CSparkTest() {
        classes_.getGame().slamDT(0.25F);
        spark_.setup({.y = 100.0F}, common::CVector3f{}, classes_.get());
    }

    CTestClasses classes_;
    CSpark spark_;
};

TEST_F(CSparkTest, ItStartsAtThreeQuartersOfItsBrightnessOrMore) {
    spark_.light({.intensity_target = 0, .intensity_scale = 0x20000, .fade_rate = 0x10000}, 3,
                 classes_.get());
    EXPECT_GE(spark_.getIntensity(), 0x18000);
    EXPECT_LE(spark_.getIntensity(), 0x20000);
    EXPECT_EQ(spark_.getSparkType(), 3);
}

// Its first frame leaves it as bright as it was lit.
TEST_F(CSparkTest, ItBurnsDownFrameByFrameToNothing) {
    spark_.light({.intensity_target = 0x20000, .intensity_scale = 0x10000, .fade_rate = 0x10000}, 0,
                 classes_.get());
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
    spark_.light({.intensity_target = 0, .intensity_scale = 0x10000, .fade_rate = 0x8000}, 0,
                 classes_.get());
    spark_.process(classes_.get());
    EXPECT_EQ(spark_.getVelocity().y, -4.0F);
    EXPECT_EQ(spark_.getPosition().y, 99.5F);
    EXPECT_EQ(classes_.getGame().getDeltaTimeFloat(), 0.25F);
}

TEST_F(CSparkTest, ItBouncesOffWhatItMeets) {
    EXPECT_FALSE(spark_.onCollision({.y = 1.0F}, classes_.get()));
}

TEST_F(CSparkTest, DrawingItIsNotPortedYet) {
    EXPECT_THAT([&] { spark_.render(); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CSpark::render is not ported yet")));
}

} // namespace
} // namespace nocturne::core
