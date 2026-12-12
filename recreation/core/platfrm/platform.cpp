#include "core/platfrm/platform.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/actor/actorsounds.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/course/course.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/event/eventconditions.h"
#include "core/location.h"
#include "core/oneshotstate.h"
#include "core/xform/xform.h"
#include "engine/drender/demonrenderer.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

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
// Between the cameras named to show while moving.
constexpr char kCameraSeparator = ';';
// How long the camera shown while moving is held, in seconds.
constexpr float kCameraHoldTime = 999.0F;
// How far below its box, and out from its sides, it pushes a character.
constexpr float kPushReachBelow = -20.0F;
constexpr float kPushReachOut = 10.0F;
// How far clear of its side a pushed character's cylinder is put.
constexpr double kPushClearance = 0.05;
// How far off level, about x or z, it still carries what stands on it.
constexpr double kLevelTolerance = 0.01;
// How far below a cylinder's top the ray up to the platform's triangles starts, and its length.
constexpr float kRayStartBelowTop = -1.0F;
constexpr common::CVector3f kRayUp{.y = 1.0F};

using common::CExtendedFloat;

CExtendedFloat extended(float value) {
    return CExtendedFloat(static_cast<double>(value));
}

} // namespace

// nocedit 0x0054c7e0
constinit const CDemonActorType CPlatform::kType =
    makeActorType("CPlatform", &CDemonActor::kType, &CPlatform::create, kVersion);

// The ends start where the actor is made, at the origin, and turned as it is. A platform is
// processed before the actors it carries. The original also cleared the slew mode only the
// editor sets.
// nocedit 0x0054c850
CPlatform::CPlatform(CActor &classes)
    : CDemonActor(classes), classes_(classes), model_(classes.getKeyFramedModels()),
      course_(classes.getDosIo()) {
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
    for (const SAttachedActor &attached : std::exchange(attached_actors_, {})) {
        attachActor(attached.actor);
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

// nocedit 0x0054e1e0
// bw1 0x0053adb0
// bw2 0x00519a60
// bw3 0x00512aa0
void CPlatform::attachActor(CDemonActor *actor) {
    if (actor == nullptr ||
        std::ranges::contains(attached_actors_, actor, &SAttachedActor::actor)) {
        return;
    }
    if (attached_actors_.size() == kMaxAttachedActors) {
        common::displayErrorAndQuit("CPlatform::attachActor - too many!");
    }
    const common::CMatrix3x4f into_platform =
        buildMatrixFromEulerAndPosition(getLocation().position, getOrientation());
    const common::CMatrix3x4f actor_frame = buildMatrixFromEulerAndPositionDirect(
        actor->getLocation().position, actor->getOrientation());
    attached_actors_.push_back(
        {.actor = actor, .on_platform = multiplyMatrix3x4(actor_frame, into_platform)});
}

// nocedit 0x0054e320
// bw1 0x0053aef0
// bw2 0x00519ba0
// bw3 0x00512be0
void CPlatform::updateAttachedActors() {
    const common::CMatrix3x4f platform_frame =
        buildMatrixFromEulerAndPositionDirect(getLocation().position, getOrientation());
    for (const SAttachedActor &attached : attached_actors_) {
        const common::CMatrix3x4f placed = multiplyMatrix3x4(attached.on_platform, platform_frame);
        common::CVector3f orientation = matrixToEulerAngles(placed);
        common::CVector3f position = getTranslation(placed);
        attached.actor->setPositionAndOrientation(&position, &orientation);
    }
}

// One whose one move is done stays where it is. A stop leaves its active sound playing, as the
// param it holds was the original's sign to leave everything. Its turn is pushed and crushed by
// as it was before the move, as the original's actor matrix was left. Characters dead or not
// targeted are passed by. What stands on it is carried with it.
// nocedit 0x0054cc30
// bw1 0x00539810
// bw2 0x005184c0
// bw3 0x005114f0
void CPlatform::process(float delta_time) {
    if (one_shot_ > EOneShotState::kYes) {
        return;
    }
    const float param_before = param_;
    const SStep step = stepMovement(delta_time);
    if (render_in_background_when_not_moving_) {
        if (step.set_off) {
            showCameraWhileMoving();
        }
        if (step.arrived) {
            classes_.getSet().clearCameraSwitchCooldown();
        }
    }
    if (param_ == param_before) {
        return;
    }
    playActiveSound(step.moving);
    const float height_before = getLocation().position.y;
    const common::CMatrix3x4f into_before =
        buildMatrixFromEulerAndPosition(getLocation().position, getOrientation());
    evaluatePosition();
    CBoundingBox3D box;
    getBoundingBox(&box);
    for (CCharacter *character : classes_.getSet().getCharacters()) {
        if (character->getDeathState() > EDeathState::DEATH_STATE_ALIVE ||
            character->shouldIgnoreForTargeting() != 0) {
            continue;
        }
        if (pushed_) {
            pushCharacter(*character, box);
        } else if (getLocation().position.y < height_before && isActorOnPlatform(*character)) {
            character->kill(static_cast<int>(EDamageType::kCrushed), nullptr, -1.0F);
        }
    }
    carryStandingActors(into_before);
    updateAttachedActors();
}

// Each actor standing on it is taken into its frame as it was and out as it is: how far that
// moves the actor, and how far it turns it about y, are left for the actor to move by.
void CPlatform::carryStandingActors(const common::CMatrix3x4f &into_before) {
    const common::CMatrix3x4f out_of_now =
        buildMatrixFromEulerAndPositionDirect(getLocation().position, getOrientation());
    for (CDemonActor *actor : classes_.getSet().getActors()) {
        if (actor->getStandingPlatform() != this) {
            continue;
        }
        const common::CVector3f &position = actor->getLocation().position;
        const common::CVector3f &orientation = actor->getOrientation();
        const common::CMatrix3x4f carried = multiplyMatrix3x4(
            multiplyMatrix3x4(buildMatrixFromEulerAndPositionDirect(position, orientation),
                              into_before),
            out_of_now);
        const common::CVector3f moved_to = getTranslation(carried);
        const common::CVector3f turned_to = matrixToEulerAngles(carried);
        actor->setPlatformDeltas(
            {.x = moved_to.x - position.x,
             .y = moved_to.y - position.y,
             .z = moved_to.z - position.z},
            {.x = 0.0F, .y = normalizeAngleToPi(turned_to.y - orientation.y), .z = 0.0F});
    }
}

// At an end it holds its param there, setting off when the other end's event is raised; stopped,
// it sets off for whichever end's event is raised, the far end first.
// One in a state of no other is left as it is.
CPlatform::SStep CPlatform::stepMovement(float delta_time) {
    IEventConditions &events = classes_.getEvents();
    const auto hold_at_end = [this, &events](const std::string &event, float other_end,
                                             float travel_time, float end) {
        const bool set_off = events.evaluateCondition(event);
        if (set_off) {
            startMovement(other_end, 1.0F / travel_time);
        }
        param_ = end;
        return SStep{.set_off = set_off, .arrived = false, .moving = false};
    };
    switch (state_) {
    case EPlatformState::kAtStart:
        return hold_at_end(to_end_event_, 1.0F, travel_time_to_end_, 0.0F);
    case EPlatformState::kAtEnd:
        return hold_at_end(to_start_event_, 0.0F, travel_time_to_start_, 1.0F);
    case EPlatformState::kStopped:
        if (events.evaluateCondition(to_end_event_)) {
            startMovement(1.0F, 1.0F / travel_time_to_end_);
        } else if (events.evaluateCondition(to_start_event_)) {
            startMovement(0.0F, 1.0F / travel_time_to_start_);
        }
        break;
    case EPlatformState::kMovingToEnd:
    case EPlatformState::kMovingToStart:
        if (!events.evaluateCondition(stop_event_)) {
            return moveAlong(delta_time);
        }
        state_ = EPlatformState::kStopped;
        if (!stop_sound_.empty()) {
            playSound(stop_sound_.data());
        }
        break;
    }
    return {};
}

// The step is compared with the goal unrounded, as the original's register held it. A one-shot
// that comes to an end is done.
CPlatform::SStep CPlatform::moveAlong(float delta_time) {
    const bool to_end = state_ == EPlatformState::kMovingToEnd;
    const CExtendedFloat step = extended(delta_time) * extended(current_movement_rate_);
    const CExtendedFloat moved = to_end ? extended(param_) + step : extended(param_) - step;
    param_ = moved.toFloat();
    if (to_end ? moved <= extended(goal_param_) : extended(goal_param_) <= moved) {
        return {.moving = true};
    }
    param_ = goal_param_;
    if (to_end ? param_ >= 1.0F : param_ <= 0.0F) {
        state_ = to_end ? EPlatformState::kAtEnd : EPlatformState::kAtStart;
        if (one_shot_ != EOneShotState::kNo) {
            one_shot_ = EOneShotState::kDone;
        }
        return {.arrived = true};
    }
    state_ = EPlatformState::kStopped;
    return {};
}

// No longer marked drawn into the backdrop once its camera is shown.
void CPlatform::showCameraWhileMoving() {
    IActorSet &set = classes_.getSet();
    std::string_view names = camera_while_moving_;
    while (true) {
        const std::size_t separator = names.find(kCameraSeparator);
        const std::optional<std::size_t> camera = set.findCameraByName(names.substr(0, separator));
        if (camera.has_value() && static_cast<int>(*camera) != set.getSelectedCameraIndex()) {
            set.setPendingCamera(static_cast<int>(*camera), kCameraHoldTime);
            rendered_in_background_ = false;
            return;
        }
        if (separator == std::string_view::npos) {
            return;
        }
        names.remove_prefix(separator + 1);
    }
}

void CPlatform::playActiveSound(bool moving) {
    IActorSounds &sounds = classes_.getSounds();
    if (!moving || active_sound_.empty()) {
        sounds.killSound(sfx_handle_);
    } else if (!sounds.isSoundPlaying(sfx_handle_)) {
        sfx_handle_ = playAmbientSound(active_sound_.data());
    }
}

// Only a cylinder is pushed, from the nearest point of the box out past its radius, in the
// platform's frame at the character's height. The sums are the original's, unrounded where its
// registers held them.
void CPlatform::pushCharacter(CCharacter &character, const CBoundingBox3D &box) {
    common::CVector3f position = character.getLocation().position;
    common::CVector3f local;
    worldToLocalPoint(&local, &position);
    if (box.max.y < local.y ||
        extended(local.y) < extended(box.min.y) + extended(kPushReachBelow)) {
        return;
    }
    const common::CVector3f nearest = box.clampPoint(local);
    const float out_x = local.x - nearest.x;
    const float out_z = local.z - nearest.z;
    if (std::fabs(out_x) > kPushReachOut || std::fabs(out_z) > kPushReachOut) {
        return;
    }
    SCollisionInfo collision{.ray_type = ERayType::kBody};
    if (character.getCollisionType(&collision) != ECollisionType::kCylinder ||
        extended(local.y) + extended(collision.cylinder_bottom_y) > extended(box.max.y) ||
        extended(local.y) + extended(collision.cylinder_top_y) < extended(box.min.y)) {
        return;
    }
    const float radius = collision.cylinder_radius;
    const float distance_squared =
        ((extended(out_z) * extended(out_z)) + (extended(out_x) * extended(out_x))).toFloat();
    if (extended(radius) * extended(radius) < extended(distance_squared)) {
        return;
    }
    const double distance = extended(distance_squared).sqrt().toDouble();
    if (distance <= 0.0) {
        return;
    }
    const float scale =
        ((extended(radius) + CExtendedFloat(kPushClearance)) / CExtendedFloat(distance)).toFloat();
    common::CVector3f clear{
        .x = nearest.x + (out_x * scale), .y = nearest.y, .z = nearest.z + (out_z * scale)};
    common::CVector3f world;
    localToWorldPoint(&world, &clear);
    world.y = position.y;
    common::CVector3f orientation = character.getOrientation();
    character.setPositionAndOrientation(&world, &orientation);
}

// The platform's turns about x and z are kept taken into -pi to pi.
// nocedit 0x0054df80
// bw1 0x0053ab00
// bw2 0x005197b0
// bw3 0x005127f0
bool CPlatform::isActorOnPlatform(CDemonActor &actor) {
    SCollisionInfo collision{.ray_type = ERayType::kBody};
    if (actor.getCollisionType(&collision) != ECollisionType::kCylinder) {
        return false;
    }
    common::CVector3f orientation = getOrientation();
    orientation.x = normalizeAngleToPi(orientation.x);
    orientation.z = normalizeAngleToPi(orientation.z);
    setOrientation(orientation);
    if (static_cast<double>(std::fabs(orientation.x)) > kLevelTolerance ||
        static_cast<double>(std::fabs(orientation.z)) > kLevelTolerance) {
        return false;
    }
    CBoundingBox3D box;
    getBoundingBox(&box);
    common::CVector3f position = actor.getLocation().position;
    common::CVector3f local;
    worldToLocalPoint(&local, &position);
    const CExtendedFloat radius = extended(collision.cylinder_radius);
    const CExtendedFloat top = extended(local.y) + extended(collision.cylinder_top_y);
    // A sum that isn't a number is short of the min, as the original's checks fell, and not past
    // the max.
    const auto short_of = [](const CExtendedFloat &sum, float min) {
        return !(sum >= extended(min));
    };
    if (short_of(extended(local.x) + radius, box.min.x) ||
        extended(local.x) - radius > extended(box.max.x) ||
        short_of(extended(local.z) + radius, box.min.z) ||
        extended(local.z) - radius > extended(box.max.z) || short_of(top, box.min.y) ||
        extended(local.y) + extended(collision.cylinder_bottom_y) > extended(box.max.y)) {
        return false;
    }
    const CKeyFramedModel &model = model_.getModelPtr();
    if (model.getCollisionTriangles().empty()) {
        return true;
    }
    const common::CVector3f origin{
        .x = local.x,
        .y = (extended(collision.cylinder_top_y) + extended(kRayStartBelowTop) + extended(local.y))
                 .toFloat(),
        .z = local.z};
    // The model gives no fraction below 0, which the original also turned away.
    return model.intersectRay(0, origin, kRayUp, nullptr) <= 1.0F;
}

// A model with collision triangles is met by them.
// nocedit 0x0054e180
// bw1 0x0053ad50
// bw2 0x00519a00
// bw3 0x00512a40
ECollisionType CPlatform::getCollisionType(SCollisionInfo *collision_info) {
    if (!model_.getModelPtr().getCollisionTriangles().empty()) {
        collision_info->keyframed_model = &model_;
    }
    return ECollisionType::kMesh;
}

// The state is left as it was for a goal at the param, and the original compared the goal as
// given, before it was held from 0 to 1.
// nocedit 0x0054d690
// bw1 0x0053a340
// bw2 0x00518ff0
// bw3 0x00512020
void CPlatform::startMovement(float goal_param, float movement_rate) {
    goal_param_ = std::min(std::max(goal_param, 0.0F), 1.0F);
    current_movement_rate_ = movement_rate;
    if (param_ < goal_param) {
        state_ = EPlatformState::kMovingToEnd;
    }
    if (goal_param < param_) {
        state_ = EPlatformState::kMovingToStart;
    }
    if (!start_sound_.empty()) {
        playAmbientSound(start_sound_.data());
    }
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
        int count = static_cast<int>(
            std::ranges::count_if(attached_actors_, [](const SAttachedActor &attached) {
                return attached.actor != nullptr;
            }));
        actor_archive.archiveInteger(count, "attachCount");
        for (SAttachedActor &attached : attached_actors_) {
            if (attached.actor != nullptr) {
                actor_archive.archiveActor(attached.actor, "attach actor");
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
        attached_actors_.push_back({.actor = actor, .on_platform = {}});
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

std::vector<CDemonActor *> CPlatform::getAttachedActors() const {
    std::vector<CDemonActor *> actors;
    actors.reserve(attached_actors_.size());
    for (const SAttachedActor &attached : attached_actors_) {
        actors.push_back(attached.actor);
    }
    return actors;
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
