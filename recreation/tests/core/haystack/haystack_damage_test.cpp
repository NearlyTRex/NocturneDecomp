#include "core/charactr/character.h"
#include "core/haystack/haystack.h"
#include "tests/mocks/core/damagefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

constexpr int kHurt = 4;
constexpr int kDying = 8;
constexpr int kDead = 9;
constexpr int kHurtFighting = 11;

class CHaystackDamageTest : public CDamageFixture {
protected:
    CHaystackDamageTest() {
        givenStates(haystack_, kHurtFighting + 1);
    }

    CHaystack haystack_{classes_};
};

TEST_F(CHaystackDamageTest, ABlowHurtsHim) {
    strike(haystack_, 10.0F);
    EXPECT_EQ(wanted(haystack_), kHurt);
    // Invincible now.
    play(haystack_, 0);
    strike(haystack_, 10.0F);
    EXPECT_EQ(wanted(haystack_), -1);
}

TEST_F(CHaystackDamageTest, ABlowHurtsHimInHisStanceWithHisFistsRaised) {
    haystack_.drawWeapon(1);
    strike(haystack_, 10.0F);
    EXPECT_EQ(wanted(haystack_), kHurtFighting);
}

TEST_F(CHaystackDamageTest, HeDiesOnce) {
    expectFlies(haystack_, 50, 50.0F);
    strike(haystack_, 200.0F);
    EXPECT_EQ(wanted(haystack_), kDying);
    for (const int state : {kDying, kDead}) {
        play(haystack_, state);
        strike(haystack_, 200.0F);
    }
}

} // namespace
} // namespace nocturne::core
