#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/game/game.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/tommygun/tommygun.h"

#include <cstddef>

namespace nocturne::core {
namespace {

using stranger::EStrangerState;

// How long no attack harms him after a blow, and after a bug's.
constexpr float kInvincibleSeconds = 2.0F;
constexpr float kInvincibleToBugsSeconds = 0.15F;
// How likely a tommy gun's bullet is to stagger him.
constexpr float kTommyGunStaggers = 0.333F;
constexpr int kLeftHand = 0;
constexpr int kRightHand = 1;

} // namespace

// An attack does nothing while he is invincible; the world's harms still do. A blow hurts him,
// crying out, or he dies once and lets go of what his hands hold.
// dropped: resetInventoryDisplayTimer of the game's (nocedit) and the network's (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY), as the bar is his own inventory's
// deferred: stopping his use of the actor near him (stopNearbyInteraction), with
//   CHero::tryApproachNearbyActor, which gives him one
// deferred: another hero's blow doing nothing in a network game (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), with CNetGame's sessions
// deferred: retail's shake of the controller, from the way the blow came at 3 to 4 quarters'
//   strength (CForceFeedback::processEvent), with force feedback
// nocedit 0x005c48b0
// nocturne 0x0053e860
// bw1 0x0058fcb0
// bw2 0x0056d060
void CStranger::processDamage(SDamageInfo *damage_info) {
    if (!classes_.getGame().allow_damage) {
        damage_info->damage_amount = 0.0F;
    }
    if (isInvincible() && isAttack(damage_info->damage_type)) {
        damage_info->damage_amount = 0.0F;
        return;
    }
    setInvincible(isOfClass(damage_info->wielder, "CBugs") ? kInvincibleToBugsSeconds
                                                           : kInvincibleSeconds);
    setHitPoints(getHitPoints() - damage_info->damage_amount);
    spendHealthItemOn(*damage_info);
    if (!(0.0F < getHitPoints())) {
        setHitPoints(0.0F);
        die(*damage_info);
    } else if (0.0F < damage_info->damage_amount) {
        if (staggersFrom(*damage_info)) {
            setDesiredState(EStrangerState::kHurt, true);
        }
        cryOut("stranger_hit??.wav");
    }
    if (0.0F < damage_info->damage_amount) {
        getInventory().resetInventoryDisplayTimer();
    }
    CCharacter::processDamage(damage_info);
}

// Not from gas, on a ladder, nor with an action under way.
bool CStranger::staggersFrom(const SDamageInfo &damage_info) {
    if (damage_info.damage_type == EDamageType::kAttackGas || getLadderToClimb() != nullptr ||
        ladder_to_descend_ != nullptr || action_pending_ != stranger::kNoAction) {
        return false;
    }
    return !isOfClassHash(damage_info.attacker, CTommyGun::kType.name_hash) ||
           classes_.randomChance(kTommyGunStaggers) != 0;
}

// Off a ladder he falls; drowned he makes no sound; otherwise he dies either way as likely.
void CStranger::die(const SDamageInfo &damage_info) {
    constexpr float kPercent = 100.0F;
    constexpr float kHalf = 50.0F;
    releaseFromGrab();
    if (const EStrangerState state = currentState();
        state != EStrangerState::kDead && state != EStrangerState::kDie) {
        EStrangerState dying = EStrangerState::kDieDrown;
        if (getLadderToClimb() != nullptr || ladder_to_descend_ != nullptr) {
            clearLadderToClimb();
            ladder_to_descend_ = nullptr;
            dying = EStrangerState::kFalling;
        } else if (damage_info.damage_type != EDamageType::kDrown) {
            dying = classes_.getRandomFloatFromRange(0.0F, kPercent) <= kHalf
                        ? EStrangerState::kDie2
                        : EStrangerState::kDie1;
        }
        startDying(stateIndex(dying));
        if (damage_info.damage_type == EDamageType::kDrown) {
            silenceCry();
        } else {
            cryOutOver("stranger_die??.wav");
        }
    }
    for (const int hand : {kLeftHand, kRightHand}) {
        if (weapon_ == getCarriedActor(static_cast<std::size_t>(hand))) {
            weapon_ = nullptr;
        }
        dropCarriedObject(hand, nullptr);
    }
}

// Not while he goes to pick something up or open a door, nor with an action under way but a toss.
// Held, he drops all but his weapon.
// deferred: how long he has been held started over, with his being dragged, which counts it
// nocedit 0x005c66a0
// nocturne 0x00540770
// bw1 0x00591c30
// bw2 0x0056efe0
int CStranger::getGrabbed(CDemonActor *grabber, int grab_type) {
    if (getObjectToPickUp() != nullptr || getDoorToOpen() != nullptr ||
        (action_pending_ != stranger::kNoAction && action_pending_ != stranger::kTossAction) ||
        CHero::getGrabbed(grabber, grab_type) == 0) {
        return 0;
    }
    for (const int hand : {kLeftHand, kRightHand}) {
        const CDemonActor *carried = getCarriedActor(static_cast<std::size_t>(hand));
        if (carried != nullptr && carried != weapon_) {
            dropCarriedObject(hand, nullptr);
        }
    }
    return 1;
}

// Letting go of the weapon he has drawn puts it away.
// nocedit 0x005c67f0
// nocturne 0x005408c0
// bw1 0x00591d80
// bw2 0x0056f130
void CStranger::dropCarriedObject(int hand_index, common::CVector3f *drop_direction) {
    if (weapon_ == getCarriedActor(static_cast<std::size_t>(hand_index))) {
        weapon_ = nullptr;
        drawWeapon(0);
    }
    CCharacter::dropCarriedObject(hand_index, drop_direction);
}

// Put away, his flashlight goes out, without the click the original gave (the decomp's
// NOCTURNE_AUTHENTIC_FLASHLIGHT_DRAW), and it is his own (NOCTURNE_AUTHENTIC_NETPLAY).
// nocedit 0x005c6660
// nocturne 0x00540730
// bw1 0x00591bf0
// bw2 0x0056efa0
void CStranger::drawWeapon(int drawn) {
    guns_drawn_ = drawn != 0;
    if (!guns_drawn_) {
        flashlight_on_ = false;
    }
}

} // namespace nocturne::core
