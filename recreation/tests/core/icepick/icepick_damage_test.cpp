#include "core/charactr/character.h"
#include "core/icepick/icepick.h"
#include "tests/mocks/core/damagefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

constexpr int kHurt = 4;
constexpr int kDying = 8;
constexpr int kDead = 9;

class CIcePickDamageTest : public CDamageFixture {
protected:
    CIcePickDamageTest() {
        givenStates(icepick_, kDead + 1);
    }

    CIcePick icepick_{classes_};
};

TEST_F(CIcePickDamageTest, ABlowHurtsHimAndHeCriesOut) {
    expectSound(icepick_, "icepick_injured??.wav");
    strike(icepick_, 10.0F);
    EXPECT_EQ(wanted(icepick_), kHurt);
    // Invincible now.
    play(icepick_, 0);
    strike(icepick_, 10.0F);
    EXPECT_EQ(wanted(icepick_), -1);
}

TEST_F(CIcePickDamageTest, HeDiesOnce) {
    expectSound(icepick_, "icepick_die01.wav");
    expectFlies(icepick_, 50, 50.0F);
    strike(icepick_, 200.0F);
    EXPECT_EQ(wanted(icepick_), kDying);
    for (const int state : {kDying, kDead}) {
        play(icepick_, state);
        strike(icepick_, 200.0F);
    }
}

} // namespace
} // namespace nocturne::core
