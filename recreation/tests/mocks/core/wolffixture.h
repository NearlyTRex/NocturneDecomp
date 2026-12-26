#pragma once

#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/enemy/enemy.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/trap/trap.h"
#include "core/waypoint/waypoint.h"
#include "core/werewolf/werewolf.h"
#include "core/werewolf/werewolfstates.h"
#include "core/werewolf/werewolftype.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testprey.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <format>
#include <string_view>

namespace nocturne::core {

inline constexpr auto kWolfBones =
    std::to_array<std::string_view>({"Bip01 Head", "Bip01jaw2", "Bip01 Spine3", "Bip01 L Finger1",
                                     "Bip01 R Finger1", "Bip01 L Foot"});

// A werewolf whose attacks and guard the test may set.
class CTestWolf : public CWerewolf {
public:
    using CWerewolf::CWerewolf;
    using CWerewolf::isAttackCoolingDown;
    using CWerewolf::setAttackCooldown;
    using CWerewolf::setGuardDistance;
};

// A werewolf at the origin facing along z, on ground at 0, with a motion in each of its states
// and one for each signal, and a hero, the mission's own, its victim once the test says.
class CWolfFixture : public CDamageFixture {
protected:
    // Shorter than a motion's one frame at 30 a second, so the motion doesn't end.
    static constexpr float kStep = 0.01F;
    static constexpr int kStepSignal = 24;
    static constexpr int kEatSignal = 25;
    static constexpr int kDeleteSignal = 26;
    static constexpr auto kMotions = std::to_array<std::string_view>(
        {"m0",  "m1",  "m2",  "m3",  "m4",  "m5",  "m6",  "m7",  "m8",
         "m9",  "m10", "m11", "m12", "m13", "m14", "m15", "m16", "m17",
         "m18", "m19", "m20", "m21", "m22", "m23", "s1",  "s10", "s666"});
    static constexpr common::CVector3f kJaw{.y = 3.0F, .z = 1.0F};

    CWolfFixture() {
        first_motion_in_state_zero_ = true;
        motion_signals_ = {{"s1", "1\n0,1\n"}, {"s10", "1\n0,10\n"}, {"s666", "1\n0,666\n"}};
        bone_origins_ = {{"Bip01 Head", "0,3,0"},
                         {"Bip01jaw2", "0,3,1"},
                         {"Bip01 Spine3", "0,2,0"},
                         {"Bip01 L Finger1", "-1,2,1.5"},
                         {"Bip01 R Finger1", "1,2,1.5"}};
        givenCuttableModel("wolfbrn.dfm", kWolfBones, kOnePart, "", kMotions);
        game_parts_.getGame().slamDT(kStep);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
        hero_.getModel().init("wolfbrn.dfm");
        hero_.getModel().preCache();
        hero_.getModel().updateAnimation();
        hero_.updateOrientationMatrix();
        wolf_.setActorName("Wolf");
        post_.setActorName("Post");
        trap_.setActorName("Trap");
        first_alpha_.setActorName("Alpha1");
        second_alpha_.setActorName("Alpha2");
        givenWolf({});
    }

    // What a saved werewolf may be.
    struct SSaved {
        EWerewolfType type = EWerewolfType::kTrain;
        std::string_view anchor = "(none)";
        float chain_length = 5.0F;
        int phase = 0;
        float phase_timer = 10.0F;
        std::string_view first_alpha = "Alpha1";
        std::string_view second_alpha = "Alpha2";
    };

    // The werewolf read again as saved, and set up.
    void givenWolf(const SSaved &saved) {
        CTestFieldsArchive archive(
            wolf_, CWerewolf::kType, 6,
            std::format("100\n1\n0\n1\n\"wolfbrn.dfm\"\n{{\n\"m0\",0\n}}\n0\n\"{}\"\n{}\n{}\n{}\n"
                        "{}\n\"{}\"\n\"{}\"\n",
                        saved.anchor, saved.chain_length, static_cast<int>(saved.type), saved.phase,
                        saved.phase_timer, saved.first_alpha, saved.second_alpha));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        archive.addActor(post_);
        archive.addActor(trap_);
        archive.addActor(first_alpha_);
        archive.addActor(second_alpha_);
        wolf_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        wolf_.setup();
        wolf_.getModel().updateAnimation();
        play(wolf_, werewolf::kStandState);
        standAtOrigin();
    }

    void standAtOrigin() {
        wolf_.setLocation({});
        wolf_.setOrientation({});
        wolf_.updateOrientationMatrix();
    }

    // The hero its victim, there.
    void givenVictim(const common::CVector3f &position) {
        hero_.setLocation({.position = position});
        hero_.getPathMap()->updateIfNeeded(position, true);
        wolf_.setVictim(&hero_);
        wolf_.updateVictim(0.0F);
        ASSERT_EQ(wolf_.getVictim(), &hero_);
    }

    // The same, but another hero the mission's own.
    void givenOthersVictim(const common::CVector3f &position) {
        actor_mission_.setHeroes({&other_hero_, &hero_});
        givenVictim(position);
    }

    void givenNoVictim() {
        wolf_.keepFromVictims();
        wolf_.updateVictim(0.0F);
        ASSERT_EQ(wolf_.getVictim(), nullptr);
    }

    // A frame of the state; the state it is then sent to, or -1.
    int frame(int state, float delta_time = kStep) {
        play(wolf_, state);
        wolf_.process(delta_time);
        return wanted(wolf_);
    }

    [[nodiscard]] const common::CVector3f &position() const {
        return wolf_.getLocation().position;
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

    CTestWolf wolf_{classes_};
    CTestPrey hero_{classes_};
    CTestPrey other_hero_{classes_};
    CTestActor post_{kTestBaseType};
    CTestActor trap_{CTrap::kType};
    CWayPoint first_alpha_{classes_};
    CWayPoint second_alpha_{classes_};
};

} // namespace nocturne::core
