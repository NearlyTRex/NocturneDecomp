#pragma once

#include "common/fwd.h"
#include "core/cloth/cloth.h"
#include "core/fwd.h"
#include "core/hero/hero.h"
#include "core/hero/herobones.h"

#include <memory>

namespace nocturne::core {

// The hero Svetlana. The virtual functions not ported yet quit when called.
class CSvetlana : public CHero {
public:
    static const CDemonActorType kType;

    explicit CSvetlana(CActor &classes);
    ~CSvetlana() override;
    CSvetlana(const CSvetlana &) = delete;
    CSvetlana &operator=(const CSvetlana &) = delete;
    CSvetlana(CSvetlana &&) = delete;
    CSvetlana &operator=(CSvetlana &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    int getGrabbed(CDemonActor *grabber, int grab_type) override;
    void processDamage(SDamageInfo *damage_info) override;
    void drawWeapon(int drawn) override;
    int isWeaponDrawn() override;

    [[nodiscard]] const SHeroBones &getBones() const;
    // The bones her blades' blows run from, left then right: each on its forearm, the blade's
    // edge running to its one child.
    [[nodiscard]] int getLeftBladeBone() const;
    [[nodiscard]] int getRightBladeBone() const;
    // Her blades' parts, left then right.
    [[nodiscard]] int getLeftBladePart() const;
    [[nodiscard]] int getRightBladePart() const;
    [[nodiscard]] const CCloth &getCape() const;
    [[nodiscard]] const CCloth &getHair() const;
    // How far her head is turned from where she faces, in radians.
    [[nodiscard]] float getHeadTurn() const;

private:
    // Whom her AI heads for: the leading hero, or an enemy near him she fights.
    struct STarget {
        const CDemonActor *actor = nullptr;
        bool fighting = false;
    };

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // Her motion played on by the time, with each signal it gives.
    void advanceMotion(float delta_time);
    // Her controls, as the game steers her.
    void processAI(float delta_time);
    [[nodiscard]] STarget chooseTarget(CHero &leader);
    void fightNear(const common::CVector3f &to_target);
    void keepNearLeader(CHero &leader);
    // Her controls' turn toward the angle, at most a quarter each way.
    void steerToward(float angle);
    void turnHeadToward(const common::CVector3f &to_target, float delta_time);
    // Whether she goes on to move: not lying dead.
    [[nodiscard]] bool chooseMove(float turn_speed);
    void moveByControls(float turn_speed);
    void moveForFrame(float delta_time);

    CActor &classes_;
    SHeroBones bones_;
    int left_blade_bone_ = 0;
    int right_blade_bone_ = 0;
    int left_blade_part_ = 0;
    int right_blade_part_ = 0;
    CCloth cape_;
    CCloth hair_;
    bool blades_drawn_ = false;
    float head_turn_ = 0.0F;
};

} // namespace nocturne::core
