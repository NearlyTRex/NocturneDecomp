#include "core/baron/baronweapon.h"

#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"

#include <memory>
#include <string_view>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CBaronWeapon", function);
}

} // namespace

// nocedit 0x00412b20
constinit const CDemonActorType CBaronWeapon::kType =
    makeActorType("CBaronWeapon", &CWeapon::kType, &CBaronWeapon::create, kVersion);

// No flashlight can be lit on it; it is the Baron's kind, and its shots stop at the first
// character they hit.
// deferred: fire_cooldown, zeroed, with CGabriella::process, which reads it
// deferred: the Baron it belongs to, none, with CBaronWeapon::process and fire, which read it
// deferred: BW2's, whose weapon kinds are numbered with the Baron's as 9, with BW2's weapons
// deferred: each Baron weapon claiming a Baron of its own in a network game, where the original
//   shares the set's first (the decomp's hero_baron.h), with findOrCreateBaron and CNetGame
// nocedit 0x00413d40
// nocturne 0x00411350
CBaronWeapon::CBaronWeapon(CActor &classes) : CWeapon(classes) {
    setWeaponType(EWeaponType::kBaron);
    setCanAttachLight(false);
}

// nocedit 0x004140b0
CBaronWeapon::~CBaronWeapon() = default;

// nocedit 0x00413d30
const CDemonActorType &CBaronWeapon::getActorType() const {
    return kType;
}

// nocedit 0x00413d00
std::unique_ptr<CDemonActor> CBaronWeapon::create(CActor &classes) {
    return std::make_unique<CBaronWeapon>(classes);
}

void CBaronWeapon::setup() {
    notPorted("setup");
}

void CBaronWeapon::process(float /*delta_time*/) {
    notPorted("process");
}

// nocedit 0x00413de0
int CBaronWeapon::renderOpaque(const SActorRenderOwners &owners) {
    return CWeapon::renderOpaque(owners);
}

void CBaronWeapon::setWeaponState(int /*weapon_state*/) {
    notPorted("setWeaponState");
}

int CBaronWeapon::fire() {
    notPorted("fire");
}

int CBaronWeapon::isReadyToFire() {
    notPorted("isReadyToFire");
}

void CBaronWeapon::renderAimBeam() {
    notPorted("renderAimBeam");
}

} // namespace nocturne::core
