#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/groundtype.h"
#include "core/actor/savetext.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/fire/fireeffect.h"
#include "core/fire/spark.h"
#include "core/game/game.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <format>
#include <optional>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Each;
using ::testing::IsEmpty;
using ::testing::Property;
using ::testing::SizeIs;
using ::testing::StrEq;

constexpr common::CVector3f kWall{.x = 1.0F};
constexpr common::CVector3f kFloor{.y = 1.0F};
constexpr common::CVector3f kInView{.y = 5.0F, .z = 10.0F};
constexpr common::CVector3f kBehindCamera{.y = 5.0F, .z = -50.0F};
constexpr int kDirt = static_cast<int>(EGroundType::kDirt);
constexpr int kConcrete = static_cast<int>(EGroundType::kConcrete);

// An actor that takes bullet holes.
class CPlank : public CTestActor {
public:
    using CTestActor::CTestActor;

    int allowBulletHoles() override {
        return 1;
    }
};

// The fire effects, seen by a camera five up looking along z, in frames a quarter second long.
class CFireEffectParticlesTest : public engine::CDemonRendererFixture {
protected:
    CFireEffectParticlesTest() {
        classes_.getGame().slamDT(0.25F);
        camera_.init(48);
        common::CMatrix3x3f unturned;
        unturned.buildRotationMatrix({});
        camera_.setRotationMatrix(unturned);
        camera_.setPosition({.y = 5.0F});
        camera_.beginScene(1);
        camera_.endScene(1);
    }

    void eject() {
        fire_.createShell({.y = 100.0F}, {}, {}, classes_.getKeyFramedModel());
    }

    // One of each effect.
    void startEverything() {
        fire_.createDefaultSmoke(kInView);
        fire_.createSpark({.y = 100.0F}, common::CVector3f{}, kBurn, 1);
        fire_.createMuzzleFlash(kInView, common::CMatrix3x3f{});
        fire_.createBulletImpact(kBehindCamera, kWall, 0, nullptr);
        eject();
    }

    void expectNothingLeft() {
        EXPECT_THAT(fire_.getSmoke(), IsEmpty());
        EXPECT_THAT(fire_.getSparks(), IsEmpty());
        EXPECT_THAT(fire_.getMuzzleFlashes(), IsEmpty());
        EXPECT_THAT(fire_.getBulletHoles(), IsEmpty());
        EXPECT_THAT(fire_.getShells(), IsEmpty());
    }

    static constexpr SSparkBurn kBurn{
        .intensity_target = 0x4000, .intensity_scale = 0x10000, .fade_rate = 0x10000};

    CTestClasses classes_;
    SCameraTables tables_;
    common::CWatcomRandom crt_;
    CDemonCamera camera_{{.tables = tables_,
                          .screen = screen_,
                          .special = special_,
                          .crt_random = crt_,
                          .renderer = demon_renderer_,
                          .dosio = dosio_,
                          .matrix = matrix_,
                          .two_d = two_d_}};
    CFireEffect fire_{{.renderer = demon_renderer_,
                       .keyframed_models = classes_.getKeyFramedModels(),
                       .actor = classes_.get(),
                       .camera = camera_}};
};

TEST_F(CFireEffectParticlesTest, ItStartsWithNothingGoingOn) {
    expectNothingLeft();
    EXPECT_FALSE(fire_.hasActiveMuzzleFlash());
    fire_.process();
    expectNothingLeft();
}

TEST_F(CFireEffectParticlesTest, EachFrameMovesEverythingOn) {
    startEverything();
    fire_.process();
    EXPECT_EQ(fire_.getSmoke().front().getAge(), 7.5F);
    EXPECT_EQ(fire_.getSparks().front().getLifetime(), 4.75F);
    EXPECT_EQ(fire_.getShells().front().getLifetime(), 2.75F);
    EXPECT_TRUE(fire_.hasActiveMuzzleFlash());
    // The flash's own puff joins the first.
    EXPECT_THAT(fire_.getSmoke(), SizeIs(2));
}

// Smoke is gone after a second and a third, and a spark once it has burnt down.
TEST_F(CFireEffectParticlesTest, TheEndedAreLeftAlone) {
    fire_.createDefaultSmoke(kInView);
    fire_.createSpark(
        {.y = 100.0F}, common::CVector3f{},
        {.intensity_target = 0x80000, .intensity_scale = 0x10000, .fade_rate = 0x10000}, 0);
    for (int frame = 0; frame < 6; ++frame) {
        fire_.process();
    }
    ASSERT_FALSE(fire_.getSmoke().front().isActive());
    ASSERT_FALSE(fire_.getSparks().front().isAlive());
    const float age = fire_.getSmoke().front().getAge();
    const common::CVector3f there = fire_.getSparks().front().getPosition();
    fire_.process();
    EXPECT_EQ(fire_.getSmoke().front().getAge(), age);
    EXPECT_TRUE(common::isSameVector(fire_.getSparks().front().getPosition(), there));
}

TEST_F(CFireEffectParticlesTest, StartedAgainNothingIsLeft) {
    startEverything();
    fire_.init();
    expectNothingLeft();
    EXPECT_FALSE(fire_.hasActiveMuzzleFlash());
}

TEST_F(CFireEffectParticlesTest, ALoadStartsAgainAndReadsTheTwentyCraters) {
    startEverything();
    CSaveText save;
    CFireEffect::save(save);
    const std::string text = save.getText() + "after\n";
    common::CTextScanner scanner(text);
    fire_.load(scanner);
    EXPECT_EQ(scanner.readLine(), "after");
    expectNothingLeft();
}

TEST_F(CFireEffectParticlesTest, SmokeIsAsSolidAsTheGameHasIt) {
    fire_.createDefaultSmoke(kInView);
    EXPECT_EQ(fire_.getSmoke().back().getAlphaValue(), 0xffff);
    classes_.getContent().smoke = engine::SSmoke{.opacity = 0x4000};
    fire_.createDefaultSmoke(kInView);
    EXPECT_EQ(fire_.getSmoke().back().getAlphaValue(), 0x4000);
}

TEST_F(CFireEffectParticlesTest, ABulletInHardGroundInViewThrowsChipsAndSparks) {
    for (const EGroundType ground :
         {EGroundType::kConcrete, EGroundType::kMetal, EGroundType::kMarble}) {
        fire_.init();
        fire_.createBulletImpact(kInView, kWall, static_cast<int>(ground), nullptr);
        EXPECT_THAT(fire_.getSmoke(), SizeIs(8));
        EXPECT_THAT(fire_.getSparks(), SizeIs(8));
        EXPECT_THAT(fire_.getSparks(),
                    Each(Property(&CSpark::getTexture, &fire_.getSparkTexture())));
        EXPECT_THAT(fire_.getBulletHoles(), SizeIs(1));
    }
}

TEST_F(CFireEffectParticlesTest, ASparksTypeIsItsTexture) {
    for (const auto &[type, texture] :
         {std::pair{0, "SPARK.RAW"}, std::pair{1, "BLUSPARK.RAW"}, std::pair{2, "GRNSPARK.RAW"},
          std::pair{3, "REDSPARK.RAW"}}) {
        fire_.createSpark(kInView, common::CVector3f{}, kBurn, type);
        EXPECT_EQ(fire_.getSparks().back().getTexture()->texture_name, texture);
    }
}

TEST_F(CFireEffectParticlesTest, ASparkOfNoTypeThereIsIsFatal) {
    for (const int type : {-1, 4}) {
        const auto create = [this, type] {
            fire_.createSpark(kInView, common::CVector3f{}, kBurn, type);
        };
        EXPECT_THAT(create, ::testing::ThrowsMessage<common::CFatalError>(StrEq(std::format(
                                "CFireEffect::createSpark - no spark of type {}", type))));
    }
}

TEST_F(CFireEffectParticlesTest, ABulletInSoftGroundThrowsNoSparks) {
    fire_.createBulletImpact(kInView, kWall, kDirt, nullptr);
    EXPECT_THAT(fire_.getSmoke(), SizeIs(8));
    EXPECT_THAT(fire_.getSparks(), IsEmpty());
}

TEST_F(CFireEffectParticlesTest, ABulletOutOfViewLeavesOnlyItsHole) {
    fire_.createBulletImpact(kBehindCamera, kWall, kConcrete, nullptr);
    EXPECT_THAT(fire_.getSmoke(), IsEmpty());
    EXPECT_THAT(fire_.getSparks(), IsEmpty());
    EXPECT_THAT(fire_.getBulletHoles(), SizeIs(1));
}

TEST_F(CFireEffectParticlesTest, FloorsAndCeilingsTakeHolesOnlyWhereTheGameSaysSo) {
    const common::CVector3f ceiling{.y = -1.0F};
    fire_.createBulletImpact(kBehindCamera, kFloor, 0, nullptr);
    fire_.createBulletImpact(kBehindCamera, ceiling, 0, nullptr);
    EXPECT_THAT(fire_.getBulletHoles(), IsEmpty());
    classes_.getContent().bullet_holes = engine::SBulletHoles{.on_level_ground = true};
    fire_.createBulletImpact(kBehindCamera, kFloor, 0, nullptr);
    EXPECT_THAT(fire_.getBulletHoles(), SizeIs(1));
}

TEST_F(CFireEffectParticlesTest, OnlyAnActorThatTakesHolesGetsOne) {
    CTestActor flesh{kTestBaseType};
    CPlank plank{kTestBaseType};
    fire_.createBulletImpact(kBehindCamera, kWall, 0, &flesh);
    EXPECT_THAT(fire_.getBulletHoles(), IsEmpty());
    fire_.createBulletImpact(kBehindCamera, kWall, 0, &plank);
    EXPECT_THAT(fire_.getBulletHoles(), SizeIs(1));
}

// About a quarter of a unit apart, and only from a hole still there.
TEST_F(CFireEffectParticlesTest, AHoleIsntMadeOnTopOfAnother) {
    CPlank plank{kTestBaseType};
    common::CVector3f near = kBehindCamera;
    near.y += 0.2F;
    common::CVector3f apart = kBehindCamera;
    apart.y += 0.3F;
    fire_.createBulletImpact(kBehindCamera, kWall, 0, &plank);
    fire_.createBulletImpact(near, kWall, 0, nullptr);
    EXPECT_THAT(fire_.getBulletHoles(), SizeIs(1));
    fire_.forgetActor(plank);
    fire_.createBulletImpact(near, kWall, 0, nullptr);
    EXPECT_THAT(fire_.getBulletHoles(), SizeIs(2));
    fire_.createBulletImpact({.x = apart.x, .y = apart.y + 0.2F, .z = apart.z}, kWall, 0, nullptr);
    EXPECT_THAT(fire_.getBulletHoles(), SizeIs(3));
}

// One in six, so some of two hundred are and some aren't.
TEST_F(CFireEffectParticlesTest, SomeBulletsAreHeardGlancingOffWhatTheyHit) {
    constexpr int kShots = 200;
    for (const auto &[ground, sound] :
         {std::pair{EGroundType::kConcrete, "ric-ct!?.wav"},
          std::pair{EGroundType::kMarble, "ric-ct!?.wav"},
          std::pair{EGroundType::kDirt, "ric-dt.wav"}, std::pair{EGroundType::kGrass, "ric-dt.wav"},
          std::pair{EGroundType::kMetal, "ric-mt!?.wav"},
          std::pair{EGroundType::kWood, "ric-wd!?.wav"}}) {
        EXPECT_CALL(classes_.getSounds(),
                    playActorPositionalSoundWithDelay(nullptr, StrEq(sound), _, 0.17F))
            .Times(::testing::Between(1, kShots - 1));
        for (int shot = 0; shot < kShots; ++shot) {
            fire_.createBulletImpact(kBehindCamera, kWall, static_cast<int>(ground), nullptr);
        }
        ::testing::Mock::VerifyAndClearExpectations(&classes_.getSounds());
    }
    EXPECT_CALL(classes_.getSounds(), playActorPositionalSoundWithDelay).Times(0);
    for (int shot = 0; shot < kShots; ++shot) {
        fire_.createBulletImpact(kBehindCamera, kWall, static_cast<int>(EGroundType::kWater),
                                 nullptr);
    }
}

} // namespace
} // namespace nocturne::core
