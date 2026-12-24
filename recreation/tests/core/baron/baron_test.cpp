#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/baron/baron.h"
#include "core/hero/herocontroltype.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/3d/3d.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gtest/gtest.h>

#include <array>
#include <format>
#include <memory>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CBaron, DerivesFromCHero) {
    static_assert(std::is_base_of_v<CHero, CBaron>);
}

TEST(CBaron, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CBaron>);
}

TEST(CBaron, IsConcrete) {
    static_assert(!std::is_abstract_v<CBaron>);
}

TEST(CBaron, Constructors) {
    static_assert(std::is_constructible_v<CBaron, CActor &>);
}

TEST(CBaron, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBaron::setup), void (CBaron::*)()>);
    static_assert(std::is_same_v<decltype(&CBaron::process), void (CBaron::*)(float)>);
    static_assert(std::is_same_v<decltype(&CBaron::renderOpaque),
                                 int (CBaron::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBaron::renderTransparent),
                                 int (CBaron::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBaron::getCollisionType),
                                 ECollisionType (CBaron::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CBaron::getActorType),
                                 const CDemonActorType &(CBaron::*)() const>);
    static_assert(std::is_same_v<decltype(&CBaron::archive), void (CBaron::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CBaron::isGrabbable), int (CBaron::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CBaron::processDamage), void (CBaron::*)(SDamageInfo *)>);
    static_assert(std::is_same_v<decltype(&CBaron::drawWeapon), void (CBaron::*)(int)>);
    static_assert(std::is_same_v<decltype(&CBaron::isWeaponDrawn), int (CBaron::*)()>);
    static_assert(
        std::is_same_v<decltype(&CBaron::attachToOwner), void (CBaron::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CBaron::detachFromOwner), void (CBaron::*)(CDemonActor *)>);
}

TEST(CBaron, ItsRecordIsAVersionTwoHeroThatMissionsCanCreate) {
    EXPECT_EQ(CBaron::kType.class_name, "CBaron");
    EXPECT_EQ(CBaron::kType.parent_type, &CHero::kType);
    EXPECT_EQ(CBaron::kType.latest_version, 2);
    EXPECT_EQ(CBaron::kType.name_hash, hashClassName("CBaron"));
    ASSERT_NE(CBaron::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CBaron::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CBaron::kType);
}

TEST(CBaron, NothingMeetsTheBaron) {
    CTestClasses classes;
    CBaron baron(classes.get());
    SCollisionInfo info;
    EXPECT_EQ(baron.getCollisionType(&info), ECollisionType::kNone);
}

TEST(CBaron, TheBaronHasNoEventsAndIsNotSummonedUntilToldOtherwise) {
    CTestClasses classes;
    const CBaron hero(classes.get());
    EXPECT_EQ(hero.getSummonEvent(), "none");
    EXPECT_EQ(hero.getGoAwayEvent(), "none");
    EXPECT_FALSE(hero.isSummoned());
}

TEST(CBaron, TheBaronIsReadWithItsEventsAndWhetherItIsSummoned) {
    CTestClasses classes;
    CBaron hero(classes.get());
    CTestHeroArchive archive(hero, CBaron::kType, 2,
                             "\"callBaron\" // summonEvent\n\"dismissBaron\"\n1 // summoned\n");
    hero.archive(archive.get());
    EXPECT_EQ(hero.getLocation().area_id, CTestHeroArchive::kArea);
    EXPECT_EQ(hero.getSummonEvent(), "callBaron");
    EXPECT_EQ(hero.getGoAwayEvent(), "dismissBaron");
    EXPECT_TRUE(hero.isSummoned());
    EXPECT_TRUE(archive.isFinished());
}

TEST(CBaron, AVersionOneBaronHasOnlyAHerosFields) {
    CTestClasses classes;
    CBaron hero(classes.get());
    CTestHeroArchive archive(hero, CBaron::kType, 1, "");
    hero.archive(archive.get());
    EXPECT_EQ(hero.getLocation().area_id, CTestHeroArchive::kArea);
    EXPECT_EQ(hero.getSummonEvent(), "none");
    EXPECT_FALSE(hero.isSummoned());
}

TEST(CBaron, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CBaron hero(classes.get());
    const NotPortedCalls calls = {
        {"setup", [&] { hero.setup(); }},
        {"process", [&] { hero.process(0.0F); }},
        {"drawWeapon", [&] { hero.drawWeapon(0); }},
        {"isWeaponDrawn", [&] { static_cast<void>(hero.isWeaponDrawn()); }},
    };
    EXPECT_EQ(calls.size(), 4U);
    expectEachQuitsNotPorted("CBaron", calls);
}

TEST(CBaron, NothingHuntsTheBaron) {
    CTestClasses classes;
    CBaron hero(classes.get());
    EXPECT_EQ(hero.isGrabbable(nullptr), 0);
}

TEST(CBaron, NothingHarmsTheBaron) {
    CTestClasses classes;
    CBaron hero(classes.get());
    SDamageInfo damage;
    damage.damage_amount = 1000.0F;
    hero.processDamage(&damage);
    EXPECT_EQ(damage.damage_amount, 0.0F);
    EXPECT_EQ(hero.getHitPoints(), 100.0F);
}

TEST(CBaron, TheBaronIsLeftOutOfTheOpaquePass) {
    CTestClasses classes;
    CBaron hero(classes.get());
    EXPECT_EQ(hero.renderOpaque(CRenderOwnersStandIn().get()), 0);
}

// The Baron on a model of seven motions of one frame, the first in state 1, each after in the
// next; the renderer keeps his fade's top byte.
class CBaronDrawTest : public CDrawnModelledCharacterFixture<CBaron> {
protected:
    static constexpr auto kMotions =
        std::to_array<std::string_view>({"m1", "m2", "m3", "m4", "m5", "m6", "m7"});

    CBaronDrawTest() {
        givenDrawableModel("baron.dfm", {}, kMotions);
        character_.getModel().preCache();
        markBoxUntested();
    }

    // Read as a version 5 hero the controls drive, or the game, summoned or not.
    void read(EHeroControlType control, bool summoned) {
        CTestFieldsArchive archive(
            character_, CBaron::kType, 2,
            std::format("100\n{{\n0,0\n}}\n{{\n0\n}}\n\"(none)\"\n{}\n\"none\"\n\"none\"\n{}\n",
                        static_cast<int>(control), summoned ? 1 : 0));
        archive.getClasses().setSavedVersion(CHero::kType, 5);
        character_.archive(archive.get());
    }

    // Summoned, in the state at the frame.
    void summonIn(int state, float frame) {
        read(EHeroControlType::kAi, true);
        character_.getModel().jumpToMotion(state - 1, frame);
    }

    [[nodiscard]] int fade() const {
        return three_d_.getCurrentAlphaValue();
    }
};

TEST_F(CBaronDrawTest, AnUnsummonedBaronTheGameDrivesIsNotDrawn) {
    read(EHeroControlType::kAi, false);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(boxTested());
}

TEST_F(CBaronDrawTest, ABaronTheControlsDriveIsDrawnUnsummoned) {
    read(EHeroControlType::kPlayer, false);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_TRUE(boxTested());
}

// Half the frame is 32500 of 65000, its top byte 126.
TEST_F(CBaronDrawTest, ASummonedBaronFadesInAsHeAppears) {
    summonIn(5, 0.5F);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_EQ(fade(), 126);
    summonIn(6, 0.5F);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_EQ(fade(), 126);
}

// Three quarters of the frame left is 48750 of 65000, its top byte 190.
TEST_F(CBaronDrawTest, ABaronSentAwayFadesOut) {
    summonIn(7, 0.25F);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_EQ(fade(), 190);
}

// 65000's top byte is 253.
TEST_F(CBaronDrawTest, OtherwiseHeIsFullyFadedIn) {
    summonIn(1, 0.5F);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_EQ(fade(), 253);
    EXPECT_EQ(three_d_.getBlendMode(), engine::C3d::kMixedBlend);
}

TEST_F(CBaronDrawTest, AHiddenBaronIsNotDrawn) {
    summonIn(1, 0.0F);
    hideEverything();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 0);
}

} // namespace
} // namespace nocturne::core
