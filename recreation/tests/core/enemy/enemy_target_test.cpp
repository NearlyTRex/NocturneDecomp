#include "common/math/vector3f.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"
#include "core/game/game.h"
#include "core/gore/bloodtype.h"
#include "core/path/pathmap.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <format>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;

constexpr CBoundingBox3D kBodyBox{.min = {.x = -1.0F, .z = -1.0F},
                                  .max = {.x = 1.0F, .y = 6.0F, .z = 1.0F}};
// On the flat ground, about the middle of the field of voxels.
constexpr common::CVector3f kHere{.x = 50.5F, .y = 0.5F, .z = 50.5F};

[[nodiscard]] common::CVector3f off(float x, float y = 0.0F, float z = 0.0F) {
    return {.x = kHere.x + x, .y = kHere.y + y, .z = kHere.z + z};
}

// An enemy in the body's box, which may itself be hunted.
class CHunter : public CTestEnemy {
public:
    using CEnemy::setPathsToNewTargets;
    using CTestEnemy::CTestEnemy;

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = box;
        return out_box;
    }

    int isGrabbable(CDemonActor * /*grabber*/) override {
        return 1;
    }

    CBoundingBox3D box = kBodyBox;
};

// A hero in the body's box, hunted or passed over as the test says, that takes blows only down to
// what the test lets it.
class CPrey : public CTestHero {
public:
    using CTestHero::CTestHero;

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = kBodyBox;
        return out_box;
    }

    int isGrabbable(CDemonActor * /*grabber*/) override {
        return grabbable;
    }

    int shouldIgnoreForTargeting() override {
        return ignored;
    }

    void processDamage(SDamageInfo *damage_info) override {
        damage_info->damage_amount = std::min(damage_info->damage_amount, most_harm);
    }

    int grabbable = 1;
    int ignored = 0;
    float most_harm = 1000.0F;
};

class CEnemyTargetTest : public ::testing::Test {
protected:
    CEnemyTargetTest() {
        enemy_.setActorName("Ghoul1");
        enemy_.setLocation({.position = kHere});
        enemy_.updateOrientationMatrix();
        classes_.getSet().setCharacters({&enemy_, &prey_, &other_});
        place(prey_, off(10.0F));
        place(other_, off(1000.0F));
    }

    // The way to it can be found once its path map is brought there.
    static void place(CPrey &prey, const common::CVector3f &position) {
        prey.setLocation({.position = position});
        prey.updateOrientationMatrix();
        prey.getPathMap()->updateIfNeeded(position, true);
    }

    // The enemy read with the patrol and the distance it guards.
    void readGuard(float guard_distance, std::string_view patrol = "") {
        CTestFieldsArchive archive(
            enemy_, CEnemy::kType, 10,
            std::format("60\n1\n0\n1\n\"(none)\"\n\"{}\"\n{}\n6\n\"(none)\"\n", patrol,
                        guard_distance));
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        enemy_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        enemy_.setLocation({.position = kHere});
    }

    // The prey the enemy's victim, and the enemy due to look again.
    void givenVictim() {
        enemy_.setVictim(&prey_);
        enemy_.updateVictim(0.0F);
        enemy_.setVictim(nullptr);
        ASSERT_EQ(enemy_.getVictim(), &prey_);
    }

    // The ground round the enemy sunk, so no way leads from it.
    void cutOff() {
        constexpr int kPit = -10;
        const auto x = static_cast<int>(kHere.x);
        const auto z = static_cast<int>(kHere.z);
        for (const auto &[column_x, column_z] :
             {std::pair{x + 1, z}, std::pair{x - 1, z}, std::pair{x, z + 1}, std::pair{x, z - 1}}) {
            classes_.getSet().getVoxelField().setColumn(column_x, column_z, kPit);
        }
    }

    CTestClasses classes_;
    CHunter enemy_{classes_.get()};
    CPrey prey_{classes_.get()};
    CPrey other_{classes_.get()};
};

TEST_F(CEnemyTargetTest, HeroesAimAtAnEnemyAboveTheMiddleOfItsBox) {
    enemy_.box = {.min = {.x = -1.0F, .z = -3.0F}, .max = {.x = 3.0F, .y = 10.0F, .z = 1.0F}};
    common::CVector3f point;
    EXPECT_EQ(enemy_.CEnemy::getTargetPoints(&point), 1);
    EXPECT_TRUE(common::isSameVector(point, {.x = 1.0F, .y = 8.0F, .z = -1.0F}));
}

TEST_F(CEnemyTargetTest, AnEnemySeesFromASixthOfTheWayDownItsBox) {
    enemy_.box = {.min = {.x = -1.0F, .z = -3.0F}, .max = {.x = 3.0F, .y = 6.0F, .z = 1.0F}};
    common::CVector3f point;
    EXPECT_EQ(enemy_.getTargetPoint(&point), &point);
    EXPECT_TRUE(common::isSameVector(point, {.x = 1.0F, .y = 5.0F, .z = -1.0F}));
}

TEST_F(CEnemyTargetTest, AnEnemySeesTheNearestPointOfItsTargetsBox) {
    EXPECT_TRUE(enemy_.canSeeTarget(&prey_));
    const auto &lines = classes_.getSet().getVoxelLines();
    ASSERT_EQ(lines.size(), 1U);
    EXPECT_TRUE(common::isSameVector(lines[0].first, off(0.0F, 5.0F)));
    EXPECT_TRUE(common::isSameVector(lines[0].second, off(9.0F, 5.0F)));
    classes_.getSet().setVoxelWall(kHere.x + 5.0F);
    EXPECT_FALSE(enemy_.canSeeTarget(&prey_));
}

TEST_F(CEnemyTargetTest, AnEnemyWithNoTargetSeesNone) {
    EXPECT_FALSE(enemy_.canSeeTarget(nullptr));
}

TEST_F(CEnemyTargetTest, TheNearestVictimItSeesIsHunted) {
    place(other_, off(-5.0F));
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &other_);
    EXPECT_EQ(classes_.getConsole().getRow(0), "Ghoul1 can see hero");
}

TEST_F(CEnemyTargetTest, OneItCantSeeOrReachIsPassedOverForOneFurtherOff) {
    enemy_.setPathsToNewTargets(false);
    classes_.getSet().setVoxelWall(kHere.x + 5.0F);
    place(other_, off(-15.0F));
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &other_);
}

TEST_F(CEnemyTargetTest, OnlyTheLivingThatMayBeHuntedAre) {
    const auto finds_none = [this] {
        enemy_.setVictim(nullptr);
        enemy_.updateVictim(0.0F);
        return enemy_.getVictim() == nullptr;
    };
    prey_.grabbable = 0;
    EXPECT_TRUE(finds_none());
    prey_.grabbable = 1;
    prey_.death_state = EDeathState::DEATH_STATE_DYING;
    EXPECT_TRUE(finds_none());
    prey_.death_state = EDeathState::DEATH_STATE_ALIVE;
    prey_.ignored = 1;
    EXPECT_TRUE(finds_none());
    prey_.ignored = 0;
    prey_.setSpeechTimer(1.0F);
    EXPECT_TRUE(finds_none());
    prey_.setSpeechTimer(0.0F);
    EXPECT_FALSE(finds_none());
}

// Within 50 units, a difference in height counted three times over, and 6 up or down.
TEST_F(CEnemyTargetTest, AVictimMustBeNearEnough) {
    const auto finds_at = [this](const common::CVector3f &position) {
        place(prey_, position);
        enemy_.setVictim(nullptr);
        enemy_.updateVictim(0.0F);
        return enemy_.getVictim() == &prey_;
    };
    EXPECT_TRUE(finds_at(off(30.0F, 0.0F, 40.0F)));
    EXPECT_FALSE(finds_at(off(30.0F, 0.0F, 41.0F)));
    EXPECT_TRUE(finds_at(off(47.0F, 5.0F)));
    EXPECT_FALSE(finds_at(off(48.0F, 5.0F)));
    EXPECT_TRUE(finds_at(off(5.0F, -6.0F)));
    EXPECT_FALSE(finds_at(off(5.0F, 6.5F)));
}

// It chases one it already has beyond the distance it guards.
TEST_F(CEnemyTargetTest, AnEnemyTakesNoNewVictimBeyondTheDistanceItGuards) {
    readGuard(20.0F);
    place(prey_, off(30.0F));
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    givenVictim();
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
}

TEST_F(CEnemyTargetTest, AVictimOutOfSightIsHuntedIfThereIsAWayToIt) {
    classes_.getSet().setVoxelWall(kHere.x + 5.0F);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
    EXPECT_EQ(classes_.getConsole().getRow(0), "");
}

TEST_F(CEnemyTargetTest, AnEnemyMayFindItsWayOnlyToTheVictimItHas) {
    enemy_.setPathsToNewTargets(false);
    classes_.getSet().setVoxelWall(kHere.x + 5.0F);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    givenVictim();
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
}

TEST_F(CEnemyTargetTest, AVictimItCanNeitherSeeNorReachIsDropped) {
    classes_.getSet().setVoxelWall(kHere.x + 5.0F);
    givenVictim();
    cutOff();
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
}

// An enemy keeps no path map for others to find it by.
TEST_F(CEnemyTargetTest, OneWithNoPathMapCantBeReached) {
    CHunter hunted(classes_.get());
    hunted.setLocation({.position = off(10.0F)});
    classes_.getSet().setCharacters({&hunted});
    classes_.getSet().setVoxelWall(kHere.x + 5.0F);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
}

// It looks again half a second to a second and a half on.
TEST_F(CEnemyTargetTest, AVictimIsKeptUntilItLooksAgain) {
    enemy_.updateVictim(0.0F);
    place(prey_, off(1000.0F));
    enemy_.updateVictim(0.4F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
    enemy_.updateVictim(1.2F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    place(prey_, off(10.0F));
    enemy_.updateVictim(0.4F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
}

TEST_F(CEnemyTargetTest, AVictimThatDiesIsDroppedAndAnotherLookedForAtOnce) {
    place(other_, off(20.0F));
    enemy_.updateVictim(0.0F);
    ASSERT_EQ(enemy_.getVictim(), &prey_);
    prey_.death_state = EDeathState::DEATH_STATE_DYING;
    enemy_.updateVictim(0.1F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &other_);
}

TEST_F(CEnemyTargetTest, NoEnemyHuntsWhileTheScriptWontHaveIt) {
    enemy_.updateVictim(0.0F);
    ASSERT_EQ(enemy_.getVictim(), &prey_);
    classes_.getGame().allow_enemy_attack = false;
    enemy_.updateVictim(0.1F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    classes_.getGame().allow_enemy_attack = true;
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
}

TEST_F(CEnemyTargetTest, NoEnemyHuntsDuringACapture) {
    EXPECT_CALL(classes_.getEvents(), evaluateCondition(std::string_view("Capture")))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
}

TEST_F(CEnemyTargetTest, TheScriptsVictimComesFirst) {
    enemy_.setVictim(&other_);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &other_);
    enemy_.setVictim(nullptr);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
}

TEST_F(CEnemyTargetTest, AnEnemyKeptFromVictimsHasNoneUntilTheScriptLetsIt) {
    enemy_.setVictim(&other_);
    enemy_.keepFromVictims();
    EXPECT_TRUE(enemy_.isKeptFromVictims());
    EXPECT_EQ(enemy_.getScriptVictim(), nullptr);
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), nullptr);
    enemy_.setVictim(nullptr);
    EXPECT_FALSE(enemy_.isKeptFromVictims());
    enemy_.updateVictim(0.0F);
    EXPECT_EQ(enemy_.getVictim(), &prey_);
}

// On its way to the one waypoint its patrol names, until enemies are held.
TEST_F(CEnemyTargetTest, AnEnemyPatrolsTheWaypointsNamed) {
    readGuard(100.0F, "WP_Hall*");
    enemy_.setWalkSteps(0.5F, 0.1F);
    CWayPoint waypoint(classes_.get());
    waypoint.setActorName("WP_Hall1");
    waypoint.setLocation({.position = off(25.0F)});
    waypoint.setup();
    classes_.getSet().setWaypoints({&waypoint});
    EXPECT_CALL(classes_.getEvents(), evaluateCondition(_))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_TRUE(enemy_.updatePatrol(0.1F));
    EXPECT_FALSE(enemy_.updatePatrol(0.1F));
}

// An enemy whose victim stands at the origin, its cylinder 0.9 across and from 1.6 to 6 up.
class CEnemyAttackTest : public CEnemyTargetTest {
protected:
    CEnemyAttackTest() {
        prey_.setLocation({});
        damage_.damage_amount = 10.0F;
    }

    void expectBlood(const common::CVector3f &at) {
        EXPECT_CALL(classes_.getGoreEffects(),
                    spawnBloodBurst(::testing::Truly([at](const common::CVector3f &position) {
                                        return common::isSameVector(position, at);
                                    }),
                                    ::testing::Eq(std::nullopt), 3, EBloodType::kRed));
    }

    SDamageInfo damage_;
    common::CVector3f beside_{.x = 1.0F, .y = 3.0F};
    common::CVector3f clear_{.x = 5.0F, .y = 3.0F};
    common::CVector3f above_{.y = 8.0F};
    common::CVector3f below_;
};

// Three drops for a blow of 10.
TEST_F(CEnemyAttackTest, ABlowAtAPointStrikesTheVictimWithinReach) {
    givenVictim();
    expectBlood(beside_);
    EXPECT_TRUE(enemy_.testAttackRadius(&beside_, 0.5F, &damage_));
    EXPECT_FALSE(enemy_.testAttackRadius(&clear_, 0.5F, &damage_));
}

// It bleeds where the line meets it, on the way.
TEST_F(CEnemyAttackTest, ABlowAlongALineStrikesTheVictimItMeets) {
    givenVictim();
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodBurst(_, ::testing::Ne(std::nullopt), _, _));
    expectBlood({.y = 6.0F});
    EXPECT_TRUE(enemy_.testAttackLine(&above_, &below_, &damage_));
    EXPECT_FALSE(enemy_.testAttackLine(&clear_, &clear_, &damage_));
}

TEST_F(CEnemyAttackTest, ABlowThatDoesNoHarmDoesntStrike) {
    givenVictim();
    prey_.most_harm = 0.0F;
    EXPECT_FALSE(enemy_.testAttackRadius(&beside_, 0.5F, &damage_));
}

TEST_F(CEnemyAttackTest, WithNoVictimNothingIsStruck) {
    EXPECT_FALSE(enemy_.testAttackRadius(&beside_, 0.5F, &damage_));
    EXPECT_FALSE(enemy_.testAttackLine(&above_, &below_, &damage_));
    EXPECT_EQ(damage_.damage_amount, 10.0F);
}

} // namespace
} // namespace nocturne::core
