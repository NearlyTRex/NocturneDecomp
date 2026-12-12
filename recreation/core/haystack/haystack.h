#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/hero/hero.h"
#include "core/hero/herobones.h"

#include <memory>
#include <string_view>

namespace nocturne::core {

// The hero Haystack, a boxer. The virtual functions not ported yet quit when called.
class CHaystack : public CHero {
public:
    static const CDemonActorType kType;

    explicit CHaystack(CActor &classes);
    ~CHaystack() override;
    CHaystack(const CHaystack &) = delete;
    CHaystack &operator=(const CHaystack &) = delete;
    CHaystack(CHaystack &&) = delete;
    CHaystack &operator=(CHaystack &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    void processDamage(SDamageInfo *damage_info) override;
    void drawWeapon(int drawn) override;
    int isWeaponDrawn() override;

    [[nodiscard]] const SHeroBones &getBones() const;
    // How far his head is turned from where he faces, in radians.
    [[nodiscard]] float getHeadTurn() const;

private:
    // Whom his AI heads for: the leading hero, or an enemy near him he fights.
    struct STarget {
        const CDemonActor *actor = nullptr;
        bool fighting = false;
    };

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // His motion played on by the time, with each signal it gives.
    void advanceMotion(float delta_time);
    // A blow of the hand on the bone.
    void checkMeleeHit(int bone_index);
    // Whether the listener is near enough to hear him.
    [[nodiscard]] bool isHeard() const;
    void playNamedSound(std::string_view sound_name);
    // His controls, as the game steers him.
    void updateAI(float delta_time);
    [[nodiscard]] STarget chooseTarget(CHero &leader);
    void fightNear(const common::CVector3f &to_target);
    // Whether he goes on to move: not lying dead.
    [[nodiscard]] bool chooseMove(float turn_speed);
    void moveByControls(float turn_speed);
    void moveForFrame(float delta_time);

    CActor &classes_;
    SHeroBones bones_;
    bool fists_raised_ = false;
    // Whether fire throws his first attack rather than his second; each blow swaps them.
    bool first_attack_next_ = false;
    float head_turn_ = 0.0F;
};

} // namespace nocturne::core
