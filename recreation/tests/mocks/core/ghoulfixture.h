#pragma once

#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/enemy/enemy.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <format>
#include <string_view>
#include <vector>

namespace nocturne::core {

// The bones and parts a ghoul's model has.
inline constexpr auto kGhoulBones = std::to_array<std::string_view>(
    {"Bip01 Spine", "Bip01 Spine2", "Bip01 Head", "Bip01 L UpperArm", "Bip01 R UpperArm",
     "Bip01 L ForeArm", "Bip01 R ForeArm", "Bip01 L Hand", "Bip01 R Hand", "Bip01 L Foot",
     "Bip01 R Foot"});
inline constexpr auto kGhoulParts = std::to_array<std::string_view>(
    {"head01", "high torso01", "lo torso01", "r high arm01", "r lo arm01", "l high arm01",
     "l lo arm01", "r thigh01", "r shin01", "l thigh01", "l shin01"});

// A hero the ghoul may hunt, held or refusing it as the test says, that keeps the blows it takes
// and is harmed no more than the test lets it.
class CGhoulPrey : public CTestHero {
public:
    using CTestHero::CTestHero;

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = {.min = {.x = -1.0F, .z = -1.0F}, .max = {.x = 1.0F, .y = 6.0F, .z = 1.0F}};
        return out_box;
    }

    int canBeGrabbed(CDemonActor * /*grabber*/, int /*grab_type*/) override {
        return can_be_grabbed ? 1 : 0;
    }

    int getGrabbed(CDemonActor *new_grabber, int /*grab_type*/) override {
        if (!lets_itself_be_grabbed) {
            return 0;
        }
        grabber = new_grabber;
        return 1;
    }

    CDemonActor *getGrabber() override {
        return grabber;
    }

    void releaseFromGrab() override {
        grabber = nullptr;
    }

    void processDamage(SDamageInfo *damage_info) override {
        blows.push_back(*damage_info);
        damage_info->damage_amount = std::min(damage_info->damage_amount, most_harm);
        setHitPoints(getHitPoints() - damage_info->damage_amount);
    }

    bool can_be_grabbed = true;
    bool lets_itself_be_grabbed = true;
    CDemonActor *grabber = nullptr;
    float most_harm = 1000.0F;
    std::vector<SDamageInfo> blows;
};

// A ghoul whose attacks and cylinder the test may set.
class CTestGhoul : public CGhoul {
public:
    using CGhoul::CGhoul;
    using CGhoul::isAttackCoolingDown;
    using CGhoul::setAttackCooldown;
    using CGhoul::setCollisionCylinder;
};

// A ghoul at the origin facing along z, on ground at 0, set up with a motion in each of its
// states and one for each signal, and a hero, the ghoul's victim once the test says.
class CGhoulFixture : public CDamageFixture {
protected:
    // Shorter than a motion's one frame at 30 a second, so the motion doesn't end.
    static constexpr float kStep = 0.01F;
    // Those after its states' are its flinches, then the motions of the signals.
    static constexpr auto kMotions = std::to_array<std::string_view>(
        {"m0",  "m1",  "m2",  "m3",  "m4",  "m5",  "m6",  "m7",  "m8",           "m9",
         "m10", "m11", "m12", "m13", "m14", "m15", "m16", "m17", "guul flinch1", "guul flinch2",
         "s1",  "s5",  "s10", "s11", "s12", "s13", "s14", "s16", "s17",          "s18"});
    static constexpr common::CVector3f kHead{.y = 3.0F};
    static constexpr common::CVector3f kLeftHand{.x = -1.0F, .y = 2.0F, .z = 1.5F};
    static constexpr common::CVector3f kRightHand{.x = 1.0F, .y = 2.0F, .z = 1.5F};

    CGhoulFixture() {
        first_motion_in_state_zero_ = true;
        state_names_ = {{"m0", "STAND"},
                        {"m9", "DIE"},
                        {"m10", "DEAD"},
                        {"guul flinch1", "FLINCH1"},
                        {"guul flinch2", "FLINCH2"}};
        motion_signals_ = {{"s1", "1\n0,1\n"},   {"s5", "1\n0,5\n"},   {"s10", "1\n0,10\n"},
                           {"s11", "1\n0,11\n"}, {"s12", "1\n0,12\n"}, {"s13", "1\n0,13\n"},
                           {"s14", "1\n0,14\n"}, {"s16", "1\n0,16\n"}, {"s17", "1\n0,17\n"},
                           {"s18", "1\n0,18\n"}};
        // The swipes strike from frame 5 to 10.
        motion_lengths_ = {{"m2", 20}, {"m12", 20}, {"m17", 20}};
        motion_markers_ = {{"m2", "2 5 10"}, {"m12", "2 5 10"}};
        // It blends from standing to its walk over two and a half seconds.
        motion_transitions_ = {{"m0", "1\n1,3,1,0,2.5,0\n"}};
        turned_bones_ = {{"Bip01 Spine", "0,0,1,0"}};
        turned_motions_ = {"guul flinch1", "guul flinch2"};
        bone_origins_ = {{"Bip01 Spine", "0,1,0"},        {"Bip01 Spine2", "0,2,0"},
                         {"Bip01 Head", "0,3,0"},         {"Bip01 L UpperArm", "-1,2,0.5"},
                         {"Bip01 R UpperArm", "1,2,0.5"}, {"Bip01 L ForeArm", "-1,2,1"},
                         {"Bip01 R ForeArm", "1,2,1"},    {"Bip01 L Hand", "-1,2,1.5"},
                         {"Bip01 R Hand", "1,2,1.5"}};
        givenCuttableModel("guul.dfm", kGhoulBones, kGhoulParts, "", kMotions);
        game_parts_.getGame().slamDT(kStep);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
        hero_.getModel().init("guul.dfm");
        hero_.getModel().preCache();
        // Its body lies where it stands.
        hero_.getModel().updateAnimation();
        hero_.updateOrientationMatrix();
        givenGhoul({});
    }

    // What a saved ghoul may be.
    struct SSaved {
        float hit_points = 100.0F;
        float speed = 1.0F;
        int spasm_count = 2;
        int lives_left = 1;
        int arise_timer = 0xa0000;
    };

    // The ghoul read again as saved, and set up.
    void givenGhoul(const SSaved &saved) {
        CTestFieldsArchive archive(
            ghoul_, CGhoul::kType, 7,
            std::format("{}\n{}\n0\n\"guul.dfm\"\n{}\n{{\n\"m0\",0\n}}\n{{\n0\n}}\n{}\n{}\n{}\n",
                        saved.hit_points, saved.speed, saved.lives_left, saved.spasm_count,
                        saved.lives_left, saved.arise_timer));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        ghoul_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        setUp(ghoul_);
    }

    // At the origin.
    static void setUp(CTestGhoul &ghoul) {
        ghoul.setLocation({});
        ghoul.setOrientation({});
        ghoul.updateOrientationMatrix();
        ghoul.setup();
        ghoul.getModel().updateAnimation();
        play(ghoul, ghoul::kStandState);
    }

    void placeHero(const common::CVector3f &position) {
        hero_.setLocation({.position = position});
        hero_.getPathMap()->updateIfNeeded(position, true);
    }

    // The hero its victim, there.
    void givenVictim(const common::CVector3f &position) {
        placeHero(position);
        ghoul_.setVictim(&hero_);
        ghoul_.updateVictim(0.0F);
        ASSERT_EQ(ghoul_.getVictim(), &hero_);
    }

    void givenNoVictim() {
        ghoul_.keepFromVictims();
        ghoul_.updateVictim(0.0F);
        ASSERT_EQ(ghoul_.getVictim(), nullptr);
    }

    // A waypoint it may hide at, at the place, among the set's actors.
    void givenDarkWayPoint(const common::CVector3f &position) {
        dark_waypoint_.setActorName("DarkPoint1");
        dark_waypoint_.setLocation({.position = position});
        actor_set_.setActors({&dark_waypoint_});
    }

    // A frame of the state, from the motion's frame; the state it is then sent to, or -1.
    int frame(int state, float motion_frame = 0.0F, float delta_time = kStep) {
        ghoul_.getModel().jumpToMotion(state, motion_frame);
        ghoul_.getModel().setDesiredState(-1, false);
        ghoul_.process(delta_time);
        return wanted(ghoul_);
    }

    // A frame in which its motion gives the signal.
    int signal(int value) {
        const auto motion =
            std::ranges::find(kMotions, std::string_view(std::format("s{}", value)));
        return frame(static_cast<int>(motion - kMotions.begin()));
    }

    // Struck until it only flinches.
    void makeFlinch() {
        do {
            play(ghoul_, ghoul::kRunState);
            strike(ghoul_, 0.0F);
        } while (wanted(ghoul_) >= 0);
    }

    // The part, one of ghoulstates.h's, knocked off.
    void lose(std::size_t part) {
        ghoul_.getModel().setPartVisibility(static_cast<std::size_t>(ghoul_.getParts()[part]),
                                            EPartVisibility::kHidden);
    }

    [[nodiscard]] bool isGone(std::size_t part) {
        return ghoul_.getModel().getPartVisibility(
                   static_cast<std::size_t>(ghoul_.getParts()[part])) == EPartVisibility::kHidden;
    }

    [[nodiscard]] static auto isAt(const common::CVector3f &expected) {
        return ::testing::Truly([expected](const common::CVector3f &position) {
            constexpr float kNear = 1e-4F;
            const common::CVector3f off{.x = position.x - expected.x,
                                        .y = position.y - expected.y,
                                        .z = position.z - expected.z};
            return off.length() < kNear;
        });
    }

    CTestGhoul ghoul_{classes_};
    CGhoulPrey hero_{classes_};
    CWayPoint dark_waypoint_{classes_};
};

} // namespace nocturne::core
