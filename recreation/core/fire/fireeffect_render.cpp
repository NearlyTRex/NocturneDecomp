#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/fire/bullethole.h"
#include "core/fire/fireeffect.h"
#include "core/fire/muzzleflash.h"
#include "core/fire/shell.h"
#include "core/fire/smokeparticle.h"
#include "core/fire/spark.h"
#include "core/game/game.h"
#include "core/set/demonset.h"
#include "engine/drender/demonrenderer.h"
#include "engine/package/gamecontent.h"

#include <optional>

namespace nocturne::core {

// The shells alone cast shadows of those ported.
// deferred: the stakes, rocks and fireballs before the shells, in the lights' maps too, with
//   createStake, createRock and createFireball: CStake::render, CRock::render,
//   CFireball::setupRenderState and CFireball::render
// deferred: the laser beams after the flashes, with createLaserCone: CLaserBeam::render
// deferred: after the sparks, the glass, bullet trails, explosions, tosses, gun flames, lightning
//   bolts, trails, popcorn and raindrops, each with its create function: CGlassParticle::render,
//   CBulletTrail::render, CExplosion::render, CToss::render, CGunFlame::render,
//   CLightningBolt::render, CTrail::render, CPopcorn::render and CRainDrop::render
// deferred: BW1's, BW2's and BW3's leaves and fireflies, with CLeaf::render,
//   CFirefly::setupRenderState and CFirefly::render
// deferred: BW2's muzzle effects and its simple particles last, with CMuzzleEffect::render and
//   CSimpleParticleSystem::render
// nocedit 0x004c7180
// nocturne 0x0048a650
// bw1 0x004b5100
// bw2 0x0049c780
// bw3 0x004a1ad0
void CFireEffect::render(const SActorRenderOwners &owners) {
    for (CShell &shell : shells_.getUsed()) {
        shell.render(owners);
    }
    if (owners.renderer.isShadowPass() != 0) {
        return;
    }
    owners.set.setLightingParameters(std::nullopt);
    for (const CBulletHole &hole : bullet_holes_.getUsed()) {
        if (hole.isInActor()) {
            renderHole(owners, hole);
        }
    }
    for (const CSmokeParticle &smoke : smoke_.getUsed()) {
        if (smoke.isActive()) {
            smoke.render(owners, smoke_textures_);
        }
    }
    for (const CMuzzleFlash &flash : muzzle_flashes_.getUsed()) {
        flash.render(owners, gun_flash_model_, owners_.actor);
    }
    for (CSpark &spark : sparks_.getUsed()) {
        if (spark.isAlive()) {
            spark.render(owners);
        }
    }
}

// The original drew a hole made just before a camera change twice into the new backdrop.
// dropped: the completeness every caller passes as whole, which nothing but nocedit reads
// deferred: the stakes in the whole backdrop, with createStake and CStake::render
// deferred: the craters, as the holes are, with createCrater and CCrater::render
// nocedit 0x004c74a0
// nocturne 0x0048a970
// bw1 0x004b54a0
// bw2 0x0049cb50
// bw3 0x004a1e90
void CFireEffect::renderDecals(const SActorRenderOwners &owners, bool whole_backdrop) {
    for (CBulletHole &hole : bullet_holes_.getUsed()) {
        const bool due = whole_backdrop || !hole.isInBackdrop();
        if (due && hole.isActive() && !hole.isInActor()) {
            renderHole(owners, hole);
            hole.markInBackdrop();
        }
    }
}

// The original set its state up once for all the holes, with none to draw too.
void CFireEffect::renderHole(const SActorRenderOwners &owners, const CBulletHole &hole) {
    const engine::SBulletHoles look = getBulletHoleLook();
    CBulletHole::setupRenderState(owners.renderer, black_hole_texture_, look.opacity);
    hole.render(owners, look.tinted_by_backdrop);
}

engine::SBulletHoles CFireEffect::getBulletHoleLook() const {
    return owners_.actor.getGame().getContent().bullet_holes.value_or(engine::SBulletHoles{});
}

} // namespace nocturne::core
