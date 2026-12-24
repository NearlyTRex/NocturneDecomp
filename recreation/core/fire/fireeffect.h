#pragma once

#include "common/fwd.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fire/bullethole.h"
#include "core/fire/fireeffects.h"
#include "core/fire/muzzleflash.h"
#include "core/fire/ringpool.h"
#include "core/fire/shell.h"
#include "core/fire/smokeparticle.h"
#include "core/fire/spark.h"
#include "core/fwd.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "platform/mrgltexturebasic.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace nocturne::core {

// What the fire effects load their textures with and find their models among, the classes whose
// set they move through and whose sounds and cosmetic draws they use, and the scene camera, which
// is spared the chips it can't see.
struct SFireEffectOwners {
    engine::CDemonRenderer &renderer;
    IKeyFramedModels &keyframed_models;
    CActor &actor;
    CDemonCamera &camera;
};

// The game's shots, flames, sparks, explosions and the like: those going on, and the models and
// textures they are drawn with.
class CFireEffect : public IFireEffects {
public:
    static constexpr std::size_t kDebrisModelCount = 5;
    static constexpr std::size_t kGunFlameFrameCount = 20;
    static constexpr std::size_t kLightningBoltTextureCount = 6;
    // The most of each at once.
    static constexpr std::size_t kMaxSmoke = 2048;
    static constexpr std::size_t kMaxSparks = 256;
    static constexpr std::size_t kMaxMuzzleFlashes = 20;
    static constexpr std::size_t kMaxBulletHoles = 256;
    static constexpr std::size_t kMaxShells = 50;

    // deferred: the pools of stakes, glass, bullet trails, fireballs, rocks, laser beams,
    //   explosions, tosses, craters, gun flames, lightning bolts, trails, popcorn and raindrops,
    //   each with its create function
    // nocedit 0x004bef20
    explicit CFireEffect(const SFireEffectOwners &owners);

    // Every effect ends at once, leaving nothing behind.
    void init();
    // A frame of the game's time for each.
    void process();
    // Over the scene; into a light's map only what casts a shadow.
    void render(const SActorRenderOwners &owners);
    // The holes in the set drawn into the backdrop: those it hasn't yet, or into one drawn anew
    // all of them.
    void renderDecals(const SActorRenderOwners &owners, bool whole_backdrop);
    void createDefaultSmoke(const common::CVector3f &position) override;
    // The camera sees chips, and sparks off hard ground, only where it is looking; a ricochet is
    // heard one time in six.
    void createBulletImpact(const common::CVector3f &impact_pos,
                            const common::CVector3f &surface_normal, int ground_type,
                            CDemonActor *hit_actor) override;
    void createSpark(const common::CVector3f &position,
                     const std::optional<common::CVector3f> &velocity, const SSparkBurn &burn,
                     int spark_type) override;
    void createMuzzleFlash(const common::CVector3f &position,
                           const common::CMatrix3x3f &rotation_matrix) override;
    void loadAssets();
    void createSmokeParticle(const common::CVector3f &position, float drag_factor,
                             const common::CVector3f &wind_influence, int alpha_value) override;
    void createStake(common::CVector3f *impact_position, common::CVector3f *orientation_angles,
                     common::CVector3f *surface_normal, int ground_type);
    void createGlassParticle(STriangleVertices *triangle_vertices,
                             common::CVector3i *uv_u_per_vertex, common::CVector3i *uv_v_per_vertex,
                             platform::SMRGLTextureBasic *texture, int lifetime);
    void createFireball(common::CVector3f *position, common::CVector3f *velocity,
                        int lighting_active, std::uint32_t sfx_handle);
    void createRock(common::CVector3f *position, common::CVector3f *velocity,
                    CKeyFramedModel *model_ptr);
    void createLaserCone(common::CVector3f *origin, common::CVector3f *hit_position,
                         float beam_width, int red, int green, int blue, float cone_angle);
    void createLaserPath(common::CVector3f *start_position, common::CVector3f *velocity,
                         float beam_width, float reticle_intensity,
                         common::CVector3f *reflection_normal, float total_time, int red, int green,
                         int blue);
    void traceLaser(common::CVector3f *origin, common::CVector3f *direction, SLaserInfo *laser_info,
                    int recursion_depth);
    void createExplosion(common::CVector3f *position, float scale, float gore_multiplier,
                         float radius);
    int getExplosionEffect(common::CVector3f *position, float radius,
                           common::CVector3f *out_force_dir, float *out_gore_multiplier);
    void createToss(common::CVector3f *position, common::UOrientationVector *orientation,
                    common::CVector3f *velocity, float fuse_time, std::uint32_t sfx_handle);
    void createCrater(common::CVector3f *position, float radius);
    void createGunFlames(common::CVector3f *position, common::CVector3f *euler_angles,
                         int flame_count, int flame_type);
    void createLightningBolt(common::CVector3f *start_position, float start_width,
                             int enable_camera_shake, float end_width);
    void createLightningBoltDirectional(common::CVector3f *start_position,
                                        common::CVector3f *end_position, int enable_camera_shake,
                                        float end_width, float end_spread);
    void createTrailFromPoints(common::CVector3f *start_point, common::CVector3f *end_point,
                               float size, float alpha, float lifetime,
                               platform::SMRGLTextureBasic *texture_ptr);
    void createShell(const common::CVector3f &position, const common::CVector3f &euler_angles,
                     const common::CVector3f &velocity, CKeyFramedModel &model) override;
    void createPopcorn(common::CVector3f *position, common::CVector3f *velocity);
    void createRainDrop(common::CVector3f *position, common::CVector3f *velocity);
    void forgetActor(const CDemonActor &actor) override;
    // Every effect ends, then what save writes is read.
    void load(common::CTextScanner &scanner);
    // A heading, the craters' version, then each of the 20 craters' state, as a save holds them.
    static void save(CSaveText &save);
    // Whether any is in its last frame.
    [[nodiscard]] bool hasActiveMuzzleFlash() const;

    // Those made since the last init, the ended among them, as long as nothing newer has taken
    // their place.
    [[nodiscard]] std::span<const CSmokeParticle> getSmoke() const;
    [[nodiscard]] std::span<const CSpark> getSparks() const;
    [[nodiscard]] std::span<const CMuzzleFlash> getMuzzleFlashes() const;
    [[nodiscard]] std::span<const CBulletHole> getBulletHoles() const;
    [[nodiscard]] std::span<const CShell> getShells() const;

    // The models a flaming stake, the three fireballs, large, small and green, the gun flash
    // and the bits of debris are drawn with.
    [[nodiscard]] const CKeyFramedModelInstance &getStakeModel() const;
    [[nodiscard]] const CKeyFramedModelInstance &getFireballModel() const;
    [[nodiscard]] const CKeyFramedModelInstance &getSmallFireballModel() const;
    [[nodiscard]] const CKeyFramedModelInstance &getGreenFireballModel() const;
    [[nodiscard]] const CKeyFramedModelInstance &getGunFlashModel() const;
    [[nodiscard]] std::span<const CKeyFramedModelInstance> getDebrisModels() const;
    // The textures of a bullet hole, a spark and a blue spark.
    [[nodiscard]] const platform::SMRGLTextureBasic &getBlackHoleTexture() const;
    [[nodiscard]] const platform::SMRGLTextureBasic &getSparkTexture() const;
    [[nodiscard]] const platform::SMRGLTextureBasic &getBlueSparkTexture() const;
    // The frames a gun's flames burn through, and the lightning bolts' textures.
    [[nodiscard]] std::span<const platform::SMRGLTextureBasic> getGunFlameTextures() const;
    [[nodiscard]] std::span<const platform::SMRGLTextureBasic> getLightningBoltTextures() const;

private:
    void loadStakeAssets();
    void loadFireBallAssets();
    // Rocks borrow their models from whoever throws them.
    static void loadRockAssets();
    void loadDynamiteAssets();
    void loadGunFlameAssets();
    void loadGunFlashAssets();
    void loadLightningBoltAssets();
    void loadDebrisAssets();
    // Whether the surface takes a hole there, with none already as near as one covers.
    [[nodiscard]] bool takesBulletHole(const common::CVector3f &impact_pos,
                                       const common::CVector3f &surface_normal,
                                       CDemonActor *hit_actor) const;
    void renderHole(const SActorRenderOwners &owners, const CBulletHole &hole);
    [[nodiscard]] engine::SBulletHoles getBulletHoleLook() const;
    void throwChips(const common::CVector3f &impact_pos, EGroundType ground);
    void playRicochet(const common::CVector3f &impact_pos, EGroundType ground);

    SFireEffectOwners owners_;
    CRingPool<CSmokeParticle, kMaxSmoke> smoke_;
    CRingPool<CSpark, kMaxSparks> sparks_;
    CRingPool<CMuzzleFlash, kMaxMuzzleFlashes> muzzle_flashes_;
    CRingPool<CBulletHole, kMaxBulletHoles> bullet_holes_;
    CRingPool<CShell, kMaxShells> shells_;
    CShell::LandingSounds landing_sounds_{};
    CKeyFramedModelInstance stake_model_;
    CKeyFramedModelInstance fireball_model_;
    CKeyFramedModelInstance small_fireball_model_;
    CKeyFramedModelInstance green_fireball_model_;
    CKeyFramedModelInstance gun_flash_model_;
    std::array<CKeyFramedModelInstance, kDebrisModelCount> debris_models_;
    platform::SMRGLTextureBasic black_hole_texture_{.texture_name = "BHOLE.RAW"};
    // By a spark's type: plain, blue, green and red.
    std::array<platform::SMRGLTextureBasic, 4> spark_textures_{{{.texture_name = "SPARK.RAW"},
                                                                {.texture_name = "BLUSPARK.RAW"},
                                                                {.texture_name = "GRNSPARK.RAW"},
                                                                {.texture_name = "REDSPARK.RAW"}}};
    std::array<platform::SMRGLTextureBasic, CSmokeParticle::kFrameCount> smoke_textures_;
    std::array<platform::SMRGLTextureBasic, kGunFlameFrameCount> gun_flame_textures_;
    std::array<platform::SMRGLTextureBasic, kLightningBoltTextureCount> lightning_bolt_textures_;
};

} // namespace nocturne::core
