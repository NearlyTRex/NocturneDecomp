#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/game/game.h"
#include "core/npc/npc.h"
#include "core/platfrm/platform.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <numbers>
#include <string_view>

namespace nocturne::core {
namespace {

using common::CVector3f;
using ::testing::FieldsAre;
using ::testing::FloatNear;

// A character of no class but its own, so its calls reach CCharacter's.
class CMovingCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;
    using CCharacter::setCollisionCylinder;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

using SSweepResult = CFakeActorSet::SSweepResult;

constexpr float kFrame = 0.1F;
constexpr float kNear = 1e-5F;

// A character at the origin of a set whose ground is at 0, a tenth of a second a frame.
class CCharacterMoveTest : public ::testing::Test {
protected:
    CCharacterMoveTest() {
        classes_.getGame().slamDT(kFrame);
        set().setGround(0.0F, nullptr, {.y = 1.0F});
        character_.updateOrientationMatrix();
    }

    CFakeActorSet &set() {
        return classes_.getSet();
    }

    // It finds its ground, and stands on it there.
    void standAt(const CVector3f &position) {
        character_.setLocation({.position = position});
        static_cast<void>(character_.processCharacter(kFrame));
    }

    [[nodiscard]] const CVector3f &position() const {
        return character_.getLocation().position;
    }

    CTestClasses classes_;
    CMovingCharacter character_{classes_.get()};
};

// Standing on its ground, not moving, it only stops, the set's passing by cleared.
TEST_F(CCharacterMoveTest, ACharacterStandingStillOnItsGroundOnlyStops) {
    standAt({});
    character_.moveAndCollide({});
    EXPECT_TRUE(set().getSweeps().empty());
    EXPECT_EQ(set().getInits(), 1);
    EXPECT_THAT(character_.getVelocity(), FieldsAre(0.0F, 0.0F, 0.0F));
}

// Its cylinder, at its size, is swept along the move: the default's top below its bottom stands
// for half its size above the bottom of a model without a box.
TEST_F(CCharacterMoveTest, ACharactersCylinderIsSweptAlongItsMove) {
    standAt({.x = 1.0F, .z = 2.0F});
    character_.moveAndCollide({.x = 3.0F, .z = 4.0F});
    ASSERT_EQ(set().getSweeps().size(), 1U);
    const CFakeActorSet::SSweep &sweep = set().getSweeps()[0];
    EXPECT_EQ(sweep.start_x, 1.0F);
    EXPECT_EQ(sweep.start_z, 2.0F);
    EXPECT_EQ(sweep.dir_x, 3.0F);
    EXPECT_EQ(sweep.dir_z, 4.0F);
    EXPECT_EQ(sweep.radius, 2.0F);
    EXPECT_EQ(sweep.bottom_y, 2.0F);
    EXPECT_EQ(sweep.top_y, 2.5F);
    EXPECT_THAT(position(), FieldsAre(4.0F, 0.0F, 6.0F));
    EXPECT_EQ(character_.getLastCollisionActor(), nullptr);
    EXPECT_EQ(set().getInits(), 1);
}

// A cylinder given its own top keeps it; the move is turned with the character.
TEST_F(CCharacterMoveTest, ACharacterMovesInItsOwnFrame) {
    standAt({});
    character_.setCollisionCylinder({.radius = 1.0F, .bottom = 0.5F, .top = 3.0F});
    character_.setOrientation({.y = std::numbers::pi_v<float> / 2.0F});
    character_.updateOrientationMatrix();
    character_.moveAndCollide({.z = 1.0F});
    ASSERT_EQ(set().getSweeps().size(), 1U);
    EXPECT_EQ(set().getSweeps()[0].top_y, 3.0F);
    EXPECT_THAT(position(), FieldsAre(FloatNear(1.0F, kNear), 0.0F, FloatNear(0.0F, kNear)));
}

// Met halfway along by a wall facing back along x, it slides along the wall with what is left of
// the move, less a tenth, turned off the wall a little more than it ran into it.
TEST_F(CCharacterMoveTest, ACharacterSlidesAlongWhatItMeets) {
    CTestActor wall(kTestBaseType);
    standAt({});
    set().setSweepResults({{.along = 0.5F, .actor = &wall, .normal = {.x = -1.0F}}});
    character_.moveAndCollide({.x = 2.0F, .z = 2.0F});
    ASSERT_EQ(set().getSweeps().size(), 2U);
    EXPECT_FLOAT_EQ(set().getSweeps()[1].dir_x, -0.16F);
    EXPECT_FLOAT_EQ(set().getSweeps()[1].dir_z, 0.8F);
    EXPECT_FLOAT_EQ(position().x, 0.84F);
    EXPECT_FLOAT_EQ(position().z, 1.8F);
    EXPECT_EQ(character_.getLastCollisionActor(), &wall);
}

// Something met it moves away from, or met with no way across the floor, stops the move there.
TEST_F(CCharacterMoveTest, ACharacterStopsWhereNothingTurnsItsMove) {
    for (const CVector3f &normal : {CVector3f{.x = 1.0F}, CVector3f{.y = 1.0F}}) {
        CTestClasses classes;
        classes.getGame().slamDT(kFrame);
        classes.getSet().setGround(0.0F, nullptr, {.y = 1.0F});
        CMovingCharacter character(classes.get());
        character.updateOrientationMatrix();
        classes.getSet().setSweepResults({{.along = 0.5F, .normal = normal}});
        character.moveAndCollide({.x = 2.0F});
        EXPECT_EQ(classes.getSet().getSweeps().size(), 1U);
        EXPECT_FLOAT_EQ(character.getLocation().position.x, 1.0F);
    }
}

// The first actor met is kept, however many tries the move takes, and it tries no more than
// three.
TEST_F(CCharacterMoveTest, ACharacterTriesAMoveThreeTimesAndKeepsTheFirstActorMet) {
    CTestActor first(kTestBaseType);
    CTestActor second(kTestBaseType);
    standAt({});
    set().setSweepResults({{.along = 0.1F, .actor = &first, .normal = {.x = -1.0F}},
                           {.along = 0.1F, .actor = &second, .normal = {.z = -1.0F}},
                           {.along = 0.1F, .actor = &second, .normal = {.x = -1.0F}}});
    character_.moveAndCollide({.x = 2.0F, .z = 2.0F});
    EXPECT_EQ(set().getSweeps().size(), 3U);
    EXPECT_EQ(character_.getLastCollisionActor(), &first);
}

// Starting within something, it is pushed out past the overlap, and its ground found again.
TEST_F(CCharacterMoveTest, ACharacterStartingWithinSomethingIsPushedOut) {
    standAt({});
    const SSweepResult within{.along = -0.5F, .normal = {.x = 1.0F}};
    set().setSweepResults({within, within, within});
    const std::size_t probes = set().getGroundProbes().size();
    character_.moveAndCollide({.x = 2.0F});
    EXPECT_FLOAT_EQ(position().x, 1.53F);
    EXPECT_EQ(set().getGroundProbes().size(), probes + 1);
}

// Falling, it falls the whole fall above its ground; below it, it lands on it; how fast it fell
// is its velocity.
TEST_F(CCharacterMoveTest, ACharacterFallsOntoItsGround) {
    set().setGround(-5.0F, nullptr, {.y = 1.0F});
    character_.moveAndCollide({.y = -1.0F});
    EXPECT_EQ(position().y, -1.0F);
    EXPECT_FLOAT_EQ(character_.getVelocity().y, -10.0F);
    set().setGround(-1.5F, nullptr, {.y = 1.0F});
    character_.moveAndCollide({.y = -1.0F});
    EXPECT_EQ(position().y, -1.5F);
    EXPECT_FLOAT_EQ(character_.getVelocity().y, -5.0F);
}

// On its ground, it is held on it within half a unit above it, and put up on ground that rises
// under it.
TEST_F(CCharacterMoveTest, ACharacterOnItsGroundStaysOnIt) {
    standAt({});
    character_.moveAndCollide({.y = 0.3F});
    EXPECT_EQ(position().y, 0.0F);
    EXPECT_EQ(character_.getVelocity().y, 0.0F);
    set().setGround(1.0F, nullptr, {.y = 1.0F});
    character_.moveAndCollide({.x = 1.0F});
    EXPECT_EQ(position().y, 1.0F);
    EXPECT_EQ(character_.getVelocity().y, 0.0F);
}

// On a platform, it is carried and turned by the platform's move, which is then taken.
TEST_F(CCharacterMoveTest, ACharacterOnAPlatformIsCarriedByIt) {
    CPlatform platform{classes_.get()};
    set().setGround(0.0F, &platform, {.y = 1.0F});
    standAt({});
    character_.setPlatformDeltas({.x = 1.0F, .y = 2.0F, .z = 3.0F}, {.y = 0.5F});
    character_.moveAndCollide({});
    ASSERT_EQ(set().getSweeps().size(), 1U);
    EXPECT_EQ(set().getSweeps()[0].dir_x, 1.0F);
    EXPECT_EQ(set().getSweeps()[0].dir_z, 3.0F);
    EXPECT_EQ(character_.getOrientation().y, 0.5F);
    EXPECT_THAT(character_.getPlatformPositionDelta(), FieldsAre(0.0F, 0.0F, 0.0F));
    EXPECT_TRUE(character_.needsPhysicsUpdate());
}

// Above its ground, or off it as it last found, it still needs moving.
TEST_F(CCharacterMoveTest, ACharacterOffItsGroundNeedsMoving) {
    standAt({.y = 0.005F});
    EXPECT_TRUE(character_.needsPhysicsUpdate());
    standAt({.y = 3.0F});
    EXPECT_TRUE(character_.needsPhysicsUpdate());
    character_.setLocation({});
    EXPECT_TRUE(character_.needsPhysicsUpdate());
}

// The turn gathered over the frame is taken, and the frame's move turns with the character.
TEST_F(CCharacterMoveTest, TheTurnGatheredIsTakenAndTheMoveTurnsWithIt) {
    character_.setTurnAngleAccumulator(std::numbers::pi_v<float> / 2.0F);
    character_.setPositionDelta({.x = 1.0F});
    character_.preProcess();
    EXPECT_FLOAT_EQ(character_.getOrientation().y, std::numbers::pi_v<float> / 2.0F);
    EXPECT_EQ(character_.getTurnAngleAccumulator(), 0.0F);
    EXPECT_NEAR(character_.getPositionDelta().x, 0.0F, kNear);
    EXPECT_NEAR(std::abs(character_.getPositionDelta().z), 1.0F, kNear);
}

// Processing takes the frame's move and turn, and placing it stops it.
TEST_F(CCharacterMoveTest, ProcessingTakesTheFramesMoveAndPlacingStopsIt) {
    standAt({});
    character_.moveAndCollide({.y = 2.0F});
    EXPECT_NE(character_.getVelocity().y, 0.0F);
    character_.setPositionDelta({.x = 1.0F});
    character_.setTurnAngleAccumulator(1.0F);
    static_cast<void>(character_.processCharacter(kFrame));
    EXPECT_THAT(character_.getPositionDelta(), FieldsAre(0.0F, 0.0F, 0.0F));
    EXPECT_EQ(character_.getTurnAngleAccumulator(), 0.0F);
    CVector3f place;
    CVector3f turn;
    character_.setPositionAndOrientation(&place, &turn);
    EXPECT_THAT(character_.getVelocity(), FieldsAre(0.0F, 0.0F, 0.0F));
}

// A modelled character standing, walking, through everything and dead, with its left foot but
// not its right.
class CCharacterMotionTest : public CCharacterModelFixture {
protected:
    static constexpr auto kMotions =
        std::to_array<std::string_view>({"stand", "walk", "walk_NOCOLLISION", "Dead"});
    static constexpr std::array<std::string_view, 1> kLeftFoot = {"Bip01 L Foot"};

    CCharacterMotionTest() {
        givenCharacterModel("priest.dfm", kLeftFoot, kOnePart, "", kMotions);
        character_.setup();
        character_.updateOrientationMatrix();
        game_parts_.getGame().slamDT(kFrame);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
    }

    void play(std::string_view motion) {
        character_.getModel().jumpToMotionByName(motion, 0.0F);
    }

    CNPC character_{classes_};
};

// Standing on its ground, it needs no moving until it walks.
TEST_F(CCharacterMotionTest, AStandingCharacterIsStillAndAWalkingOneIsInMotion) {
    static_cast<void>(character_.processCharacter(kFrame));
    play("stand");
    EXPECT_EQ(character_.isInMotion(), 0);
    EXPECT_FALSE(character_.needsPhysicsUpdate());
    play("walk");
    EXPECT_EQ(character_.isInMotion(), 1);
    EXPECT_TRUE(character_.needsPhysicsUpdate());
}

// A model with no stand is always in motion.
class CCharacterWithoutAStandTest : public CCharacterModelFixture {
protected:
    static constexpr std::array<std::string_view, 1> kWalk = {"walk"};

    CCharacterWithoutAStandTest() {
        givenCharacterModel("priest.dfm", {}, kOnePart, "", kWalk);
        character_.setup();
    }

    CNPC character_{classes_};
};

TEST_F(CCharacterWithoutAStandTest, ACharacterWithoutAStandIsInMotion) {
    EXPECT_EQ(character_.isInMotion(), 1);
}

TEST_F(CCharacterMotionTest, ADeadCharacterIsStill) {
    play("Dead");
    EXPECT_EQ(character_.isInMotion(), 0);
}

// A motion letting it pass through everything moves it nowhere, and stops it.
TEST_F(CCharacterMotionTest, AMotionThroughEverythingMovesItNowhere) {
    play("walk_NOCOLLISION");
    character_.setLocation({.position = {.y = 3.0F}});
    character_.moveAndCollide({.x = 1.0F});
    EXPECT_TRUE(actor_set_.getSweeps().empty());
    EXPECT_EQ(character_.getLocation().position.x, 0.0F);
    EXPECT_THAT(character_.getVelocity(), FieldsAre(0.0F, 0.0F, 0.0F));
    play("walk");
    character_.moveAndCollide({.x = 1.0F});
    EXPECT_EQ(actor_set_.getSweeps().size(), 1U);
}

// Signals but a foot's, and a foot's off the ground, come back as they came; a foot's the model
// lacks gives back its bone's absence.
TEST_F(CCharacterMotionTest, OnlyAFootLandingOnTheGroundSteps) {
    EXPECT_EQ(character_.processMotion(2), 2);
    character_.setLocation({.position = {.y = 3.0F}});
    static_cast<void>(character_.processCharacter(kFrame));
    EXPECT_EQ(character_.processMotion(1), 1);
    EXPECT_EQ(character_.processMotion(37), 37);
    character_.setLocation({});
    CVector3f place;
    CVector3f turn;
    character_.setPositionAndOrientation(&place, &turn);
    static_cast<void>(character_.processCharacter(kFrame));
    ASSERT_TRUE(character_.isOnGround());
    EXPECT_EQ(character_.processMotion(7), -1);
    EXPECT_EQ(character_.processMotion(37), -1);
}

// The step's handle is given back, louder running.
TEST_F(CCharacterMotionTest, AFootLandingStepsLouderRunning) {
    static_cast<void>(character_.processCharacter(kFrame));
    ASSERT_TRUE(character_.isOnGround());
    EXPECT_CALL(actor_sounds_,
                playActorSound(&character_, std::string_view("footstep-str-!-df-?.wav @ 1.000000"),
                               ::testing::_))
        .WillOnce(::testing::Return(5U));
    EXPECT_CALL(actor_sounds_,
                playActorSound(&character_, std::string_view("footstep-str-!-df-?.wav @ 1.700000"),
                               ::testing::_))
        .WillOnce(::testing::Return(6U));
    EXPECT_EQ(character_.processMotion(1), 5);
    EXPECT_EQ(character_.processMotion(31), 6);
}

} // namespace
} // namespace nocturne::core
