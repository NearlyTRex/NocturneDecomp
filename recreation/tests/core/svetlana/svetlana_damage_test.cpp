#include "core/charactr/character.h"
#include "core/hero/herocontroltype.h"
#include "core/svetlana/svetlana.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

constexpr int kHurt = 4;
constexpr int kDying = 8;
constexpr int kDead = 9;
constexpr int kHurtFighting = 11;

class CSvetlanaDamageTest : public CDamageFixture {
protected:
    CSvetlanaDamageTest() {
        givenStates(svetlana_, kHurtFighting + 1);
    }

    CSvetlana svetlana_{classes_};
};

TEST_F(CSvetlanaDamageTest, ABlowHurtsHerAndSheCriesOut) {
    expectSound(svetlana_, "svet-hurt?.wav");
    strike(svetlana_, 10.0F);
    EXPECT_EQ(wanted(svetlana_), kHurt);
    // Invincible now.
    play(svetlana_, 0);
    strike(svetlana_, 10.0F);
    EXPECT_EQ(wanted(svetlana_), -1);
}

TEST_F(CSvetlanaDamageTest, ABlowHurtsHerInHerStanceWithHerBladesDrawn) {
    svetlana_.drawWeapon(1);
    strike(svetlana_, 10.0F);
    EXPECT_EQ(wanted(svetlana_), kHurtFighting);
}

TEST_F(CSvetlanaDamageTest, SheDiesOnce) {
    expectSound(svetlana_, "svet-die.wav");
    expectFlies(svetlana_, 50, 50.0F);
    strike(svetlana_, 200.0F);
    EXPECT_EQ(wanted(svetlana_), kDying);
    for (const int state : {kDying, kDead}) {
        play(svetlana_, state);
        strike(svetlana_, 200.0F);
    }
}

using CSvetlanaGrabTest = CDamageFixture;

TEST_F(CSvetlanaGrabTest, OnlyAPlayersSvetlanaIsHeld) {
    CSvetlana svetlana(classes_);
    CTestActor grabber{kTestBaseType};
    givenStates(svetlana, {"STAND", "GETGRABBED"});
    EXPECT_EQ(svetlana.getGrabbed(&grabber, CCharacter::kOrdinaryGrab), 0);
    EXPECT_EQ(svetlana.getGrabber(), nullptr);
    svetlana.setControlType(EHeroControlType::kPlayer);
    EXPECT_EQ(svetlana.getGrabbed(&grabber, CCharacter::kOrdinaryGrab), 1);
    EXPECT_EQ(svetlana.getGrabber(), &grabber);
}

} // namespace
} // namespace nocturne::core
