#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/npc/npc.h"
#include "tests/mocks/core/damagefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <set>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

// An NPC held by whatever the test says.
class CHeldNPC : public CNPC {
public:
    using CNPC::CNPC;

    CDemonActor *getGrabber() override {
        return grabber;
    }

    CDemonActor *grabber = nullptr;
};

constexpr CDemonActorType kOtherNPCType = makeActorType("COtherNPC", &CNPC::kType, nullptr, 1);

// Of a class of its own.
class COtherNPC : public CNPC {
public:
    using CNPC::CNPC;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kOtherNPCType;
    }
};

class CNPCDamageTest : public CDamageFixture {
protected:
    CHeldNPC npc_{classes_};
};

// The first there is, of being hurt, damaged or shot.
TEST_F(CNPCDamageTest, ABlowHurtsIt) {
    givenStates(npc_, {"STAND", "SHOT", "DAMAGE", "HURT"});
    strike(npc_, 10.0F);
    EXPECT_EQ(npc_.getHitPoints(), 90.0F);
    EXPECT_EQ(wanted(npc_), 3);
}

TEST_F(CNPCDamageTest, WithNoMotionOfBeingHurtItIsDamaged) {
    givenStates(npc_, {"STAND", "SHOT", "DAMAGE"});
    strike(npc_, 10.0F);
    EXPECT_EQ(wanted(npc_), 2);
}

TEST_F(CNPCDamageTest, WithNeitherItIsShot) {
    givenStates(npc_, {"STAND", "SHOT"});
    strike(npc_, 10.0F);
    EXPECT_EQ(wanted(npc_), 1);
}

TEST_F(CNPCDamageTest, WithNoMotionForItABlowMovesItNot) {
    givenStates(npc_, {"STAND", "WALK"});
    strike(npc_, 10.0F);
    EXPECT_EQ(wanted(npc_), -1);
}

TEST_F(CNPCDamageTest, HeldOrUnharmedItMovesNot) {
    givenStates(npc_, {"STAND", "HURT"});
    strike(npc_, 0.0F);
    EXPECT_EQ(wanted(npc_), -1);
    npc_.grabber = &npc_;
    strike(npc_, 10.0F);
    EXPECT_EQ(wanted(npc_), -1);
}

// Of the numbered ones up to the first missing, any.
TEST_F(CNPCDamageTest, KilledItDiesOneOfItsWays) {
    constexpr int kDeaths = 40;
    givenStates(npc_, {"STAND", "DIE", "DIE_1", "DIE_2", "DIE_4"});
    expectFlies(npc_, 50, 25.0F, kDeaths);
    std::set<int> ways;
    for (int death = 0; death < kDeaths; ++death) {
        play(npc_, 0);
        strike(npc_, 200.0F);
        ways.insert(wanted(npc_));
    }
    EXPECT_EQ(npc_.getHitPoints(), 0.0F);
    EXPECT_THAT(ways, ::testing::ElementsAre(2, 3));
}

TEST_F(CNPCDamageTest, AClassOfItsOwnTakesItsHarmItself) {
    COtherNPC other{classes_};
    strike(other, 10.0F);
    EXPECT_EQ(other.getHitPoints(), 100.0F);
}

} // namespace
} // namespace nocturne::core
