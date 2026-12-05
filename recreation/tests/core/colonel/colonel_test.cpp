#include "core/actor/demonactortype.h"
#include "core/colonel/colonel.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CColonel, DerivesFromCHero) {
    static_assert(std::is_base_of_v<CHero, CColonel>);
}

TEST(CColonel, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CColonel>);
}

TEST(CColonel, IsConcrete) {
    static_assert(!std::is_abstract_v<CColonel>);
}

TEST(CColonel, Constructors) {
    static_assert(std::is_constructible_v<CColonel, CActor &>);
}

TEST(CColonel, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CColonel::setup), void (CColonel::*)()>);
    static_assert(std::is_same_v<decltype(&CColonel::process), void (CColonel::*)(float)>);
    static_assert(std::is_same_v<decltype(&CColonel::renderOpaque),
                                 int (CColonel::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CColonel::getActorType),
                                 const CDemonActorType &(CColonel::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CColonel::archive), void (CColonel::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CColonel::processDamage), void (CColonel::*)(SDamageInfo *)>);
    static_assert(std::is_same_v<decltype(&CColonel::drawWeapon), void (CColonel::*)(int)>);
    static_assert(std::is_same_v<decltype(&CColonel::isWeaponDrawn), int (CColonel::*)()>);
}

TEST(CColonel, ItsRecordIsAVersionOneHeroThatMissionsCanCreate) {
    EXPECT_EQ(CColonel::kType.class_name, "CColonel");
    EXPECT_EQ(CColonel::kType.parent_type, &CHero::kType);
    EXPECT_EQ(CColonel::kType.latest_version, 1);
    EXPECT_EQ(CColonel::kType.name_hash, hashClassName("CColonel"));
    ASSERT_NE(CColonel::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CColonel::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CColonel::kType);
}

TEST(CColonel, ItsFieldsAreAHerosFields) {
    CTestClasses classes;
    CColonel hero(classes.get());
    CTestHeroArchive archive(hero, CColonel::kType, 1, "");
    hero.archive(archive.get());
    EXPECT_EQ(hero.getLocation().area_id, CTestHeroArchive::kArea);
    EXPECT_TRUE(archive.isFinished());
}

TEST(CColonel, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CColonel hero(classes.get());
    const NotPortedCalls calls = {
        {"setup", [&] { hero.setup(); }},
        {"process", [&] { hero.process(0.0F); }},
        {"processDamage", [&] { hero.processDamage(nullptr); }},
        {"drawWeapon", [&] { hero.drawWeapon(0); }},
        {"isWeaponDrawn", [&] { static_cast<void>(hero.isWeaponDrawn()); }},
    };
    EXPECT_EQ(calls.size(), 5U);
    expectEachQuitsNotPorted("CColonel", calls);
}

class CColonelDrawTest : public CActorRenderFixture {
protected:
    CColonelDrawTest() {
        placeInView(hero_);
        markBoxUntested();
    }

    CTestClasses classes_;
    CColonel hero_{classes_.get()};
};

// He is drawn as a character is: hidden, his box is tested and he is left out.
TEST_F(CColonelDrawTest, TheColonelIsDrawnAsACharacter) {
    hideEverything();
    EXPECT_EQ(hero_.renderOpaque(render_owners_), 0);
    EXPECT_TRUE(boxTested());
}

} // namespace
} // namespace nocturne::core
