#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/enemy/enemy.h"
#include "core/skeleton/deformablemodelinstance.h"

namespace nocturne::core {

// Hurt, it lets go of its victim and turns on whoever hurt it, looking for no other for a while.
// deferred: BW1-3's invulnerable enemy running the ShotInvulnerable event instead
//   (executeCommands), with the invulnerableFlag CCharacter::archive reads from BW1-3's files
// deferred: BW3's enemy not turning on a swarm of bugs, and one bound that a holy cross kills
//   shattering, its burning's sound stopped (killSfx), with BW3's bugs and
//   CCharacter::shatter
// nocedit 0x004a9f10
// nocturne 0x00479f70
// bw1 0x004a0f00
// bw2 0x00488890
// bw3 0x00489b80
void CEnemy::processDamage(SDamageInfo *damage_info) {
    constexpr float kGrudgeTime = 15.0F;
    releaseVictim();
    CCharacter::processDamage(damage_info);
    if (!(0.0F < damage_info->damage_amount)) {
        return;
    }
    CDemonActor *foe = castToClass<CCharacter>(damage_info->wielder);
    if (foe == nullptr) {
        foe = castToClass<CCharacter>(damage_info->attacker);
    }
    if (foe != nullptr) {
        victim_ = foe;
        victim_search_timer_ = kGrudgeTime;
        in_combat_ = true;
    }
}

// Only a victim it holds, stepping back a thousandth from it, which finds its ground again. The
// original checked first that it was still a live actor.
// dropped: BW1-3's printf, a note on the console that the victim is let go
// nocedit 0x004aa030
// nocturne 0x0047a090
// bw1 0x004a1040
// bw2 0x004889d0
// bw3 0x0048a050
void CEnemy::releaseVictim() {
    constexpr common::CVector3f kStepBack{.z = -0.001F};
    auto *const victim = castToClass<CCharacter>(victim_);
    if (victim == nullptr || victim->getGrabber() != this) {
        return;
    }
    victim->releaseFromGrab();
    if (getModel().getMotionList() != nullptr) {
        moveAndCollide(kStepBack);
    }
    victim_ = nullptr;
}

// nocedit 0x004aa0c0
// nocturne 0x0047a120
// bw1 0x004a10f0
// bw2 0x00488a80
// bw3 0x0048a100
void CEnemy::onVictimLost(CDemonActor *lost_actor) {
    if (lost_actor == victim_) {
        releaseVictim();
    }
}

} // namespace nocturne::core
