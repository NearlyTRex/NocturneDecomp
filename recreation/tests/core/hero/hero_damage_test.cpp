#include "common/math/vector3f.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/game/game.h"
#include "core/health/healthitem.h"
#include "core/hero/herocontroltype.h"
#include "core/inv/inventory.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

namespace nocturne::core {
namespace {

using ::testing::Return;

// A health item that can be handed over.
class CHandyHealthItem : public CHealthItem {
public:
    using CHealthItem::CHealthItem;

    void onPickup(CDemonActor * /*owner*/) override {}
};

// A hero that takes a blow as the heroes do and keeps what it came to.
class CBlowHero : public CTestHero {
public:
    using CHero::cryOut;
    using CHero::cryOutOver;
    using CHero::EBlow;
    using CHero::isInvincible;
    using CHero::passInvincibility;
    using CHero::silenceCry;
    using CTestHero::CTestHero;

    void processDamage(SDamageInfo *damage_info) override {
        blow = takeBlow(*damage_info, 2.0F);
    }

    EBlow blow = EBlow::kHarmless;
};

using EBlow = CBlowHero::EBlow;

class CHeroDamageTest : public CDamageFixture {
protected:
    void carryHealth() {
        ASSERT_EQ(hero_.getInventory().addItem(std::make_unique<CHandyHealthItem>(classes_), false),
                  nullptr);
        carried_ = hero_.getInventory().getItems().size();
    }

    [[nodiscard]] bool usedHealth() {
        return hero_.getInventory().getItems().size() < carried_;
    }

    CGame &game_ = game_parts_.getGame();
    CBlowHero hero_{classes_};
    std::size_t carried_ = 0;
};

TEST_F(CHeroDamageTest, ABlowHurtsAndLeavesTheHeroInvincible) {
    EXPECT_EQ(strike(hero_, 30.0F).damage_amount, 30.0F);
    EXPECT_EQ(hero_.blow, EBlow::kHurt);
    EXPECT_EQ(hero_.getHitPoints(), 70.0F);
    EXPECT_TRUE(hero_.isInvincible());
}

// The way it is held is only posed for the ordinary grab, by a state for each side, or for both.
class CHeroHeldTest : public CHeroDamageTest {
protected:
    [[nodiscard]] bool grab(int grab_type = CCharacter::kOrdinaryGrab) {
        const bool can = hero_.canBeGrabbed(&grabber_, grab_type) != 0;
        EXPECT_EQ(hero_.getGrabbed(&grabber_, grab_type) != 0, can);
        EXPECT_EQ(hero_.getGrabber(), can ? &grabber_ : nullptr);
        return can;
    }

    CTestActor grabber_{kTestBaseType};
};

TEST_F(CHeroHeldTest, WithoutTheStateItIsOnlyHeldAnotherWay) {
    EXPECT_FALSE(grab()) << "without a model";
    givenStates(hero_, {"STAND"});
    EXPECT_FALSE(grab());
    EXPECT_TRUE(grab(2));
    EXPECT_EQ(hero_.getGrabbedType(), 2);
    EXPECT_EQ(wanted(hero_), -1);
}

TEST_F(CHeroHeldTest, WithOneStateItIsHeldTheSameFromAnySide) {
    givenStates(hero_, {"STAND", "GETGRABBED"});
    EXPECT_TRUE(grab());
    EXPECT_EQ(hero_.getGrabbedType(), CCharacter::kOrdinaryGrab);
    EXPECT_EQ(wanted(hero_), 1);
}

TEST_F(CHeroHeldTest, WithAStateForEachSideItIsHeldFromTheGrabbers) {
    givenStates(hero_, {"STAND", "GETGRABBED", "GETGRABBED_FRONT", "GETGRABBED_BACK"});
    hero_.updateOrientationMatrix();
    grabber_.setLocation({.position = {.z = 2.0F}});
    EXPECT_TRUE(grab());
    EXPECT_EQ(wanted(hero_), 2);
    grabber_.setLocation({.position = {.z = -2.0F}});
    EXPECT_TRUE(grab());
    EXPECT_EQ(wanted(hero_), 3);
}

// A blow that does nothing starts the time again.
TEST_F(CHeroDamageTest, NothingHarmsAnInvincibleHero) {
    strike(hero_, 30.0F);
    hero_.passInvincibility(1.5F);
    EXPECT_EQ(strike(hero_, 30.0F).damage_amount, 0.0F);
    EXPECT_EQ(hero_.blow, EBlow::kHarmless);
    EXPECT_EQ(hero_.getHitPoints(), 70.0F);
    hero_.passInvincibility(1.5F);
    EXPECT_TRUE(hero_.isInvincible());
    hero_.passInvincibility(1.0F);
    EXPECT_FALSE(hero_.isInvincible());
}

TEST_F(CHeroDamageTest, NothingHarmsAHeroWhileTheScriptWontHaveIt) {
    game_.allow_damage = false;
    EXPECT_EQ(strike(hero_, 30.0F).damage_amount, 0.0F);
    EXPECT_EQ(hero_.getHitPoints(), 100.0F);
}

TEST_F(CHeroDamageTest, AFatalBlowLeavesNoHitPoints) {
    strike(hero_, 130.0F);
    EXPECT_EQ(hero_.blow, EBlow::kFatal);
    EXPECT_EQ(hero_.getHitPoints(), 0.0F);
}

// Nothing meets it, so nothing more strikes it.
TEST_F(CHeroDamageTest, AnInvincibleHeroIsntMet) {
    strike(hero_, 1.0F);
    SCollisionReturnInfo collision;
    EXPECT_EQ(hero_.testCylinderCollision(&collision, 0.0F), 0);
    common::CVector3f above{.y = 8.0F};
    common::CVector3f within{.y = 4.0F};
    EXPECT_EQ(hero_.testLineIntersection(&above, &within, nullptr), 0);
}

TEST_F(CHeroDamageTest, KillingEndsTheInvincibility) {
    strike(hero_, 1.0F);
    hero_.kill(EDamageType::kCrushed, nullptr, -1.0F);
    EXPECT_EQ(hero_.blow, EBlow::kFatal);
}

// Half of the most a hero has, from an item used once.
TEST_F(CHeroDamageTest, APlayersFatalAttackSpendsAHealthItem) {
    game_.auto_use_health = 1;
    hero_.setControlType(EHeroControlType::kPlayer);
    carryHealth();
    strike(hero_, 130.0F);
    EXPECT_EQ(hero_.blow, EBlow::kHurt);
    EXPECT_EQ(hero_.getHitPoints(), 50.0F);
    EXPECT_TRUE(usedHealth());
    EXPECT_EQ(classes_.getConsole().getRow(0), "Using auto health");
    EXPECT_EQ(classes_.getConsole().getRow(1), "Auto use health");
    EXPECT_EQ(classes_.getConsole().getRow(2), "hit points: 50.00");
}

TEST_F(CHeroDamageTest, HealthIsntSpentUnlessAPlayersGameSpendsItOnAFatalAttack) {
    carryHealth();
    game_.auto_use_health = 1;
    strike(hero_, 130.0F);
    EXPECT_FALSE(usedHealth()) << "the game's own hero";

    hero_.setControlType(EHeroControlType::kPlayer);
    hero_.setHitPoints(100.0F);
    hero_.passInvincibility(10.0F);
    strike(hero_, 130.0F, EDamageType::kFall);
    EXPECT_FALSE(usedHealth()) << "a fall";

    hero_.setHitPoints(100.0F);
    hero_.passInvincibility(10.0F);
    strike(hero_, 30.0F);
    EXPECT_FALSE(usedHealth()) << "not fatal";

    game_.auto_use_health = 0;
    hero_.passInvincibility(10.0F);
    strike(hero_, 130.0F);
    EXPECT_FALSE(usedHealth()) << "a game that doesn't";
}

// Until the last one stops, but a last cry cuts it off.
TEST_F(CHeroDamageTest, AHeroCriesOutOnceAtATime) {
    expectSound(hero_, "ow.wav");
    EXPECT_CALL(actor_sounds_, isSoundPlaying(0)).WillOnce(Return(false));
    EXPECT_CALL(actor_sounds_, isSoundPlaying(kCry)).WillOnce(Return(true));
    hero_.cryOut("ow.wav");
    hero_.cryOut("ow.wav");
    EXPECT_CALL(actor_sounds_, killSound(kCry)).Times(2);
    expectSound(hero_, "argh.wav");
    hero_.cryOutOver("argh.wav");
    hero_.silenceCry();
}

} // namespace
} // namespace nocturne::core
