#include "core/charactr/character.h"
#include "core/scat/scat.h"
#include "tests/mocks/core/damagefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

constexpr int kDying = 4;
constexpr int kDead = 5;
constexpr int kHurt = 12;

class CScatDamageTest : public CDamageFixture {
protected:
    CScatDamageTest() {
        givenStates(scat_, kHurt + 1);
    }

    CScat scat_{classes_};
};

TEST_F(CScatDamageTest, ABlowHurtsHimAndHeCriesOut) {
    expectSound(scat_, "scat-hurt-?.wav");
    strike(scat_, 10.0F);
    EXPECT_EQ(wanted(scat_), kHurt);
    // Invincible now.
    play(scat_, 0);
    strike(scat_, 10.0F);
    EXPECT_EQ(wanted(scat_), -1);
}

TEST_F(CScatDamageTest, HeDiesOnceButCriesOutAtEachBlow) {
    expectSound(scat_, "scat-die-?.wav", 3);
    expectFlies(scat_, 50, 50.0F);
    strike(scat_, 200.0F);
    EXPECT_EQ(wanted(scat_), kDying);
    for (const int state : {kDying, kDead}) {
        play(scat_, state);
        strike(scat_, 200.0F);
    }
}

} // namespace
} // namespace nocturne::core
