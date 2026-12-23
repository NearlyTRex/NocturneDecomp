#include "common/error/error.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorsounds.h"
#include "core/actor/demonactor.h"
#include "core/actor/groundtype.h"
#include "core/dcamera/demoncamera.h"
#include "core/fire/bullethole.h"
#include "core/fire/fireeffect.h"
#include "core/fire/muzzleflash.h"
#include "core/fire/shell.h"
#include "core/fire/smokeparticle.h"
#include "core/fire/spark.h"
#include "core/game/game.h"
#include "core/ground/ground_functions.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <optional>
#include <span>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

constexpr float kDefaultSmokeRise = 0.6F;
// What a bullet throws off: chips as smoke, and off hard ground sparks, over half a unit.
constexpr float kImpactRadius = 0.5F;
constexpr int kChips = 8;
constexpr float kChipRise = 0.3F;
constexpr int kWholeOpacity = 0xffff;
constexpr SSparkBurn kImpactSpark{
    .intensity_target = 0x20000, .intensity_scale = 0x10000, .fade_rate = 0xffff};
// A surface nearer level than this, by how far its normal points up or down, takes no hole.
constexpr float kLevelNormal = 0.2F;
// The square of how near another a hole isn't made.
constexpr double kHoleSpacingSquared = 0.0578;
constexpr float kRicochetChance = 1.0F / 6.0F;
constexpr float kRicochetDelay = 0.17F;

bool isHardGround(EGroundType ground) {
    return ground == EGroundType::kConcrete || ground == EGroundType::kMetal ||
           ground == EGroundType::kMarble;
}

// The ricochet's sound off the ground, as CSound::playSound names one, one of several by its
// digits; none for ground that has none.
std::optional<std::string> getRicochetSound(EGroundType ground) {
    switch (ground) {
    case EGroundType::kConcrete:
    case EGroundType::kMarble:
        return std::format("ric-{}!?.wav", getGroundTypeCode(EGroundType::kConcrete));
    case EGroundType::kDirt:
    case EGroundType::kGrass:
        return std::format("ric-{}.wav", getGroundTypeCode(EGroundType::kDirt));
    case EGroundType::kMetal:
    case EGroundType::kWood:
        return std::format("ric-{}!?.wav", getGroundTypeCode(ground));
    default:
        return std::nullopt;
    }
}

} // namespace

// deferred: the other effects' pools emptied, each with its create function: CExplosion::ctor,
//   CToss::reset, CCrater::reset, CGunFlame::reset, CLightningBolt::reset and CTrail::reset
// nocedit 0x004c6c80
// nocturne 0x0048a150
// bw1 0x004b4b30
// bw2 0x0049c190
// bw3 0x004a1480
void CFireEffect::init() {
    for (CSmokeParticle &smoke : smoke_.getUsed()) {
        smoke.reset();
    }
    for (CSpark &spark : sparks_.getUsed()) {
        spark.setLifetime(0.0F);
    }
    for (CMuzzleFlash &flash : muzzle_flashes_.getUsed()) {
        flash.putOut();
    }
    for (CShell &shell : shells_.getUsed()) {
        shell.setLifetime(0.0F);
    }
    smoke_.restart();
    sparks_.restart();
    muzzle_flashes_.restart();
    bullet_holes_.restart();
    shells_.restart();
}

// deferred: the other effects moved on, each with its create function: CStake::process,
//   CBulletTrail::process, CExplosion::process, CToss::process, CCrater::process,
//   CGunFlame::process after its initProcess, CLightningBolt::process and CTrail::process; the
//   glass, fireballs, rocks, popcorn and raindrops, and BW3's rings and storms; and the laser
//   beams cleared
// deferred: the count of each texture's animation frames (updateTextureAnimCounts), with
//   createExplosion
// nocedit 0x004c6ec0
// nocturne 0x0048a390
// bw1 0x004b4dd0
// bw2 0x0049c430
// bw3 0x004a1760
void CFireEffect::process() {
    for (CSmokeParticle &smoke : smoke_.getUsed()) {
        if (smoke.isActive()) {
            smoke.process(owners_.actor);
        }
    }
    for (CSpark &spark : sparks_.getUsed()) {
        if (spark.isAlive()) {
            spark.process(owners_.actor);
        }
    }
    for (CMuzzleFlash &flash : muzzle_flashes_.getUsed()) {
        flash.process(*this);
    }
    for (CBulletHole &hole : bullet_holes_.getUsed()) {
        hole.process();
    }
    for (CShell &shell : shells_.getUsed()) {
        shell.process(owners_.actor);
    }
}

// nocedit 0x004c7620
// nocturne 0x0048aae0
// bw1 0x004b5620
// bw2 0x0049ccd0
// bw3 0x004a2010
void CFireEffect::createDefaultSmoke(const common::CVector3f &position) {
    const engine::SSmoke smoke =
        owners_.actor.getGame().getContent().smoke.value_or(engine::SSmoke{});
    createSmokeParticle(position, kDefaultSmokeRise, {}, smoke.opacity);
}

// nocedit 0x004c7b20
// nocturne 0x0048afe0
// bw1 0x004b5b30
// bw2 0x0049d230
// bw3 0x004a2560
void CFireEffect::createSmokeParticle(const common::CVector3f &position, float drag_factor,
                                      const common::CVector3f &wind_influence, int alpha_value) {
    smoke_.take().init(position, drag_factor, wind_influence, alpha_value, owners_.actor);
}

// How bright it is lit is a cosmetic draw, the enhanced game's (the decomp's
// NOCTURNE_AUTHENTIC_RNG). A type past the last, which nothing makes, is fatal here; the original
// drew it with whatever texture was left.
// deferred: BW3's types 4 to 6, with its rings and storms
// nocedit 0x004c79d0
// nocturne 0x0048ae90
// bw1 0x004b59e0
// bw2 0x0049d090
// bw3 0x004a23c0
void CFireEffect::createSpark(const common::CVector3f &position,
                              const std::optional<common::CVector3f> &velocity,
                              const SSparkBurn &burn, int spark_type) {
    if (spark_type < 0 || std::cmp_greater_equal(spark_type, spark_textures_.size())) {
        common::displayErrorAndQuit(
            std::format("CFireEffect::createSpark - no spark of type {}", spark_type));
    }
    CSpark &spark = sparks_.take();
    spark.setup(position, velocity, owners_.actor);
    spark.light(burn, spark_textures_.at(static_cast<std::size_t>(spark_type)), owners_.actor);
}

// nocedit 0x004c7a60
// nocturne 0x0048af20
// bw1 0x004b5a70
// bw2 0x0049d120
// bw3 0x004a2450
void CFireEffect::createMuzzleFlash(const common::CVector3f &position,
                                    const common::CMatrix3x3f &rotation_matrix) {
    muzzle_flashes_.take().init(position, rotation_matrix, owners_.actor.getSet());
}

// nocedit 0x004c91e0
// nocturne 0x0048c6b0
// bw1 0x004b7270
// bw2 0x0049e970
// bw3 0x004a3e70
void CFireEffect::createShell(const common::CVector3f &position,
                              const common::CVector3f &euler_angles,
                              const common::CVector3f &velocity, CKeyFramedModel &model) {
    shells_.take().setup(position, euler_angles, velocity, model, landing_sounds_, owners_.actor);
}

// The ricochet's chance is a cosmetic draw, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// deferred: BW3's holes of another decal type made however near another, with BW3's weapons that
//   leave them
// dropped: allocateBulletHole, CRingPool::take gives out the pool's next hole
// nocedit 0x004c76a0
// nocturne 0x0048ab60
// bw1 0x004b56a0
// bw2 0x0049cd50
// bw3 0x004a2090
void CFireEffect::createBulletImpact(const common::CVector3f &impact_pos,
                                     const common::CVector3f &surface_normal, int ground_type,
                                     CDemonActor *hit_actor) {
    const auto ground = static_cast<EGroundType>(ground_type);
    if (takesBulletHole(impact_pos, surface_normal, hit_actor)) {
        bullet_holes_.take().init(impact_pos, surface_normal, hit_actor, owners_.actor);
    }
    if (owners_.camera.isSphereVisible(impact_pos, kImpactRadius)) {
        throwChips(impact_pos, ground);
    }
    playRicochet(impact_pos, ground);
}

bool CFireEffect::takesBulletHole(const common::CVector3f &impact_pos,
                                  const common::CVector3f &surface_normal,
                                  CDemonActor *hit_actor) const {
    const bool level = surface_normal.y >= kLevelNormal || surface_normal.y <= -kLevelNormal;
    if (level && !getBulletHoleLook().on_level_ground) {
        return false;
    }
    if (hit_actor != nullptr && hit_actor->allowBulletHoles() == 0) {
        return false;
    }
    return std::ranges::none_of(bullet_holes_.getUsed(), [&impact_pos](const CBulletHole &hole) {
        const common::CVector3f &there = hole.getPosition();
        const double x = static_cast<double>(impact_pos.x) - static_cast<double>(there.x);
        const double y = static_cast<double>(impact_pos.y) - static_cast<double>(there.y);
        const double z = static_cast<double>(impact_pos.z) - static_cast<double>(there.z);
        return hole.isActive() && (x * x) + (y * y) + (z * z) < kHoleSpacingSquared;
    });
}

void CFireEffect::throwChips(const common::CVector3f &impact_pos, EGroundType ground) {
    for (int chip = 0; chip < kChips; ++chip) {
        createSmokeParticle(impact_pos, kChipRise, {}, kWholeOpacity);
    }
    if (!isHardGround(ground)) {
        return;
    }
    for (int chip = 0; chip < kChips; ++chip) {
        createSpark(impact_pos, std::nullopt, kImpactSpark, 0);
    }
}

void CFireEffect::playRicochet(const common::CVector3f &impact_pos, EGroundType ground) {
    const std::optional<std::string> sound = getRicochetSound(ground);
    if (sound && owners_.actor.isCosmeticChance(kRicochetChance)) {
        owners_.actor.getSounds().playActorPositionalSoundWithDelay(nullptr, *sound, impact_pos,
                                                                    kRicochetDelay);
    }
}

void CFireEffect::forgetActor(const CDemonActor &actor) {
    for (CBulletHole &hole : bullet_holes_.getUsed()) {
        hole.forgetActor(actor);
    }
}

// nocedit 0x004c93d0
// nocturne 0x0048c8a0
// bw1 0x004b7440
// bw2 0x0049eb50
// bw3 0x004a4100
bool CFireEffect::hasActiveMuzzleFlash() const {
    return std::ranges::any_of(muzzle_flashes_.getUsed(), &CMuzzleFlash::isInLastFrame);
}

std::span<const CSmokeParticle> CFireEffect::getSmoke() const {
    return smoke_.getUsed();
}

std::span<const CSpark> CFireEffect::getSparks() const {
    return sparks_.getUsed();
}

std::span<const CMuzzleFlash> CFireEffect::getMuzzleFlashes() const {
    return muzzle_flashes_.getUsed();
}

std::span<const CBulletHole> CFireEffect::getBulletHoles() const {
    return bullet_holes_.getUsed();
}

std::span<const CShell> CFireEffect::getShells() const {
    return shells_.getUsed();
}

} // namespace nocturne::core
