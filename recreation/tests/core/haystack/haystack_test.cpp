#include "core/actor/demonactortype.h"
#include "core/haystack/haystack.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CHaystack, DerivesFromCHero) {
    static_assert(std::is_base_of_v<CHero, CHaystack>);
}

TEST(CHaystack, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CHaystack>);
}

TEST(CHaystack, IsConcrete) {
    static_assert(!std::is_abstract_v<CHaystack>);
}

TEST(CHaystack, Constructors) {
    static_assert(std::is_constructible_v<CHaystack, CActor &>);
}

TEST(CHaystack, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CHaystack::setup), void (CHaystack::*)()>);
    static_assert(std::is_same_v<decltype(&CHaystack::process), void (CHaystack::*)(float)>);
    static_assert(std::is_same_v<decltype(&CHaystack::renderOpaque),
                                 int (CHaystack::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CHaystack::getActorType),
                                 const CDemonActorType &(CHaystack::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CHaystack::archive), void (CHaystack::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CHaystack::processDamage), void (CHaystack::*)(SDamageInfo *)>);
    static_assert(std::is_same_v<decltype(&CHaystack::drawWeapon), void (CHaystack::*)(int)>);
    static_assert(std::is_same_v<decltype(&CHaystack::isWeaponDrawn), int (CHaystack::*)()>);
}

TEST(CHaystack, ItsRecordIsAVersionOneHeroThatMissionsCanCreate) {
    EXPECT_EQ(CHaystack::kType.class_name, "CHaystack");
    EXPECT_EQ(CHaystack::kType.parent_type, &CHero::kType);
    EXPECT_EQ(CHaystack::kType.latest_version, 1);
    EXPECT_EQ(CHaystack::kType.name_hash, hashClassName("CHaystack"));
    ASSERT_NE(CHaystack::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CHaystack::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CHaystack::kType);
}

TEST(CHaystack, ItsFieldsAreAHerosFields) {
    CTestClasses classes;
    CHaystack hero(classes.get());
    CTestHeroArchive archive(hero, CHaystack::kType, 1, "");
    hero.archive(archive.get());
    EXPECT_EQ(hero.getLocation().area_id, CTestHeroArchive::kArea);
    EXPECT_TRUE(archive.isFinished());
}

TEST(CHaystack, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CHaystack hero(classes.get());
    const NotPortedCalls calls = {
        {"process", [&] { hero.process(0.0F); }},
        {"processDamage", [&] { hero.processDamage(nullptr); }},
        {"drawWeapon", [&] { hero.drawWeapon(0); }},
        {"isWeaponDrawn", [&] { static_cast<void>(hero.isWeaponDrawn()); }},
    };
    EXPECT_EQ(calls.size(), 4U);
    expectEachQuitsNotPorted("CHaystack", calls);
}

class CHaystackDrawTest : public CActorRenderFixture {
protected:
    CHaystackDrawTest() {
        placeInView(hero_);
        markBoxUntested();
    }

    CTestClasses classes_;
    CHaystack hero_{classes_.get()};
};

// He is drawn as a character is: hidden, his box is tested and he is left out.
TEST_F(CHaystackDrawTest, HaystackIsDrawnAsACharacter) {
    hideEverything();
    EXPECT_EQ(hero_.renderOpaque(render_owners_), 0);
    EXPECT_TRUE(boxTested());
}

} // namespace
} // namespace nocturne::core
