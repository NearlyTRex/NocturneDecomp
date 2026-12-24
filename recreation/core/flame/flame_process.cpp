#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/actor/actorsounds.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/notported.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/enemy/enemy.h"
#include "core/event/eventconditions.h"
#include "core/fire/fireeffects.h"
#include "core/fire/spark.h"
#include "core/flame/flame.h"
#include "core/flame/flametype.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "engine/package/gamecontent.h"
#include "sound/sndmain/sampleinfo.h"
#include "sound/sndmain/sfxplayer.h"

#include <cmath>
#include <cstdint>
#include <format>
#include <optional>
#include <span>
#include <string>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// Frames of its animation a second.
constexpr double kAnimationRate = 16.0;
// The torch sound plays at a pitch from the one to the other, as a frequency's multiplier.
constexpr float kLowestTorchPitch = 0.95F;
constexpr float kHighestTorchPitch = 1.05F;
// How far below the flame's base a character may stand and still be reached.
constexpr float kReachBelow = -0.5F;
// The flame reaches a quarter of its width and depth together, in whole units, past a
// character's cylinder.
constexpr double kReachPerSize = 0.25;
// The globe sits at this share of the flame's height, its light whole at 0xffff, and it reaches
// so many times the flame's height by its globe scalar.
constexpr double kHalfway = 0.5;
constexpr double kWholeLight = 65535.0;
constexpr double kGlobeReach = 2.0;
// The original cut the light by 256, then by 4.
constexpr int kCoronaIntensityDivisor = 1024;
// What it throws as an event lights it, and how fast the smoke it leaves rises by its height.
constexpr int kSparks = 10;
constexpr int kSparkType = 1;
constexpr SSparkBurn kSparkBurn{
    .intensity_target = 0x4000, .intensity_scale = 0x10000, .fade_rate = 0xffff};
constexpr float kSmokeRisePerHeight = 0.5F;

} // namespace

// An event lights the flame, and one puts it out, each when it has one. Lit, its animation runs
// sixteen frames a second, it stays upright, its globe flickers, its torch sound plays while it
// has a corona, and it
// tests the local hero and the next of the set's enemies for being within its reach. The original
// also resets a negative enemy index, which it never holds.
// An event lighting it throws ten sparks but from a candle or a light alone, and one putting it out
// leaves a puff of smoke but from a light alone.
// The torch sound's pitch and start are cosmetic draws, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// deferred: testing the hero netplay gives the flame rather than the local one (the decomp's
//   nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY), with netplay's sim targets
// deferred: setting alight at the flame's base, at a flame scale of 2, the hero within its reach
//   or the enemy within it, then moving on to the next enemy, with CCharacter::igniteBone
// deferred: BW3's seventh igniteBone argument, a float 2, with BW3's CCharacter::igniteBone
// nocedit 0x004c9c00
// bw1 0x004b7b90
// bw2 0x0049f2e0
// bw3 0x004a5b10
void CFlame::process(float delta_time) {
    lightOrPutOut();
    if (!flame_state_) {
        return;
    }
    animation_time_ = ((CExtendedFloat(delta_time) * CExtendedFloat(kAnimationRate)) +
                       CExtendedFloat(animation_time_))
                          .toFloat();
    if (animation_time_ >= kAnimationFrames) {
        animation_time_ =
            (CExtendedFloat(animation_time_) - CExtendedFloat(kAnimationFrames)).toFloat();
    }
    setOrientation({});
    updateGlobe();
    keepTorchSoundPlaying();
    if (burn_hero_ && reaches(*classes_.getMission().getHeroes().front())) {
        quitNotPorted("CCharacter", "igniteBone");
    }
    if (burn_enemy_) {
        burnNextEnemy();
    }
}

// An off event that comes as the on event lights the flame puts it straight out.
void CFlame::lightOrPutOut() {
    IEventConditions &events = classes_.getEvents();
    if (!on_event_.empty() && !flame_state_ && events.evaluateCondition(on_event_)) {
        if (which_flame_ != EFlameType::kCandle && which_flame_ != EFlameType::kNone) {
            throwSparks();
        }
        is_visible_ = true;
        flame_state_ = true;
    }
    if (!off_event_.empty() && flame_state_ && events.evaluateCondition(off_event_)) {
        flame_state_ = false;
        if (which_flame_ != EFlameType::kNone) {
            const engine::SSmoke smoke =
                classes_.getGame().getContent().smoke.value_or(engine::SSmoke{});
            classes_.getFireEffects().createSmokeParticle(
                getLocation().position, flame_size_.y * kSmokeRisePerHeight, {}, smoke.opacity);
        }
    }
}

void CFlame::throwSparks() {
    for (int spark = 0; spark < kSparks; ++spark) {
        classes_.getFireEffects().createSpark(getLocation().position, std::nullopt, kSparkBurn,
                                              kSparkType);
    }
}

// Whether the sound still plays differs between machines, so its pitch and the point it starts
// at in its sample are drawn off the CRT's stream, not the sim's.
void CFlame::keepTorchSoundPlaying() {
    IActorSounds &sounds = classes_.getSounds();
    if (!corona_) {
        if (sfx_handle_ != 0) {
            sounds.killSound(sfx_handle_);
            sfx_handle_ = 0;
        }
        return;
    }
    if (sounds.isSoundPlaying(sfx_handle_)) {
        return;
    }
    const float pitch = classes_.getCosmeticFloatFromRange(kLowestTorchPitch, kHighestTorchPitch);
    const std::string torch_sound =
        classes_.getGame().getContent().flame.value_or(engine::SFlame{}).torch_sound;
    std::string sound = std::format("{} * {:f}", torch_sound, static_cast<double>(pitch));
    sound::ISfxPlayer &sfx = classes_.getSfx();
    sfx.pushSfxOptions();
    sfx.setNextSfxTriggerTime(static_cast<double>(classes_.getCosmeticFloatFromRange(0.0F, 1.0F)),
                              sound::EPlaybackPosType::Relative);
    sfx_handle_ = playSound(sound.data());
    sfx.popSfxOptions();
}

// The reach is the cylinder's radius plus the flame's own, summed at the x87's precision.
bool CFlame::reaches(CDemonActor &character) const {
    SCollisionInfo cylinder;
    if (character.getCollisionType(&cylinder) != ECollisionType::kCylinder) {
        return false;
    }
    const common::CVector3f &here = getLocation().position;
    const common::CVector3f &there = character.getLocation().position;
    const float dx = (CExtendedFloat(there.x) - CExtendedFloat(here.x)).toFloat();
    const float dy = (CExtendedFloat(there.y) - CExtendedFloat(here.y)).toFloat();
    const float dz = (CExtendedFloat(there.z) - CExtendedFloat(here.z)).toFloat();
    if (!(dy > kReachBelow) || !(dy < cylinder.cylinder_top_y)) {
        return false;
    }
    const std::int32_t flame_reach =
        ((CExtendedFloat(flame_size_.x) + CExtendedFloat(flame_size_.z)) *
         CExtendedFloat(kReachPerSize))
            .truncateToInt();
    const double reach =
        (CExtendedFloat(cylinder.cylinder_radius) + CExtendedFloat(static_cast<float>(flame_reach)))
            .toDouble();
    return std::abs(static_cast<double>(dx)) < reach && std::abs(static_cast<double>(dz)) < reach;
}

// The globe sits halfway up the flame, its light the flame's intensity flickering by its
// randomness, and reaches twice its height by its globe scalar. Its corona's intensity is the
// light's 0 to 0xffff over 1024, cut toward zero. The flicker is drawn from the cosmetic stream,
// since it only lights what is drawn (the decomp's NOCTURNE_AUTHENTIC_RNG). BW1-3 rounded the
// light's product to a float and then half away from zero, which differs only at a half.
// nocedit 0x004cad90
// bw1 0x004b8e40
// bw2 0x004a0590
// bw3 0x004a6dd0
void CFlame::updateGlobe() {
    const common::CVector3f &base = getLocation().position;
    globe_.setPosition(
        {.x = base.x,
         .y = ((CExtendedFloat(flame_size_.y) * CExtendedFloat(kHalfway)) + CExtendedFloat(base.y))
                  .toFloat(),
         .z = base.z});
    const float flicker = classes_.getCosmeticFloatFromRange(-randomness_, randomness_);
    const auto light = static_cast<int>(std::nearbyint(
        ((CExtendedFloat(flicker) + CExtendedFloat(intensity_)) * CExtendedFloat(kWholeLight))
            .toDouble()));
    globe_.setIntensityMultiplier(light);
    globe_.setIntensity(static_cast<std::uint8_t>(light / kCoronaIntensityDivisor));
    globe_.precomputeAttenuation((CExtendedFloat(flame_size_.y) * CExtendedFloat(globe_scalar_) *
                                  CExtendedFloat(kGlobeReach))
                                     .toFloat());
    globe_.setCoronaMode(EGlobeCorona::kFlame);
}

// One enemy a frame, wrapping to the first past the last, so a flame tests them all in turn.
void CFlame::burnNextEnemy() {
    const std::span<CEnemy *const> enemies = classes_.getSet().getEnemies();
    if (enemy_burn_index_ >= enemies.size()) {
        enemy_burn_index_ = 0;
    }
    if (enemies.empty()) {
        return;
    }
    if (reaches(*enemies[enemy_burn_index_])) {
        quitNotPorted("CCharacter", "igniteBone");
    }
    ++enemy_burn_index_;
}

} // namespace nocturne::core
