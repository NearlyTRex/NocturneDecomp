#include "common/error/fatalerror.h"
#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/ammo/ammo.h"
#include "core/backgnd/backgroundactor.h"
#include "core/baron/baron.h"
#include "core/baron/baronweapon.h"
#include "core/barrier/barrier.h"
#include "core/battery/battery.h"
#include "core/bodypart/bodypart.h"
#include "core/boxactor/boxactor.h"
#include "core/charactr/character.h"
#include "core/colonel/colonel.h"
#include "core/door/door.h"
#include "core/enemy/enemy.h"
#include "core/flame/flame.h"
#include "core/flies/flies.h"
#include "core/gabriela/gabriella.h"
#include "core/game/game.h"
#include "core/ghoul/ghoul.h"
#include "core/gun/gun.h"
#include "core/haystack/haystack.h"
#include "core/health/healthitem.h"
#include "core/hero/hero.h"
#include "core/hero/heroplaceholder.h"
#include "core/icepick/icepick.h"
#include "core/lever/lever.h"
#include "core/lightgun/lightgun.h"
#include "core/litecone/lightcone.h"
#include "core/mobster/mobster.h"
#include "core/moloch/moloch.h"
#include "core/npc/npc.h"
#include "core/platfrm/platform.h"
#include "core/scat/scat.h"
#include "core/stranger/stranger.h"
#include "core/svetlana/svetlana.h"
#include "core/trigger/trigger.h"
#include "core/waypoint/waypoint.h"
#include "core/weapon/weapon.h"
#include "core/werewolf/werewolf.h"
#include "core/zombie/zombie.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string_view>
#include <type_traits>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

TEST(CActor, IsConcrete) {
    static_assert(!std::is_abstract_v<CActor>);
}

TEST(CActor, Constructors) {
    static_assert(
        std::is_constructible_v<CActor, CGame &, common::CWatcomRandom &, IDeformableModels &,
                                IKeyFramedModels &, IEventConditions &, IActorSet &,
                                IActorMission &, sound::ISfxPlayer &, IActorSounds &,
                                IFireEffects &, IGoreEffects &, engine::CConsole &>);
    static_assert(
        !std::is_constructible_v<CActor, const CGame &, common::CWatcomRandom &,
                                 IDeformableModels &, IKeyFramedModels &, IEventConditions &,
                                 IActorSet &, IActorMission &, sound::ISfxPlayer &, IActorSounds &,
                                 IFireEffects &, IGoreEffects &, engine::CConsole &>);
    static_assert(
        !std::is_constructible_v<CActor, CGame &, common::CWatcomRandom &, IDeformableModels &,
                                 IKeyFramedModels &, IEventConditions &, IActorSet &,
                                 IActorMission &, sound::ISfxPlayer &, IActorSounds &,
                                 IFireEffects &, IGoreEffects &, const engine::CConsole &>);
}

TEST(CActor, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CActor::setRandomSeed), void (CActor::*)(std::uint32_t)>);
    static_assert(std::is_same_v<decltype(&CActor::getRandomFloatFromRange),
                                 float (CActor::*)(float, float)>);
    static_assert(std::is_same_v<decltype(&CActor::getCosmeticFloatFromRange),
                                 float (CActor::*)(float, float)>);
    static_assert(std::is_same_v<decltype(&CActor::getRandomInt), int (CActor::*)(int, int)>);
    static_assert(std::is_same_v<decltype(&CActor::randomChance), int (CActor::*)(float)>);
    static_assert(std::is_same_v<decltype(&CActor::getSimRand), int (CActor::*)()>);
    static_assert(std::is_same_v<decltype(&CActor::registerActorClass),
                                 void (CActor::*)(const CDemonActorType &)>);
    static_assert(std::is_same_v<decltype(&CActor::getActorClassByName),
                                 const CDemonActorType *(CActor::*)(std::string_view) const>);
    static_assert(std::is_same_v<decltype(&CActor::createActorByName),
                                 std::unique_ptr<CDemonActor> (CActor::*)(std::string_view)>);
}

class CActorRegistryTest : public ::testing::Test {
protected:
    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    CGame &game_ = game_parts_.getGame();
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor actor_{game_,         crt_,          models_,        keyframed_models_,
                  actor_events_, actor_set_,    actor_mission_, actor_sfx_,
                  actor_sounds_, fire_effects_, gore_effects_,  game_parts_.getConsole()};
};

TEST_F(CActorRegistryTest, TheActorsItMakesFindTheirModelsInWhatItWasGiven) {
    EXPECT_EQ(&actor_.getModels(), &models_);
}

TEST_F(CActorRegistryTest, TheActorsItMakesFindTheSetTheyAreInInWhatItWasGiven) {
    EXPECT_EQ(&actor_.getSet(), &actor_set_);
}

TEST_F(CActorRegistryTest, TheActorsItMakesFindTheMissionTheyAreInInWhatItWasGiven) {
    EXPECT_EQ(&actor_.getMission(), &actor_mission_);
}

TEST_F(CActorRegistryTest, TheActorsItMakesPlayTheirSoundsInWhatItWasGiven) {
    EXPECT_EQ(&actor_.getSfx(), &actor_sfx_);
    EXPECT_EQ(&actor_.getSounds(), &actor_sounds_);
}

TEST_F(CActorRegistryTest, TheActorsItMakesWriteTheirNotesToTheConsoleItWasGiven) {
    EXPECT_EQ(&actor_.getConsole(), &game_parts_.getConsole());
}

TEST_F(CActorRegistryTest, ThePortedClassesAreRegistered) {
    EXPECT_EQ(actor_.getActorClassByName("CDemonActor"), &CDemonActor::kType);
    EXPECT_EQ(actor_.getActorClassByName("CHeroPlaceholder"), &CHeroPlaceholder::kType);
    EXPECT_EQ(actor_.getActorClassByName("CCharacter"), &CCharacter::kType);
    EXPECT_EQ(actor_.getActorClassByName("CHero"), &CHero::kType);
    EXPECT_EQ(actor_.getActorClassByName("CGabriella"), &CGabriella::kType);
    EXPECT_EQ(actor_.getActorClassByName("CSvetlana"), &CSvetlana::kType);
    EXPECT_EQ(actor_.getActorClassByName("CStranger"), &CStranger::kType);
    EXPECT_EQ(actor_.getActorClassByName("CScat"), &CScat::kType);
    EXPECT_EQ(actor_.getActorClassByName("CBaron"), &CBaron::kType);
    EXPECT_EQ(actor_.getActorClassByName("CIcePick"), &CIcePick::kType);
    EXPECT_EQ(actor_.getActorClassByName("CHaystack"), &CHaystack::kType);
    EXPECT_EQ(actor_.getActorClassByName("CColonel"), &CColonel::kType);
    EXPECT_EQ(actor_.getActorClassByName("CMoloch"), &CMoloch::kType);
    EXPECT_EQ(actor_.getActorClassByName("CWeapon"), &CWeapon::kType);
    EXPECT_EQ(actor_.getActorClassByName("CGun"), &CGun::kType);
    EXPECT_EQ(actor_.getActorClassByName("CBaronWeapon"), &CBaronWeapon::kType);
    EXPECT_EQ(actor_.getActorClassByName("CAmmo"), &CAmmo::kType);
    EXPECT_EQ(actor_.getActorClassByName("CTrigger"), &CTrigger::kType);
    EXPECT_EQ(actor_.getActorClassByName("CWayPoint"), &CWayPoint::kType);
    EXPECT_EQ(actor_.getActorClassByName("CBarrier"), &CBarrier::kType);
    EXPECT_EQ(actor_.getActorClassByName("CBackgroundActor"), &CBackgroundActor::kType);
    EXPECT_EQ(actor_.getActorClassByName("CHealthItem"), &CHealthItem::kType);
    EXPECT_EQ(actor_.getActorClassByName("CLightCone"), &CLightCone::kType);
    EXPECT_EQ(actor_.getActorClassByName("CDoor"), &CDoor::kType);
    EXPECT_EQ(actor_.getActorClassByName("CLever"), &CLever::kType);
    EXPECT_EQ(actor_.getActorClassByName("CBoxActor"), &CBoxActor::kType);
    EXPECT_EQ(actor_.getActorClassByName("CPlatform"), &CPlatform::kType);
    EXPECT_EQ(actor_.getActorClassByName("CNPC"), &CNPC::kType);
    EXPECT_EQ(actor_.getActorClassByName("CEnemy"), &CEnemy::kType);
    EXPECT_EQ(actor_.getActorClassByName("CZombie"), &CZombie::kType);
    EXPECT_EQ(actor_.getActorClassByName("CWerewolf"), &CWerewolf::kType);
    EXPECT_EQ(actor_.getActorClassByName("CMobster"), &CMobster::kType);
    EXPECT_EQ(actor_.getActorClassByName("CGhoul"), &CGhoul::kType);
    EXPECT_EQ(actor_.getActorClassByName("CFlame"), &CFlame::kType);
    EXPECT_EQ(actor_.getActorClassByName("CLightGun"), &CLightGun::kType);
    EXPECT_EQ(actor_.getActorClassByName("CBattery"), &CBattery::kType);
    EXPECT_EQ(actor_.getActorClassByName("CFlies"), &CFlies::kType);
    EXPECT_EQ(actor_.getActorClassByName("CBodyPart"), &CBodyPart::kType);
    EXPECT_EQ(actor_.getActorClassCount(), 38U);
}

TEST_F(CActorRegistryTest, EachHeroIsMadeWithItsOwnModel) {
    for (const auto &[class_name, model_name] :
         {std::pair{"CGabriella", "gabriela.dfm"}, std::pair{"CSvetlana", "svetlana.dfm"},
          std::pair{"CStranger", "stranger.dfm"}, std::pair{"CScat", "scat.dfm"},
          std::pair{"CBaron", "baron.dfm"}, std::pair{"CIcePick", "icepick.dfm"},
          std::pair{"CHaystack", "haystack.dfm"}, std::pair{"CColonel", "colonel.dfm"},
          std::pair{"CMoloch", "moloch_h.dfm"}}) {
        const std::unique_ptr<CDemonActor> hero = actor_.createActorByName(class_name);
        EXPECT_EQ(dynamic_cast<CCharacter &>(*hero).getModel().getModelName(), model_name)
            << class_name;
    }
}

// Only the letters and digits count, in either case.
TEST_F(CActorRegistryTest, AClassIsFoundByItsNamesHash) {
    EXPECT_EQ(actor_.getActorClassByName("cheroplaceholder"), &CHeroPlaceholder::kType);
    EXPECT_EQ(actor_.getActorClassByName("C_Hero Placeholder"), &CHeroPlaceholder::kType);
    EXPECT_EQ(actor_.getActorClassByName("CTestLeaf"), nullptr);
    actor_.registerActorClass(kTestLeafType);
    EXPECT_EQ(actor_.getActorClassByName("CTestLeaf"), &kTestLeafType);
}

TEST_F(CActorRegistryTest, AnActorIsCreatedByItsClassName) {
    const std::unique_ptr<CDemonActor> actor = actor_.createActorByName("cheroplaceholder");
    EXPECT_EQ(&actor->getActorType(), &CHeroPlaceholder::kType);
}

TEST_F(CActorRegistryTest, CreatingAnUnknownOrAbstractClassIsFatal) {
    EXPECT_THAT([this] { static_cast<void>(actor_.createActorByName("CNothing")); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Can't create actor of unknown class type: CNothing")));
    EXPECT_THAT([this] { static_cast<void>(actor_.createActorByName("CDemonActor")); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Can't create instance of abstract type CDemonActor")));
}

TEST_F(CActorRegistryTest, MoreThanTwoHundredClassesIsFatal) {
    for (std::size_t i = actor_.getActorClassCount(); i < CActor::kMaxActorTypes; ++i) {
        actor_.registerActorClass(kTestLeafType);
    }
    EXPECT_THAT([this] { actor_.registerActorClass(kTestLeafType); },
                ThrowsMessage<common::CFatalError>(StrEq("Too many actor types!")));
}

// A class a file didn't list reads as version 1, as do all once they are forgotten.
TEST_F(CActorRegistryTest, ItKeepsTheVersionsAFileSavedItsClassesIn) {
    EXPECT_EQ(actor_.getSavedVersion(CDemonActor::kType), 1);
    actor_.setSavedVersion(CDemonActor::kType, 6);
    actor_.setSavedVersion(CHero::kType, 3);
    actor_.setSavedVersion(CDemonActor::kType, 7);
    EXPECT_EQ(actor_.getSavedVersion(CDemonActor::kType), 7);
    EXPECT_EQ(actor_.getSavedVersion(CHero::kType), 3);
    actor_.resetActorTypeInfo();
    EXPECT_EQ(actor_.getSavedVersion(CDemonActor::kType), 1);
    EXPECT_EQ(actor_.getSavedVersion(CHero::kType), 1);
}

// Expected values are nocedit's own, from its machine code run with the same seeds.
class CActorTest : public ::testing::Test {
protected:
    // Inside a sim frame, on the sim stream from the given seed.
    void inSimFrame(std::uint32_t seed) {
        game_.is_processing = 1;
        actor_.setRandomSeed(seed);
    }

    ::testing::StrictMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    CGame &game_ = game_parts_.getGame();
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor actor_{game_,         crt_,          models_,        keyframed_models_,
                  actor_events_, actor_set_,    actor_mission_, actor_sfx_,
                  actor_sounds_, fire_effects_, gore_effects_,  game_parts_.getConsole()};
};

TEST_F(CActorTest, OutsideASimFrameDrawsFromTheCrtStream) {
    EXPECT_EQ(actor_.getRandomFloatFromRange(0.0F, 10.0F), 5.13870668F);
    common::CWatcomRandom fresh;
    fresh.rand();
    EXPECT_EQ(crt_.rand(), fresh.rand());
}

TEST_F(CActorTest, InsideASimFrameDrawsFromTheSimStream) {
    inSimFrame(1);
    EXPECT_EQ(actor_.getRandomFloatFromRange(-1.0F, 1.0F), -0.625465631F);
    common::CWatcomRandom untouched;
    EXPECT_EQ(crt_.rand(), untouched.rand());
}

TEST_F(CActorTest, TheSimStreamReplaysFromItsSeed) {
    inSimFrame(77);
    const float first = actor_.getRandomFloatFromRange(0.0F, 1.0F);
    const float second = actor_.getRandomFloatFromRange(0.0F, 1.0F);
    actor_.setRandomSeed(77);
    EXPECT_EQ(actor_.getRandomFloatFromRange(0.0F, 1.0F), first);
    EXPECT_EQ(actor_.getRandomFloatFromRange(0.0F, 1.0F), second);
    EXPECT_NE(first, second);
}

TEST_F(CActorTest, ACosmeticDrawComesOffTheCrtStreamEvenInASimFrame) {
    inSimFrame(1);
    EXPECT_EQ(actor_.getCosmeticFloatFromRange(0.0F, 10.0F), 5.13870668F);
    EXPECT_EQ(actor_.getRandomFloatFromRange(-1.0F, 1.0F), -0.625465631F);
}

TEST_F(CActorTest, CosmeticWholeValuesAndChancesComeOffTheCrtStreamToo) {
    inSimFrame(1);
    EXPECT_EQ(actor_.getCosmeticInt(1, 6), 4);
    // Every draw is below 1 and none below 0.
    EXPECT_TRUE(actor_.isCosmeticChance(1.0F));
    EXPECT_FALSE(actor_.isCosmeticChance(0.0F));
    EXPECT_EQ(actor_.getRandomFloatFromRange(-1.0F, 1.0F), -0.625465631F);
}

TEST_F(CActorTest, ItHandsOutTheFireEffectsItWasGiven) {
    EXPECT_EQ(&actor_.getFireEffects(), &fire_effects_);
}

TEST_F(CActorTest, ItHandsOutTheGoreEffectsItWasGiven) {
    EXPECT_EQ(&actor_.getGoreEffects(), &gore_effects_);
}

TEST_F(CActorTest, TheSimulationsRandOutsideASimFrameIsTheCrts) {
    common::CWatcomRandom fresh;
    EXPECT_EQ(actor_.getSimRand(), fresh.rand());
}

// From seed 1 the sim stream's next is 0x2ff0be, kept within rand's range.
TEST_F(CActorTest, TheSimulationsRandInASimFrameComesOffTheSimStream) {
    inSimFrame(1);
    EXPECT_EQ(actor_.getSimRand(), 0x70be);
    common::CWatcomRandom untouched;
    EXPECT_EQ(crt_.rand(), untouched.rand());
}

TEST_F(CActorTest, AReversedRangeDrawsFromTheMaximumDown) {
    EXPECT_EQ(actor_.getRandomFloatFromRange(5.0F, -5.0F), -0.138706565F);
}

TEST_F(CActorTest, GetRandomIntDrawsWholeValuesInTheRange) {
    EXPECT_EQ(actor_.getRandomInt(1, 6), 4);
    inSimFrame(1);
    EXPECT_EQ(actor_.getRandomInt(1, 6), 2);
}

TEST_F(CActorTest, GetRandomIntReachesTheTopValue) {
    // The next CRT draw is 0x7fff.
    crt_.srand(0x1112a683U);
    EXPECT_EQ(actor_.getRandomInt(0, 3), 3);
}

TEST_F(CActorTest, GetRandomIntClampsADrawBelowTheMinimum) {
    EXPECT_EQ(actor_.getRandomInt(10, -10), 10);
    crt_.srand(1);
    // The span wraps, and the sum overflows to the x87's integer indefinite.
    EXPECT_EQ(actor_.getRandomInt(2147483000, -2147483000), 2147483000);
}

TEST_F(CActorTest, GetRandomIntClampsADrawAboveTheMaximum) {
    // The next CRT draw is 0, landing on the minimum, which is above the maximum.
    crt_.srand(0);
    EXPECT_EQ(actor_.getRandomInt(10, -10), -10);
}

// The first CRT draw is 16838, just over a half.
TEST_F(CActorTest, RandomChanceHitsWhenTheDrawIsBelowTheThreshold) {
    EXPECT_EQ(actor_.randomChance(0.6F), 1);
    crt_.srand(1);
    EXPECT_EQ(actor_.randomChance(0.5F), 0);
    crt_.srand(1);
    EXPECT_EQ(actor_.randomChance(0.0F), 0);
}

TEST_F(CActorTest, RandomChanceUsesTheSimStreamInASimFrame) {
    inSimFrame(1);
    EXPECT_EQ(actor_.randomChance(0.01F), 0);
    inSimFrame(0);
    EXPECT_EQ(actor_.randomChance(0.0000001F), 1);
}

TEST_F(CActorTest, RandomChanceCountsANanThresholdAsAHit) {
    EXPECT_EQ(actor_.randomChance(std::nanf("")), 1);
}

} // namespace
} // namespace nocturne::core
