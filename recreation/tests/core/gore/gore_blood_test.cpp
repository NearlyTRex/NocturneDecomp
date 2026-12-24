#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/flies/flies.h"
#include "core/game/game.h"
#include "core/gore/gore.h"
#include "engine/package/gamecontent.h"
#include "platform/mrgltexturebasic.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <optional>
#include <span>

namespace nocturne::core {
namespace {

using ::testing::IsEmpty;
using ::testing::SizeIs;
using ::testing::StartsWith;

constexpr common::CVector3f kOnGround{.y = -1.0F, .z = 4.0F};
constexpr common::CVector3f kTowardCamera{.z = -1.0F};

// The gore with its textures on disk, over ground a unit below the camera.
class CGoreBloodTest : public CFireRenderFixture {
protected:
    CGoreBloodTest() {
        givenTexture(gore_.getBloodParticleTexture().texture_name);
        for (const std::span<const platform::SMRGLTextureBasic> textures :
             {gore_.getSplatTextures(), gore_.getSplatFrameTextures(),
              gore_.getPoolFrameTextures()}) {
            for (const platform::SMRGLTextureBasic &texture : textures) {
                givenTexture(texture.texture_name);
            }
        }
        classes_.getSet().setGround(-1.1F, nullptr, {.y = 1.0F});
    }

    void passTime(float seconds) {
        classes_.getGame().slamDT(seconds);
        gore_.process();
    }

    CGore gore_{{.renderer = demon_renderer_, .actor = classes_.get()}};
};

TEST_F(CGoreBloodTest, FliesSentToAnActorJoinTheMission) {
    CTestActor body(kTestLeafType);
    gore_.spawnFliesOnActor(body, 50, 25.0F);
    ASSERT_THAT(classes_.getMission().getAddedActors(), SizeIs(1));
    const auto *flies = castToClass<CFlies>(classes_.getMission().getAddedActors().front().get());
    ASSERT_NE(flies, nullptr);
    EXPECT_EQ(flies->getFollowedActor(), &body);
    EXPECT_EQ(flies->getFlyCount(), 0U);
}

TEST_F(CGoreBloodTest, WhoeverBleedsNothingLeavesNothing) {
    gore_.spawnBloodBurst({}, std::nullopt, 5, EBloodType::kNone);
    gore_.spawnBloodBurst({}, common::CVector3f{.z = 1.0F}, 5, EBloodType::kNone);
    gore_.spawnBloodParticles({}, std::nullopt, EBloodType::kNone);
    gore_.createGroundBloodSplat({}, EBloodType::kNone);
    gore_.createWallBloodSplat({}, kTowardCamera, EBloodType::kNone);
    gore_.createBloodPool({}, EBloodType::kNone);
    EXPECT_THAT(gore_.getParticles(), IsEmpty());
    EXPECT_THAT(gore_.getSplats(), IsEmpty());
    EXPECT_THAT(gore_.getPools(), IsEmpty());
}

// Each at the speed a particle thrown without a velocity takes.
TEST_F(CGoreBloodTest, ABurstWithNoDirectionGoesUpAndOut) {
    gore_.spawnBloodBurst(kInView, std::nullopt, 5, EBloodType::kIchor);
    ASSERT_THAT(gore_.getParticles(), SizeIs(5));
    for (const CBloodParticle &drop : gore_.getParticles()) {
        EXPECT_EQ(drop.getBloodType(), EBloodType::kIchor);
        EXPECT_TRUE(common::isSameVector(drop.getPosition(), kInView));
        EXPECT_NEAR(drop.getVelocity().length(), 10.0F, 0.01F);
    }
}

// An eighth of a turn off it at most each way, so half its speed at least is along it.
TEST_F(CGoreBloodTest, ABurstSpreadsAboutItsDirectionAtItsSpeed) {
    gore_.spawnBloodBurst(kInView, common::CVector3f{.x = 20.0F}, 64, EBloodType::kRed);
    ASSERT_THAT(gore_.getParticles(), SizeIs(64));
    float least = 20.0F;
    for (const CBloodParticle &drop : gore_.getParticles()) {
        EXPECT_NEAR(drop.getVelocity().length(), 20.0F, 0.01F);
        EXPECT_GE(drop.getVelocity().x, 9.99F);
        least = std::min(least, drop.getVelocity().x);
    }
    EXPECT_LT(least, 18.0F);
}

TEST_F(CGoreBloodTest, ADropFallsAndLeavesASplatWhereItLands) {
    gore_.spawnBloodParticles({.y = 20.0F}, common::CVector3f{}, EBloodType::kRed);
    passTime(0.25F);
    EXPECT_TRUE(common::isSameVector(gore_.getParticles().front().getVelocity(), {.y = -8.0F}));
    classes_.getSet().getFloor().setHeight(10.0F);
    classes_.getSet().getVoxelField().setGround(10);
    EXPECT_CALL(classes_.getGoreEffects(), createGroundBloodSplat(::testing::_, EBloodType::kRed));
    for (int frame = 0; frame < 8; ++frame) {
        passTime(0.25F);
    }
    EXPECT_FALSE(gore_.getParticles().front().isAlive());
}

TEST_F(CGoreBloodTest, TheSplatsRunAndThePoolsSpreadWithTheGame) {
    gore_.createWallBloodSplat(kInView, kTowardCamera, EBloodType::kRed);
    gore_.createBloodPool(kOnGround, EBloodType::kRed);
    passTime(0.25F);
    passTime(0.25F);
    EXPECT_EQ(gore_.getSplats().front().getAge(), 0.5F);
    EXPECT_EQ(gore_.getPools().front().getAge(), 0.5F);
}

TEST_F(CGoreBloodTest, ResetNoneIsLeft) {
    gore_.spawnBloodParticles(kInView, std::nullopt, EBloodType::kRed);
    gore_.createGroundBloodSplat(kOnGround, EBloodType::kRed);
    gore_.createBloodPool(kOnGround, EBloodType::kRed);
    gore_.reset();
    EXPECT_THAT(gore_.getParticles(), IsEmpty());
    EXPECT_THAT(gore_.getSplats(), IsEmpty());
    EXPECT_THAT(gore_.getPools(), IsEmpty());
}

// Each with its tail of three.
TEST_F(CGoreBloodTest, TheDropsInTheAirAreDrawn) {
    gore_.spawnBloodParticles(kInView, common::CVector3f{}, EBloodType::kRed);
    gore_.spawnBloodParticles(kInView, common::CVector3f{}, EBloodType::kRed);
    gore_.renderParticles(render_owners_);
    EXPECT_THAT(drawn_, SizeIs(8));
    for (int frame = 0; frame < 6; ++frame) {
        passTime(1.0F);
    }
    drawn_.clear();
    gore_.renderParticles(render_owners_);
    EXPECT_THAT(drawn_, IsEmpty());
}

TEST_F(CGoreBloodTest, TheDropsCastNoShadow) {
    gore_.spawnBloodParticles(kInView, common::CVector3f{}, EBloodType::kRed);
    demon_renderer_.setShadowPass(1);
    gore_.renderParticles(render_owners_);
    EXPECT_THAT(camera_.fogged_at, IsEmpty());
}

TEST_F(CGoreBloodTest, WithTheGamesBloodOffNoneIsDrawn) {
    gore_.spawnBloodParticles(kInView, common::CVector3f{}, EBloodType::kRed);
    gore_.createGroundBloodSplat(kOnGround, EBloodType::kRed);
    gore_.createBloodPool(kOnGround, EBloodType::kRed);
    classes_.getGame().blood_flag = 0;
    gore_.renderParticles(render_owners_);
    gore_.renderDecals(render_owners_, true);
    EXPECT_THAT(drawn_, IsEmpty());
}

// The splats first. Those on the ground are in it for good at once, the pool once it has spread.
TEST_F(CGoreBloodTest, ADecalGoesIntoTheBackdropUntilItIsDoneAndIntoEachNewOne) {
    gore_.createGroundBloodSplat(kOnGround, EBloodType::kRed);
    gore_.createBloodPool(kOnGround, EBloodType::kRed);
    gore_.renderDecals(render_owners_, false);
    ASSERT_THAT(drawn_, SizeIs(2));
    EXPECT_THAT(drawn_[0].texture, StartsWith("BHSP"));
    EXPECT_THAT(drawn_[1].texture, StartsWith("BPOL"));
    gore_.renderDecals(render_owners_, false);
    ASSERT_THAT(drawn_, SizeIs(3));
    EXPECT_THAT(drawn_[2].texture, StartsWith("BPOL"));
    passTime(4.0F);
    gore_.renderDecals(render_owners_, false);
    EXPECT_THAT(drawn_, SizeIs(4));
    gore_.renderDecals(render_owners_, false);
    EXPECT_THAT(drawn_, SizeIs(4));
    gore_.renderDecals(render_owners_, true);
    EXPECT_THAT(drawn_, SizeIs(6));
}

// The enhanced game drew one made just before a camera change twice.
TEST_F(CGoreBloodTest, OneDrawnIntoANewBackdropIsInIt) {
    gore_.createGroundBloodSplat(kOnGround, EBloodType::kRed);
    gore_.renderDecals(render_owners_, true);
    gore_.renderDecals(render_owners_, false);
    EXPECT_THAT(drawn_, SizeIs(1));
}

// Without the game's word a splat is solid and ichor green; a pool is solid either way.
TEST_F(CGoreBloodTest, TheBloodLooksAsTheGameHasIt) {
    classes_.getContent().blood =
        engine::SBlood{.ichor_colour = {1, 2, 3}, .splat_opacity = 0x8000};
    gore_.createGroundBloodSplat(kOnGround, EBloodType::kIchor);
    gore_.createBloodPool(kOnGround, EBloodType::kIchor);
    gore_.renderDecals(render_owners_, true);
    classes_.getContent().blood.reset();
    gore_.renderDecals(render_owners_, true);
    ASSERT_THAT(drawn_, SizeIs(4));
    EXPECT_EQ(drawn_[0].alpha, 0x80);
    EXPECT_EQ(drawn_[0].corners.front().b, 3);
    EXPECT_EQ(drawn_[1].alpha, 0xff);
    EXPECT_EQ(drawn_[1].corners.front().b, 3);
    EXPECT_EQ(drawn_[2].alpha, 0xff);
    EXPECT_EQ(drawn_[2].corners.front().g, 0x7f80);
    EXPECT_EQ(drawn_[3].alpha, 0xff);
}

} // namespace
} // namespace nocturne::core
