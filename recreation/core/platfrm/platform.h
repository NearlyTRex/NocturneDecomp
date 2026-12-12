#pragma once

#include "common/fwd.h"
#include "common/math/matrix3x4f.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/actor/groundtype.h"
#include "core/course/course.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fwd.h"
#include "core/oneshotstate.h"
#include "core/platfrm/platformstate.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace nocturne::core {

// A model that moves between two ends, or along a course, carrying what stands on it. The
// virtual functions not ported yet quit when called.
class CPlatform : public CDemonActor {
public:
    static const CDemonActorType kType;
    // The most actors a platform carries.
    static constexpr std::size_t kMaxAttachedActors = 10;

    // Its model is found among those the classes hold.
    explicit CPlatform(CActor &classes);
    ~CPlatform() override;
    CPlatform(const CPlatform &) = delete;
    CPlatform &operator=(const CPlatform &) = delete;
    CPlatform(CPlatform &&) = delete;
    CPlatform &operator=(CPlatform &&) = delete;

    void setup() override;
    // Its events move it between its ends, and stop it; what it carries goes with it. Moving, it
    // shoves characters at its sides out of its way if it pushes, and otherwise kills one it comes
    // down on. One that rests in the backdrop shows its camera as it sets off.
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    // Met as its model's mesh.
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    EGroundType getGroundType() override;
    int getBlockVirtualDirectorFlag() override;
    // Always.
    int allowBulletHoles() override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    // Sets off for the goal, held from 0 to 1, at the rate a second, playing its start sound.
    void startMovement(float goal_param, float movement_rate);
    // From then on the actor keeps its place and turn on the platform as it moves. An actor
    // already carried, or none, is passed over. More than kMaxAttachedActors is fatal.
    void attachActor(CDemonActor *actor);

    [[nodiscard]] const CKeyFramedModelInstance &getModel() const;
    // The events raised as the platform sets off to each end, and as it stops.
    [[nodiscard]] const std::string &getToStartEvent() const;
    [[nodiscard]] const std::string &getToEndEvent() const;
    [[nodiscard]] const std::string &getStopEvent() const;
    [[nodiscard]] const std::string &getStartSound() const;
    [[nodiscard]] const std::string &getStopSound() const;
    [[nodiscard]] const std::string &getActiveSound() const;
    // The course it follows, from the data folder; none for one moving between its ends.
    [[nodiscard]] const std::string &getCourseFilename() const;
    [[nodiscard]] const common::CVector3f &getStartPosition() const;
    [[nodiscard]] const common::CQuaternion4f &getStartOrientation() const;
    [[nodiscard]] const common::CVector3f &getEndPosition() const;
    [[nodiscard]] const common::CQuaternion4f &getEndOrientation() const;
    [[nodiscard]] EPlatformState getState() const;
    // How far along the platform is, from 0 at its start to 1 at its end.
    [[nodiscard]] float getParam() const;
    [[nodiscard]] float getTravelTimeToStart() const;
    [[nodiscard]] float getTravelTimeToEnd() const;
    // Whether the platform moves only once, and how far it has got.
    [[nodiscard]] EOneShotState getOneShotState() const;
    [[nodiscard]] bool isRenderedInBackgroundWhenNotMoving() const;
    // The camera shown while the platform moves, if any.
    [[nodiscard]] const std::string &getCameraWhileMoving() const;
    [[nodiscard]] bool isPlottedAsBoxInShadow() const;
    // Where the platform is moving to, and how fast.
    [[nodiscard]] float getGoalParam() const;
    [[nodiscard]] float getCurrentMovementRate() const;
    // Null where a file named none.
    [[nodiscard]] std::vector<CDemonActor *> getAttachedActors() const;
    [[nodiscard]] bool isPushed() const;
    // Whether the fog is worked out again as it moves.
    [[nodiscard]] bool isFogRecomputed() const;
    [[nodiscard]] bool isPlottedInShadow() const;

private:
    static constexpr float kDefaultTravelTime = 2.0F;

    // An actor carried, and where it sits in the platform's frame.
    struct SAttachedActor {
        CDemonActor *actor = nullptr;
        common::CMatrix3x4f on_platform;
    };
    // What a frame's step did: set off from an end, came to one, or went on moving.
    struct SStep {
        bool set_off = false;
        bool arrived = false;
        bool moving = false;
    };

    // Steps the state and param on by the frame.
    SStep stepMovement(float delta_time);
    // Moving, one along its way toward the goal, which it stops at or, at an end, arrives at.
    SStep moveAlong(float delta_time);
    // The first camera of those named, ';' between, that the set has and isn't showing.
    void showCameraWhileMoving();
    // Moving, its active sound plays on; otherwise none.
    void playActiveSound(bool moving);
    // A character at one of its sides and within its height is put clear of it, along the side.
    void pushCharacter(CCharacter &character, const CBoundingBox3D &box);
    // Whether the actor's cylinder stands within the platform's box while the platform is level,
    // its turns about x and z taken into -pi to pi. On a model with collision triangles, a ray up
    // from just below the cylinder's top must meet one within its length.
    [[nodiscard]] bool isActorOnPlatform(CDemonActor &actor);
    // Each actor carried put back at its place on the platform.
    void updateAttachedActors();
    // Gives each actor standing on it the move and turn its frame, as into_before took it in,
    // now carries it by.
    void carryStandingActors(const common::CMatrix3x4f &into_before);

    [[nodiscard]] bool isMoving() const;
    // Looping for ever, and on the shorter of its legs.
    [[nodiscard]] bool isOnLoopReturn() const;
    // How an actor is turned as it is made: not at all.
    static constexpr common::CQuaternion4f kNoTurn{.w = 1.0F};

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // The platform is put as far along as its param says, its param kept from 0 to 1.
    void evaluatePosition();
    // The count, then each actor carried; written, only those that are actors. More than
    // kMaxAttachedActors read is fatal.
    void archiveAttachedActors(CActorArchive &actor_archive);

    CActor &classes_;
    CKeyFramedModelInstance model_;
    CCourse course_;
    std::string to_start_event_;
    std::string to_end_event_;
    std::string stop_event_;
    std::string start_sound_;
    std::string stop_sound_;
    std::string active_sound_;
    std::string course_filename_;
    common::CVector3f start_position_;
    common::CQuaternion4f start_orientation_ = kNoTurn;
    common::CVector3f end_position_;
    common::CQuaternion4f end_orientation_ = kNoTurn;
    EPlatformState state_ = EPlatformState::kAtStart;
    float param_ = 0.0F;
    float travel_time_to_start_ = kDefaultTravelTime;
    float travel_time_to_end_ = kDefaultTravelTime;
    EGroundType ground_type_ = EGroundType::kDefault;
    EOneShotState one_shot_ = EOneShotState::kNo;
    bool block_virtual_director_ = false;
    bool render_in_background_when_not_moving_ = false;
    std::string camera_while_moving_;
    bool plot_as_box_in_shadow_ = false;
    float goal_param_ = 0.0F;
    float current_movement_rate_ = 0.0F;
    std::vector<SAttachedActor> attached_actors_;
    // The active sound playing.
    std::uint32_t sfx_handle_ = 0;
    bool pushed_ = false;
    bool fog_recomputed_ = false;
    bool plot_in_shadow_ = true;
    // A platform resting between moves drawn into the backdrop since it last moved.
    bool rendered_in_background_ = false;
};

} // namespace nocturne::core
