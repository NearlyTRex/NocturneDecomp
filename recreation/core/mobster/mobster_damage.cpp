#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/damageinfo.h"
#include "core/mobster/mobster.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/tommygun/tommygun.h"

#include <cstddef>

namespace nocturne::core {
namespace {

// Of its motions' states: hurt, dying, and dead.
constexpr int kHurtState = 3;
constexpr int kDyingState = 4;
constexpr int kDeadState = 5;
// Both forearms gone, it can't live.
constexpr float kFatalDamage = 9999.9F;
// How likely a tommy gun's bullet is to stagger it.
constexpr float kTommyGunStaggers = 0.5F;

} // namespace

// Hurt, it cries out; it dies once, dropping what its right hand holds.
// deferred: its shot's and its taunt's sounds cut off (killSfx), with CMobster::process and
//   CMobster::playTaunt, which play them
// nocedit 0x00527740
// nocturne 0x004dc690
// bw1 0x0051f040
// bw2 0x00500080
void CMobster::processDamage(SDamageInfo *damage_info) {
    processDismemberment(*damage_info);
    if (isPartGone(kLeftForearm) && isPartGone(kRightForearm)) {
        damage_info->damage_amount = kFatalDamage;
    }
    setHitPoints(getHitPoints() - damage_info->damage_amount);
    if (!(0.0F < getHitPoints())) {
        setHitPoints(0.0F);
        if (!isInEitherState(kDeadState, kDyingState)) {
            getModel().setDesiredState(kDyingState, true);
            dropCarriedObject(kRightHand, nullptr);
            if (!cried_dying_) {
                cried_dying_ = true;
                cryOutOver("mobster-die-?.wav");
            }
        }
    } else {
        if (!isOfClassHash(damage_info->attacker, CTommyGun::kType.name_hash) ||
            classes_.randomChance(kTommyGunStaggers) != 0) {
            getModel().setDesiredState(kHurtState, true);
        }
        cryOut("mobster-hit-?.wav");
    }
    CEnemy::processDamage(damage_info);
}

// A blow to the torso takes an arm two times in three instead. Losing its right arm or forearm it
// drops what both hands hold, losing its left what that one does. The part of a blow that met none
// comes from the simulation's random numbers, as the decomp's NOCTURNE_AUTHENTIC_RNG draws it.
// deferred: the cheat that takes a part off with every blow (gratuitous_dismemberment), with the
//   cheats
// nocedit 0x00527380
// nocturne 0x004dc2d0
// bw1 0x0051ec80
// bw2 0x004ffcc0
void CMobster::processDismemberment(SDamageInfo &damage_info) {
    constexpr float kTorsoChance = 0.06F;
    constexpr float kLeftArmBelow = 0.333F;
    constexpr double kRightArmBelow = 0.666;
    const SLimbs limbs{.left_arm = parts_[kLeftArm],
                       .left_forearm = parts_[kLeftForearm],
                       .right_arm = parts_[kRightArm],
                       .right_forearm = parts_[kRightForearm],
                       .waist = parts_[kWaist],
                       .torso = parts_[kTorso],
                       .head = parts_[kHead]};
    int &part = damage_info.hit_part_index;
    chooseHitPart(damage_info, limbs);
    if (part == limbs.torso) {
        const float drawn = classes_.getRandomFloatFromRange(0.0F, 1.0F);
        if (drawn < kLeftArmBelow) {
            part = limbs.left_arm;
        } else if (static_cast<double>(drawn) < kRightArmBelow) {
            part = limbs.right_arm;
        }
    }
    if (loseHitPart(damage_info, limbs, kTorsoChance) && part != limbs.head) {
        if (part != limbs.left_arm && part != limbs.left_forearm) {
            dropCarriedObject(kRightHand, nullptr);
        }
        dropCarriedObject(kLeftHand, nullptr);
    }
    weighHitPart(damage_info, limbs);
}

bool CMobster::isPartGone(std::size_t part) {
    return getModel().getPartVisibility(static_cast<std::size_t>(parts_.at(part))) ==
           EPartVisibility::kHidden;
}

} // namespace nocturne::core
