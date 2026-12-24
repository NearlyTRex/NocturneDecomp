#include "core/scat/scat.h"

#include "core/actor/demonactortype.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <memory>
#include <string>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
// Of his motions' states: dying, dead, and hurt.
constexpr int kDyingState = 4;
constexpr int kDeadState = 5;
constexpr int kHurtState = 12;
// How long nothing harms him after a blow.
constexpr float kInvincibleSeconds = 0.5F;

} // namespace

// nocedit 0x00556e00
constinit const CDemonActorType CScat::kType =
    makeActorType("CScat", &CHero::kType, &CScat::create, kVersion);

// deferred: creating Scat's default weapon (createDefaultWeapon), with the weapon classes
// deferred: adding the layer actions that draw the pistols, with addLayerAction
// deferred: the defaults the constructor gives Scat's own fields, with the steps that read them
// deferred: a player Scat's fire opening doors, pulling levers and talking with the weapon away,
//   which the original never reaches (the decomp's hero_interact.h nocturne_hero_fire_interact),
//   with CScat::process
// deferred: a player Scat putting the Baron away when deselected while standing, where the
//   original leaves him summoned (the decomp's hero_weapon.h nocturne_hero_put_away_weapon), with
//   CScat::updateWeaponState
// deferred: the network pistol's reserve topped up after each shot (the decomp's hero_weapon.h
//   nocturne_hero_reload_extra_gun), with CScat::process and CNetGame
// nocedit 0x00556ed0
// bw2 0x0051e9a0
CScat::CScat(CActor &classes) : CHero(classes) {
    getModel().init("scat.dfm");
}

// nocedit 0x00559160
CScat::~CScat() = default;

// nocedit 0x00556ec0
const CDemonActorType &CScat::getActorType() const {
    return kType;
}

// Drawn as a character is.
// deferred: the weapon in his hands after a drawn body, and its aim beam once his layer action
//   is nearly on the aim for the weapon's type (getLayerActionBlendWeight), with weapon_actor,
//   CScat::createDefaultWeapon, the layer actions and CWeapon::renderAimBeam
// nocedit 0x00557df0
int CScat::renderOpaque(const SActorRenderOwners &owners) {
    return CCharacter::renderOpaque(owners);
}

// nocedit 0x00557db0
void CScat::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
}

// A blow hurts him, or he dies once, but cries out as he dies at each blow after. takeBlow spends
// a player's health items (the decomp's NOCTURNE_AUTHENTIC_HERO_ACTIONS).
// deferred: being hurt with the Baron drawn (isWeaponReady) in state 13, with CScat::drawWeapon
//   and his weapon
// deferred: another hero's blow doing nothing in a network game (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), with CNetGame's sessions
// nocedit 0x00557ea0
// nocturne 0x004fcbd0
// bw1 0x00541c70
// bw2 0x0051fb40
void CScat::processDamage(SDamageInfo *damage_info) {
    const EBlow blow = takeBlow(*damage_info, kInvincibleSeconds);
    if (blow == EBlow::kFatal) {
        if (!isInEitherState(kDyingState, kDeadState)) {
            startDying(kDyingState);
        }
        std::string sound = "scat-die-?.wav";
        static_cast<void>(playSound(sound.data()));
    } else if (blow == EBlow::kHurt) {
        getModel().setDesiredState(kHurtState, true);
        std::string sound = "scat-hurt-?.wav";
        static_cast<void>(playSound(sound.data()));
    }
    CCharacter::processDamage(damage_info);
}

// nocedit 0x00556e90
// bw1 0x00540aa0
// bw2 0x0051e970
std::unique_ptr<CDemonActor> CScat::create(CActor &classes) {
    return std::make_unique<CScat>(classes);
}

} // namespace nocturne::core
