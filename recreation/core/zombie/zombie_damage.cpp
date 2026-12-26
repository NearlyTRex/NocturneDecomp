#include "core/charactr/damageinfo.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/zombie/zombie.h"
#include "core/zombie/zombiestates.h"

#include <cstddef>

namespace nocturne::core {
namespace {

// How long after a groan before the next, and how long a blow keeps it from attacking.
constexpr float kGroanSeconds = 2.0F;
constexpr float kHurtSeconds = 1.2F;

} // namespace

// It lets go of its victim. Hurt, it groans; without its head, or no hit points left, it dies once.
// deferred: BW3's states, one later, and its being hurt only past its pain threshold
//   (testPainThreshold), with BW3's zombie states
// nocedit 0x005fc4f0
// nocturne 0x00561fc0
// bw1 0x005be750
// bw2 0x005996d0
// bw3 0x0058c5a0
void CZombie::processDamage(SDamageInfo *damage_info) {
    processDismemberment(*damage_info);
    releaseVictim();
    setHitPoints(getHitPoints() - damage_info->damage_amount);
    setAttackCooldown(kHurtSeconds);
    if (!isPartShown(kHead) || !(0.0F < getHitPoints())) {
        setHitPoints(0.0F);
        if (!isInEitherState(zombie::kDeadState, zombie::kFirstDeadState)) {
            die();
        }
    } else {
        sendTo(zombie::kHurtState);
        if (pain_cooldown_ <= 0.0F) {
            pain_cooldown_ = kGroanSeconds;
            cryOut(female_ ? "f-zombie-hit?.wav" : "zom-s0?.wav");
        }
    }
    CEnemy::processDamage(damage_info);
}

// A model without a waist, half a zombie, dies of losing any part. The part of a blow that met
// none comes from the simulation's random numbers, as the decomp's NOCTURNE_AUTHENTIC_RNG draws it.
// deferred: the cheat that takes a part off with every blow (gratuitous_dismemberment), with the
//   cheats
// deferred: BW3's parts drawn into the backdrop once they lie still, and every blow harming alike
//   wherever it lands, with BW3's zombie states
// nocedit 0x005fc220
// nocturne 0x00561cf0
// bw1 0x005be480
// bw2 0x00599400
// bw3 0x0058c330
void CZombie::processDismemberment(SDamageInfo &damage_info) {
    constexpr float kTorsoChance = 0.02F;
    constexpr float kHalfZombieDamage = 999.0F;
    const SLimbs limbs = getLimbs();
    chooseHitPart(damage_info, limbs);
    if (loseHitPart(damage_info, limbs, kTorsoChance) && limbs.waist < 0) {
        damage_info.damage_amount = kHalfZombieDamage;
    }
    weighHitPart(damage_info, limbs);
}

// With an arm but no head, it feels about for it, where its skeleton has the motion.
void CZombie::die() {
    dropAndClearTarget();
    const bool looks = !isPartShown(kHead) && (isPartShown(kRightArm) || isPartShown(kLeftArm)) &&
                       getModel().getMotionList()->findMotionIndex("lookForHead", false) >= 0;
    sendTo(looks ? zombie::kLookForHeadState : zombie::kDyingState);
    silenceCry();
    say(female_ ? "f-zombie-die?.wav" : "zom-d0?.wav");
    spawnFlies(kDeathFlies, kDeathFliesPerMinute);
}

// nocedit 0x005fbde0
// nocturne 0x005618c0
// bw1 0x005bdfa0
// bw2 0x00598f20
// bw3 0x0058be30
void CZombie::dropAndClearTarget() {
    dropAllCarriedObjects();
    pickup_target_ = nullptr;
}

bool CZombie::isPartShown(std::size_t part) {
    return getModel().getPartVisibility(static_cast<std::size_t>(parts_.at(part))) !=
           EPartVisibility::kHidden;
}

} // namespace nocturne::core
