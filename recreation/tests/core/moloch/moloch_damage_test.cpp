#include "core/charactr/character.h"
#include "core/charactr/damagetype.h"
#include "core/game/game.h"
#include "core/hero/herocontroltype.h"
#include "core/moloch/moloch.h"
#include "tests/mocks/core/damagefixture.h"

#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

class CMolochDamageTest : public CDamageFixture {
protected:
    CMoloch moloch_{classes_};
};

TEST_F(CMolochDamageTest, TheGamesMolochIsntHurt) {
    EXPECT_EQ(strike(moloch_, 10.0F).damage_amount, 10.0F);
    EXPECT_EQ(moloch_.getHitPoints(), 100.0F);
}

TEST_F(CMolochDamageTest, APlayersMolochIsHurtThenInvincible) {
    moloch_.setControlType(EHeroControlType::kPlayer);
    strike(moloch_, 10.0F);
    EXPECT_EQ(moloch_.getHitPoints(), 90.0F);
    EXPECT_EQ(strike(moloch_, 10.0F).damage_amount, 0.0F);
    EXPECT_EQ(moloch_.getHitPoints(), 90.0F);
}

TEST_F(CMolochDamageTest, TheScriptCanSpareAPlayersMoloch) {
    moloch_.setControlType(EHeroControlType::kPlayer);
    game_parts_.getGame().allow_damage = false;
    EXPECT_EQ(strike(moloch_, 10.0F).damage_amount, 0.0F);
    EXPECT_EQ(moloch_.getHitPoints(), 100.0F);
}

TEST_F(CMolochDamageTest, NothingKillsOrDestroysAPlayersMoloch) {
    for (const EDamageType type : {EDamageType::kExplode, EDamageType::kFallApart,
                                   EDamageType::kShatter, EDamageType::kChopped}) {
        CMoloch moloch{classes_};
        moloch.setControlType(EHeroControlType::kPlayer);
        EXPECT_EQ(strike(moloch, 9999.0F, type).damage_type, EDamageType::kGeneric);
        EXPECT_EQ(moloch.getHitPoints(), 1.0F);
    }
}

} // namespace
} // namespace nocturne::core
