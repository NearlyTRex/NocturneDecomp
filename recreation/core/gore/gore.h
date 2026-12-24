#pragma once

#include "common/fwd.h"
#include "core/fire/ringpool.h"
#include "core/fwd.h"
#include "core/gore/bloodparticle.h"
#include "core/gore/bloodpool.h"
#include "core/gore/bloodsplat.h"
#include "core/gore/goreeffects.h"
#include "engine/fwd.h"
#include "platform/mrgltexturebasic.h"

#include <array>
#include <cstddef>
#include <optional>
#include <span>

namespace nocturne::core {

// What the gore loads its textures with, and the classes whose set its blood falls through and
// whose cosmetic draws it uses.
struct SGoreOwners {
    engine::CDemonRenderer &renderer;
    CActor &actor;
};

// The game's blood and footprints: the drops, splats and pools there are, and the textures they
// are drawn with.
class CGore : public IGoreEffects {
public:
    // The most of each at once; one more takes the oldest's place.
    static constexpr std::size_t kMaxParticles = 256;
    static constexpr std::size_t kMaxSplats = 2000;
    static constexpr std::size_t kMaxPools = 32;

    // deferred: the footsteps, with createFootstep
    // nocedit 0x004eb8c0
    // nocturne 0x004adf90
    // bw1 0x004e3d40
    // bw2 0x004c7360
    // bw3 0x004cc8d0
    explicit CGore(const SGoreOwners &owners);

    // All of it is gone at once.
    void reset();
    // A frame of the game's time for each.
    void process();
    // The drops, over the scene; nothing in a light's map or with the game's blood off.
    void renderParticles(const SActorRenderOwners &owners);
    // The splats and pools drawn into the backdrop: those it doesn't hold yet, or into one drawn
    // anew all of them; nothing with the game's blood off.
    void renderDecals(const SActorRenderOwners &owners, bool whole_backdrop);
    void spawnBloodParticles(const common::CVector3f &position,
                             const std::optional<common::CVector3f> &velocity,
                             EBloodType blood_type) override;
    void createGroundBloodSplat(const common::CVector3f &position, EBloodType blood_type) override;
    void createWallBloodSplat(const common::CVector3f &position, const common::CVector3f &normal,
                              EBloodType blood_type) override;
    void spawnBloodBurst(const common::CVector3f &position,
                         const std::optional<common::CVector3f> &direction, int count,
                         EBloodType blood_type) override;
    void createBloodPool(const common::CVector3f &position, EBloodType blood_type) override;
    void loadAssets();
    void spawnFliesOnActor(CDemonActor *actor, int gather_count, float spawn_rate,
                           common::CVector3f *box_size);
    void createFootstep(common::CVector3f *position, common::UOrientationVector *orientation,
                        int surface_type, int alpha, EBloodType blood_type);
    int findBloodTypeAtPosition(common::CVector3f *position, int *out_blood_type);
    // What save writes, of any game's version, added to what there is.
    void load(common::CTextScanner &scanner);
    // A heading, then the blood pools and the splats, each a count and then each one.
    void save(CSaveText &save) const;

    // Those made since the last reset, as long as nothing newer has taken their place; the drops
    // that have landed among them.
    [[nodiscard]] std::span<const CBloodParticle> getParticles() const;
    [[nodiscard]] std::span<const CBloodSplat> getSplats() const;
    [[nodiscard]] std::span<const CBloodPool> getPools() const;

    [[nodiscard]] const platform::SMRGLTextureBasic &getBloodParticleTexture() const;
    // A ground splat's texture of each shape.
    [[nodiscard]] std::span<const platform::SMRGLTextureBasic> getSplatTextures() const;
    // Each wall splat's frames, then each pool's, shape by shape.
    [[nodiscard]] std::span<const platform::SMRGLTextureBasic> getSplatFrameTextures() const;
    [[nodiscard]] std::span<const platform::SMRGLTextureBasic> getPoolFrameTextures() const;
    [[nodiscard]] const platform::SMRGLTextureBasic &getFootstepTexture() const;

private:
    [[nodiscard]] engine::SBlood getBloodLook() const;

    SGoreOwners owners_;
    CRingPool<CBloodParticle, kMaxParticles> particles_;
    CRingPool<CBloodSplat, kMaxSplats> splats_;
    CRingPool<CBloodPool, kMaxPools> pools_;
    platform::SMRGLTextureBasic blood_particle_texture_{.texture_name = "BGLOB.RAW"};
    std::array<platform::SMRGLTextureBasic, CBloodSplat::kShapeCount> splat_textures_;
    std::array<platform::SMRGLTextureBasic, CBloodSplat::kShapeCount * CBloodSplat::kFrameCount>
        splat_frame_textures_;
    std::array<platform::SMRGLTextureBasic, CBloodPool::kShapeCount * CBloodPool::kFrameCount>
        pool_frame_textures_;
    platform::SMRGLTextureBasic footstep_texture_{.texture_name = "FOOTSTEP.RAW"};
};

} // namespace nocturne::core
