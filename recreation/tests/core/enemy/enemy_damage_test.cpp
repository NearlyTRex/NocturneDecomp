#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testhero.h"

#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

// A hero held by whatever the test says until let go.
class CHeldHero : public CTestHero {
public:
    using CTestHero::CTestHero;

    CDemonActor *getGrabber() override {
        return grabber;
    }

    void releaseFromGrab() override {
        grabber = nullptr;
    }

    CDemonActor *grabber = nullptr;
};

class CEnemyDamageTest : public CDamageFixture {
protected:
    CEnemyDamageTest() {
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
    }

    void strikeWith(CDemonActor *attacker, CDemonActor *wielder, float amount = 10.0F) {
        SDamageInfo damage;
        damage.damage_amount = amount;
        damage.attacker = attacker;
        damage.wielder = wielder;
        enemy_.processDamage(&damage);
    }

    CTestEnemy enemy_{classes_};
    CHeldHero hero_{classes_};
    CHeldHero other_{classes_};
    CTestActor crate_{kTestBaseType};
};

// Whoever deals the blow, or else what strikes it.
TEST_F(CEnemyDamageTest, AHurtEnemyTurnsOnWhoeverHurtIt) {
    strikeWith(&other_, &hero_);
    EXPECT_EQ(enemy_.getVictim(), &hero_);
    strikeWith(&other_, &crate_);
    EXPECT_EQ(enemy_.getVictim(), &other_);
    strikeWith(&crate_, nullptr);
    EXPECT_EQ(enemy_.getVictim(), &other_);
}

// Though the other stands beside it, for 15 seconds.
TEST_F(CEnemyDamageTest, AHurtEnemyLooksForNoOtherVictimForAWhile) {
    actor_set_.setCharacters({&other_});
    strikeWith(nullptr, &hero_);
    EXPECT_TRUE(enemy_.isInCombat());
    enemy_.updateVictim(14.0F);
    EXPECT_EQ(enemy_.getVictim(), &hero_);
    EXPECT_TRUE(enemy_.isInCombat());
    enemy_.updateVictim(1.5F);
    EXPECT_EQ(enemy_.getVictim(), &other_);
    EXPECT_FALSE(enemy_.isInCombat());
}

TEST_F(CEnemyDamageTest, ABlowThatDoesNoHarmTurnsItOnNoOne) {
    strikeWith(&hero_, &hero_, 0.0F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
}

TEST_F(CEnemyDamageTest, AHurtEnemyLetsGoOfItsVictim) {
    strikeWith(nullptr, &hero_);
    hero_.grabber = &enemy_;
    strikeWith(nullptr, nullptr);
    EXPECT_EQ(hero_.grabber, nullptr);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    EXPECT_EQ(enemy_.getLocation().position.z, 0.0F);
}

TEST_F(CEnemyDamageTest, LettingGoAnEnemyWithItsModelStepsBack) {
    givenStates(enemy_, 1);
    enemy_.updateOrientationMatrix();
    strikeWith(nullptr, &hero_);
    hero_.grabber = &enemy_;
    enemy_.releaseVictim();
    EXPECT_NEAR(enemy_.getLocation().position.z, -0.001F, 1e-6F);
}

TEST_F(CEnemyDamageTest, AVictimSomethingElseHoldsIsKept) {
    strikeWith(nullptr, &hero_);
    hero_.grabber = &other_;
    enemy_.releaseVictim();
    EXPECT_EQ(hero_.grabber, &other_);
    EXPECT_EQ(enemy_.getVictim(), &hero_);
}

TEST_F(CEnemyDamageTest, OnlyItsOwnVictimIsLost) {
    strikeWith(nullptr, &hero_);
    hero_.grabber = &enemy_;
    enemy_.onVictimLost(&other_);
    EXPECT_EQ(enemy_.getVictim(), &hero_);
    enemy_.onVictimLost(&hero_);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
}

} // namespace
} // namespace nocturne::core
