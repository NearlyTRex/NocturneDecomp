#pragma once

#include "common/math/vector3f.h"
#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/door/door.h"
#include "core/enemy/enemy.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/zombie/zombie.h"
#include "core/zombie/zombiestates.h"
#include "engine/console/console.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testprey.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

inline constexpr auto kZombieBones = std::to_array<std::string_view>(
    {"Bip01 Spine", "Bip01 Spine2", "Bip01 Head", "Bip01 L UpperArm", "Bip01 R UpperArm",
     "Bip01 L ForeArm", "Bip01 R ForeArm", "Bip01 L Hand", "Bip01 R Hand", "Bip01 L Foot",
     "Bip01 R Foot"});
inline constexpr auto kZombieParts = std::to_array<std::string_view>(
    {"head01", "torso01", "waist01", "larm01", "l4arm01", "rarm01", "r4arm01"});

// Something lying about that a character may carry, which keeps who has it, how it was let go of
// and the blows struck with it.
class CTestThing : public CTestActor {
public:
    using CTestActor::CTestActor;

    int canPickup(CDemonActor * /*picker*/) override {
        return pickup_type;
    }

    void pickup(CDemonActor *new_carrier) override {
        carrier = new_carrier;
    }

    CDemonActor *getCarrier() override {
        return carrier;
    }

    void onDropped(common::CVector3f *drop_position) override {
        carrier = nullptr;
        ++drops;
        thrown = drop_position != nullptr ? std::optional(*drop_position) : std::nullopt;
    }

    int processMeleeHit(int hit_type) override {
        strikes.push_back(hit_type);
        return 0;
    }

    int pickup_type = 3;
    CDemonActor *carrier = nullptr;
    int drops = 0;
    std::optional<common::CVector3f> thrown;
    std::vector<int> strikes;
};

// A door two units wide and eight high, with no model.
class CTestDoor : public CDoor {
public:
    using CDoor::CDoor;

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = {.min = {.x = -1.0F}, .max = {.x = 1.0F, .y = 8.0F}};
        return out_box;
    }
};

// A zombie whose attacks and guard the test may set.
class CTestZombie : public CZombie {
public:
    using CZombie::clearVictim;
    using CZombie::CZombie;
    using CZombie::isAttackCoolingDown;
    using CZombie::setAttackCooldown;
    using CZombie::setGuardDistance;
};

// A zombie at the origin facing along z, on ground at 0, that reaches far for things to pick up,
// set up with a motion in each of its states and one for each signal, and a hero, its victim once
// the test says.
class CZombieFixture : public CDamageFixture {
protected:
    // Shorter than a motion's one frame at 30 a second, so the motion doesn't end.
    static constexpr float kStep = 0.01F;
    static constexpr auto kMotions = std::to_array<std::string_view>(
        {"m0",  "m1",  "m2",  "m3",  "m4",  "m5",   "m6",   "m7",     "m8",  "m9",
         "m10", "m11", "m12", "m13", "m14", "m15",  "m16",  "m17",    "m18", "m19",
         "m20", "m21", "m22", "m23", "m24", "m25",  "m26",  "m27",    "m28", "s1",
         "s2",  "s5",  "s10", "s12", "s13", "s101", "s666", "pickass"});
    // Boxes of things to pick up.
    static constexpr CBoundingBox3D kClub{.min = {.x = -0.25F, .y = -0.25F},
                                          .max = {.x = 0.25F, .y = 0.25F, .z = 4.0F}};
    static constexpr CBoundingBox3D kBrick{.min = {.x = -0.25F, .y = -0.25F},
                                           .max = {.x = 0.25F, .y = 0.25F, .z = 1.5F}};

    CZombieFixture() {
        first_motion_in_state_zero_ = true;
        state_names_ = {{"m0", "STAND"}, {"m6", "DIE"}, {"m8", "DEAD"}};
        motion_signals_ = {{"s1", "1\n0,1\n"},     {"s2", "1\n0,2\n"},    {"s5", "1\n0,5\n"},
                           {"s10", "1\n0,10\n"},   {"s12", "1\n0,12\n"},  {"s13", "1\n0,13\n"},
                           {"s101", "1\n0,101\n"}, {"s666", "1\n0,666\n"}};
        // The swing strikes from frame 5 to 10; the chase and waits outlast a test's longest frame.
        motion_lengths_ = {{"m1", 2000}, {"m2", 20}, {"m14", 200}, {"m28", 200}};
        motion_markers_ = {{"m2", "2 5 10"}};
        bone_origins_ = {{"Bip01 Spine", "0,1,0"},        {"Bip01 Spine2", "0,2,0"},
                         {"Bip01 Head", "0,3,0"},         {"Bip01 L UpperArm", "-1,2,0.5"},
                         {"Bip01 R UpperArm", "1,2,0.5"}, {"Bip01 L ForeArm", "-1,2,1"},
                         {"Bip01 R ForeArm", "1,2,1"},    {"Bip01 L Hand", "-1,2,1.5"},
                         {"Bip01 R Hand", "1,2,1.5"}};
        game_parts_.getGame().slamDT(kStep);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
        zombie_.setActorName("Zombie");
        thing_.setActorName("Thing");
        hero_.updateOrientationMatrix();
    }

    // What a saved zombie may be.
    struct SSaved {
        std::string_view model = "zombie1.dfm";
        std::string_view grave = "(none)";
        bool always_chases_fast = false;
    };

    // The zombie read again as saved, its model without the part or motion named, if any.
    void givenZombie(const SSaved &saved, std::string_view missing = "") {
        givenCuttableModel(saved.model, kZombieBones, kZombieParts, missing, kMotions);
        CTestFieldsArchive archive(
            zombie_, CZombie::kType, 11,
            std::format("100\n1\n0\n1\n\"{}\"\n{{\n\"m0\",0\n}}\n{{\n0\n}}\n\"@rise\"\n\"{}\"\n0\n"
                        "{}\n",
                        saved.model, saved.grave, saved.always_chases_fast ? 1 : 0));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        archive.addActor(thing_);
        zombie_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        zombie_.setup();
        zombie_.getModel().updateAnimation();
        play(zombie_, zombie::kStandState);
        standAtOrigin();
    }

    void givenZombie() {
        givenZombie(SSaved{});
    }

    // One whose skeleton has the fast chase.
    void givenFastZombie(bool always = false) {
        state_names_["m22"] = "CHASE_2";
        givenZombie({.model = "fast.dfm", .always_chases_fast = always});
    }

    void standAtOrigin() {
        zombie_.setLocation({});
        zombie_.setOrientation({});
        zombie_.updateOrientationMatrix();
    }

    void placeHero(const common::CVector3f &position) {
        hero_.setLocation({.position = position});
        hero_.getPathMap()->updateIfNeeded(position, true);
    }

    // The hero its victim, there.
    void givenVictim(const common::CVector3f &position) {
        placeHero(position);
        zombie_.setVictim(&hero_);
        zombie_.updateVictim(0.0F);
        ASSERT_EQ(zombie_.getVictim(), &hero_);
    }

    void givenNoVictim() {
        zombie_.keepFromVictims();
        zombie_.updateVictim(0.0F);
        ASSERT_EQ(zombie_.getVictim(), nullptr);
    }

    // A frame of the state, from the motion's frame; the state it is then sent to, or -1.
    int frame(int state, float motion_frame = 0.0F, float delta_time = kStep) {
        zombie_.getModel().jumpToMotion(state, motion_frame);
        zombie_.getModel().setDesiredState(-1, false);
        zombie_.process(delta_time);
        return wanted(zombie_);
    }

    // A frame in which its motion gives the signal.
    int signal(int value) {
        const auto motion =
            std::ranges::find(kMotions, std::string_view(std::format("s{}", value)));
        return frame(static_cast<int>(motion - kMotions.begin()));
    }

    // Something of the box on its way, ten units off.
    void givenThing(const CBoundingBox3D &bounds) {
        thing_.bounds = bounds;
        thing_.setLocation({.position = {.z = 10.0F}});
        thing_.setOrientation({});
        thing_.updateOrientationMatrix();
        actor_set_.setActors({&thing_});
    }

    // The thing where its hand can take it up as it stands.
    void bringThing() {
        standAtOrigin();
        thing_.setLocation({.position = {.x = 1.5F, .z = -0.4F}});
    }

    // The thing in its hand, picked up while it chases a far victim.
    void givenHolding(const CBoundingBox3D &bounds) {
        givenThing(bounds);
        givenVictim({.z = 60.0F});
        ASSERT_EQ(frame(zombie::kChaseState), -1);
        bringThing();
        ASSERT_EQ(frame(zombie::kChaseState), zombie::kPickUpState);
        signal(2);
        ASSERT_EQ(zombie_.getCarriedActor(1), &thing_);
        standAtOrigin();
        static_cast<void>(consoleLines());
    }

    // The part, by its place among its parts, knocked off.
    void lose(std::size_t part) {
        zombie_.getModel().setPartVisibility(static_cast<std::size_t>(zombie_.getParts()[part]),
                                             EPartVisibility::kHidden);
    }

    static constexpr std::size_t kLeftForearm = 1;
    static constexpr std::size_t kRightForearm = 3;
    static constexpr std::size_t kTorso = 5;
    static constexpr std::size_t kHeadPart = 6;

    // What the console has said since it was last asked.
    [[nodiscard]] std::vector<std::string> consoleLines() {
        engine::CConsole &console = game_parts_.getConsole();
        std::vector<std::string> lines;
        lines.reserve(static_cast<std::size_t>(console.getCurrentRow()));
        for (int row = 0; row < console.getCurrentRow(); ++row) {
            lines.emplace_back(console.getRow(row));
        }
        console.reset();
        return lines;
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

    CTestZombie zombie_{drawnToFarReach()};
    CTestPrey hero_{classes_};
    CTestThing thing_{kTestBaseType};

private:
    // The classes, their next zombie one that reaches for things past 13.5 units.
    CActor &drawnToFarReach() {
        constexpr float kFar = 0.9F;
        common::CWatcomRandom before = crt_;
        while (CZombie(classes_).getPickupRangeFactor() < kFar) {
            before = crt_;
        }
        crt_ = before;
        return classes_;
    }
};

} // namespace nocturne::core
