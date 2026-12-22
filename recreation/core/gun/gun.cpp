#include "core/gun/gun.h"

#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
constexpr float kBoltVelocity = 50.0F;

} // namespace

// nocedit 0x004f0280
constinit const CDemonActorType CGun::kType =
    makeActorType("CGun", &CWeapon::kType, &CGun::create, kVersion);

// One shot a press, going on through the first character it hits, at 50 units a second. The
// original also zeroed is_spread_weapon, which nothing reads.
// deferred: fire_cooldown, zeroed, with CGabriella::process, which reads it
// deferred: BW2's, which loads it with 6 rounds, with BW2's weapons
// nocedit 0x004f02f0
// nocturne 0x004b2760
CGun::CGun(CActor &classes) : CWeapon(classes) {
    setModelName("gat.kfm");
    setFireMode(EFireMode::kSingle);
    setCanPenetrate(true);
    setBoltVelocity(kBoltVelocity);
}

// nocedit 0x004f0b50
CGun::~CGun() = default;

// nocedit 0x004f02e0
const CDemonActorType &CGun::getActorType() const {
    return kType;
}

// nocedit 0x004f02b0
// bw1 0x004e85a0
// bw2 0x004cbd20
// bw3 0x004d0f30
std::unique_ptr<CDemonActor> CGun::create(CActor &classes) {
    return std::make_unique<CGun>(classes);
}

int CGun::fire() {
    quitNotPorted("CGun", "fire");
}

float CGun::getDamage() {
    quitNotPorted("CGun", "getDamage");
}

} // namespace nocturne::core
