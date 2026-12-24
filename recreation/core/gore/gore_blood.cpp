#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/actorrenderowners.h"
#include "core/flies/flies.h"
#include "core/game/game.h"
#include "core/gore/gore.h"
#include "core/set/demonset.h"
#include "core/vecdir/vecdir.h"
#include "engine/drender/demonrenderer.h"
#include "engine/package/gamecontent.h"

#include <memory>
#include <numbers>
#include <optional>
#include <utility>

namespace nocturne::core {
namespace {

// The most a burst's drop strays from its direction each way.
constexpr float kBurstSpread = std::numbers::pi_v<float> / 4.0F;

float scaled(float value, float by) {
    return static_cast<float>(static_cast<double>(value) * by);
}

} // namespace

// deferred: the footsteps forgotten, with createFootstep
// nocedit 0x004ed760
// nocturne 0x004afdb0
// bw1 0x004e5c00
// bw2 0x004c93f0
// bw3 0x004ce560
void CGore::reset() {
    for (CBloodParticle &particle : particles_.getUsed()) {
        particle.setLifetime(0.0F);
    }
    particles_.restart();
    splats_.restart();
    pools_.restart();
}

// dropped: setting up to draw the pools, which nothing here draws
// nocedit 0x004ed9e0
// nocturne 0x004b0030
// bw1 0x004e5e80
// bw2 0x004c9670
// bw3 0x004ce7e0
void CGore::process() {
    for (CBloodParticle &particle : particles_.getUsed()) {
        if (particle.isAlive()) {
            particle.process(owners_.actor);
        }
    }
    const float seconds = owners_.actor.getGame().getDeltaTimeFloat();
    for (CBloodSplat &splat : splats_.getUsed()) {
        splat.processAge(seconds);
    }
    for (CBloodPool &pool : pools_.getUsed()) {
        pool.processAge(seconds);
    }
}

// dropped: CBloodParticle::setupRenderState, each drop finds the camera's view itself
// nocedit 0x004ed7b0
// nocturne 0x004afe00
// bw1 0x004e5c50
// bw2 0x004c9440
// bw3 0x004ce5b0
void CGore::renderParticles(const SActorRenderOwners &owners) {
    if (owners_.actor.getGame().blood_flag == 0 || owners.renderer.isShadowPass() != 0) {
        return;
    }
    owners.set.setLightingParameters(std::nullopt);
    for (CBloodParticle &particle : particles_.getUsed()) {
        if (particle.isAlive()) {
            particle.render(owners);
        }
    }
}

// dropped: the completeness every caller passes as whole, which nothing but nocedit reads
// deferred: the footsteps after the pools, with createFootstep and CFootstep::render
// nocedit 0x004ed830
// nocturne 0x004afe80
// bw1 0x004e5cd0
// bw2 0x004c94c0
// bw3 0x004ce630
void CGore::renderDecals(const SActorRenderOwners &owners, bool whole_backdrop) {
    if (owners_.actor.getGame().blood_flag == 0) {
        return;
    }
    const engine::SBlood blood = getBloodLook();
    CBloodSplat::setupRenderState(owners.renderer, blood.splat_opacity);
    for (CBloodSplat &splat : splats_.getUsed()) {
        if (whole_backdrop || !splat.isInBackdrop()) {
            splat.render(owners, {.ground = splat_textures_, .wall_frames = splat_frame_textures_},
                         blood);
        }
    }
    CBloodPool::setupRenderState(owners.renderer);
    for (CBloodPool &pool : pools_.getUsed()) {
        if (whole_backdrop || !pool.isInBackdrop()) {
            pool.render(owners, pool_frame_textures_, blood);
        }
    }
}

// nocedit 0x004edaa0
// nocturne 0x004b00f0
// bw1 0x004e5f40
// bw2 0x004c9730
// bw3 0x004ce8a0
void CGore::spawnBloodParticles(const common::CVector3f &position,
                                const std::optional<common::CVector3f> &velocity,
                                EBloodType blood_type) {
    if (blood_type == EBloodType::kNone) {
        return;
    }
    CBloodParticle &particle = particles_.take();
    particle.setup(position, velocity, owners_.actor);
    particle.fill({.blood_type = blood_type,
                   .color = getBloodColor(blood_type, getBloodLook()),
                   .texture = &blood_particle_texture_},
                  owners_.actor);
}

// dropped: allocateBloodSplat, CRingPool::take gives out the pool's next splat
// nocedit 0x004edb40
// nocturne 0x004b0190
// bw1 0x004e5ff0
// bw2 0x004c97e0
// bw3 0x004ce950
void CGore::createGroundBloodSplat(const common::CVector3f &position, EBloodType blood_type) {
    if (blood_type != EBloodType::kNone) {
        splats_.take().initGroundSplat(position, blood_type, owners_.actor);
    }
}

// dropped: allocateBloodSplat, CRingPool::take gives out the pool's next splat
// nocedit 0x004edb70
// nocturne 0x004b01c0
// bw1 0x004e6020
// bw2 0x004c9810
// bw3 0x004ce980
void CGore::createWallBloodSplat(const common::CVector3f &position, const common::CVector3f &normal,
                                 EBloodType blood_type) {
    if (blood_type != EBloodType::kNone) {
        splats_.take().initWallSplat(position, normal, blood_type, owners_.actor);
    }
}

// The draws are cosmetic, the enhanced game's fx door (the decomp's NOCTURNE_AUTHENTIC_RNG).
// dropped: a third draw for each drop, which the original doesn't use
// nocedit 0x004edbb0
// nocturne 0x004b0200
// bw1 0x004e6060
// bw2 0x004c9850
// bw3 0x004ce9c0
void CGore::spawnBloodBurst(const common::CVector3f &position,
                            const std::optional<common::CVector3f> &direction, int count,
                            EBloodType blood_type) {
    if (blood_type == EBloodType::kNone) {
        return;
    }
    if (!direction) {
        for (int i = 0; i < count; ++i) {
            spawnBloodParticles(position, std::nullopt, blood_type);
        }
        return;
    }
    const float speed = direction->length();
    const common::CVector3f along = convertDirectionVectorToEulerAngles(*direction);
    for (int i = 0; i < count; ++i) {
        const float pitch = owners_.actor.getCosmeticFloatFromRange(-kBurstSpread, kBurstSpread);
        const float yaw = owners_.actor.getCosmeticFloatFromRange(-kBurstSpread, kBurstSpread);
        common::CMatrix3x3f turned;
        turned.buildRotationMatrix({.x = pitch + along.x, .y = yaw + along.y});
        spawnBloodParticles(position,
                            common::CVector3f{.x = scaled(turned.m[0].z, speed),
                                              .y = scaled(turned.m[1].z, speed),
                                              .z = scaled(turned.m[2].z, speed)},
                            blood_type);
    }
}

// dropped: allocateBloodPool, CRingPool::take gives out the pool's next pool of blood
// nocedit 0x004ede30
// nocturne 0x004b0480
// bw1 0x004e62e0
// bw2 0x004c9ad0
// bw3 0x004cec40
void CGore::createBloodPool(const common::CVector3f &position, EBloodType blood_type) {
    if (blood_type != EBloodType::kNone) {
        pools_.take().init(position, blood_type, owners_.actor);
    }
}

// The mission takes them as one of its actors, so they are saved with it.
// dropped: the box's size, which nothing gives
// nocedit 0x004edf30
// nocturne 0x004b0580
// bw1 0x004e63e0
// bw2 0x004c9bd0
// bw3 0x004ced40
// nocedit 0x004ee030
// nocturne 0x004b0670
// bw1 0x004e64d0
// bw2 0x004c9cc0
// bw3 0x004cee30
void CGore::spawnFliesOnActor(CDemonActor &actor, int gather_count, float flies_per_minute) {
    auto flies = std::make_unique<CFlies>(owners_.actor);
    flies->gatherAbout(actor, gather_count, flies_per_minute);
    flies->setup();
    owners_.actor.getMission().addActorToList(std::move(flies));
}

engine::SBlood CGore::getBloodLook() const {
    return owners_.actor.getGame().getContent().blood.value_or(engine::SBlood{});
}

} // namespace nocturne::core
