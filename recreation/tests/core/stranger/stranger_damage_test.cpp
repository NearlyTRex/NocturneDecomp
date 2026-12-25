#include "core/bugs/bugs.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/tommygun/tommygun.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/kindweapon.h"
#include "tests/mocks/core/strangermotions.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <format>
#include <list>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using stranger::EStrangerState;
using ::testing::_;

constexpr auto kBones = std::to_array<std::string_view>(
    {"Bip01 Pelvis",     "Bip01 Spine",      "Bip01 Spine1",     "Bip01 Spine2",
     "Bip01 Neck",       "Bip01 head",       "Bip01 L Clavicle", "Bip01 R Clavicle",
     "Bip01 L UpperArm", "Bip01 R UpperArm", "Bip01 L ForeArm",  "Bip01 R ForeArm",
     "Bip01 L Hand",     "Bip01 R Hand",     "Bip01 L Thigh",    "Bip01 R Thigh",
     "Bip01 L Calf",     "Bip01 R Calf",     "Bip01 L Foot",     "Bip01 R Foot"});
constexpr auto kParts = std::to_array<std::string_view>({"body", "head01"});

constexpr std::string_view kNone = "\"(none)\"";
constexpr std::string_view kLadder = "\"Ladder\"";
constexpr std::string_view kGun = "\"Gun\"";
constexpr std::string_view kHitCry = "stranger_hit??.wav";
constexpr std::string_view kDeathCry = "stranger_die??.wav";

// The Stranger, whose invincibility the test ends.
class CStruckStranger : public CStranger {
public:
    using CHero::isInvincible;
    using CHero::passInvincibility;
    using CStranger::CStranger;
};

// The Stranger set up with a motion in each of his states, and a ladder and a gun to name.
class CStrangerDamageTest : public CDamageFixture {
protected:
    CStrangerDamageTest() {
        // Without his coat.
        stranger_.getClothList().setFilenames({});
        first_motion_in_state_zero_ = true;
        for (std::size_t state = 0; state < stranger::kStateNames.size(); ++state) {
            names_.push_back(std::format("state{}", state));
        }
        std::vector<std::string_view> motions(names_.begin(), names_.end());
        for (std::size_t state = 0; state < stranger::kStateNames.size(); ++state) {
            state_names_[motions[state]] = stranger::kStateNames.at(state);
        }
        motions.insert(motions.end(), {"pickup", "turnlstart", "turnrstart"});
        ON_CALL(keyframed_models_, loadModel(_)).WillByDefault(::testing::ReturnRef(hat_model_));
        givenCharacterModel("stranger.dfm", kBones, kParts, "", withStrangerLayerMotions(motions));
        ladder_.setActorName("Ladder");
        gun_.setActorName("Gun");
        stranger_.setup();
        restore();
    }

    // A version 4 record's: the ladders he climbs and goes down.
    void givenLadders(std::string_view climb, std::string_view descend) {
        read(std::format("{0}\n{0}\n{0}\n{1}\n{2}\n", kNone, climb, descend), 4);
    }

    // A version 4 record's: what he goes to pick up and the door he goes to open.
    void givenErrands(std::string_view object, std::string_view door) {
        read(std::format("{1}\n{2}\n{0}\n{0}\n{0}\n", kNone, object, door), 4);
    }

    // A version 8 record's: his guns drawn, his weapon and his action.
    void givenWeapon(std::string_view weapon, int action = stranger::kNoAction) {
        read(std::format("{}\n1\n{}\n{}\n", kNone, weapon, action), 8);
    }

    // A version 2 record's: what his hands carry.
    void givenInHisHands(std::string_view left, std::string_view right) {
        read(std::format("{0}\n{0}\n{0}\n{0}\n{1}\n{2}\n", kNone, left, right), 2);
    }

    void playState(EStrangerState state) {
        play(stranger_, static_cast<int>(state));
    }

    [[nodiscard]] EStrangerState wantedState() {
        return static_cast<EStrangerState>(wanted(stranger_));
    }

    // Standing in full health, to be struck anew.
    void restore() {
        stranger_.passInvincibility(10.0F);
        stranger_.setHitPoints(100.0F);
        playState(EStrangerState::kStand);
    }

    [[nodiscard]] bool movedBy(float amount, EDamageType type = EDamageType::kAttackGeneric) {
        restore();
        strike(stranger_, amount, type);
        return wanted(stranger_) >= 0;
    }

    CKeyFramedModel hat_model_{dosio_};
    // Kept past him, as each holds the classes his inventory was read with.
    std::list<CTestFieldsArchive> archives_;
    CStruckStranger stranger_{classes_};
    CTestActor ladder_{kTestBaseType};
    CKindWeapon gun_{classes_};

private:
    void read(const std::string &fields, int version) {
        CTestFieldsArchive &archive =
            archives_.emplace_back(stranger_, CStranger::kType, version, fields);
        archive.getClasses().setSavedVersion(CHero::kType, 1);
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        archive.addActor(ladder_);
        archive.addActor(gun_);
        stranger_.archive(archive.get());
        EXPECT_TRUE(archive.isFinished());
    }

    std::vector<std::string> names_;
};

TEST_F(CStrangerDamageTest, ABlowHurtsHimAndHeCriesOut) {
    expectSound(stranger_, kHitCry);
    strike(stranger_, 10.0F);
    EXPECT_EQ(stranger_.getHitPoints(), 90.0F);
    EXPECT_EQ(wantedState(), EStrangerState::kHurt);
}

// For two seconds, but the world still harms him.
TEST_F(CStrangerDamageTest, AttacksDoNothingWhileHeIsInvincible) {
    strike(stranger_, 10.0F);
    stranger_.passInvincibility(1.5F);
    EXPECT_EQ(strike(stranger_, 10.0F).damage_amount, 0.0F);
    EXPECT_EQ(stranger_.getHitPoints(), 90.0F);
    strike(stranger_, 10.0F, EDamageType::kFall);
    EXPECT_EQ(stranger_.getHitPoints(), 80.0F);
    stranger_.passInvincibility(2.0F);
    strike(stranger_, 10.0F);
    EXPECT_EQ(stranger_.getHitPoints(), 70.0F);
}

TEST_F(CStrangerDamageTest, BugsLeaveHimInvincibleOnlyAMoment) {
    CTestActor bugs{CBugs::kType};
    SDamageInfo bite;
    bite.damage_amount = 1.0F;
    bite.wielder = &bugs;
    stranger_.processDamage(&bite);
    EXPECT_TRUE(stranger_.isInvincible());
    stranger_.passInvincibility(0.15F);
    EXPECT_FALSE(stranger_.isInvincible());
}

TEST_F(CStrangerDamageTest, TheScriptCanSpareHim) {
    game_parts_.getGame().allow_damage = false;
    EXPECT_FALSE(movedBy(10.0F));
    EXPECT_EQ(stranger_.getHitPoints(), 100.0F);
}

// He still cries out.
TEST_F(CStrangerDamageTest, SomeBlowsDontStaggerHim) {
    expectSound(stranger_, kHitCry, 4);
    EXPECT_FALSE(movedBy(10.0F, EDamageType::kAttackGas));
    givenLadders(kLadder, kNone);
    EXPECT_FALSE(movedBy(10.0F)) << "climbing";
    givenLadders(kNone, kLadder);
    EXPECT_FALSE(movedBy(10.0F)) << "going down";
    givenLadders(kNone, kNone);
    givenWeapon(kNone, stranger::kPickUpAction);
    EXPECT_FALSE(movedBy(10.0F)) << "picking up";
}

TEST_F(CStrangerDamageTest, ATommyGunStaggersHimAThirdOfTheTime) {
    constexpr int kShots = 300;
    CTestActor tommy_gun{CTommyGun::kType};
    int staggers = 0;
    for (int shot = 0; shot < kShots; ++shot) {
        restore();
        SDamageInfo damage;
        damage.damage_amount = 10.0F;
        damage.attacker = &tommy_gun;
        stranger_.processDamage(&damage);
        staggers += wanted(stranger_) >= 0 ? 1 : 0;
    }
    EXPECT_GT(staggers, kShots / 5);
    EXPECT_LT(staggers, kShots / 2);
}

TEST_F(CStrangerDamageTest, HeDiesOneWayOrTheOther) {
    constexpr int kDeaths = 30;
    expectSound(stranger_, kDeathCry, kDeaths);
    expectFlies(stranger_, 50, 50.0F, kDeaths);
    std::set<EStrangerState> ways;
    for (int death = 0; death < kDeaths; ++death) {
        restore();
        strike(stranger_, 200.0F);
        EXPECT_EQ(stranger_.getHitPoints(), 0.0F);
        ways.insert(wantedState());
    }
    EXPECT_THAT(ways, ::testing::ElementsAre(EStrangerState::kDie1, EStrangerState::kDie2));
}

TEST_F(CStrangerDamageTest, HeDrownsInSilence) {
    EXPECT_CALL(actor_sounds_, playActorSound(_, _, _)).Times(0);
    strike(stranger_, 200.0F, EDamageType::kDrown);
    EXPECT_EQ(wantedState(), EStrangerState::kDieDrown);
}

TEST_F(CStrangerDamageTest, KilledOnALadderHeFallsFromIt) {
    for (const auto &[climb, descend] : {std::pair{kLadder, kNone}, std::pair{kNone, kLadder}}) {
        givenLadders(climb, descend);
        restore();
        strike(stranger_, 200.0F);
        EXPECT_EQ(wantedState(), EStrangerState::kFalling);
        EXPECT_EQ(stranger_.getLadderToClimb(), nullptr);
        EXPECT_EQ(stranger_.getLadderToDescend(), nullptr);
    }
}

TEST_F(CStrangerDamageTest, DyingOrDeadHeDiesNoMore) {
    expectSound(stranger_, kDeathCry, 0);
    expectFlies(stranger_, 50, 50.0F, 0);
    for (const EStrangerState state : {EStrangerState::kDie, EStrangerState::kDead}) {
        restore();
        playState(state);
        strike(stranger_, 200.0F);
        EXPECT_EQ(wanted(stranger_), -1);
    }
}

TEST_F(CStrangerDamageTest, KilledHeLetsGoOfTheWeaponInHand) {
    givenInHisHands(kNone, kGun);
    givenWeapon(kGun);
    restore();
    ASSERT_EQ(stranger_.getWeapon(), &gun_);
    strike(stranger_, 200.0F);
    EXPECT_EQ(stranger_.getWeapon(), nullptr);
    EXPECT_FALSE(stranger_.isCarryingAnything());
}

TEST_F(CStrangerDamageTest, DroppingHisWeaponPutsHisGunsAway) {
    givenInHisHands(kLadder, kGun);
    givenWeapon(kGun);
    stranger_.dropCarriedObject(0, nullptr);
    EXPECT_EQ(stranger_.getWeapon(), &gun_);
    EXPECT_TRUE(stranger_.areGunsDrawn());
    stranger_.dropCarriedObject(1, nullptr);
    EXPECT_EQ(stranger_.getWeapon(), nullptr);
    EXPECT_FALSE(stranger_.areGunsDrawn());
    EXPECT_FALSE(stranger_.isCarryingAnything());
}

// He keeps his weapon, whichever hand it is in, and drops what else he holds.
TEST_F(CStrangerDamageTest, GrabbedHeDropsAllButHisWeapon) {
    givenInHisHands(kLadder, kGun);
    givenWeapon(kGun);
    ladder_.setLocation({.position = {.z = 2.0F}});
    EXPECT_EQ(stranger_.getGrabbed(&ladder_, CCharacter::kOrdinaryGrab), 1);
    EXPECT_EQ(stranger_.getGrabber(), &ladder_);
    EXPECT_EQ(wantedState(), EStrangerState::kGetGrabbedFront);
    EXPECT_EQ(stranger_.getCarriedActor(0), nullptr);
    EXPECT_EQ(stranger_.getCarriedActor(1), &gun_);
}

TEST_F(CStrangerDamageTest, BusyHeIsntGrabbed) {
    const auto is_grabbed = [this] {
        return stranger_.getGrabbed(&ladder_, CCharacter::kOrdinaryGrab) != 0;
    };
    givenErrands(kLadder, kNone);
    EXPECT_FALSE(is_grabbed()) << "picking up";
    givenErrands(kNone, kLadder);
    EXPECT_FALSE(is_grabbed()) << "opening a door";
    givenErrands(kNone, kNone);
    givenWeapon(kNone, stranger::kPickUpAction);
    EXPECT_FALSE(is_grabbed()) << "with an action under way";
    EXPECT_EQ(stranger_.getGrabber(), nullptr);
    givenWeapon(kNone, stranger::kTossAction);
    EXPECT_TRUE(is_grabbed()) << "tossing";
}

TEST_F(CStrangerDamageTest, WithNoStateToBeHeldInHeIsntGrabbed) {
    CStranger unloaded(classes_);
    EXPECT_EQ(unloaded.getGrabbed(&ladder_, CCharacter::kOrdinaryGrab), 0);
}

TEST_F(CStrangerDamageTest, DrawingHisWeaponIsItsBeingDrawn) {
    stranger_.drawWeapon(1);
    EXPECT_EQ(stranger_.isWeaponDrawn(), 1);
    stranger_.drawWeapon(0);
    EXPECT_EQ(stranger_.isWeaponDrawn(), 0);
    EXPECT_FALSE(stranger_.isFlashlightOn());
}

} // namespace
} // namespace nocturne::core
