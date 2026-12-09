#include "core/platfrm/platform.h"

#include "common/error/error.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/box/boundingbox3d.h"
#include "core/course/course.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/event/eventconditions.h"
#include "core/location.h"
#include "core/oneshotstate.h"
#include "core/xform/xform.h"
#include "engine/drender/demonrenderer.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 11;
// The versions that first held each field after the ground.
constexpr int kOneShotVersion = 2;
constexpr int kBlockDirectorVersion = 3;
constexpr int kBackgroundVersion = 4;
constexpr int kCameraVersion = 5;
constexpr int kShadowBoxVersion = 6;
// Before this version the trip to the end took as long as the trip to the start.
constexpr int kTravelTimeToEndVersion = 7;
constexpr int kMovementVersion = 8;
constexpr int kPushVersion = 9;
constexpr int kFogVersion = 10;
constexpr int kShadowVersion = 11;
// Before the actors it carries.
constexpr int kProcessOrder = 50;
// The condition that always holds.
constexpr std::string_view kAlways = "true";

} // namespace

// nocedit 0x0054c7e0
constinit const CDemonActorType CPlatform::kType =
    makeActorType("CPlatform", &CDemonActor::kType, &CPlatform::create, kVersion);

// The ends start where the actor is made, at the origin, and turned as it is. A platform is
// processed before the actors it carries.
// deferred: the slew mode the editor sets, being drawn in the background and the attached
//   actors' places, with CPlatform::process
// nocedit 0x0054c850
CPlatform::CPlatform(CActor &classes)
    : CDemonActor(classes), model_(classes.getKeyFramedModels()), course_(classes.getDosIo()) {
    model_.setModelName("slider1.kfm");
    setProcessOrder(kProcessOrder);
}

// Each actor read is attached again, so one read twice is carried once.
// nocedit 0x0054ca20
void CPlatform::setup() {
    CDemonActor::setup();
    if (!course_filename_.empty()) {
        course_.load(course_filename_);
        course_.setLooping(false);
    }
    evaluatePosition();
    static_cast<void>(model_.preCache());
    for (CDemonActor *actor : std::exchange(attached_actors_, {})) {
        attachActor(actor);
    }
}

// A param that isn't a number goes to the end, as the original's comparison sent it.
// nocedit 0x0054cab0
// bw1 0x00539660
// bw2 0x00518310
// bw3 0x00511340
void CPlatform::evaluatePosition() {
    param_ = std::max(param_, 0.0F);
    if (!(param_ <= 1.0F)) {
        param_ = 1.0F;
    }
    CLocation location = getLocation();
    common::CVector3f orientation;
    if (course_filename_.empty()) {
        const float keep = 1.0F - param_;
        // z adds the start's product unrounded, as the original's register stack left it.
        location.position = {
            .x = (start_position_.x * keep) + (end_position_.x * param_),
            .y = (start_position_.y * keep) + (end_position_.y * param_),
            .z = static_cast<float>((static_cast<double>(start_position_.z) * keep) +
                                    (end_position_.z * param_))};
        orientation =
            quaternionToEulerAngles(slerpQuaternion(start_orientation_, end_orientation_, param_));
    } else {
        course_.evaluate(static_cast<float>(course_.getLength()) * param_, location.position,
                         orientation);
    }
    setLocation(location);
    setOrientation(orientation);
}

// deferred: where the actor sits on the platform, with CPlatform::updateAttachedActors
// nocedit 0x0054e1e0
void CPlatform::attachActor(CDemonActor *actor) {
    if (actor == nullptr || std::ranges::contains(attached_actors_, actor)) {
        return;
    }
    if (attached_actors_.size() == kMaxAttachedActors) {
        common::displayErrorAndQuit("CPlatform::attachActor - too many!");
    }
    attached_actors_.push_back(actor);
}

// nocedit 0x00442380
// bw2 0x00438920
CPlatform::~CPlatform() = default;

// nocedit 0x0054c840
const CDemonActorType &CPlatform::getActorType() const {
    return kType;
}

// nocedit 0x0054c810
// bw1 0x005393d0
// bw2 0x00518080
// bw3 0x005110b0
std::unique_ptr<CDemonActor> CPlatform::create(CActor &classes) {
    return std::make_unique<CPlatform>(classes);
}

// Not in the shadow pass unless it plots there. Outside it, not once drawn into the backdrop: a
// one-shot done there, or a resting platform until it moves again. A platform looping for ever,
// both its events "true", isn't drawn along its shorter leg, so the train's scenery isn't seen
// sweeping back past the windows (the decomp's NOCTURNE_AUTHENTIC_PLATFORM_LOOP_RETURN). In the
// shadow pass one plotted as a box is drawn as its box. The original also drew the editor's
// selected platform at its ends while the mission is in the editor, which the game never is.
// deferred: a moving platform no longer marked drawn into the backdrop, with CPlatform::process
// nocedit 0x0054d720
// bw1 0x0053a3d0
// bw2 0x00519080
// bw3 0x005120b0
int CPlatform::renderOpaque(const SActorRenderOwners &owners) {
    const bool shadow_pass = owners.renderer.isShadowPass() != 0;
    if (shadow_pass && !plot_in_shadow_) {
        return 0;
    }
    if (isOnLoopReturn()) {
        return 0;
    }
    if (!shadow_pass && one_shot_ == EOneShotState::kDoneInBackground) {
        return 0;
    }
    if (!shadow_pass && render_in_background_when_not_moving_ && !isMoving() &&
        rendered_in_background_) {
        return 0;
    }
    return renderIfBoxVisible(owners,
                              [this, &owners, shadow_pass] {
                                  if (plot_as_box_in_shadow_ && shadow_pass) {
                                      CBoundingBox3D box;
                                      getBoundingBox(&box)->render(owners);
                                      return;
                                  }
                                  model_.prepareForRendering(
                                      0.0F, CKeyFramedModelInstance::kModelsOwnFlags,
                                      owners.renderer, owners.set);
                              })
               ? 1
               : 0;
}

bool CPlatform::isMoving() const {
    return state_ == EPlatformState::kMovingToEnd || state_ == EPlatformState::kMovingToStart;
}

bool CPlatform::isOnLoopReturn() const {
    if (!common::equalsIgnoringAsciiCase(to_start_event_, kAlways) ||
        !common::equalsIgnoringAsciiCase(to_end_event_, kAlways)) {
        return false;
    }
    if (state_ == EPlatformState::kMovingToStart) {
        return travel_time_to_start_ < travel_time_to_end_;
    }
    if (state_ == EPlatformState::kMovingToEnd) {
        return travel_time_to_end_ < travel_time_to_start_;
    }
    return false;
}

// A platform on a course has no ends of its own to read.
// A platform that rests between moves is drawn into the backdrop while it rests and no move is
// raised; any other only once its one move is done, and from then on. Nothing is drawn in the
// shadow pass. A resting platform is marked drawn into the backdrop.
// deferred: the draw lit per pixel with the fog sampled at its place, while recomputeFog is set,
//   with getFogValueAtPosition and the set's per-pixel lighting
// nocedit 0x0054d9b0
// bw1 0x0053a520
// bw2 0x005191d0
// bw3 0x00512200
void CPlatform::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    if (owners.renderer.isShadowPass() != 0 || layer_flag == 0) {
        return;
    }
    if (render_in_background_when_not_moving_) {
        if (isMoving() || owners.events.evaluateCondition(to_end_event_) ||
            owners.events.evaluateCondition(to_start_event_)) {
            return;
        }
        rendered_in_background_ = true;
    } else {
        if (one_shot_ < EOneShotState::kDone) {
            return;
        }
        one_shot_ = EOneShotState::kDoneInBackground;
    }
    renderIfBoxVisible(owners, [this, &owners] {
        if (fog_recomputed_) {
            quitNotPorted("CPlatform", "renderBackground's per-pixel lit draw");
        }
        model_.prepareForRendering(0.0F, CKeyFramedModelInstance::kModelsOwnFlags, owners.renderer,
                                   owners.set);
    });
}

// nocedit 0x0054dbc0
// bw2 0x005193f0
// bw3 0x00512420
void CPlatform::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    actor_archive.archiveString(to_start_event_, "toStartEvent");
    actor_archive.archiveString(to_end_event_, "toEndEvent");
    actor_archive.archiveString(stop_event_, "stopEvent");
    actor_archive.archiveString(start_sound_, "startSound");
    actor_archive.archiveString(stop_sound_, "stopSound");
    actor_archive.archiveString(active_sound_, "activeSound");
    actor_archive.archiveString(course_filename_, "courseFilename");
    if (course_filename_.empty()) {
        actor_archive.archiveVector(start_position_, "startPos");
        actor_archive.archiveQuaternion(start_orientation_, "origOrient");
        actor_archive.archiveVector(end_position_, "endPos");
        actor_archive.archiveQuaternion(end_orientation_, "endOrient");
    }
    actor_archive.archiveEnum(state_, "state");
    actor_archive.archiveFloat(param_, "param");
    actor_archive.archiveFloat(travel_time_to_start_, "travelTimeToStart");
    const int version = actor_archive.getSavedVersion(kType);
    if (version >= kTravelTimeToEndVersion) {
        actor_archive.archiveFloat(travel_time_to_end_, "travelTimeToEnd");
    } else {
        travel_time_to_end_ = travel_time_to_start_;
    }
    actor_archive.archiveEnum(ground_type_, "groundType");
    if (version >= kOneShotVersion) {
        actor_archive.archiveEnum(one_shot_, "oneShot");
    }
    if (version >= kBlockDirectorVersion) {
        actor_archive.archiveFlag(block_virtual_director_, "blockVirtualDirectorFlag");
    }
    if (version >= kBackgroundVersion) {
        actor_archive.archiveFlag(render_in_background_when_not_moving_,
                                  "renderInBackgroundWhenNotMovingFlag");
    }
    if (version >= kCameraVersion) {
        actor_archive.archiveString(camera_while_moving_, "cameraWhileMoving");
    }
    if (version >= kShadowBoxVersion) {
        actor_archive.archiveFlag(plot_as_box_in_shadow_, "plotAsBoxInShadow");
    }
    if (version >= kMovementVersion) {
        actor_archive.archiveFloat(goal_param_, "goalParam");
        actor_archive.archiveFloat(current_movement_rate_, "currentMovementRate");
        archiveAttachedActors(actor_archive);
    }
    if (version >= kPushVersion) {
        actor_archive.archiveFlag(pushed_, "pushFlag");
    }
    if (version >= kFogVersion) {
        actor_archive.archiveFlag(fog_recomputed_, "recomputeFog");
    }
    if (version >= kShadowVersion) {
        actor_archive.archiveFlag(plot_in_shadow_, "plotInShadowFlag");
    }
}

void CPlatform::archiveAttachedActors(CActorArchive &actor_archive) {
    if (actor_archive.isWriting()) {
        int count = static_cast<int>(std::ranges::count_if(
            attached_actors_, [](const CDemonActor *actor) { return actor != nullptr; }));
        actor_archive.archiveInteger(count, "attachCount");
        for (CDemonActor *actor : attached_actors_) {
            if (actor != nullptr) {
                actor_archive.archiveActor(actor, "attach actor");
            }
        }
        return;
    }
    int count = 0;
    actor_archive.archiveInteger(count, "attachCount");
    if (std::cmp_greater(count, kMaxAttachedActors)) {
        common::displayErrorAndQuit("CPlatform::archive - too many attached actors.");
    }
    attached_actors_.clear();
    for (int i = 0; i < count; ++i) {
        CDemonActor *actor = nullptr;
        actor_archive.archiveActor(actor, "attach actor");
        attached_actors_.push_back(actor);
    }
}

// nocedit 0x0054e1a0
int CPlatform::allowBulletHoles() {
    return 1;
}

// nocedit 0x0054e1c0
EGroundType CPlatform::getGroundType() {
    return ground_type_;
}

// nocedit 0x0054e1d0
int CPlatform::getBlockVirtualDirectorFlag() {
    return block_virtual_director_ ? 1 : 0;
}

// nocedit 0x0054db70
// bw1 0x0053a700
// bw2 0x005193b0
// bw3 0x005123e0
CBoundingBox3D *CPlatform::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = model_.getModelPtr().getFrameBounds().front();
    return out_box;
}

const CKeyFramedModelInstance &CPlatform::getModel() const {
    return model_;
}

const std::string &CPlatform::getToStartEvent() const {
    return to_start_event_;
}

const std::string &CPlatform::getToEndEvent() const {
    return to_end_event_;
}

const std::string &CPlatform::getStopEvent() const {
    return stop_event_;
}

const std::string &CPlatform::getStartSound() const {
    return start_sound_;
}

const std::string &CPlatform::getStopSound() const {
    return stop_sound_;
}

const std::string &CPlatform::getActiveSound() const {
    return active_sound_;
}

const std::string &CPlatform::getCourseFilename() const {
    return course_filename_;
}

const common::CVector3f &CPlatform::getStartPosition() const {
    return start_position_;
}

const common::CQuaternion4f &CPlatform::getStartOrientation() const {
    return start_orientation_;
}

const common::CVector3f &CPlatform::getEndPosition() const {
    return end_position_;
}

const common::CQuaternion4f &CPlatform::getEndOrientation() const {
    return end_orientation_;
}

EPlatformState CPlatform::getState() const {
    return state_;
}

float CPlatform::getParam() const {
    return param_;
}

float CPlatform::getTravelTimeToStart() const {
    return travel_time_to_start_;
}

float CPlatform::getTravelTimeToEnd() const {
    return travel_time_to_end_;
}

EOneShotState CPlatform::getOneShotState() const {
    return one_shot_;
}

bool CPlatform::isRenderedInBackgroundWhenNotMoving() const {
    return render_in_background_when_not_moving_;
}

const std::string &CPlatform::getCameraWhileMoving() const {
    return camera_while_moving_;
}

bool CPlatform::isPlottedAsBoxInShadow() const {
    return plot_as_box_in_shadow_;
}

float CPlatform::getGoalParam() const {
    return goal_param_;
}

float CPlatform::getCurrentMovementRate() const {
    return current_movement_rate_;
}

std::span<CDemonActor *const> CPlatform::getAttachedActors() const {
    return attached_actors_;
}

bool CPlatform::isPushed() const {
    return pushed_;
}

bool CPlatform::isFogRecomputed() const {
    return fog_recomputed_;
}

bool CPlatform::isPlottedInShadow() const {
    return plot_in_shadow_;
}

} // namespace nocturne::core
