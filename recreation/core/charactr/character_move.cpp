#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/actor/notported.h"
#include "core/charactr/character.h"
#include "core/charactr/deathstate.h"
#include "core/cloth/clothlist.h"
#include "core/dcamera/fog.h"
#include "core/game/game.h"
#include "core/location.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/skeleton.h"

#include <algorithm>
#include <cmath>
#include <string_view>

namespace nocturne::core {
namespace {

// Tries a move takes: the first, then two slides along what it met.
constexpr int kMoveAttempts = 3;
// Of the move left, the share a slide goes on with, and how far it is turned off what was met.
constexpr float kSlideShare = 0.9F;
constexpr float kSlideBounce = 1.2F;
// How far out of an actor's cylinder a character starting within it is pushed, past the overlap.
constexpr float kPushOutMargin = -0.01F;
// How far above its ground a character on it, falling, is put back on it.
constexpr float kSnapToGround = 0.5F;
// Of a cylinder whose top is below its bottom and the model's box's, how tall it stands.
constexpr float kFallbackHeight = 0.5F;
// Part of a motion's name that lets the character move through everything.
constexpr std::string_view kNoCollision = "noCollision";
// How much the stand must lead the blend for a character to count as still.
constexpr float kStandingBlend = 0.95F;
// The signals a motion gives as each foot lands, walking and running, and how loud a running
// step is.
constexpr int kLeftStepSignal = 1;
constexpr int kRightStepSignal = 7;
constexpr int kLeftRunStepSignal = 31;
constexpr int kRightRunStepSignal = 37;
constexpr float kWalkStepVolume = 1.0F;
constexpr float kRunStepVolume = 1.7F;
// Below this, in Fahrenheit, breath shows.
constexpr float kFreezing = 32.0F;

[[nodiscard]] bool containsIgnoringAsciiCase(std::string_view text, std::string_view part) {
    for (std::size_t at = 0; at + part.size() <= text.size(); ++at) {
        if (common::equalsIgnoringAsciiCase(text.substr(at, part.size()), part)) {
            return true;
        }
    }
    return false;
}

// The move left after meeting what faces the way given, the share along it met: along it, flat,
// turned off it a little more than it ran into it. Whether it goes on: not when it already moves
// away from it.
bool slideAlong(const common::CVector3f &met, float along, common::CVector3f &move) {
    common::CVector3f away{.x = met.x, .y = 0.0F, .z = met.z};
    const float length = std::sqrt((away.z * away.z) + (away.x * away.x));
    if (length > 0.0F) {
        const float inverse = 1.0F / length;
        away = {.x = away.x * inverse, .y = 0.0F * inverse, .z = away.z * inverse};
    }
    const float share = kSlideShare - along;
    move = {.x = move.x * share, .y = move.y * share, .z = move.z * share};
    const float into = (away.z * move.z) + (away.x * move.x) + (away.y * move.y);
    if (into >= 0.0F) {
        return false;
    }
    const float bounce = into * kSlideBounce;
    move = {.x = move.x - (away.x * bounce),
            .y = move.y - (away.y * bounce),
            .z = move.z - (away.z * bounce)};
    return true;
}

} // namespace

// Moved by the velocity, turned by its orientation, and by the platform it stands on, then put
// on its ground: the move tried against the set, sliding along what it meets, and the fall after.
// One standing on its ground that doesn't move only stops; one playing a motion that lets it pass
// through everything stops without moving. Its velocity is then how fast it rose or fell.
// deferred: the collision's test points and the met triangles' corners kept, for the collision's
//   drawing (the original's collisionTestPoints and collisionTestNormals), with
//   CCharacter::renderCollision
// nocedit 0x00428f40
// nocturne 0x00425050
// bw1 0x0042d750
// bw2 0x00423a60
// bw3 0x0042c230
void CCharacter::moveAndCollide(const common::CVector3f &velocity) {
    common::CVector3f input = velocity;
    common::CVector3f move;
    transformVector(&move, &input);
    CLocation location = getLocation();
    if (getStandingPlatform() != nullptr) {
        const common::CVector3f carried = getPlatformPositionDelta();
        const common::CVector3f turned = getPlatformOrientationDelta();
        location.position.y = carried.y + location.position.y;
        move.x = move.x + carried.x;
        move.z = move.z + carried.z;
        setPlatformDeltas({}, {});
        const common::CVector3f &orientation = getOrientation();
        setOrientation({.x = turned.x + orientation.x,
                        .y = turned.y + orientation.y,
                        .z = turned.z + orientation.z});
        updateOrientationMatrix();
        setLocation(location);
    }
    last_collision_actor_ = nullptr;
    IActorSet &set = classes_.getSet();
    if (velocity.z == 0.0F && velocity.x == 0.0F && velocity.y <= 0.0F &&
        getStandingPlatform() == nullptr && location.position.y == ground_height_) {
        set.init();
        velocity_ = {};
        return;
    }
    if (!model_.getModelName().empty() &&
        containsIgnoringAsciiCase(model_.getCurrentMotion().motion_name, kNoCollision)) {
        velocity_ = {};
        return;
    }
    float settled_y = location.position.y;
    set.ignore(this);
    const float fall = velocity.y;
    bool pushed_out = false;
    for (int attempt = 0; attempt < kMoveAttempts; ++attempt) {
        move.y = 0.0F;
        const float bottom = collision_cylinder_.bottom * size_scale_;
        float top = collision_cylinder_.top * size_scale_;
        if (top < bottom) {
            top = model_.getBoundingBox().max.y;
        }
        if (top < bottom) {
            top = (size_scale_ * kFallbackHeight) + bottom;
        }
        float along =
            set.testCylinderCollision(location.position.x, location.position.z, move.x, move.z,
                                      collision_cylinder_.radius * size_scale_,
                                      bottom + location.position.y, location.position.y + top);
        if (last_collision_actor_ == nullptr) {
            last_collision_actor_ = set.getCollisionActor();
        }
        if (!(along >= 0.0F)) {
            const float push = along + kPushOutMargin;
            const common::CVector3f &normal = set.getCollisionNormal();
            location.position.x = location.position.x - (normal.x * push);
            location.position.y = location.position.y - (normal.y * push);
            location.position.z = location.position.z - (normal.z * push);
            setLocation(location);
            pushed_out = true;
            continue;
        }
        along = std::min(along, 1.0F);
        location.position.x = location.position.x + (move.x * along);
        location.position.y = location.position.y + (move.y * along);
        location.position.z = location.position.z + (move.z * along);
        setLocation(location);
        const common::CVector3f met = set.getCollisionNormal();
        common::CVector3f unused_normal;
        ground_height_ = cylinderGroundCheck(ground_probe_radius_, &unused_normal);
        pushed_out = false;
        if (location.position.y < ground_height_) {
            location.position.y = ground_height_;
            settled_y = location.position.y;
            setLocation(location);
        }
        if (along > kSlideShare || !slideAlong(met, along, move)) {
            break;
        }
    }
    if (pushed_out) {
        ground_height_ = cylinderGroundCheck(ground_probe_radius_, nullptr);
    }
    location.position.y = location.position.y + fall;
    if (!(ground_height_ <= location.position.y)) {
        location.position.y = ground_height_;
    } else if (on_ground_ && location.position.y < ground_height_ + kSnapToGround) {
        location.position.y = ground_height_;
        settled_y = location.position.y;
    }
    setLocation(location);
    velocity_ = {.x = 0.0F,
                 .y = (location.position.y - settled_y) / classes_.getGame().getDeltaTimeFloat(),
                 .z = 0.0F};
    set.init();
}

// Until a character standing still on its ground, as its own test says, stops; one on a platform
// or off its ground keeps on.
// nocedit 0x004297e0
// nocturne 0x00425960
// bw1 0x0042e120
// bw2 0x00424430
// bw3 0x0042ccf0
bool CCharacter::needsPhysicsUpdate() {
    return getStandingPlatform() != nullptr || getLocation().position.y != ground_height_ ||
           !on_ground_ || isInMotion() != 0;
}

// The turn gathered over the frame is taken.
// nocedit 0x00429820
// nocturne 0x004259a0
// bw1 0x0042e160
// bw2 0x00424470
// bw3 0x0042cd30
void CCharacter::preProcess() {
    const common::CVector3f &orientation = getOrientation();
    const common::CVector3f turned{
        .x = orientation.x, .y = orientation.y + turn_angle_accumulator_, .z = orientation.z};
    turn_angle_accumulator_ = 0.0F;
    setCharacterOrientation(turned);
}

// The frame's root motion and move, held in the character's own frame, turn with it.
// nocedit 0x0042ded0
// nocturne 0x0042a060
// bw1 0x00433d50
// bw2 0x00429d60
// bw3 0x00433220
void CCharacter::setCharacterOrientation(const common::CVector3f &orientation) {
    common::CVector3f root_motion = model_.getAccumulatedRootMotion();
    common::CVector3f world_root_motion;
    transformVector(&world_root_motion, &root_motion);
    common::CVector3f world_delta;
    transformVector(&world_delta, &position_delta_);
    setOrientation(orientation);
    updateOrientationMatrix();
    inverseTransformVector(&root_motion, &world_root_motion);
    model_.setAccumulatedRootMotion(root_motion);
    inverseTransformVector(&position_delta_, &world_delta);
}

// Still once the stand leads the blend, with a model that has one; never once dead. The original
// also asked that the model had a name, as every model whose state is read has.
// nocedit 0x0042de50
// nocturne 0x00429fe0
// bw1 0x00433cd0
// bw2 0x00429ce0
// bw3 0x004331a0
int CCharacter::isInMotion() {
    if (getDeathState() > EDeathState::DEATH_STATE_DYING) {
        return 0;
    }
    const int stand = model_.getMotionList()->findStateIndex("STAND", false);
    return stand >= 0 && model_.getStateBlendWeight(stand) > kStandingBlend ? 0 : 1;
}

// The posed bones taken for the frame, and the box around them; the cloth swings with the
// character while it is seen, and while it falls dying, in the scene's wind. Otherwise it follows
// the character, where the original left it to swing, when next seen, by all the way the
// character had gone unseen. That following is the enhanced game's (the decomp's
// NOCTURNE_AUTHENTIC_CLOTH): CClothList::follow, and the catch-up in renderCharacter.
// deferred: a gesture's motion blended over the bones from its branch root (applyGesture), with
//   CCharacter::initGesture, which starts one
// deferred: the head turned toward what the character looks at (applyLookAt), with
//   CCharacter::setLookAtTarget and findSomethingToLookAt, which give it something
// deferred: carried objects moved with the bones holding them (updateCarriedObjects; it quits
//   here while anything is carried), with CCharacter::updateCarriedObjects
// nocedit 0x0042dfc0
// nocturne 0x0042a150
// bw1 0x00433e80
// bw2 0x00429e90
// bw3 0x00433350
void CCharacter::applyGestureLookAt(float delta_time) {
    model_.computeBoneTransforms();
    computeBoundingBox();
    if (isCarryingAnything()) {
        quitNotPorted("CCharacter", "updateCarriedObjects");
    }
    if (!was_rendered_opaque_ && getDeathState() != EDeathState::DEATH_STATE_DYING) {
        cloth_list_.follow(getLocation().position, getOrientation(), delta_time, ground_height_,
                           classes_.getSet().getActiveFog().scroll);
        return;
    }
    cloth_list_.process(getLocation().position, getOrientation(), delta_time, ground_height_,
                        &model_, classes_.getSet().getActiveFog().scroll);
}

// Only a character seen, standing, in fog below freezing breathes.
// deferred: its breath, a smoke puff from the head every 0.2 s (createSmokeParticle), and every
//   1.5 s, with the head out of water (isPointInWater), the breath toggled on or off, with
//   CFireEffect::createSmokeParticle and CDemonSet::isPointInWater; it quits here until then
// nocedit 0x0042ea40
// nocturne 0x0042abd0
// bw1 0x00434790
// bw2 0x0042a7a0
// bw3 0x00433c60
void CCharacter::processSmoking(float /*delta_time*/) {
    if (!was_rendered_opaque_ || !(classes_.getSet().getActiveFog().temperature < kFreezing) ||
        model_.getCurrentMotion().state_index != 0) {
        return;
    }
    quitNotPorted("CCharacter", "processSmoking");
}

// A foot's signal, on the ground, steps on the foot's bone, louder running; the step's own result
// is given back, any other signal as it came.
// nocedit 0x0042ec40
// nocturne 0x0042add0
// bw1 0x00434a80
// bw2 0x0042aa00
// bw3 0x00433fb0
int CCharacter::processMotion(int signal) {
    std::string_view foot;
    float volume = kWalkStepVolume;
    switch (signal) {
    case kLeftStepSignal:
        foot = "Bip01 L Foot";
        break;
    case kRightStepSignal:
        foot = "Bip01 R Foot";
        break;
    case kLeftRunStepSignal:
        foot = "Bip01 L Foot";
        volume = kRunStepVolume;
        break;
    case kRightRunStepSignal:
        foot = "Bip01 R Foot";
        volume = kRunStepVolume;
        break;
    default:
        return signal;
    }
    if (!on_ground_) {
        return signal;
    }
    const int bone = model_.getSkeletonPtr()->findBone(foot, false);
    if (bone < 0) {
        return bone;
    }
    common::CVector3f position;
    model_.getBoneModelPosition(&position, bone);
    return static_cast<int>(processFootstepAtOffset(position, volume));
}

} // namespace nocturne::core
