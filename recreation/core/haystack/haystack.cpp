#include "core/haystack/haystack.h"

#include "core/actor/demonactortype.h"
#include "core/hero/herobones.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
// Of his motions' states: hurt with his fists down and raised, dying, and dead.
constexpr int kHurtState = 4;
constexpr int kHurtFightingState = 11;
constexpr int kDyingState = 8;
constexpr int kDeadState = 9;
// How long nothing harms him after a blow.
constexpr float kInvincibleSeconds = 0.5F;

} // namespace

// nocedit 0x004f0ba0
constinit const CDemonActorType CHaystack::kType =
    makeActorType("CHaystack", &CHero::kType, &CHaystack::create, kVersion);

// His fists start down and his head ahead.
// nocedit 0x004f0c10
// bw2 0x004cc760
CHaystack::CHaystack(CActor &classes) : CHero(classes), classes_(classes) {
    getModel().init("haystack.dfm");
}

// nocedit 0x004f1d10
CHaystack::~CHaystack() = default;

// The original keeps the bones for every Haystack in one global; here each keeps his own. His
// fists are put down.
// nocedit 0x004f0c80
void CHaystack::setup() {
    CHero::setup();
    bones_ = findHeroBones(*getModel().getSkeletonPtr());
    fists_raised_ = false;
}

const SHeroBones &CHaystack::getBones() const {
    return bones_;
}

float CHaystack::getHeadTurn() const {
    return head_turn_;
}

// His fists raised: his weapon drawn.
// nocedit 0x004f1ca0
// bw1 0x004ea270
// bw2 0x004cd9b0
void CHaystack::drawWeapon(int drawn) {
    fists_raised_ = drawn != 0;
}

// nocedit 0x004f1c90
// bw1 0x004ea260
// bw2 0x004cd9a0
int CHaystack::isWeaponDrawn() {
    return fists_raised_ ? 1 : 0;
}

// nocedit 0x004f0c00
const CDemonActorType &CHaystack::getActorType() const {
    return kType;
}

// nocedit 0x004f1b50
void CHaystack::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
}

// nocedit 0x004f1b60
int CHaystack::renderOpaque(const SActorRenderOwners &owners) {
    return CCharacter::renderOpaque(owners);
}

// A blow hurts him, or he dies once. takeBlow spends a player's health items (the decomp's
// NOCTURNE_AUTHENTIC_HERO_ACTIONS).
// deferred: another hero's blow doing nothing in a network game (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), with CNetGame's sessions
// nocedit 0x004f1b70
// nocturne 0x004b4000
// bw1 0x004ea140
// bw2 0x004cd880
void CHaystack::processDamage(SDamageInfo *damage_info) {
    const EBlow blow = takeBlow(*damage_info, kInvincibleSeconds);
    if (blow == EBlow::kFatal && !isInEitherState(kDyingState, kDeadState)) {
        startDying(kDyingState);
    } else if (blow == EBlow::kHurt) {
        getModel().setDesiredState(fists_raised_ ? kHurtFightingState : kHurtState, true);
    }
    CCharacter::processDamage(damage_info);
}

// nocedit 0x004f0bd0
// bw1 0x004e8ff0
// bw2 0x004cc730
std::unique_ptr<CDemonActor> CHaystack::create(CActor &classes) {
    return std::make_unique<CHaystack>(classes);
}

} // namespace nocturne::core
