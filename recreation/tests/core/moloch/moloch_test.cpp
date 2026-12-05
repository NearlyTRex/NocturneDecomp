#include "common/error/fatalerror.h"
#include "core/actor/demonactortype.h"
#include "core/moloch/moloch.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CMoloch, DerivesFromCHero) {
    static_assert(std::is_base_of_v<CHero, CMoloch>);
}

TEST(CMoloch, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CMoloch>);
}

TEST(CMoloch, IsConcrete) {
    static_assert(!std::is_abstract_v<CMoloch>);
}

TEST(CMoloch, Constructors) {
    static_assert(std::is_constructible_v<CMoloch, CActor &>);
}

TEST(CMoloch, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CMoloch::setup), void (CMoloch::*)()>);
    static_assert(std::is_same_v<decltype(&CMoloch::process), void (CMoloch::*)(float)>);
    static_assert(std::is_same_v<decltype(&CMoloch::renderOpaque),
                                 int (CMoloch::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CMoloch::getActorType),
                                 const CDemonActorType &(CMoloch::*)() const>);
    static_assert(std::is_same_v<decltype(&CMoloch::archive), void (CMoloch::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CMoloch::drawWeapon), void (CMoloch::*)(int)>);
    static_assert(std::is_same_v<decltype(&CMoloch::isWeaponDrawn), int (CMoloch::*)()>);
}

TEST(CMoloch, ItsRecordIsAVersionOneHeroThatMissionsCanCreate) {
    EXPECT_EQ(CMoloch::kType.class_name, "CMoloch");
    EXPECT_EQ(CMoloch::kType.parent_type, &CHero::kType);
    EXPECT_EQ(CMoloch::kType.latest_version, 1);
    EXPECT_EQ(CMoloch::kType.name_hash, hashClassName("CMoloch"));
    ASSERT_NE(CMoloch::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CMoloch::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CMoloch::kType);
}

TEST(CMoloch, MolochStartsHumanWithTheShippedConditions) {
    CTestClasses classes;
    const CMoloch hero(classes.get());
    EXPECT_EQ(hero.getHumanToDemonCondition(), "molochToDemon");
    EXPECT_EQ(hero.getDemonToHumanCondition(), "molochToHuman");
    EXPECT_TRUE(hero.isInHumanForm());
    EXPECT_FALSE(hero.isMorphing());
    EXPECT_EQ(hero.getMorphTimer(), 0.0F);
}

TEST(CMoloch, MolochIsReadWithItsFormAndMorph) {
    CTestClasses classes;
    CMoloch hero(classes.get());
    CTestHeroArchive archive(hero, CMoloch::kType, 1,
                             "\"toDemon\" // humanToDemonCond\n\"toHuman\"\n0 // inHumanForm\n"
                             "1 // morphing\n0.75 // morphTimer\n");
    hero.archive(archive.get());
    EXPECT_EQ(hero.getLocation().area_id, CTestHeroArchive::kArea);
    EXPECT_EQ(hero.getHumanToDemonCondition(), "toDemon");
    EXPECT_EQ(hero.getDemonToHumanCondition(), "toHuman");
    EXPECT_FALSE(hero.isInHumanForm());
    EXPECT_TRUE(hero.isMorphing());
    EXPECT_EQ(hero.getMorphTimer(), 0.75F);
    EXPECT_TRUE(archive.isFinished());
}

TEST(CMoloch, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CMoloch hero(classes.get());
    const NotPortedCalls calls = {
        {"process", [&] { hero.process(0.0F); }},
        {"drawWeapon", [&] { hero.drawWeapon(0); }},
        {"isWeaponDrawn", [&] { static_cast<void>(hero.isWeaponDrawn()); }},
    };
    EXPECT_EQ(calls.size(), 3U);
    expectEachQuitsNotPorted("CMoloch", calls);
}

class CMolochDrawTest : public CActorRenderFixture {
protected:
    CMolochDrawTest() {
        placeInView(hero_);
        markBoxUntested();
    }

    CTestClasses classes_;
    CMoloch hero_{classes_.get()};
};

// In one form he is drawn as a character is: hidden, his box is tested and he is left out.
TEST_F(CMolochDrawTest, MolochInOneFormIsDrawnAsACharacter) {
    hideEverything();
    EXPECT_EQ(hero_.renderOpaque(render_owners_), 0);
    EXPECT_TRUE(boxTested());
}

TEST_F(CMolochDrawTest, MorphingIsNotPortedYet) {
    CTestHeroArchive archive(hero_, CMoloch::kType, 1,
                             "\"toDemon\"\n\"toHuman\"\n0\n1 // morphing\n0.75\n");
    hero_.archive(archive.get());
    EXPECT_THAT([this] { static_cast<void>(hero_.renderOpaque(render_owners_)); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CMoloch::renderOpaque's morph is not ported yet")));
}

} // namespace
} // namespace nocturne::core
