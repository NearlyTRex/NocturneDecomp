#include "core/icepick/icepick.h"

#include "core/actor/demonactortype.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
// Of his motions' states: hurt, dying, and dead.
constexpr int kHurtState = 4;
constexpr int kDyingState = 8;
constexpr int kDeadState = 9;
constexpr int kRightHand = 1;
// How long nothing harms him after a blow.
constexpr float kInvincibleSeconds = 3.0F;

} // namespace

// nocedit 0x004f7d80
constinit const CDemonActorType CIcePick::kType =
    makeActorType("CIcePick", &CHero::kType, &CIcePick::create, kVersion);

// deferred: the defaults the constructor gives Ice Pick's own fields, with the steps that read
//   them
// deferred: 300 hit points, and 300 the most, where the original left the most at CCharacter's
//   100, so health items and the health bar measure against Ice Pick's own (the decomp's
//   NOCTURNE_AUTHENTIC_HERO_ACTIONS in the constructor), with CCharacter's hit point setters
// nocedit 0x004f7df0
// bw2 0x004d4990
CIcePick::CIcePick(CActor &classes) : CHero(classes) {
    getModel().init("icepick.dfm");
}

// nocedit 0x004f97e0
CIcePick::~CIcePick() = default;

// nocedit 0x004f7de0
const CDemonActorType &CIcePick::getActorType() const {
    return kType;
}

// nocedit 0x004f9590
void CIcePick::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
}

// nocedit 0x004f95a0
int CIcePick::renderOpaque(const SActorRenderOwners &owners) {
    return CCharacter::renderOpaque(owners);
}

// A blow hurts him, or he dies once, crying out and dropping what his right hand holds. takeBlow
// spends a player's health items (the decomp's NOCTURNE_AUTHENTIC_HERO_ACTIONS).
// deferred: any blow cutting off the sound of his own that CIcePick::process plays (killSfx), and
//   being hurt with his guns drawn in state 11, with CIcePick::process and drawWeapon
// deferred: another hero's blow doing nothing in a network game (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), with CNetGame's sessions
// nocedit 0x004f95b0
// nocturne 0x004bb4e0
// bw1 0x004f2570
// bw2 0x004d6370
void CIcePick::processDamage(SDamageInfo *damage_info) {
    const EBlow blow = takeBlow(*damage_info, kInvincibleSeconds);
    if (blow == EBlow::kFatal && !isInEitherState(kDyingState, kDeadState)) {
        startDying(kDyingState);
        dropCarriedObject(kRightHand, nullptr);
        cryOutOver("icepick_die01.wav");
    } else if (blow == EBlow::kHurt) {
        getModel().setDesiredState(kHurtState, true);
        cryOut("icepick_injured??.wav");
    }
    CCharacter::processDamage(damage_info);
}

// nocedit 0x004f7db0
// bw1 0x004f0b60
// bw2 0x004d4960
std::unique_ptr<CDemonActor> CIcePick::create(CActor &classes) {
    return std::make_unique<CIcePick>(classes);
}

} // namespace nocturne::core
