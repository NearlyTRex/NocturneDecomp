#pragma once

#include "common/fwd.h"
#include "common/math/matrix3x4f.h"
#include "core/actor/demonactor.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/charactr/healthbarmode.h"
#include "core/charactr/walkstate.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fwd.h"
#include "core/gore/bloodtype.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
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
    void spawnFlies(int fly_count, float flies_per_minute) override;
    void calculateChecksum(std::uint32_t *out_crc) override;
    void archive(CActorArchive &actor_archive) override;
    // A blow of the kind and amount, unless it is dying or dead.
    virtual void applyDamage(EDamageType damage_type, float damage_amount);
    // A blow it can't live through, unless it is dying or dead, dropping all it carries. The way
    // the blow goes may be null, and a force below 0 is the usual one.
    virtual void kill(EDamageType damage_type, const common::CVector3f *damage_direction,
                      float impact_force);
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
    // The actor's point drawn to where the character holds what it grabs; 0 when it holds nothing.
    virtual int attractActorToward(CDemonActor *actor, common::CVector3f *target_local_point);
    // Where that is, and whether it is holding anything.
    virtual int canBeAttracted(common::CVector3f *out_attract_position);
    virtual int getPartDominantBone(int part_index);
    // The door to walk to, stand at and turn to.
    virtual void setDoorTarget(CDoor *door_target);
    // Its door opened, when it has one, and no door to walk to.
    virtual void clearDoorTarget();
    // 1 while it has no door to walk to, else 0.
    virtual int hasNoDoorTarget();
    // What the hand holds is let go, thrown in the direction, which is in the character's space,
    // or just dropped with none.
    virtual void dropCarriedObject(int hand_index, common::CVector3f *drop_direction);
    // Where what the hand carries goes in the character's space.
    virtual common::CMatrix3x4f *getCarryObjToBodyXForm(int hand_index,
                                                        common::CMatrix3x4f *out_matrix);
    // A walk to the target, to within the least distance of it and hurrying past the most; to
    // what isn't a character it may give up in time, by the game. None stops the walk.
    virtual void setWalkTarget(CDemonActor *target, float min_distance, float max_distance);
    // Turning on the spot to face the target, by the game given up in time where it stands.
    virtual void setWalkTargetImmediate(CDemonActor *target);
    // The seconds before a walk gives up and puts it on its target; below 0 for none.
    virtual void setWalkTimeout(float timeout);
    // 1 once it has nowhere to walk or has stopped, with no door to walk to.
    virtual int isWalkComplete();

    // A step toward the point, along the path map's way while far or up or down from it and
    // straight on near it, the direction kept off it, turned with the character, and as far as
    // it may turn toward it. 1 once within the least distance of being that far off and the
    // most of facing that way, otherwise 0.
    int walkToPoint(common::CVector3f *target_pos, CPathMap *path_map, common::CVector3f *direction,
                    float min_distance, float max_distance);
    void turnTowardPoint(common::CVector3f *target);
    // Moved by the velocity, in its own frame, against the set, then put on its ground.
    void moveAndCollide(const common::CVector3f &velocity);
    // Whether it still needs moving: not while standing still on its ground.
    [[nodiscard]] bool needsPhysicsUpdate();
    // The turn gathered over the frame taken.
    void preProcess();
    // The frame's start for every character: its line run down, its health bar posted when it is
    // always shown, its ground found again when it doesn't know it or stands on a platform, which
    // raises it with the platform first. Whether it goes on to move: not when drawn into the
    // camera's backdrop, nor standing on nothing, with no hero near and nowhere to walk.
    [[nodiscard]] bool processCharacter(float delta_time);
    // The body, skinned and lit at the level its size on the screen picks.
    void renderCharacter(const SActorRenderOwners &owners);
    // The stakes stuck in the parts it still has.
    void renderAttachedModels(const SActorRenderOwners &owners);
    void igniteBone(common::CVector3f *position, int fire_type, int flame_type, float flame_scale,
                    int include_hero);
    // A stake left where the set's last ray met its body; five at most, any more leaving none.
    void addDamageDecal();
    // Blood from each stake now and then.
    void processDamageDecals();
    // Once the part is gone, a drop from the bone as likely as the chance: to its side, or up.
    void spawnGoreAtBone(int part_index, int bone_index, float chance);
    void spawnBloodAtBone(int part_index, int bone_index, float chance);
    void shatter();
    // Every part taken off on its own, thrown the way the blow goes and spread by its force, 20
    // for one below 0, or at random without a way; the character itself is destroyed.
    void dismember(const std::optional<common::CVector3f> &impact, float impact_force,
                   EBodyPartBackground background);
    // The part, unless it is gone, on its own at the velocity, or thrown at random without one.
    void detachBodyPart(int part_index, const std::optional<common::CVector3f> &initial_velocity,
                        EBodyPartBackground background);
    // The parts it still has of these, together on one body part.
    void detachTogether(std::span<const int> parts,
                        const std::optional<common::CVector3f> &initial_velocity);
    // The part, unless it is gone, added to the body part with the stakes in it, and what the
    // hand on it holds dropped.
    void dismemberPartInternal(CBodyPart &body_part, int part_index,
                               EBodyPartBackground background);
    // A frame of a walk after the actor, the state it leaves: standing within the least distance,
    // walking out to the most, running beyond it, or no path. With no least distance it turns on
    // the spot to face the actor instead, walking while it turns.
    void followActor(CDemonActor *actor, float min_distance, float max_distance,
                     EWalkState &walk_state);
    // A frame of the walk the character was given, which moves it in place of its controls; 0
    // with none, 1 otherwise.
    int processWalking(float delta_time);
    // The console's note that a walk the script gave found no way, as a hero that stands for it
    // writes it.
    void noteLostWalk() const;
    // How long its line lasts; when that runs out, the script's speaker is let go of it.
    void setSpeechTimer(float seconds);
    [[nodiscard]] float getSpeechTimer() const;
    // The object taken up in the hand, unless the hand's part is gone, brought there over the time.
    void pickupObjectNow(int hand_index, CDemonActor *object, float blend_time);
    void dropAllCarriedObjects();
    // What it carries moved with its hands as they are posed.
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
    // A walk about the waypoints the pattern names, by turns; none for an empty one. Whether it
    // is under way.
    bool updateWanderToWaypoint(float delta_time, std::string_view pattern);
    // The layer action played on toward the pose, as far as the time takes it, which is taken:
    // the pose it ended at, or -1 while it is still under way.
    int advanceLayerAction(float &remaining_time, int target_pose);
    // A motion layered over the body taking its arms from one pose to another: played forward
    // only (kForwardLayerAction), back only (kBackLayerAction), or either way (kEitherWayLayerAction).
    void addLayerAction(int from_pose, int to_pose, std::string_view motion_name, int direction);
    static constexpr int kForwardLayerAction = 1;
    static constexpr int kBackLayerAction = -1;
    static constexpr int kEitherWayLayerAction = 0;
    // How far the layer action has the arms at the pose: as far through as it is toward its end
    // pose, and as far as it has to go from its start pose.
    [[nodiscard]] float getLayerActionBlendWeight(int pose);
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
    // Nothing within a tenth of a second of the last played so.
    void playSoundWithCooldown(std::string_view sound_name);

    // The character's body and the motions it plays.
    [[nodiscard]] CDeformableModelInstance &getModel();
    // Where the bone is in the world as the model is posed.
    [[nodiscard]] common::CVector3f getBoneWorldPosition(int bone_index);
    // The bone the rest of a skeleton hangs from.
    static constexpr int kRootBone = 0;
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
    [[nodiscard]] EBloodType getBloodType() const;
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
    // What it was told to walk to, and how the walk goes.
    [[nodiscard]] CDemonActor *getWalkTarget() const;
    [[nodiscard]] EWalkState getWalkState() const;
    [[nodiscard]] float getWalkTimeout() const;
    // The walk a script has it on, there or not; none for none. And one taken up where a save
    // left it.
    [[nodiscard]] std::optional<SScriptedWalk> getScriptedWalk() const;
    void resumeWalk(const SScriptedWalk &walk);
    // How far its motion steps it this frame and how far it may turn, which its walk goes by;
    // each character's frame gives them before it walks.
    void setWalkSteps(float walk_step, float turn_step);
    [[nodiscard]] float getTurnStep() const;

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
    void setGrabbedBy(CDemonActor *grabber, int grab_type);
    // Whether its model still shows the part; false without a model.
    [[nodiscard]] bool hasPart(int part_index) const;
    // Whether a stake is stuck in it, and in the part.
    [[nodiscard]] bool hasDamageDecals() const;
    [[nodiscard]] bool hasDamageDecalIn(int part_index) const;
    // Off the ground, as a jump leaves it, until it next finds it.
    void leaveGround();
    // On the ground, as a landing finds it.
    void touchGround();
    // Below full, the amount back, up to full; over full, as many as it has.
    void regainHitPoints(float amount);
    // Nothing grabbing it, and nothing carried, without dropping what was.
    void forgetGrabAndCarried();
    // The layer action, from its start.
    void startLayerAction(int index);
    struct SLayerAction {
        int from_pose = 0;
        int to_pose = 0;
        std::string motion_name;
        int direction = kEitherWayLayerAction;
        float duration = 0.0F;
    };
    // One of the layer actions added, in the order they were.
    [[nodiscard]] const SLayerAction &getLayerAction(int index) const;
    // Whether it has somewhere, or a door, a script sent it to.
    [[nodiscard]] bool isScriptedWalk() const;
    // The nearest hero's time in its way started over.
    void resetHeroProximityTimer();
    // The part whose loss makes the hand drop what it holds.
    void setCarryPart(std::size_t hand, int part_index);
    // The bone the hand holds things by; it can take nothing up without one.
    void setCarryBone(std::size_t hand, int bone_index);
    // Whether the motion playing is in one of the two states.
    [[nodiscard]] bool isInEitherState(int first, int second);
    // A cry by its sound's name, unless the last still sounds, or cutting that off.
    void cryOut(std::string_view sound_name);
    void cryOutOver(std::string_view sound_name);
    void silenceCry();
    // The flies a dead one draws, and how many come a minute.
    static constexpr int kDeathFlies = 50;
    static constexpr float kDeathFliesPerMinute = 25.0F;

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
    void setBloodType(EBloodType blood_type);

private:
    static constexpr float kFullHitPoints = 100.0F;
    // The step the cloth is moved on by as it is set up, and the floor below it then: none.
    static constexpr float kClothSettleTime = 0.05F;
    static constexpr float kNoFloor = 9999.0F;
    static constexpr SCollisionCylinder kDefaultCylinder{
        .radius = 2.0F, .bottom = 2.0F, .top = kNoCylinderTop};
    static constexpr float kDefaultGroundProbeRadius = 1.0F;
    static constexpr SDetectionRange kDefaultDetectionRange{.min = 20.0F, .max = 50.0F};
    static constexpr float kDefaultWalkMinDistance = 3.0F;
    static constexpr float kNoWalkMaxDistance = 1e30F;
    static constexpr float kNoWalkTimeout = -1.0F;

    void runDownSpeech(float delta_time);

    CActor &classes_;
    // The handle of the last cry's sound, 0 for none.
    std::uint32_t cry_sound_ = 0;
    CDeformableModelInstance model_;
    SCollisionCylinder collision_cylinder_ = kDefaultCylinder;
    bool render_active_ = false;
    // Whether the opaque pass drew it last, which the tinted pass draws its flames over.
    bool was_rendered_opaque_ = false;
    float hit_points_ = kFullHitPoints;
    float max_hit_points_ = kFullHitPoints;
    std::array<CDemonActor *, kCarryHands> carried_actors_{};
    // How a hand holds what it carries: its bone and part, which only a class that gives them has;
    // where the object was in the bone's space as it was taken up; and how far it has been
    // brought from there into the hand, to 1, and how fast.
    struct SCarryGrip {
        static constexpr int kNone = -1;
        int bone = kNone;
        int part = kNone;
        common::CMatrix3x4f initial_transform;
        float blend = 1.0F;
        float blend_speed = 0.0F;
    };
    std::array<SCarryGrip, kCarryHands> carry_grips_;
    [[nodiscard]] const common::CMatrix3x4f &getCarryBoneMatrix(std::size_t hand) const;
    void computePickup(std::size_t hand, float blend_time);
    // What it carries taken up where it is, at once.
    void takeInHand();
    // The object's place, as the hand holds it, still on the way there from where it was taken up.
    void bringToHand(std::size_t hand, common::CMatrix3x4f &held, float delta_time);
    // A stake in a part, and its place in a bone's space.
    struct SDamageDecal {
        int part_index = 0;
        int bone_index = 0;
        common::CMatrix3x4f transform;
        CKeyFramedModelInstance model;
    };
    // Where the stake is in the character's space as it is posed.
    [[nodiscard]] common::CMatrix3x4f placeDecal(const SDamageDecal &decal) const;
    // Once the part is gone, a drop from the bone going the way, in the character's space.
    void dripWherePartWas(int part_index, int bone_index, float chance, common::CVector3f way);
    static constexpr std::size_t kMaxDamageDecals = 5;
    std::vector<SDamageDecal> damage_decals_;
    float sound_cooldown_ = 0.0F;
    std::string talk_to_me_event_;
    CDemonActor *grabbed_by_ = nullptr;
    int grabbed_type_ = kOrdinaryGrab;
    CClothList cloth_list_;
    float size_scale_ = 1.0F;
    EHealthBarMode health_bar_mode_ = EHealthBarMode::kNone;
    EBloodType blood_type_ = EBloodType::kRed;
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
    // The seconds left of the line it says; 0 for none.
    float speech_timer_ = 0.0F;
    // What the script last told it to walk to, and how far along it is.
    CDemonActor *walk_to_target_ = nullptr;
    EWalkState walk_state_ = EWalkState::kIdle;
    // How near the walk brings it, below 0 to turn to the target on the spot, and how far it may
    // fall behind before running.
    float walk_min_distance_ = kDefaultWalkMinDistance;
    float walk_max_distance_ = kNoWalkMaxDistance;
    // The seconds left before the walk gives up; below 0 for none.
    float walk_timeout_ = kNoWalkTimeout;
    // Whether the walk is a turn on the spot, which gives up where it stands.
    bool walk_immediate_ = false;
    CDoor *door_target_ = nullptr;
    float walk_step_ = 0.0F;
    float turn_step_ = 0.0F;

    // Where a scripted walker last stood and faced, how long it has stood still or moved freely,
    // the sidestep under way and the side of the next, and the sidesteps tried.
    struct SWalkPin {
        const CDemonActor *target = nullptr;
        common::CVector3f position;
        float heading = 0.0F;
        float still_time = 0.0F;
        float free_time = 0.0F;
        float sidestep = 0.0F;
        float sidestep_time = 0.0F;
        float side = 1.0F;
        int tries = 0;
    };
    // A scripted walker stuck on what it walks into: true when it was put on its target.
    bool unpinWalk(float delta_time);
    // A walk's step to its next waypoint or its target, or to the door to stand at and turn to.
    int walkToWaypointOrTarget();
    int walkToDoor();
    // The scripted walk's forward step scaled down by how far it faces off its heading, and how
    // near it steps straight onto its point.
    [[nodiscard]] float scaleScriptedStep(float heading_error) const;
    [[nodiscard]] float getArrivalWindow() const;
    SWalkPin walk_pin_;

    // Another waypoint to wander to, one of those the pattern names that are some way off.
    void pickWanderTarget(std::string_view pattern);
    // The waypoint it wanders to, the one it heads for on the way, and the seconds until it looks
    // for its way again.
    CWayPoint *wander_target_ = nullptr;
    CWayPoint *wander_nearest_waypoint_ = nullptr;
    float wander_cooldown_ = 0.0F;
};

} // namespace nocturne::core
