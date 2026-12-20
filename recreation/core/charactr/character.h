#pragma once

#include "common/fwd.h"
#include "core/actor/demonactor.h"
#include "core/charactr/healthbarmode.h"
#include "core/charactr/walkstate.h"
#include "core/cloth/clothlist.h"
#include "core/fwd.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// An actor with a body, that walks, carries, is hurt and dies. The virtual functions not ported
// yet quit when called.
class CCharacter : public CDemonActor {
public:
    // Abstract: missions can't hold one.
    static const CDemonActorType kType;

    // The cylinder a character collides as, at its model's size: its radius, and its bottom and
    // top up from its place. A top below the bottom stands for the model's own top.
    struct SCollisionCylinder {
        float radius = 0.0F;
        float bottom = 0.0F;
        float top = 0.0F;
    };
    // A top that leaves the model's own.
    static constexpr float kNoCylinderTop = -999.0F;

    // Its model is found among those the classes hold.
    explicit CCharacter(CActor &classes);
    ~CCharacter() override;
    CCharacter(const CCharacter &) = delete;
    CCharacter &operator=(const CCharacter &) = delete;
    CCharacter(CCharacter &&) = delete;
    CCharacter &operator=(CCharacter &&) = delete;

    // Picks up what it carries, finds its model at its size, takes the box its bones make and
    // loads its cloth. With no descriptive name, it is named after its class.
    void setup() override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    // The box computeBoundingBox last took.
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    // Passed through by a line of sight and once dead; met as its body by a shot or a laser,
    // and as its cylinder by anything else.
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    int isInMotion() override;
    void setPositionAndOrientation(common::CVector3f *new_position,
                                   common::CVector3f *new_orientation) override;
    void drop(CDemonActor *carrier, common::CVector3f *drop_position) override;
    void spawnFlies(int fly_count, float spawn_radius) override;
    void calculateChecksum(std::uint32_t *out_crc) override;
    void archive(CActorArchive &actor_archive) override;
    virtual void applyDamage(int damage_type, float damage_amount);
    virtual void kill(int damage_type, common::CVector3f *damage_direction, float impact_force);
    virtual int isInvulnerable();
    virtual int isGrabbable(CDemonActor *grabber);
    virtual int canBeGrabbed(CDemonActor *grabber, int grab_type);
    virtual int getGrabbed(CDemonActor *grabber, int grab_type);
    virtual void releaseFromGrab();
    // What holds the character; null for nothing.
    virtual CDemonActor *getGrabber();
    virtual void releaseVictim();
    virtual void onVictimLost(CDemonActor *lost_actor);
    virtual int checkCylinderCollisionWorld(common::CVector3f *world_point, float tolerance,
                                            SDamageInfo *damage_info);
    virtual int testDamageLine(common::CVector3f *start, common::CVector3f *end,
                               SDamageInfo *damage_info, common::CVector3f *out_hit);
    virtual void processDamage(SDamageInfo *damage_info);
    virtual EDeathState getDeathState();
    virtual int attractActorToward(CDemonActor *actor, common::CVector3f *target_local_point);
    virtual int canBeAttracted(common::CVector3f *out_attract_position);
    virtual int getPartDominantBone(int part_index);
    virtual void setDoorTarget(CDoor *door_target);
    virtual void clearDoorTarget();
    virtual int hasDoorTarget();
    virtual void dropCarriedObject(int hand_index, common::CVector3f *drop_direction);
    virtual common::CMatrix3x4f *getCarryObjToBodyXForm(int hand_index,
                                                        common::CMatrix3x4f *out_matrix);
    virtual void setWalkTarget(CDemonActor *target, float min_distance, float max_distance);
    virtual void setWalkTargetImmediate(CDemonActor *target);
    virtual void setWalkTimeout(float timeout);
    virtual int isWalkComplete();

    int walkToPoint(common::CVector3f *target_pos, CPathMap *path_map, common::CVector3f *direction,
                    float min_distance, float max_distance);
    void turnTowardPoint(common::CVector3f *target);
    // Moved by the velocity, in its own frame, against the set, then put on its ground.
    void moveAndCollide(const common::CVector3f &velocity);
    // Whether it still needs moving: not while standing still on its ground.
    [[nodiscard]] bool needsPhysicsUpdate();
    // The turn gathered over the frame taken.
    void preProcess();
    // The frame's start for every character: its health bar posted when it is always shown, its
    // ground found again when it doesn't know it or stands on a platform, which raises it with the
    // platform first. Whether it goes on to move: not when drawn into the camera's backdrop, nor
    // standing on nothing with no hero near.
    [[nodiscard]] bool processCharacter(float delta_time);
    // The body, skinned and lit at the level its size on the screen picks.
    void renderCharacter(const SActorRenderOwners &owners);
    void renderAttachedModels();
    void igniteBone(common::CVector3f *position, int fire_type, int flame_type, float flame_scale,
                    int include_hero);
    void processDamageDecals();
    void spawnGoreAtBone(int part_index, int bone_index, float chance);
    void spawnBloodAtBone(int part_index, int bone_index, float chance);
    void shatter();
    void dismember(common::CVector3f *impact_point, float impact_force, int render_in_background);
    void detachBodyPart(int part_index, common::CVector3f *initial_velocity,
                        int render_in_background);
    void dismemberPartInternal(CBodyPart *body_part, int part_index, int render_in_background);
    void followActor(CDemonActor *actor, float min_dist, float max_dist, int *out_state);
    int processWalking(float delta_time);
    void pickupObjectNow(int hand_index, CDemonActor *object, float blend_time);
    void dropAllCarriedObjects();
    void updateCarriedObjects(float delta_time);
    [[nodiscard]] bool isCarryingAnything() const;
    int initGesture(char *motion_name);
    // The box the model's posed bones take up; none without a model.
    void computeBoundingBox();
    void findSomethingToLookAt(float delta_time, int disable_search);
    void setLookAtTarget(CDemonActor *target);
    // Turned to the orientation, the frame's root motion and move turning with it.
    void setCharacterOrientation(const common::CVector3f &orientation);
    // The pose finished for the frame: its bones, its box, and its cloth while it is seen or
    // dying.
    void applyGestureLookAt(float delta_time);
    int updateWanderToWaypoint(float delta_time, char *pattern);
    // The layer action played on toward the pose, as far as the time takes it, which is taken:
    // the pose it ended at, or -1 while it is still under way.
    int advanceLayerAction(float &remaining_time, int target_pose);
    // A motion layered over the body taking its arms from one pose to another: played forward
    // only (kForwardLayerAction), back only (kBackLayerAction), or either way (kEitherWayLayerAction).
    void addLayerAction(int from_pose, int to_pose, std::string_view motion_name, int direction);
    static constexpr int kForwardLayerAction = 1;
    static constexpr int kBackLayerAction = -1;
    static constexpr int kEitherWayLayerAction = 0;
    float getLayerActionBlendWeight(int state_index);
    // At either end of its layer action, the action starting the quickest way from there toward
    // the pose.
    void chooseNextLayerAction(int target_pose);
    // Its breath, seen standing in fog below freezing.
    void processSmoking(float delta_time);
    // A motion's signal: a foot landing steps, louder running.
    int processMotion(int signal);
    // A step aside from the nearest hero's way: kStayPut, kWalkAside or kRunAside.
    int moveOutOfHeroWay(float delta_time);
    static constexpr int kStayPut = 0;
    static constexpr int kWalkAside = 1;
    static constexpr int kRunAside = 2;
    void playSoundWithCooldown(char *sound_name);

    // The character's body and the motions it plays.
    [[nodiscard]] CDeformableModelInstance &getModel();
    [[nodiscard]] float getHitPoints() const;
    [[nodiscard]] float getMaxHitPoints() const;
    void setHitPoints(float hit_points);
    // What the hand carries; null for nothing.
    [[nodiscard]] CDemonActor *getCarriedActor(std::size_t hand) const;
    // The event raised when the hero talks to the character.
    [[nodiscard]] const std::string &getTalkToMeEvent() const;
    // How the grabber holds the character, kOrdinaryGrab unless it says otherwise.
    [[nodiscard]] int getGrabbedType() const;
    [[nodiscard]] const CClothList &getClothList() const;
    [[nodiscard]] CClothList &getClothList();
    // The character's size, as a multiple of its model's.
    [[nodiscard]] float getSizeScale() const;
    [[nodiscard]] EHealthBarMode getHealthBarMode() const;
    void setHealthBarMode(EHealthBarMode health_bar_mode);
    // The name the character is shown by, marked for translation.
    [[nodiscard]] const std::string &getDescriptiveName() const;
    // The layer action the character is in, and how far through it.
    [[nodiscard]] int getLayerActionIndex() const;
    [[nodiscard]] float getLayerActionT() const;
    // Whether this frame's opaque pass drew the body.
    [[nodiscard]] bool wasRenderedOpaque() const;
    [[nodiscard]] const SCollisionCylinder &getCollisionCylinder() const;
    // How high the ground under it stands, and whether it is on it.
    [[nodiscard]] float getGroundHeight() const;
    [[nodiscard]] bool isOnGround() const;
    // How fast it rose or fell as it last moved.
    [[nodiscard]] const common::CVector3f &getVelocity() const;
    // How far it is moved this frame besides its motion, in its own frame.
    [[nodiscard]] const common::CVector3f &getPositionDelta() const;
    void setPositionDelta(const common::CVector3f &position_delta);
    // The turn gathered over the frame, which preProcess takes.
    [[nodiscard]] float getTurnAngleAccumulator() const;
    void setTurnAngleAccumulator(float turn_angle);
    // The first actor its last move met; null for none.
    [[nodiscard]] CDemonActor *getLastCollisionActor() const;

    // How near a hero must come for a character standing on nothing to move: within max across,
    // and min above or below.
    struct SDetectionRange {
        float min = 0.0F;
        float max = 0.0F;
    };
    [[nodiscard]] float getGroundProbeRadius() const;
    [[nodiscard]] const SDetectionRange &getDetectionRange() const;

    // One for each hand.
    static constexpr std::size_t kCarryHands = 2;
    static constexpr int kOrdinaryGrab = 0;

protected:
    // For a derived class whose older files held these apart from the rest of the fields, or
    // only CDemonActor's.
    void archiveDemonActorFields(CActorArchive &actor_archive);
    void archiveGrabbedBy(CActorArchive &actor_archive);
    void archiveHitPoints(CActorArchive &actor_archive);
    // What the left hand, then the right, carries.
    void archiveCarryObjects(CActorArchive &actor_archive);
    void archiveCarriedActor(CActorArchive &actor_archive, std::size_t hand,
                             std::string_view description);
    void archiveClothList(CActorArchive &actor_archive);
    void archiveLayerAction(CActorArchive &actor_archive);
    void clearGrabbedType();
    // Nothing grabbing it, however it was held.
    void clearGrabbedBy();
    // Off the ground, as a jump leaves it, until it next finds it.
    void leaveGround();
    // On the ground, as a landing finds it.
    void touchGround();
    // Below full, the amount back, up to full; over full, as many as it has.
    void regainHitPoints(float amount);
    // Nothing grabbing it, and nothing carried, without dropping what was.
    void forgetGrabAndCarried();
    // The first layer action, from its start.
    void resetLayerAction();
    struct SLayerAction {
        int from_pose = 0;
        int to_pose = 0;
        std::string motion_name;
        int direction = kEitherWayLayerAction;
        float duration = 0.0F;
    };
    // One of the layer actions added, in the order they were.
    [[nodiscard]] const SLayerAction &getLayerAction(int index) const;
    // The nearest hero's time in its way started over.
    void resetHeroProximityTimer();

private:
    // Written: how many hands carry something, then each such hand and what it carries.
    void archiveCarriedActors(CActorArchive &actor_archive);
    // Each layer action's length from its motion, and the quickest time between any two poses.
    void buildLayerActionTimes();

protected:
    void setVelocity(const common::CVector3f &velocity);
    void setCollisionCylinder(const SCollisionCylinder &collision_cylinder);
    void setCollisionRadius(float radius);
    void setCollisionTop(float top);
    // The radius the ground is looked for under the character with, which the original named its
    // collision cylinder's height.
    void setGroundProbeRadius(float radius);
    void setDetectionRange(const SDetectionRange &detection_range);
    // Drawn into the camera's backdrop: a body left lying where it fell.
    void setRenderActive(bool render_active);

private:
    static constexpr float kFullHitPoints = 100.0F;
    // The step the cloth is moved on by as it is set up, and the floor below it then: none.
    static constexpr float kClothSettleTime = 0.05F;
    static constexpr float kNoFloor = 9999.0F;
    static constexpr SCollisionCylinder kDefaultCylinder{
        .radius = 2.0F, .bottom = 2.0F, .top = kNoCylinderTop};
    static constexpr float kDefaultGroundProbeRadius = 1.0F;
    static constexpr SDetectionRange kDefaultDetectionRange{.min = 20.0F, .max = 50.0F};

    CActor &classes_;
    CDeformableModelInstance model_;
    SCollisionCylinder collision_cylinder_ = kDefaultCylinder;
    bool render_active_ = false;
    // Whether the opaque pass drew it last, which the tinted pass draws its flames over.
    bool was_rendered_opaque_ = false;
    float hit_points_ = kFullHitPoints;
    float max_hit_points_ = kFullHitPoints;
    std::array<CDemonActor *, kCarryHands> carried_actors_{};
    std::string talk_to_me_event_;
    CDemonActor *grabbed_by_ = nullptr;
    int grabbed_type_ = kOrdinaryGrab;
    CClothList cloth_list_;
    float size_scale_ = 1.0F;
    EHealthBarMode health_bar_mode_ = EHealthBarMode::kNone;
    std::string descriptive_name_;
    int layer_action_index_ = 0;
    float layer_action_t_ = 0.0F;
    // Room for any game's: Nocturne held 20 of each, BW1 and BW2 22, BW3 33.
    static constexpr std::size_t kMaxLayerActions = 33;
    static constexpr std::size_t kPoseCount = 33;
    std::vector<SLayerAction> layer_actions_;
    // The seconds the quickest way from one pose to another takes, as the original worked it.
    std::array<std::array<float, kPoseCount>, kPoseCount> pose_times_{};
    CBoundingBox3D bounding_box_;
    // The original's closest distance threshold: kNoFloor until the ground is found.
    float ground_height_ = kNoFloor;
    bool on_ground_ = false;
    common::CVector3f velocity_;
    common::CVector3f position_delta_;
    float turn_angle_accumulator_ = 0.0F;
    // The original's g_LastCollisionActor.
    CDemonActor *last_collision_actor_ = nullptr;
    float ground_probe_radius_ = kDefaultGroundProbeRadius;
    SDetectionRange detection_range_ = kDefaultDetectionRange;
    // How long the nearest hero has stood in its way.
    float hero_proximity_timer_ = 0.0F;
    // What the script last told it to walk to, and how far along it is.
    CDemonActor *walk_to_target_ = nullptr;
    EWalkState walk_state_ = EWalkState::kIdle;
};

} // namespace nocturne::core
