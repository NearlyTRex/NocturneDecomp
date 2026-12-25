#include "core/actor/actor.h"
#include "core/actor/actorsounds.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/console/console.h"

#include <format>

namespace nocturne::core {

// Struck in hiding, it goes berserk; a burn stops it a while. It lets go of its victim. Without
// its head, or no hit points left, it falls dead once; otherwise it is hurt, or only flinches, and
// cries out.
// deferred: tracing each blow for netplay debugging (the decomp's nocturne_sim_trace_damage,
//   NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
// deferred: a mimic in its shape shattering as it dies, with CMimic::beginMorph and
//   CCharacter::shatter
// nocedit 0x004e87e0
// nocturne 0x004ab450
// bw1 0x004e0870
// bw2 0x004c40f0
// bw3 0x004c9400
void CGhoul::processDamage(SDamageInfo *damage_info) {
    constexpr float kBurnSeconds = 4.0F;
    classes_.getSounds().killSound(alert_sound_);
    if (dark_waypoint_ != nullptr &&
        getModel().getCurrentMotion().state_index == ghoul::kStandState) {
        leaveDark();
        berserk_ = true;
        stuck_timer_ = ghoul::kStuckSeconds;
        prev_position_ = getLocation().position;
        classes_.getConsole().printf("go berzerk\n");
    }
    if (damage_info->damage_type == EDamageType::kBurn) {
        stun_timer_ = kBurnSeconds;
    }
    processDismemberment(*damage_info);
    if (CCharacter *victim = getVictimCharacter();
        victim != nullptr && victim->getGrabber() == this) {
        victim->releaseFromGrab();
    }
    setHitPoints(getHitPoints() - damage_info->damage_amount);
    if (!isPartShown(ghoul::kHeadPart) || getHitPoints() <= 0.0F) {
        setHitPoints(0.0F);
        if (!isInEitherState(ghoul::kDeadState, ghoul::kDyingState)) {
            collapse();
        }
    } else {
        flinch();
        sayOnce(mad_sound_, "ghoul-mad-!-?.wav");
    }
    CEnemy::processDamage(damage_info);
}

// The part of a blow that met none comes from the simulation's random numbers, as the decomp's
// NOCTURNE_AUTHENTIC_RNG draws it.
// deferred: the cheat that takes a part off with every blow (gratuitous_dismemberment), with the
//   cheats
// deferred: BW3's parts drawn into the backdrop once they lie still, with BW3's zombie states
// nocedit 0x004e8520
// nocturne 0x004ab190
// bw1 0x004e05b0
// bw2 0x004c3e30
// bw3 0x004c9140
void CGhoul::processDismemberment(SDamageInfo &damage_info) {
    constexpr float kTorsoChance = 0.02F;
    const SLimbs limbs{.left_arm = parts_[ghoul::kRightUpperArmPart],
                       .left_forearm = parts_[ghoul::kRightForearmPart],
                       .right_arm = parts_[ghoul::kLeftUpperArmPart],
                       .right_forearm = parts_[ghoul::kLeftForearmPart],
                       .waist = parts_[ghoul::kLowerTorsoPart],
                       .torso = parts_[ghoul::kUpperTorsoPart],
                       .head = parts_[ghoul::kHeadPart]};
    chooseHitPart(damage_info, limbs);
    static_cast<void>(loseHitPart(damage_info, limbs, kTorsoChance));
    weighHitPart(damage_info, limbs);
}

// A life spent, all of them without its head. A stake through its upper torso has a death of its
// own, one elsewhere the first; with none, either of the others.
void CGhoul::collapse() {
    lives_left_ = isPartShown(ghoul::kHeadPart) ? lives_left_ - 1 : 0;
    int death = ghoul::kFirstDeathState;
    if (hasDamageDecals()) {
        if (hasDamageDecalIn(parts_[ghoul::kUpperTorsoPart])) {
            death = ghoul::kStakedDeathState;
        }
    } else if (classes_.randomChance(0.5F) != 0) {
        death = ghoul::kSecondDeathState;
    }
    sendTo(death);
    sayOnce(death_sound_, "ghoul-die-!-?.wav @1.6");
    arise_timer_ = kDefaultAriseTimer;
    spasm_timer_ = ghoul::drawFixedSeconds(classes_, ghoul::kSoonestSpasm, ghoul::kLatestSpasm);
    spawnFlies(kDeathFlies, kDeathFliesPerMinute);
}

// Standing or attacking it is stopped by the blow, and one time in four otherwise; when not, only
// its body flinches.
void CGhoul::flinch() {
    constexpr float kStopChance = 0.25F;
    constexpr int kFlinches = 2;
    const bool stopped = isInEitherState(ghoul::kStandState, ghoul::kGrabState) ||
                         isInEitherState(ghoul::kRightSwipeState, ghoul::kLeftSwipeState) ||
                         classes_.randomChance(kStopChance) != 0;
    if (stopped) {
        sendTo(classes_.randomChance(0.5F) != 0 ? ghoul::kFirstHurtState : ghoul::kSecondHurtState);
        return;
    }
    flinch_motion_ = getModel().getMotionList()->findMotionIndex(
        std::format("guul flinch{}", classes_.getRandomInt(1, kFlinches)), true);
    flinch_left_ = 1.0F;
}

} // namespace nocturne::core
