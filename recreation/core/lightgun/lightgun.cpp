#include "core/lightgun/lightgun.h"

#include "common/math/extendedfloat.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "core/weapon/weaponstate.h"
#include "sound/sndmain/sfxplayer.h"

#include <memory>
#include <string_view>
#include <tuple>

namespace nocturne::core {

using common::CExtendedFloat;

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
// Heavier than the other weapons' 5.
constexpr float kWeight = 8.0F;
constexpr float kBoltVelocity = 32.0F;
// The rounds a full charge shows as.
constexpr double kRoundsWhenFull = 100.0;
// The hum it charges with, louder and higher the fuller it is.
constexpr std::string_view kChargeHum = "cre-charge.wav";
constexpr float kHumVolumeDrained = 2.0F;
constexpr float kHumVolumeFull = 2.5F;
constexpr float kHumFrequencyDrained = 1.0F;
constexpr float kHumFrequencyFull = 2.0F;

} // namespace

// nocedit 0x00505890
constinit const CDemonActorType CLightGun::kType =
    makeActorType("CLightGun", &CWeapon::kType, &CLightGun::create, kVersion);

// No flashlight can be lit on it; it fires while held, its beam stopping at the first character
// it hits and reaching 32 units a second. The original also zeroed is_spread_weapon, which
// nothing reads.
// deferred: fire_cooldown, set, with CGabriella::process, which reads it
// deferred: the flash and the hit flag, cleared, with CLightGun::fire
// deferred: lighting the beam with the carrying hero's own light rather than the one shared light
//   (the decomp's nocturne_hero_light), with CLightGun::fire and CLightGun::updateBeamLight
// nocedit 0x00505900
// nocturne 0x004c6e30
CLightGun::CLightGun(CActor &classes) : CWeapon(classes), sfx_(classes.getSfx()) {
    setModelName("cre.kfm");
    setWeaponType(EWeaponType::kLightGun);
    setBoltVelocity(kBoltVelocity);
    setWeight(kWeight);
    setCanAttachLight(false);
}

// nocedit 0x00506a50
CLightGun::~CLightGun() = default;

// nocedit 0x005058f0
const CDemonActorType &CLightGun::getActorType() const {
    return kType;
}

// nocedit 0x005058c0
// bw1 0x004ffe80
// bw2 0x004e29f0
std::unique_ptr<CDemonActor> CLightGun::create(CActor &classes) {
    return std::make_unique<CLightGun>(classes);
}

float CLightGun::getChargeRatio() const {
    return charge_ratio_;
}

float CLightGun::getChargeLevel() const {
    return charge_level_;
}

// The gun charges, in kFullCharge seconds from empty with each battery its carrier holds charging
// alongside, and shows its charge as rounds; in hand it hums with it.
// It charges from its carrier's batteries where the original took the local hero's: the same while
// the local hero carries it, and alike on every machine in a network game. One nothing carries
// charges by itself. That stands in for the enhanced game's charge from the hero netplay gives the
// gun (the decomp's nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY).
// deferred: the flash and beam lit in the carrier's own light rather than the one shared light
//   (the decomp's nocturne_hero_light, NOCTURNE_AUTHENTIC_NETPLAY), with CLightGun::updateBeamLight
//   and the heroes' lights
// deferred: the beam's light, and the flash of a shot through lgunmask.raw with a lightning
//   strike, added to the set's dynamic lights, with CLightGun::updateBeamLight, CLightGun::fire
//   and CDemonSet::addDynamicLight
// deferred: BW1's and BW2's light gun charging to 2 rather than 30 and showing no rounds, its hum
//   from half to two and a half times its pitch, and its flash through spark2.raw, with the
//   manifest's light gun charge, rounds, hum pitch and flash filter
// nocedit 0x00506450
void CLightGun::process(float delta_time) {
    CWeapon::process(delta_time);
    auto *const carrier = castToClass<CHero>(getCarrier());
    const float charge_time =
        carrier == nullptr ? kFullCharge
                           : carrier->getInventory().calculateTotalBatteryCharge(kFullCharge);
    const CExtendedFloat charge =
        CExtendedFloat(kFullCharge) / CExtendedFloat(charge_time) * CExtendedFloat(delta_time) +
        CExtendedFloat(charge_level_);
    charge_level_ = charge > CExtendedFloat(kFullCharge) ? kFullCharge : charge.toFloat();
    const CExtendedFloat ratio = CExtendedFloat(charge_level_) / CExtendedFloat(kFullCharge);
    charge_ratio_ = ratio.toFloat();
    setAmmoCount((ratio * CExtendedFloat(kRoundsWhenFull)).truncateToInt());
    if (getWeaponState() != EWeaponState::kInHand) {
        std::ignore = sfx_.killSfx(sfx_handle_);
        return;
    }
    const float volume = kHumVolumeDrained + ((kHumVolumeFull - kHumVolumeDrained) * charge_ratio_);
    const float frequency =
        kHumFrequencyDrained + ((kHumFrequencyFull - kHumFrequencyDrained) * charge_ratio_);
    if (sfx_.isSfxPlaying(sfx_handle_)) {
        std::ignore = sfx_.setSfxVolume(sfx_handle_, volume);
        std::ignore = sfx_.setSfxBaseFrequency(sfx_handle_, frequency);
        return;
    }
    sfx_.pushSfxOptions();
    sfx_.setNextSfxTrackedFloatPosition(&getLocation().position);
    sfx_.setNextSfxVolume(volume);
    sfx_.setNextSfxBaseFrequency(frequency);
    sfx_handle_ = sfx_.startSfx(kChargeHum);
    sfx_.popSfxOptions();
}

int CLightGun::fire() {
    quitNotPorted("CLightGun", "fire");
}

float CLightGun::getDamage() {
    quitNotPorted("CLightGun", "getDamage");
}

void CLightGun::renderAimBeam() {
    quitNotPorted("CLightGun", "renderAimBeam");
}

} // namespace nocturne::core
