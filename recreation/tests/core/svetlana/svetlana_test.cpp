#include "core/actor/demonactortype.h"
#include "core/hero/herotask.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/svetlana/svetlana.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CSvetlana, DerivesFromCHero) {
    static_assert(std::is_base_of_v<CHero, CSvetlana>);
}

TEST(CSvetlana, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CSvetlana>);
}

TEST(CSvetlana, IsConcrete) {
    static_assert(!std::is_abstract_v<CSvetlana>);
}

TEST(CSvetlana, Constructors) {
    static_assert(std::is_constructible_v<CSvetlana, CActor &>);
}

TEST(CSvetlana, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CSvetlana::setup), void (CSvetlana::*)()>);
    static_assert(std::is_same_v<decltype(&CSvetlana::process), void (CSvetlana::*)(float)>);
    static_assert(std::is_same_v<decltype(&CSvetlana::renderOpaque),
                                 int (CSvetlana::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CSvetlana::getActorType),
                                 const CDemonActorType &(CSvetlana::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CSvetlana::archive), void (CSvetlana::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CSvetlana::getGrabbed), int (CSvetlana::*)(CDemonActor *, int)>);
    static_assert(
        std::is_same_v<decltype(&CSvetlana::processDamage), void (CSvetlana::*)(SDamageInfo *)>);
    static_assert(std::is_same_v<decltype(&CSvetlana::drawWeapon), void (CSvetlana::*)(int)>);
    static_assert(std::is_same_v<decltype(&CSvetlana::isWeaponDrawn), int (CSvetlana::*)()>);
}

TEST(CSvetlana, ItsRecordIsAVersionOneHeroThatMissionsCanCreate) {
    EXPECT_EQ(CSvetlana::kType.class_name, "CSvetlana");
    EXPECT_EQ(CSvetlana::kType.parent_type, &CHero::kType);
    EXPECT_EQ(CSvetlana::kType.latest_version, 1);
    EXPECT_EQ(CSvetlana::kType.name_hash, hashClassName("CSvetlana"));
    ASSERT_NE(CSvetlana::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CSvetlana::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CSvetlana::kType);
}

TEST(CSvetlana, ItsFieldsAreAHerosFields) {
    CTestClasses classes;
    CSvetlana hero(classes.get());
    CTestHeroArchive archive(hero, CSvetlana::kType, 1, "");
    hero.archive(archive.get());
    EXPECT_EQ(hero.getLocation().area_id, CTestHeroArchive::kArea);
    EXPECT_TRUE(archive.isFinished());
}

TEST(CSvetlana, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CSvetlana hero(classes.get());
    const NotPortedCalls calls = {
        {"getGrabbed", [&] { static_cast<void>(hero.getGrabbed(nullptr, 0)); }},
        {"processDamage", [&] { hero.processDamage(nullptr); }},
        {"drawWeapon", [&] { hero.drawWeapon(0); }},
        {"isWeaponDrawn", [&] { static_cast<void>(hero.isWeaponDrawn()); }},
    };
    EXPECT_EQ(calls.size(), 4U);
    expectEachQuitsNotPorted("CSvetlana", calls);
}

// Svetlana at the origin over ground two below, as her first frame finds it.
class CSvetlanaProcessTest : public ::testing::Test {
protected:
    CSvetlanaProcessTest() {
        classes_.getSet().setGround(-2.0F, nullptr, {.y = 1.0F});
        classes_.getMission().setHeroes({&hero_});
    }

    CTestClasses classes_;
    CSvetlana svetlana_{classes_.get()};
    CTestHero hero_{classes_.get()};
};

// A hero sees others up to a million away.
TEST_F(CSvetlanaProcessTest, WithNoHeroNearSheWaitsHavingFoundHerGround) {
    hero_.setLocation({.position = {.x = 2e6F}});
    svetlana_.process(0.1F);
    EXPECT_EQ(classes_.getSet().getGroundProbes().size(), 1U);
    EXPECT_EQ(svetlana_.getGroundHeight(), -2.0F);
    EXPECT_EQ(svetlana_.getHitPoints(), 100.0F);
}

TEST_F(CSvetlanaProcessTest, SuspendedSheWaitsWithAHeroNear) {
    svetlana_.setAiTask(EHeroTask::kSuspend);
    svetlana_.process(0.1F);
    EXPECT_EQ(svetlana_.getGroundHeight(), -2.0F);
}

TEST_F(CSvetlanaProcessTest, WithAHeroNearSheMovesOn) {
    expectEachQuitsNotPorted("CSvetlana", {{"process", [&] { svetlana_.process(0.1F); }}});
}

class CSvetlanaDrawTest : public CDrawnModelledCharacterFixture<CSvetlana> {
protected:
    CSvetlanaDrawTest() {
        givenDrawableModel("svetlana.dfm", {});
        character_.getModel().preCache();
    }
};

// Her cape and hair, never loaded, are clear, and leave culling on, which her render state puts
// back.
TEST_F(CSvetlanaDrawTest, HerBodyIsDrawnAsACharactersIs) {
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(character_.wasRenderedOpaque());
}

TEST_F(CSvetlanaDrawTest, HiddenSheIsNotDrawn) {
    hideEverything();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(character_.wasRenderedOpaque());
}

} // namespace
} // namespace nocturne::core
