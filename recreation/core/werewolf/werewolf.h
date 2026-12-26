#pragma once

#include "common/fwd.h"
#include "core/enemy/enemy.h"
#include "core/fwd.h"
#include "core/werewolf/werewolftype.h"
#include "platform/mrgltexturebasic.h"

#include <cstdint>
#include <memory>

namespace nocturne::core {

// The bones of a werewolf's skeleton its own code poses and hits.
struct SWerewolfBones {
    int spine3 = 0;
    int left_finger = 0;
    int right_finger = 0;
    int jaw = 0;
    int head = 0;
};

// An enemy that runs the heroes down, howling, its eyes alight; one may be chained, and one leads
// the pack.
class CWerewolf : public CEnemy {
public:
    static const CDemonActorType kType;

    explicit CWerewolf(CActor &classes);
    ~CWerewolf() override;
    CWerewolf(const CWerewolf &) = delete;
    CWerewolf &operator=(const CWerewolf &) = delete;
    CWerewolf(CWerewolf &&) = delete;
    CWerewolf &operator=(CWerewolf &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    int getTargetPoints(common::CVector3f *out_points_array) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    void processDamage(SDamageInfo *damage_info) override;
    EDeathState getDeathState() override;
    void setWalkTarget(CDemonActor *target, float min_distance, float max_distance) override;

    [[nodiscard]] EWerewolfType getWerewolfType() const;
    [[nodiscard]] bool areEyesLit() const;
    // What it is chained to, if anything, and how far the chain lets it go.
    [[nodiscard]] CDemonActor *getChainAnchor() const;
    [[nodiscard]] float getChainLength() const;
    // The alpha's step in its fight, and how long until the next.
    [[nodiscard]] int getPhase() const;
    [[nodiscard]] float getPhaseTimer() const;
    // The pack's two leaders.
    [[nodiscard]] CDemonActor *getFirstAlpha() const;
    [[nodiscard]] CDemonActor *getSecondAlpha() const;
    [[nodiscard]] const SWerewolfBones &getBones() const;
    // Where its eyes' glow starts, from 0 to 1.
    [[nodiscard]] float getEyeGlowPhase() const;
    // Seconds, from 10 to 30, until it may howl.
    [[nodiscard]] float getHowlCooldown() const;

private:
    static constexpr float kDefaultChainLength = 5.0F;
    static constexpr float kDefaultPhaseTimer = 10.0F;

    static std::unique_ptr<CDemonActor> create(CActor &classes);
    void renderEyeGlow(const SActorRenderOwners &owners, const common::CVector3f &eye);
    void die();
    void flinch();
    void playHowl();

    // Its frame.
    void advanceMotion(float delta_time);
    // Blood from its jaw.
    void spillMouthful();
    void takeWalkSteps(float delta_time);
    void walkAsScripted(int state);
    void soundEating(int state);
    void fitCylinder(int state);
    void moveInState(float delta_time);
    void pullChain();

    // What it does in its motion's state, and in those of its attacks.
    void act(float delta_time, int state);
    void attack(int state, bool hunts_hero);
    void stand(float delta_time, int state);
    void chase(float delta_time, int state);
    // The blow given its harm anew, and struck from the bone at its victim.
    void drawBlow(SDamageInfo &blow);
    void strikeFrom(int bone_index, float radius, SDamageInfo &blow);
    // Whom, or which waypoint, it heads for.
    [[nodiscard]] CDemonActor &chooseGoal(CCharacter &victim);
    [[nodiscard]] CDemonActor &chooseWayPoint(CCharacter &victim);
    [[nodiscard]] bool isRetreating() const;
    void startNextPhase();
    void closeIn(CDemonActor &goal, int state);
    void approach(const CDemonActor &goal, int state);
    void spreadOut();
    [[nodiscard]] bool isPastChain(const CDemonActor &victim) const;
    // Whether what it is chained to is a trap.
    [[nodiscard]] bool isTrapped() const;

    CActor &classes_;
    SWerewolfBones bones_;
    // The original's one texture for every werewolf; each finds the same in the cache.
    platform::SMRGLTextureBasic eye_glow_texture_{.texture_name = "REDSPARK.RAW"};
    float eye_glow_phase_ = 0.0F;
    float howl_cooldown_ = 0.0F;
    // The handle of its last howl's sound, 0 for none.
    std::uint32_t howl_sound_ = 0;
    // And of its eating's.
    std::uint32_t eat_sound_ = 0;

    EWerewolfType werewolf_type_ = EWerewolfType::kTrain;
    bool eyes_lit_ = true;
    CDemonActor *chain_anchor_ = nullptr;
    float chain_length_ = kDefaultChainLength;
    int phase_ = 0;
    float phase_timer_ = kDefaultPhaseTimer;
    CDemonActor *first_alpha_ = nullptr;
    CDemonActor *second_alpha_ = nullptr;
};

} // namespace nocturne::core
