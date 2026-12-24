#include "core/charactr/character.h"
#include "core/colonel/colonel.h"
#include "core/hero/herocontroltype.h"
#include "tests/mocks/core/damagefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

constexpr int kHurt = 4;
constexpr int kSecondHurt = 5;
constexpr int kThirdHurt = 6;
constexpr int kDie = 7;
constexpr int kDead = 8;

class CColonelDamageTest : public CDamageFixture {
protected:
    CColonelDamageTest() {
        givenStates(colonel_, {"STAND", "WALK", "RUN", "BACKUP", "DAMAGE1", "DAMAGE2", "DAMAGE3",
                               "DIE", "DEAD"});
    }

    CColonel colonel_{classes_};
};

TEST_F(CColonelDamageTest, ABlowHurtsHim) {
    strike(colonel_, 10.0F);
    EXPECT_EQ(wanted(colonel_), kHurt);
    // Invincible now.
    play(colonel_, 0);
    strike(colonel_, 10.0F);
    EXPECT_EQ(wanted(colonel_), -1);
}

// The original's states for it are of being hurt.
TEST_F(CColonelDamageTest, KilledTheGamesColonelIsOnlyHurt) {
    expectFlies(colonel_, 50, 50.0F);
    strike(colonel_, 200.0F);
    EXPECT_EQ(wanted(colonel_), kSecondHurt);
    for (const int state : {kSecondHurt, kThirdHurt}) {
        play(colonel_, state);
        strike(colonel_, 200.0F);
    }
}

TEST_F(CColonelDamageTest, KilledAPlayersColonelDies) {
    colonel_.setControlType(EHeroControlType::kPlayer);
    expectFlies(colonel_, 50, 50.0F);
    strike(colonel_, 200.0F);
    EXPECT_EQ(wanted(colonel_), kDie);
    for (const int state : {kDie, kDead}) {
        play(colonel_, state);
        strike(colonel_, 200.0F);
    }
}

} // namespace
} // namespace nocturne::core
