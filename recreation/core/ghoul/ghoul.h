#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/enemy/bipedbones.h"
#include "core/enemy/enemy.h"
#include "core/fwd.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string_view>

namespace nocturne::core {

// An enemy that hides in the dark when hurt and feeds on the dead, rising again until its lives
// run out.
class CGhoul : public CEnemy {
public:
    static const CDemonActorType kType;

    explicit CGhoul(CActor &classes);
    ~CGhoul() override;
    CGhoul(const CGhoul &) = delete;
    CGhoul &operator=(const CGhoul &) = delete;
    CGhoul(CGhoul &&) = delete;
    CGhoul &operator=(CGhoul &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    int getTargetPoints(common::CVector3f *out_points_array) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    void processDamage(SDamageInfo *damage_info) override;
    // Between its hands, while it grabs.
    int canBeAttracted(common::CVector3f *out_attract_position) override;
    // Its eyes.
    common::CVector3f *getTargetPoint(common::CVector3f *out_point) override;
    // Now and then, unless it is berserk, a waypoint named as dark that no other ghoul hides at.
    void findDarkWayPoint(float delta_time);

    // In 16.16 seconds: until it next burps, and until it next spasms.
    [[nodiscard]] int getBurpTimer() const;
    [[nodiscard]] int getSpasmTimer() const;
    // How many times it rises again.
    [[nodiscard]] int getLivesLeft() const;
    [[nodiscard]] int getSpasmCount() const;
    // In 16.16 seconds: how long it takes to rise.
    [[nodiscard]] int getAriseTimer() const;
    [[nodiscard]] const SBipedBones &getBones() const;
    // The model's parts, each fatal when it hasn't it: the arms, upper then lower, right then
    // left, the legs, thigh then shin, right then left, the torso, lower then upper, and the head.
    [[nodiscard]] std::span<const int> getParts() const;
    // Where it hides, or is on its way to; null for nowhere.
    [[nodiscard]] CWayPoint *getDarkWayPoint() const;
    // Struck in hiding, until it lies dead: it runs, hits twice as hard and won't hide again.
    [[nodiscard]] bool isBerserk() const;

    static constexpr std::size_t kPartCount = 11;

private:
    static constexpr int kDefaultSpasmCount = 2;
    static constexpr int kDefaultAriseTimer = 0xa0000;
    // Not yet chosen how it eats.
    static constexpr int kEatUndecided = -1;
    // A swipe of the arm whose forearm it is, whose hand is the bone of the other side's name.
    struct SSwipe {
        std::size_t forearm = 0;
        int SBipedBones::*hand = nullptr;
        // Where in the hand it strikes, how near that it hits, and how far off it stands.
        common::CVector3f offset;
        float radius = 0.0F;
        float reach = 0.0F;
    };
    static const SSwipe kLeftSwipe;
    static const SSwipe kRightSwipe;

    static std::unique_ptr<CDemonActor> create(CActor &classes);
    [[nodiscard]] bool isPartShown(std::size_t part);
    [[nodiscard]] int countForearms();
    void sendTo(int state);
    void say(std::string_view sound_name);
    void leaveDark();

    // The frame's motion played on, each signal it gives acted on.
    void advanceMotion(float delta_time);
    void actOnSignal(int signal);
    void grabVictim();
    void biteVictim();
    void splatter(int bone_index, std::string_view sound_name);
    void takeWalkSteps(float delta_time, int state);
    void walkAsScripted();
    // What its state has it do. The states that attack give how far off its victim it is to keep.
    void act(float delta_time, int state);
    void keepReach(float reach);
    void moveForFrame(float delta_time);
    void poseForFrame(float delta_time);
    void soundWalk();
    void bleed();
    // Stuck on its way to the dark, it gives up.
    void noticeStuck(float delta_time, int state);

    void stand(float delta_time);
    void hide(float delta_time);
    void walk(float delta_time, int state);
    void hunt(float delta_time, int state);
    void goToDark(int state);
    void closeIn();
    void chooseAttack(float distance);
    void goToEat(CHero &hero);
    [[nodiscard]] int chooseEating();
    void eat(float delta_time);
    [[nodiscard]] std::optional<float> swipe(const SSwipe &swipe);
    [[nodiscard]] std::optional<float> grab();

    void lieDead(float delta_time);
    void spasm();
    void tryToRise(float delta_time);
    void rise();
    [[nodiscard]] bool hasRoomToRise();

    void processDismemberment(SDamageInfo &damage_info);
    void collapse();
    void flinch();
    // Unless the handle's sound still plays, the sound, its handle kept.
    void sayOnce(std::uint32_t &handle, std::string_view sound_name);

    CActor &classes_;
    SBipedBones bones_;
    std::array<int, kPartCount> parts_{};
    // The state it will eat the dead hero in, the stand for one that can't.
    int pending_eat_state_ = kEatUndecided;
    // How much of a flinch is left, from 1 to 0, and its motion.
    float flinch_left_ = 0.0F;
    int flinch_motion_ = 0;
    // The seconds a burn stops it for, until it leaves its hiding place or looks for one, and
    // until it gives up being stuck.
    float stun_timer_ = 0.0F;
    float heal_timer_ = 0.0F;
    float stuck_timer_ = 0.0F;
    CWayPoint *dark_waypoint_ = nullptr;
    bool berserk_ = false;
    // Where it stood last frame.
    common::CVector3f prev_position_;
    // The handles of its last sounds, 0 for none.
    std::uint32_t alert_sound_ = 0;
    std::uint32_t mad_sound_ = 0;
    std::uint32_t death_sound_ = 0;
    std::uint32_t walk_sound_ = 0;

    int burp_timer_;
    int spasm_timer_;
    int lives_left_;
    int spasm_count_ = kDefaultSpasmCount;
    int arise_timer_ = kDefaultAriseTimer;
};

} // namespace nocturne::core
