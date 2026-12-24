#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/game/game.h"
#include "core/hero/heroplaceholder.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorlookup.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CHeroPlaceholder, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CHeroPlaceholder>);
}

TEST(CHeroPlaceholder, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CHeroPlaceholder>);
}

TEST(CHeroPlaceholder, IsConcrete) {
    static_assert(!std::is_abstract_v<CHeroPlaceholder>);
}

TEST(CHeroPlaceholder, Constructors) {
    static_assert(std::is_constructible_v<CHeroPlaceholder>);
}

TEST(CHeroPlaceholder, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CHeroPlaceholder::getActorType),
                                 const CDemonActorType &(CHeroPlaceholder::*)() const>);
    static_assert(std::is_same_v<decltype(&CHeroPlaceholder::createHero),
                                 std::unique_ptr<CHero> (CHeroPlaceholder::*)(
                                     EHeroType, CActor &, const CDemonMission &) const>);
}

TEST(CHeroPlaceholder, ItsRecordIsAVersionOneActorThatMissionsCanCreate) {
    EXPECT_EQ(CHeroPlaceholder::kType.class_name, "CHeroPlaceholder");
    EXPECT_EQ(CHeroPlaceholder::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CHeroPlaceholder::kType.latest_version, 1);
    EXPECT_EQ(CHeroPlaceholder::kType.name_hash, hashClassName("CHeroPlaceholder"));
    ASSERT_NE(CHeroPlaceholder::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CHeroPlaceholder::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CHeroPlaceholder::kType);
    EXPECT_TRUE(actor->isTransparent());
}

// After CDemonActor's fields, which hero the place is for.
TEST(CHeroPlaceholder, ItsFileSaysWhichHeroItIsFor) {
    ::testing::NiceMock<engine::MockGameClock> clock;
    CGameParts game_parts{clock};
    CGame &game = game_parts.getGame();
    common::CWatcomRandom crt;
    ::testing::NiceMock<MockDeformableModels> models;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models;
    ::testing::NiceMock<MockEventConditions> events;
    CFakeActorSet set;
    CFakeActorMission mission;
    ::testing::NiceMock<sound::MockSfxPlayer> sfx;
    ::testing::NiceMock<MockActorSounds> sounds;
    ::testing::NiceMock<MockFireEffects> fire_effects;
    ::testing::NiceMock<MockGoreEffects> gore_effects;
    CActor classes{game,    crt, models, keyframed_models, events,       set,
                   mission, sfx, sounds, fire_effects,     gore_effects, game_parts.getConsole()};
    ::testing::NiceMock<MockActorLookup> actors;
    CHeroPlaceholder placeholder;
    common::CTextScanner scanner("{ CHeroPlaceholder \"Spot\"\n2,1,2,3\n0,0,0\n0\n1 // index\n"
                                 "} CHeroPlaceholder \"Spot\"\n");
    placeholder.load(scanner, {.actor_classes = classes, .actors = actors, .crt_random = crt});
    EXPECT_EQ(placeholder.getLocation().area_id, 2);
    EXPECT_EQ(placeholder.getIndex(), 1);
}

} // namespace
} // namespace nocturne::core
