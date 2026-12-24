#pragma once

#include "common/fwd.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/fwd.h"
#include "core/location.h"
#include "engine/fwd.h"

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {

// Whether an actor has come into the mission yet, or gone from it.
enum class EActorLifecycleState : std::uint8_t {
    kNotCreated = 0,
    kCreated = 1,
    kDestroyed = 2,
};

// Where an actor was when last drawn, and which passes must draw it again, a bit each; a new
// actor is at the origin with every pass due. The scene's opaque and tinted passes and the
// spotlights' keep their bit set while the actor drew something in them; once it drew into any
// spotlight's map it stays lit by one until the camera changes.
struct SDrawnTransform {
    static constexpr std::uint32_t kEveryPass = 0x1f;
    static constexpr std::uint32_t kDynamicLightPass = 0x1;
    static constexpr std::uint32_t kSpotlightPass = 0x2;
    static constexpr std::uint32_t kOpaquePass = 0x4;
    static constexpr std::uint32_t kTransparentPass = 0x8;
    static constexpr std::uint32_t kBackgroundPass = 0x10;
    static constexpr std::uint32_t kLitBySpotlight = 0x20;

    common::CVector3f position;
    common::CVector3f orientation;
    std::uint32_t dirty_flags = kEveryPass;
};

// Anything a mission places: what every actor class has, and what each may do differently. The
// virtual functions not ported yet quit when called.
class CDemonActor {
public:
    // Abstract: missions can't hold one.
    static const CDemonActorType kType;

    // Plays its sounds where the classes do.
    explicit CDemonActor(const CActor &classes);
    // For a class whose constructor isn't ported yet; such an actor playing a sound is fatal.
    CDemonActor();
    virtual ~CDemonActor();
    CDemonActor(const CDemonActor &) = delete;
    CDemonActor &operator=(const CDemonActor &) = delete;
    CDemonActor(CDemonActor &&) = delete;
    CDemonActor &operator=(CDemonActor &&) = delete;

    // Ready for play once the mission has loaded every actor: its angles brought to within pi.
    virtual void setup();
    virtual void process(float delta_time);
    virtual int renderOpaque(const SActorRenderOwners &owners);
    virtual int renderTransparent(const SActorRenderOwners &owners);
    virtual void renderBackground(int layer_flag, const SActorRenderOwners &owners);
    virtual CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box);
    // A step where the actor stands, or at the point in its own frame, on the ground there,
    // heard within 100 of the camera; a handle for its sound, or 0 when none plays.
    virtual std::uint32_t processFootstep(float volume);
    virtual std::uint32_t processFootstepAtOffset(const common::CVector3f &location, float volume);
    // The step's sound at the point in the world, for the ground it is on.
    virtual std::uint32_t handleFootstep(const common::CVector3f &position, EGroundType ground_type,
                                         float volume);
    // A sound by its name, as CSound::playSound reads one, where the actor is as it starts; a
    // handle for it, or 0 when none plays.
    virtual std::uint32_t playSound(char *sound_name);
    // The same, following the actor as it moves.
    virtual std::uint32_t playAmbientSound(char *sound_name);
    // Each as above, heard delay seconds later.
    virtual std::uint32_t playSoundWithDelay(char *sound_name, float delay);
    virtual std::uint32_t playAmbientSoundWithDelay(char *sound_name, float delay);
    virtual ECollisionType getCollisionType(SCollisionInfo *collision_info);
    // How high the ground stands under the actor's cylinder of the radius, the geometry or
    // another actor; the way it faces goes out when asked for. The actor stands on the platform
    // it finds, if it is one. Fatal for a class whose constructor isn't ported yet.
    virtual float cylinderGroundCheck(float radius, common::CVector3f *out_normal);
    // What the actor's surface is made of, for the footsteps on it.
    virtual EGroundType getGroundType();
    virtual int getBlockVirtualDirectorFlag();
    virtual int allowBulletHoles();
    // As the set is loaded: casts what the actor keeps paths out of into the set's voxels.
    // Nothing for most actors.
    virtual void updateCollisionData(CDemonSet &set);
    virtual int getTargetPoints(common::CVector3f *out_points_array);
    virtual void renderTargetPoints();
    // Whether the actor moves, as motion triggers and turrets sense it.
    virtual int isInMotion();
    virtual float evaluateTriggerCondition(CDemonActor *querying_actor,
                                           common::CVector3f *query_position);
    virtual int processActionButton();
    virtual void setPositionAndOrientation(common::CVector3f *new_position,
                                           common::CVector3f *new_orientation);
    virtual void onPickup(CDemonActor *owner);
    virtual int shouldIgnoreForTargeting();
    virtual int getAllowedMeleeAttackTypes();
    virtual int processMeleeHit(int hit_type);
    virtual void fillAttackDamageInfo(int attack_flags, SDamageInfo *out_damage_info,
                                      CDemonActor *victim);
    virtual void playAttackHitEffects(int attack_flags, SDamageInfo *damage_info,
                                      CDemonActor *victim);
    virtual int canPickup(CDemonActor *picker);
    virtual void pickup(CDemonActor *carrier);
    virtual void onDropped(common::CVector3f *drop_position);
    virtual void drop(CDemonActor *carrier, common::CVector3f *drop_position);
    virtual CDemonActor *getCarrier();
    virtual void getInteractionInfo(SInteractionInfo *out_info);
    virtual int startInteraction(CDemonActor *user);
    virtual int updateInteraction(common::UOrientationVector *user_orientation,
                                  SPlayerInput *player_control);
    virtual void stopInteraction(CDemonActor *user);
    // So many flies gathering about the actor, so many a minute, unless it has some.
    virtual void spawnFlies(int fly_count, float flies_per_minute);
    virtual int testCylinderCollision(SCollisionReturnInfo *collision_info, float tolerance);
    virtual int testLineIntersection(common::CVector3f *line_start, common::CVector3f *line_end,
                                     common::CVector3f *out_intersection_point);
    virtual void onLaserHit(SLaserInfo *laser_info);
    // For a class with a shape of its own: how far along the ray, 0 to 1, it meets the shape, in
    // the actor's own frame, and the way the shape faces there; any other number for a miss.
    // Fatal for any other class.
    virtual float customRayIntersect(common::CVector3f *ray_origin,
                                     common::CVector3f *ray_direction,
                                     common::CVector3f *out_normal);
    virtual void customIntersectCylinderXZ(SIntersectXZCylinder *cylinder);
    virtual int customGetFloorHeight(common::CVector3f *position, float search_radius,
                                     float *out_floor_height);
    virtual CPathMap *getPathMap();
    virtual void calculateChecksum(std::uint32_t *out_crc);
    // The original's quit when called, since nothing can be just a CDemonActor.
    // nocedit 0x00408b50
    // bw2 0x00408a20
    [[nodiscard]] virtual const CDemonActorType &getActorType() const = 0;
    // Reads the class's own fields, between the tags load reads, after its parent's.
    virtual void archive(CActorArchive &actor_archive);

    // The renderer moved to the actor's place and turned by its orientation, until the restore.
    void setupRenderState(engine::CDemonRenderer &renderer) const;
    static void restoreRenderState(engine::CDemonRenderer &renderer);
    [[nodiscard]] std::string_view getActorClassName() const;
    [[nodiscard]] const std::string &getActorName() const;
    void setActorName(std::string_view actor_name);
    [[nodiscard]] const CLocation &getLocation() const;
    void setLocation(const CLocation &location);
    // Pitch, bank and heading in radians, as x, y and z.
    [[nodiscard]] const common::CVector3f &getOrientation() const;
    void setOrientation(const common::CVector3f &orientation);
    // Each angle brought to within pi, and the transforms turned by them from here on.
    void updateOrientationMatrix();
    common::CVector3f *transformVector(common::CVector3f *output, common::CVector3f *input);
    // Turned back by the orientation as last updated.
    common::CVector3f *inverseTransformVector(common::CVector3f *output_vector,
                                              common::CVector3f *input_vector);
    // The turn the orientation last updated to.
    [[nodiscard]] const common::CMatrix3x3f &getOrientationMatrix() const;
    // Turned by the orientation as last updated, then moved to the actor's position.
    common::CVector3f *localToWorldPoint(common::CVector3f *output_world_point,
                                         common::CVector3f *input_local_point);
    common::CVector3f *worldToLocalPoint(common::CVector3f *output_local_point,
                                         common::CVector3f *input_world_point);
    // The box the actor takes up in the world as it collides: its cylinder's from the collision
    // info, its own box turned and moved to its place for a mesh or a custom shape, and a point
    // far off for none.
    [[nodiscard]] CBoundingBox3D getWorldBoundingBox(const SCollisionInfo &collision_info,
                                                     ECollisionType collision_type);
    // Where the ray, from its origin as far as its direction reaches and boxed as given, meets the
    // actor as its collision type and info say, by its model's exact triangles unless they are
    // skipped; none when it misses. The normal is in the world.
    [[nodiscard]] std::optional<SActorRayHit>
    rayIntersect(const common::CVector3f &ray_origin, const common::CVector3f &ray_direction,
                 const CBoundingBox3D &ray_bbox, const SCollisionInfo &collision_info,
                 ECollisionType collision_type, bool skip_exact_collisions);
    // Writes the actor as load reads it, its fields a level further in than its tags. An actor
    // with no name is fatal.
    void save(CSaveText &save, const SActorArchiveOwners &owners);
    // Reads the actor as a mission or save file holds it: a start tag with its class and name,
    // the class's fields, and an end tag that repeats both. A tag naming another class or actor
    // is fatal. Each class's fields are read as the version the file saved them in.
    void load(common::CTextScanner &scanner, const SActorArchiveOwners &owners);
    [[nodiscard]] EActorLifecycleState getLifecycleState() const;
    void setLifecycleState(EActorLifecycleState lifecycle_state);
    // The chance the actor is created when its creation event comes.
    [[nodiscard]] float getCreateProbability() const;
    // The event that creates the actor, or "none".
    [[nodiscard]] const std::string &getCreateEvent() const;
    // Drawn with the transparent things, after the rest.
    [[nodiscard]] bool isTransparent() const;
    void setTransparent(bool transparent);
    // Drawn with the opaque things.
    [[nodiscard]] bool isRenderable() const;
    void setRenderable(bool renderable);
    // Left out of the set's collisions.
    [[nodiscard]] bool isCollisionDisabled() const;
    void setCollisionDisabled(bool collision_disabled);
    // Where the actor was when last drawn into a camera's background, and which of the
    // background's passes must draw it again, a bit each.
    [[nodiscard]] const SDrawnTransform &getDrawnTransform() const;
    void setDrawnTransform(const SDrawnTransform &drawn_transform);
    // How much larger than its model the actor is drawn along each axis, in 16.16.
    [[nodiscard]] const common::CVector3i &getScale() const;
    void setScale(const common::CVector3i &scale);

    // The platform the last ground check found the actor on; null for none.
    [[nodiscard]] CPlatform *getStandingPlatform() const;
    // How far the platform the actor stands on carried it, and turned it, since the actor last
    // moved with it.
    [[nodiscard]] const common::CVector3f &getPlatformPositionDelta() const;
    [[nodiscard]] const common::CVector3f &getPlatformOrientationDelta() const;
    void setPlatformDeltas(const common::CVector3f &position_delta,
                           const common::CVector3f &orientation_delta);

    // The set processes its actors by this, lowest first, those of one order as it lists them.
    [[nodiscard]] int getProcessOrder() const;
    // Left out when the set processes its actors.
    [[nodiscard]] bool isProcessDisabled() const;
    // Its place in the set's list, which the set numbers as each frame's actors process, so
    // actors of one class can each start their choices somewhere else.
    [[nodiscard]] int getListIndex() const;
    void setListIndex(int list_index);

    // A scale of 1 in 16.16.
    static constexpr int kUnitScale = 0x10000;
    // Most actors' process order; platforms come before them and triggers after.
    static constexpr int kDefaultProcessOrder = 100;

protected:
    void setProcessOrder(int process_order);
    void setProcessDisabled(bool process_disabled);
    // The platform's carry taken up: the height's, by a character standing in place.
    void clearPlatformHeightDelta();
    // The set the actor is in. Fatal for a class whose constructor isn't ported yet.
    [[nodiscard]] IActorSet &getSet() const;

    // The actor's part of its footstep sounds' names.
    void setFootstepSoundCode(std::string_view footstep_sound_code);

    // In the actor's place and turn, draws only while its box is visible; whether it was.
    bool renderIfBoxVisible(const SActorRenderOwners &owners, const std::function<void()> &draw);
    // The model at its frame, with the model's own flags, the same way.
    bool renderModelIfBoxVisible(CKeyFramedModelInstance &model, float animation_frame,
                                 const SActorRenderOwners &owners);

private:
    [[nodiscard]] std::optional<SActorRayHit> rayMeetsShape(const common::CVector3f &ray_origin,
                                                            const common::CVector3f &ray_direction,
                                                            const SCollisionInfo &collision_info,
                                                            ECollisionType collision_type);
    [[nodiscard]] IActorSounds &getSounds() const;

    // Null for a class whose constructor isn't ported yet.
    IActorSounds *sounds_ = nullptr;
    IFireEffects *fire_effects_ = nullptr;
    IGoreEffects *gore_effects_ = nullptr;
    IActorSet *set_ = nullptr;
    CPlatform *standing_platform_ = nullptr;
    common::CVector3f platform_position_delta_;
    common::CVector3f platform_orientation_delta_;
    std::string actor_name_;
    std::string footstep_sound_code_ = "str";
    CLocation location_;
    common::CVector3f orientation_;
    common::CMatrix3x3f orientation_matrix_;
    EActorLifecycleState lifecycle_state_ = EActorLifecycleState::kNotCreated;
    float create_probability_ = 1.0F;
    std::string create_event_ = "none";
    bool transparent_ = false;
    bool renderable_ = true;
    bool collision_disabled_ = false;
    SDrawnTransform drawn_transform_;
    common::CVector3i scale_{.x = kUnitScale, .y = kUnitScale, .z = kUnitScale};
    // The original's health field, which the set processes its actors in the order of.
    int process_order_ = kDefaultProcessOrder;
    bool process_disabled_ = false;
    // The original's set_list_index.
    int list_index_ = 0;
};

} // namespace nocturne::core
