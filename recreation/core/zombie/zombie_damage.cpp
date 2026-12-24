#include "core/charactr/damageinfo.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/zombie/zombie.h"

#include <cstddef>
#include <string>

namespace nocturne::core {
namespace {

// Of its motions' states: hurt, dying, the two it lies dead in, and feeling about for its head.
constexpr int kHurtState = 4;
constexpr int kDyingState = 6;
constexpr int kFirstDeadState = 7;
constexpr int kSecondDeadState = 8;
constexpr int kLookForHeadState = 9;
// How long after a groan before the next.
constexpr float kGroanSeconds = 2.0F;

} // namespace

// It lets go of its victim. Hurt, it groans; without its head, or no hit points left, it dies once.
// deferred: the part the blow takes off (processDismemberment), with CBodyPart
// deferred: 1.2 seconds without attacking, with CZombie::process
// deferred: BW3's states, one later, and its being hurt only past its pain threshold
//   (testPainThreshold), with BW3's zombie states
// nocedit 0x005fc4f0
// nocturne 0x00561fc0
// bw1 0x005be750
// bw2 0x005996d0
// bw3 0x0058c5a0
void CZombie::processDamage(SDamageInfo *damage_info) {
    releaseVictim();
    setHitPoints(getHitPoints() - damage_info->damage_amount);
    if (!isPartShown(kHead) || !(0.0F < getHitPoints())) {
        setHitPoints(0.0F);
        if (!isInEitherState(kSecondDeadState, kFirstDeadState)) {
            die();
        }
    } else {
        getModel().setDesiredState(kHurtState, true);
        if (pain_cooldown_ <= 0.0F) {
            pain_cooldown_ = kGroanSeconds;
            cryOut(female_ ? "f-zombie-hit?.wav" : "zom-s0?.wav");
        }
    }
    CEnemy::processDamage(damage_info);
}

// With an arm but no head, it feels about for it, where its skeleton has the motion.
void CZombie::die() {
    dropAndClearTarget();
    CDeformableModelInstance &model = getModel();
    const bool looks = !isPartShown(kHead) && (isPartShown(kRightArm) || isPartShown(kLeftArm)) &&
                       model.getMotionList()->findMotionIndex("lookForHead", false) >= 0;
    model.setDesiredState(looks ? kLookForHeadState : kDyingState, true);
    silenceCry();
    std::string sound = female_ ? "f-zombie-die?.wav" : "zom-d0?.wav";
    static_cast<void>(playSound(sound.data()));
    spawnFlies(kDeathFlies, kDeathFliesPerMinute);
}

// deferred: what it is on the way to pick up forgotten, with CZombie::processPickup
// nocedit 0x005fbde0
// nocturne 0x005618c0
// bw1 0x005bdfa0
// bw2 0x00598f20
// bw3 0x0058be30
void CZombie::dropAndClearTarget() {
    dropAllCarriedObjects();
}

bool CZombie::isPartShown(std::size_t part) {
    return getModel().getPartVisibility(static_cast<std::size_t>(parts_.at(part))) !=
           EPartVisibility::kHidden;
}

} // namespace nocturne::core
