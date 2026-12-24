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
constexpr int kRightHand = 1;
// Both forearms gone, it can't live.
constexpr std::size_t kLeftForearm = 1;
constexpr std::size_t kRightForearm = 3;
constexpr float kFatalDamage = 9999.9F;
// How likely a tommy gun's bullet is to stagger it.
constexpr float kTommyGunStaggers = 0.5F;

} // namespace

// Hurt, it cries out; it dies once, dropping what its right hand holds.
// deferred: its shot's and its taunt's sounds cut off (killSfx), with CMobster::process and
//   CMobster::playTaunt, which play them
// deferred: the part the blow takes off (processDismemberment), with CBodyPart
// nocedit 0x00527740
// nocturne 0x004dc690
// bw1 0x0051f040
// bw2 0x00500080
void CMobster::processDamage(SDamageInfo *damage_info) {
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

bool CMobster::isPartGone(std::size_t part) {
    return getModel().getPartVisibility(static_cast<std::size_t>(parts_.at(part))) ==
           EPartVisibility::kHidden;
}

} // namespace nocturne::core
