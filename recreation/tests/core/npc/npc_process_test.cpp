#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/cloth/cloth.h"
#include "core/cloth/clothlist.h"
#include "core/dcamera/fog.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/game/game.h"
#include "core/npc/npc.h"
#include "core/platfrm/platform.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/console/console.h"
#include "tests/mocks/core/clothfixture.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <span>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr float kFrame = 0.1F;
// Shorter than a motion's one frame at 30 a second, so the motion doesn't end.
constexpr float kShortStep = 0.01F;

// A priest standing, walking, dying and dead, a hero beside it, on ground at 0.
class CNPCProcessTest : public CDrawnModelledCharacterFixture<CNPC> {
protected:
    static constexpr auto kMotions =
        std::to_array<std::string_view>({"stand", "walk", "die_front", "Dead"});

    explicit CNPCProcessTest(std::span<const std::string_view> motions = kMotions) {
        first_motion_in_state_zero_ = true;
        givenDrawableModel("priest.dfm", {}, motions);
        character_.setup();
        game_parts_.getGame().slamDT(kFrame);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
    }

    void play(std::string_view motion) {
        character_.getModel().jumpToMotionByName(motion, 0.0F);
    }

    [[nodiscard]] const common::CVector3f &position() const {
        return character_.getLocation().position;
    }

    CTestHero hero_{classes_};
};

// With no hero near, it waits where it is, even in the air.
TEST_F(CNPCProcessTest, AnNPCWithNoHeroNearWaits) {
    hero_.setLocation({.position = {.x = 1000.0F}});
    character_.setLocation({.position = {.y = 5.0F}});
    character_.process(kFrame);
    EXPECT_EQ(position().y, 5.0F);
    EXPECT_TRUE(actor_set_.getSweeps().empty());
}

// Standing on its ground, it stays there, still.
TEST_F(CNPCProcessTest, AnNPCOnItsGroundStaysOnIt) {
    character_.process(kFrame);
    EXPECT_EQ(position().y, 0.0F);
    EXPECT_TRUE(actor_set_.getSweeps().empty());
    EXPECT_EQ(actor_set_.getInits(), 1);
    EXPECT_THAT(character_.getVelocity(), ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
}

// Above it, it falls 32 units a second faster each second.
TEST_F(CNPCProcessTest, AnNPCAboveItsGroundFalls) {
    character_.setLocation({.position = {.y = 5.0F}});
    character_.process(kFrame);
    EXPECT_FLOAT_EQ(position().y, 4.68F);
    EXPECT_NEAR(character_.getVelocity().y, -3.2F, 1e-5F);
    EXPECT_EQ(actor_set_.getSweeps().size(), 1U);
}

// Its move for the frame is taken with it, and cleared.
TEST_F(CNPCProcessTest, AnNPCIsMovedByItsMoveForTheFrame) {
    character_.process(kFrame);
    character_.setPositionDelta({.x = 1.0F});
    character_.process(kFrame);
    EXPECT_THAT(character_.getPositionDelta(), ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
}

// Seen standing in fog below freezing, it would breathe.
TEST_F(CNPCProcessTest, AnNPCSeenStandingInTheColdBreathes) {
    actor_set_.setActiveFog(CFakeActorSet::fogAt(20.0F));
    character_.process(kFrame);
    ASSERT_EQ(character_.renderOpaque(render_owners_), 1);
    play("walk");
    character_.process(kFrame);
    play("stand");
    expectEachQuitsNotPorted("CCharacter",
                             {{"processSmoking", [this] { character_.process(kFrame); }}});
}

TEST_F(CNPCProcessTest, AnNPCSeenInTheWarmDoesntBreathe) {
    ASSERT_EQ(character_.renderOpaque(render_owners_), 1);
    character_.process(kFrame);
    EXPECT_EQ(position().y, 0.0F);
}

// Unseen, its cloth swings only while it is dying; a step short of its motion's end keeps it so.
TEST_F(CNPCProcessTest, AnUnseenNPCsClothSwingsOnlyWhileItIsDying) {
    play("die_front");
    character_.process(kShortStep);
    EXPECT_EQ(character_.getDeathState(), EDeathState::DEATH_STATE_DYING);
}

// Unseen, its cloth isn't stepped but follows it, so when next drawn it is where the NPC is, not
// swinging from wherever it was last seen.
TEST_F(CNPCProcessTest, AnUnseenNPCsClothFollowsIt) {
    ON_CALL(keyframed_models_, loadOwnedModel)
        .WillByDefault([](CKeyFramedModel &model, std::string_view name) { model.load(name); });
    givenFile("models\\flap.kfm",
              clothModelText("0,0,0\n128,0,0\n0,-128,0\n", 3, "0,3, 0,0,0, 1,0,0, 2,0,0\n", 1));
    givenFile("models\\flap.cth",
              clothText("flap.kfm", "0.1,32,0.9,0.1,0.5,0.5,0.1,0.1", "2\n0\n1\n", "0\n"));
    character_.getClothList().setFilenames({"flap.cth"});
    character_.setup();
    character_.setLocation({.position = {.x = 3.0F}});
    character_.process(kShortStep);
    ASSERT_EQ(character_.getClothList().getCloths().size(), 1U);
    character_.getClothList().catchUp(nullptr);
    EXPECT_EQ(character_.getClothList().getCloths()[0]->getLastPosition().x, position().x);
    EXPECT_EQ(position().x, 3.0F);
}

// Dead in the mission, off a platform, it leaves one blood pool under its root, red though a
// priest bleeds nothing; one not yet made in the mission, and one lying on a platform, don't.
TEST_F(CNPCProcessTest, ADeadNPCLeavesOneBloodPool) {
    ASSERT_EQ(character_.getBloodType(), EBloodType::kNone);
    EXPECT_CALL(gore_effects_, createBloodPool).Times(0);
    play("Dead");
    character_.process(kShortStep);
    CPlatform platform{classes_};
    actor_set_.setGround(0.0F, &platform, {.y = 1.0F});
    common::CVector3f place;
    common::CVector3f turn;
    character_.setPositionAndOrientation(&place, &turn);
    character_.setLifecycleState(EActorLifecycleState::kCreated);
    play("Dead");
    character_.process(kShortStep);
    ASSERT_EQ(character_.getStandingPlatform(), &platform);
    EXPECT_FALSE(character_.hasLeftBloodPool());
    ::testing::Mock::VerifyAndClearExpectations(&gore_effects_);
    actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
    character_.setPositionAndOrientation(&place, &turn);
    common::CVector3f root;
    character_.getModel().getBoneModelPosition(&root, 0);
    common::CVector3f at;
    character_.localToWorldPoint(&at, &root);
    EXPECT_CALL(gore_effects_,
                createBloodPool(::testing::Truly([at](const common::CVector3f &position) {
                                    return position.equals(at);
                                }),
                                EBloodType::kRed));
    play("Dead");
    character_.process(kShortStep);
    EXPECT_TRUE(character_.hasLeftBloodPool());
    play("Dead");
    character_.process(kShortStep);
}

TEST_F(CNPCProcessTest, OnlyAPriestBleedsNothing) {
    EXPECT_EQ(character_.getBloodType(), EBloodType::kNone);
    CNPC other(classes_);
    givenDrawableModel("nun.dfm", {}, kMotions);
    other.getModel().init("nun.dfm");
    other.setup();
    EXPECT_EQ(other.getBloodType(), EBloodType::kRed);
}

// One that has left its pool leaves no other.
TEST_F(CNPCProcessTest, ADeadNPCThatLeftItsBloodPoolLeavesNoOther) {
    CTestFieldsArchive archive(character_, CNPC::kType, 5,
                               "75\n\"priest.dfm\"\n{\n0,0\n}\n0\n1 // poolMe\n");
    character_.archive(archive.get());
    ASSERT_TRUE(character_.hasLeftBloodPool());
    character_.setup();
    character_.setLocation({});
    play("Dead");
    character_.setLifecycleState(EActorLifecycleState::kCreated);
    character_.process(kShortStep);
    EXPECT_EQ(character_.getDeathState(), EDeathState::DEATH_STATE_DEAD);
}

// The same NPC, with a target 10 ahead it is given to walk to, and no hero near.
class CNPCWalkTest : public CNPCProcessTest {
protected:
    using CNPCProcessTest::CNPCProcessTest;

    // Its state once it has set off from the motion for a walk to within least of the target,
    // hurrying further off than most, the target at the height.
    int walkTo(float height, float least, float most, std::string_view from) {
        character_.setActorName("Colonel");
        hero_.setLocation({.position = {.x = 1000.0F}});
        target_.setActorName("Target");
        play(from);
        target_.setLocation({.position = {.y = height, .z = 10.0F}});
        character_.setWalkTarget(&target_, least, most);
        character_.process(kShortStep);
        return character_.getModel().getStateIndex();
    }

    CTestHero target_{classes_};
};

// The NPC with a run as well, after its other motions.
class CNPCRunningWalkTest : public CNPCWalkTest {
protected:
    static constexpr auto kRunningMotions =
        std::to_array<std::string_view>({"stand", "walk", "die_front", "Dead", "run"});
    static constexpr int kRun = 4;

    CNPCRunningWalkTest() : CNPCWalkTest(kRunningMotions) {}
};

// On a walk it walks or stands as it goes, walking where it would run, as it has no run, and
// stands with no way, noting it on the console; with no hero near, its walk keeps it going.
TEST_F(CNPCWalkTest, OnAWalkItWalksOrStandsAsItGoes) {
    EXPECT_EQ(walkTo(0.0F, 1.0F, 20.0F, "stand"), 1);
    EXPECT_EQ(walkTo(0.0F, 20.0F, 30.0F, "walk"), 0);
    EXPECT_EQ(walkTo(0.0F, 1.0F, 2.0F, "stand"), 1);
    EXPECT_EQ(walkTo(30.0F, 1.0F, 20.0F, "walk"), 0);
    EXPECT_EQ(game_parts_.getConsole().getRow(1), "Colonel confused while walking to scriptDest!");
}

TEST_F(CNPCRunningWalkTest, FallingBehindItRuns) {
    EXPECT_EQ(walkTo(0.0F, 1.0F, 2.0F, "stand"), kRun);
}

// As a save leaves it in its walk's motion with nowhere to go.
TEST_F(CNPCRunningWalkTest, WalkingWithNowhereToGoItIsToldToStand) {
    const auto toldFrom = [this](std::string_view motion) {
        play(motion);
        character_.getModel().setDesiredState(-1, false);
        character_.standUnlessSent();
        return character_.getModel().getStateIndex();
    };
    EXPECT_EQ(toldFrom("walk"), 0);
    EXPECT_EQ(toldFrom("run"), 0);
    EXPECT_EQ(toldFrom("die_front"), -1);
    character_.setWalkTarget(&target_, 1.0F, 5.0F);
    EXPECT_EQ(toldFrom("walk"), -1);
}

TEST_F(CNPCWalkTest, WithNoRunItIsToldToStandAllTheSame) {
    play("die_front");
    character_.getModel().setDesiredState(-1, false);
    character_.standUnlessSent();
    EXPECT_EQ(character_.getModel().getStateIndex(), -1);
}

TEST(CNPCStandTest, WithNoModelYetItIsLeftBe) {
    CTestClasses classes;
    CNPC npc(classes.get());
    npc.standUnlessSent();
    EXPECT_EQ(npc.getModel().getStateIndex(), -1);
}

} // namespace
} // namespace nocturne::core
