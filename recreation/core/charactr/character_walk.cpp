#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actormission.h"
#include "core/actor/notported.h"
#include "core/charactr/character.h"
#include "core/charactr/scriptedwalk.h"
#include "core/charactr/walkstate.h"
#include "core/door/door.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/hero/hero_functions.h"
#include "core/hero/herosteering.h"
#include "core/location.h"
#include "core/motion/motionlist.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/vecdir/vecdir.h"
#include "core/waypoint/waypoint.h"
#include "engine/console/console.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <optional>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// In an armed hero's aim: within an eighth of a turn of where it faces.
constexpr double kInAim = 0.785398163375;
// In the hero's way: no more than 4 above or below, within a twelfth of a turn of where it faces,
// and 4.5 off; and for how long before stepping aside.
constexpr float kMostHeightApart = 4.0F;
constexpr double kInFront = 0.523598775583333;
constexpr double kInTheWay = 4.5;
constexpr double kStandFacingTime = 1.75;

// Where a character stands to open a door: 2 in front of where it is reached for.
constexpr common::CVector3f kDoorStandOffset{.x = 0.0F, .y = 0.0F, .z = 2.0F};
// Turned this near to face the door, it is at it.
constexpr double kDoorFacedTurn = 0.62831853069999999;

// Followed, an actor further than this above or below, or across along either axis, confuses.
constexpr double kMostFollowHeight = 20.0;
constexpr double kMostFollowAcross = 40.0;
// The share of the least distance its bounds give way by, so a follower doesn't flick between
// standing, walking and running; and the least the least distance gets.
constexpr double kFollowGiveShare = 0.10000000000000001;
constexpr double kLeastFollowDistance = 0.01;
constexpr float kLeastFollowDistanceSet = 0.01F;
// Turning on the spot, it starts turning when more than 10 degrees off, and stops within 2.
constexpr double kStartTurning = 0.17453292519444399;
constexpr double kStopTurning = 0.034906585038888903;

// A walk to a point is there within the slack of the distance and the turn asked, and no more
// than 5 above or below.
constexpr double kArriveSlack = 0.01;
constexpr double kArriveHeight = 5.0;
// It steers along the path map's way unless within one and a half times the direction kept off
// the point, a half, and a unit for each half turn the direction is turned off, and within a
// unit above or below.
constexpr double kInvertedPi = 0.31830988619288902;
constexpr double kNearPerHalfTurn = 2.0;
constexpr double kNearPerDirection = 1.5;
constexpr double kNearPad = 0.5;
constexpr float kNearHeight = 1.0F;
// Within this many steps of the point, it steps straight onto it.
constexpr float kArrivalSteps = 4.0F;

// A scripted walk's forward step is full while it faces within 30 degrees of its heading, and
// none from 90 (the decomp's walk_turn.h).
constexpr float kFullStepTurn = 0.5235988F;
constexpr float kNoStepTurn = 1.5707964F;

// A scripted walker neither moving 0.1 a second nor turning 0.1 radians a second for 0.75
// seconds is pinned. It sidesteps, its heading bent 45 degrees for a second, to alternating
// sides; moving freely for 2 seconds forgets the tries, and after 4 it is put on its target
// (the decomp's walk_unpin.h).
constexpr float kStillSpeed = 0.1F;
constexpr float kStillTurn = 0.1F;
constexpr float kPinnedAfter = 0.75F;
constexpr float kSidestepTurn = 0.7853982F;
constexpr float kSidestepTime = 1.0F;
constexpr float kFreeAfter = 2.0F;
constexpr int kSidestepTries = 4;
constexpr float kPi = 3.14159265F;

[[nodiscard]] engine::SWalkTimeout getWalkTimeouts(const CGame &game) {
    return game.getContent().walk_timeout.value_or(engine::SWalkTimeout{});
}

// The seconds a walk from the one to the other is given: BW1-3's fallback for one that never gets
// there.
[[nodiscard]] float timeWalk(const engine::SWalkTime &time, const common::CVector3f &from,
                             const common::CVector3f &to) {
    const CExtendedFloat across = CExtendedFloat(from.x) - CExtendedFloat(to.x);
    const CExtendedFloat height = CExtendedFloat(from.y) - CExtendedFloat(to.y);
    const CExtendedFloat depth = CExtendedFloat(from.z) - CExtendedFloat(to.z);
    const CExtendedFloat by_distance =
        ((across * across) + (height * height) + (depth * depth)).sqrt() *
        CExtendedFloat(time.seconds_per_unit);
    if (!(by_distance >= CExtendedFloat(time.least_seconds))) {
        return static_cast<float>(time.least_seconds);
    }
    return std::min(by_distance.toFloat(), static_cast<float>(time.most_seconds));
}

// The value held to the most each way; NaN held to the least.
float holdTo(float value, float most) {
    if (!(value >= -most)) {
        return -most;
    }
    return value > most ? most : value;
}

// How far one heading is turned from another, the short way round.
float turnedBetween(float from, float to) {
    float turn = to - from;
    if (turn > kPi) {
        turn -= 2.0F * kPi;
    } else if (turn < -kPi) {
        turn += 2.0F * kPi;
    }
    return std::abs(turn);
}

} // namespace

// In the nearest hero's way, it counts how long the hero has stood there; out of it, the count
// starts over. It stays put either way until it would walk aside.
// deferred: in an armed hero's aim, running to the first place a walk can be found to, tried at
//   six headings off the way from the hero (3/4, 5/4, 1/2, 3/2, 1/4 and 7/4 of a half turn, each
//   pair the other way round when left of the hero) from 6.5 off down a unit at a time while more
//   than 2.4, its walk lasting 4 seconds, with the walk aside's place and stuck time
// deferred: in the way for 1.75 seconds, walking to the first place a walk can be found to, tried
//   straight out from the hero then an eighth of a quarter turn more each side in turn out to a
//   quarter turn, from 4.5 off down a unit at a time while more than 2.4, its walk lasting 5
//   seconds, and the console's note when there is none, with the walk aside's place and stuck
//   time
// deferred: a walk aside under way kept up until its time runs out, it stops, or it has gone
//   nowhere for more than 1.5 seconds, with the walk aside's place and stuck time
// unverified: BW1-3 hold an eighth, a twelfth and a quarter of a turn as floats, nocedit as
//   doubles; which lands nearer the exact cones and headings, with the machine-code oracle
// nocedit 0x0042ede0
// nocturne 0x0042af70
// bw1 0x00434c60
// bw2 0x0042abe0
// bw3 0x00434190
int CCharacter::moveOutOfHeroWay(float delta_time) {
    CHero &hero = closestHeroToPoint(classes_.getMission().getHeroes(), getLocation());
    common::CVector3f position = getLocation().position;
    common::CVector3f local;
    hero.worldToLocalPoint(&local, &position);
    const double off_aim = std::abs(convertDirectionVectorToEulerAngles(local).y);
    if (hero.isWeaponDrawn() != 0 && !(off_aim >= kInAim)) {
        quitNotPorted("CCharacter", "walking out of a hero's way");
    }
    if (std::abs(local.y) > kMostHeightApart || off_aim > kInFront ||
        extendedLengthOf(local) > CExtendedFloat(kInTheWay)) {
        hero_proximity_timer_ = 0.0F;
        return kStayPut;
    }
    const CExtendedFloat stood = CExtendedFloat(hero_proximity_timer_) + CExtendedFloat(delta_time);
    hero_proximity_timer_ = stood.toFloat();
    if (!(stood >= CExtendedFloat(kStandFacingTime))) {
        return kStayPut;
    }
    quitNotPorted("CCharacter", "walking out of a hero's way");
}

void CCharacter::resetHeroProximityTimer() {
    hero_proximity_timer_ = 0.0F;
}

// A character on its way to a target stands as it is stopped. In a game whose walks time out,
// BW1-3's, one to what isn't a character does; Nocturne's never do. That it is no turn on the
// spot is forgotten here, where BW3 kept it until a timeout.
// deferred: BW2's basic enemies given twice the time, with BW2's characters
// nocedit 0x0042c920
// nocturne 0x00428ab0
// bw1 0x00432050
// bw2 0x004285f0
// bw3 0x00431470
void CCharacter::setWalkTarget(CDemonActor *target, float min_distance, float max_distance) {
    walk_immediate_ = false;
    if (target == nullptr) {
        const CMotionList *motions = model_.getMotionList();
        if (walk_state_ != EWalkState::kIdle && walk_to_target_ != nullptr && motions != nullptr &&
            motions->findStateIndex("STAND", false) >= 0) {
            model_.setDesiredStateByName("STAND", true);
        }
        walk_state_ = EWalkState::kIdle;
        setWalkTimeout(kNoWalkTimeout);
    } else {
        walk_state_ = EWalkState::kWalking;
        const std::optional<engine::SWalkTime> time = getWalkTimeouts(classes_.getGame()).walk;
        setWalkTimeout(time && !isOfClass(target, "CCharacter")
                           ? timeWalk(*time, getLocation().position, target->getLocation().position)
                           : kNoWalkTimeout);
    }
    walk_to_target_ = target;
    walk_min_distance_ = min_distance;
    walk_max_distance_ = max_distance;
}

// In a game whose turns time out, BW3's, it does; the others' never do.
// nocedit 0x0042c9d0
// nocturne 0x00428b60
// bw3 0x004315c0
void CCharacter::setWalkTargetImmediate(CDemonActor *target) {
    walk_state_ = EWalkState::kWalking;
    walk_min_distance_ = -1.0F;
    walk_to_target_ = target;
    walk_max_distance_ = kNoWalkMaxDistance;
    const std::optional<double> seconds = getWalkTimeouts(classes_.getGame()).turn_seconds;
    setWalkTimeout(seconds ? static_cast<float>(*seconds) : kNoWalkTimeout);
    walk_immediate_ = true;
}

// nocedit 0x0042ca20
// nocturne 0x00428bb0
void CCharacter::setWalkTimeout(float timeout) {
    walk_timeout_ = timeout;
}

// nocedit 0x0042ca30
// nocturne 0x00428bc0
int CCharacter::isWalkComplete() {
    return walk_to_target_ == nullptr ||
                   (walk_state_ == EWalkState::kIdle && door_target_ == nullptr)
               ? 1
               : 0;
}

// nocedit 0x0042cd50
// nocturne 0x00428ee0
void CCharacter::setDoorTarget(CDoor *door_target) {
    door_target_ = door_target;
}

// nocedit 0x0042cd60
// nocturne 0x00428ef0
void CCharacter::clearDoorTarget() {
    if (door_target_ == nullptr) {
        return;
    }
    door_target_->onOpened();
    door_target_ = nullptr;
}

// nocedit 0x0042cd90
// nocturne 0x00428f20
int CCharacter::hasNoDoorTarget() {
    return door_target_ == nullptr ? 1 : 0;
}

CDemonActor *CCharacter::getWalkTarget() const {
    return walk_to_target_;
}

EWalkState CCharacter::getWalkState() const {
    return walk_state_;
}

float CCharacter::getWalkTimeout() const {
    return walk_timeout_;
}

std::optional<SScriptedWalk> CCharacter::getScriptedWalk() const {
    if (!isScriptedWalk()) {
        return std::nullopt;
    }
    return SScriptedWalk{.target = walk_to_target_,
                         .door = door_target_,
                         .state = walk_state_,
                         .min_distance = walk_min_distance_,
                         .max_distance = walk_max_distance_,
                         .timeout = walk_timeout_,
                         .is_turn = walk_immediate_};
}

void CCharacter::resumeWalk(const SScriptedWalk &walk) {
    walk_to_target_ = walk.target;
    door_target_ = walk.door;
    walk_state_ = walk.state;
    walk_min_distance_ = walk.min_distance;
    walk_max_distance_ = walk.max_distance;
    walk_timeout_ = walk.timeout;
    walk_immediate_ = walk.is_turn;
}

void CCharacter::setWalkSteps(float walk_step, float turn_step) {
    walk_step_ = walk_step;
    turn_step_ = turn_step;
}

float CCharacter::getTurnStep() const {
    return turn_step_;
}

bool CCharacter::isScriptedWalk() const {
    return walk_to_target_ != nullptr || door_target_ != nullptr;
}

// Full speed within 30 degrees of the heading, slowing to none at 90, so a scripted walker turns
// before it arcs into a doorway; anything else steps on at full speed (the decomp's walk_turn.h,
// NOCTURNE_AUTHENTIC_WALK_TURN).
float CCharacter::scaleScriptedStep(float heading_error) const {
    if (!isScriptedWalk()) {
        return 1.0F;
    }
    const float error = std::abs(heading_error);
    if (error <= kFullStepTurn) {
        return 1.0F;
    }
    if (error >= kNoStepTurn) {
        return 0.0F;
    }
    return (kNoStepTurn - error) / (kNoStepTurn - kFullStepTurn);
}

// Four steps, as the original's, or for a scripted walker that turns at all its turning radius
// if wider, the step over the turn, which every lap of a circle round the point comes within; so
// it arrives at any frame rate rather than circling (the decomp's walk_arrive.h,
// NOCTURNE_AUTHENTIC_WALK_ARRIVE).
float CCharacter::getArrivalWindow() const {
    const float steps = walk_step_ * kArrivalSteps;
    if (!isScriptedWalk() || turn_step_ <= 0.0F) {
        return steps;
    }
    const float radius = walk_step_ / turn_step_;
    return radius > steps ? radius : steps;
}

// The planner's grid doesn't know how wide the walker is, and past a doorway's edge or a wall's
// corner can send it into it, telling it the same each frame it stands there; a cutscene's walk
// would wait on it for ever. Pinned, it sidesteps to alternate sides, and after enough tries is
// put on its target with its walk ended, as a timed out walk is; one walking to a door keeps
// trying. Standing within its distance of the target isn't pinned (the decomp's walk_unpin.h,
// NOCTURNE_AUTHENTIC_WALK_UNPIN).
bool CCharacter::unpinWalk(float delta_time) {
    SWalkPin &pin = walk_pin_;
    const common::CVector3f &position = getLocation().position;
    const float heading = getOrientation().y;
    const CDemonActor *target =
        door_target_ != nullptr ? static_cast<const CDemonActor *>(door_target_) : walk_to_target_;
    if (pin.target != target) {
        pin = SWalkPin{.target = target, .position = position, .heading = heading};
        return false;
    }
    const float moved_x = position.x - pin.position.x;
    const float moved_z = position.z - pin.position.z;
    const float most = kStillSpeed * delta_time;
    const bool still = (moved_x * moved_x) + (moved_z * moved_z) <= most * most &&
                       turnedBetween(pin.heading, heading) <= kStillTurn * delta_time;
    pin.position = position;
    pin.heading = heading;
    if (walk_state_ != EWalkState::kWalking) {
        pin.still_time = 0.0F;
        return false;
    }
    if (pin.sidestep_time > 0.0F) {
        pin.sidestep_time -= delta_time;
        if (pin.sidestep_time <= 0.0F) {
            pin.sidestep = 0.0F;
        }
        return false;
    }
    if (!still) {
        pin.still_time = 0.0F;
        pin.free_time += delta_time;
        if (pin.free_time >= kFreeAfter) {
            pin.tries = 0;
        }
        return false;
    }
    pin.free_time = 0.0F;
    pin.still_time += delta_time;
    if (pin.still_time < kPinnedAfter) {
        return false;
    }
    pin.still_time = 0.0F;
    if (pin.tries >= kSidestepTries && door_target_ == nullptr) {
        setLocation(walk_to_target_->getLocation());
        setOrientation(walk_to_target_->getOrientation());
        walk_state_ = EWalkState::kIdle;
        return true;
    }
    ++pin.tries;
    pin.sidestep = kSidestepTurn * pin.side;
    pin.side = -pin.side;
    pin.sidestep_time = kSidestepTime;
    return false;
}

// Far off, or more than a unit above or below, it steps forward and turns along the way the path
// map at the point, or the point's own, finds from it. Nearer, while still further than the
// arrival window, it steps forward, turning toward where the direction, turned with it, puts the
// point once it has; within it, it steps straight toward the point less the direction, a step at
// most, and turns as the direction would have it face. Each step forward is its walk step and
// each turn its turn step at most, toward a NaN heading the least of each. Distances and turns
// are worked at the x87's precision, and where the original's x87 rounded a part to a float, it
// is rounded too. Its motion's move is dropped either way.
// A scripted walker turns before it steps (the decomp's walk_turn.h,
// NOCTURNE_AUTHENTIC_WALK_TURN), arrives from its turning radius (walk_arrive.h,
// NOCTURNE_AUTHENTIC_WALK_ARRIVE) and sidesteps while pinned (walk_unpin.h,
// NOCTURNE_AUTHENTIC_WALK_UNPIN).
// The original also gave -1, and a note on the console, when the path map found no way, which a
// path map never does: with none it heads straight.
// deferred: BW1-3's spectral character drifting straight at the point, rising and falling
//   toward it a step at most, with BW's characters
// nocedit 0x004286e0
// nocturne 0x004247f0
int CCharacter::walkToPoint(common::CVector3f *target_pos, CPathMap *path_map,
                            common::CVector3f *direction, float min_distance, float max_distance) {
    const float step = walk_step_;
    const float turn = turn_step_;
    const float kept_off = ((CExtendedFloat(direction->z) * CExtendedFloat(direction->z)) +
                            (CExtendedFloat(direction->x) * CExtendedFloat(direction->x)))
                               .sqrt()
                               .toFloat();
    const float direction_heading = convertDirectionVectorToEulerAngles(*direction).y;
    common::CVector3f local;
    worldToLocalPoint(&local, target_pos);
    const float distance = ((CExtendedFloat(local.z) * CExtendedFloat(local.z)) +
                            (CExtendedFloat(local.x) * CExtendedFloat(local.x)))
                               .sqrt()
                               .toFloat();
    const float point_heading = convertDirectionVectorToEulerAngles(local).y;
    const float distance_off = std::abs(distance - kept_off);
    float turn_off = 0.0F;
    const CExtendedFloat direction_length =
        ((CExtendedFloat(direction->y) * CExtendedFloat(direction->y)) +
         (CExtendedFloat(direction->x) * CExtendedFloat(direction->x))) +
        (CExtendedFloat(direction->z) * CExtendedFloat(direction->z));
    if (!(direction_length.sqrt() <= CExtendedFloat(0.0))) {
        turn_off = std::abs(normalizeAngleToPi(point_heading - direction_heading));
    }
    const bool there = !(CExtendedFloat(distance_off) >=
                         CExtendedFloat(min_distance) + CExtendedFloat(kArriveSlack)) &&
                       !(CExtendedFloat(turn_off) >=
                         CExtendedFloat(max_distance) + CExtendedFloat(kArriveSlack)) &&
                       !(std::abs(local.y) >= kArriveHeight);
    model_.setAccumulatedRootMotion({});
    const CExtendedFloat near =
        ((CExtendedFloat(kept_off) * CExtendedFloat(kNearPerDirection)) +
         CExtendedFloat(kNearPad)) +
        ((CExtendedFloat(std::abs(direction_heading)) * CExtendedFloat(kInvertedPi)) *
         CExtendedFloat(kNearPerHalfTurn));
    const float facing = getOrientation().y;
    if (!(near > CExtendedFloat(distance)) || !(std::abs(local.y) <= kNearHeight)) {
        CPathMap *map = path_map;
        if (map == nullptr) {
            map = classes_.getPathMaps().getPathMap({.position = *target_pos});
        }
        common::CVector3f way;
        static_cast<void>(map->findPathWithRetry(getLocation().position, &way, getListIndex()));
        const float way_heading = way.y + walk_pin_.sidestep;
        const float heading_error = normalizeAngleToPi(way_heading - facing);
        position_delta_.z += holdTo(distance - kept_off, step) * scaleScriptedStep(heading_error);
        turn_angle_accumulator_ += holdTo(heading_error, turn);
        return there ? 1 : 0;
    }
    if (CExtendedFloat(distance) >= CExtendedFloat(getArrivalWindow()) + CExtendedFloat(kept_off)) {
        position_delta_.z += holdTo(distance - kept_off, step);
        common::CVector3f moved;
        localToWorldPoint(&moved, &position_delta_);
        common::CVector3f turned;
        transformVector(&turned, direction);
        const float aim_z = target_pos->z - turned.z;
        const common::CVector3f aim{
            .x = ((CExtendedFloat(target_pos->x) - CExtendedFloat(turned.x)) -
                  CExtendedFloat(moved.x))
                     .toFloat(),
            .y = ((CExtendedFloat(target_pos->y) - CExtendedFloat(turned.y)) -
                  CExtendedFloat(moved.y))
                     .toFloat(),
            .z = aim_z - moved.z};
        turn_angle_accumulator_ =
            holdTo(normalizeAngleToPi(convertDirectionVectorToEulerAngles(aim).y - facing), turn);
        return there ? 1 : 0;
    }
    float across = local.x - direction->x;
    float rise = 0.0F;
    const CExtendedFloat depth_exact = CExtendedFloat(local.z) - CExtendedFloat(direction->z);
    float depth = depth_exact.toFloat();
    const CExtendedFloat length =
        ((CExtendedFloat(across) * CExtendedFloat(across)) + (depth_exact * CExtendedFloat(depth)))
            .sqrt();
    if (length > CExtendedFloat(step)) {
        const float share = step / length.toFloat();
        across *= share;
        rise *= share;
        depth *= share;
    }
    position_delta_.x += across;
    position_delta_.y += rise;
    position_delta_.z += depth;
    const common::CVector3f aim{.x = local.x - position_delta_.x,
                                .y = local.y - position_delta_.y,
                                .z = local.z - position_delta_.z};
    turn_angle_accumulator_ = holdTo(
        normalizeAngleToPi(convertDirectionVectorToEulerAngles(aim).y - direction_heading), turn);
    return there ? 1 : 0;
}

// The follower takes the actor's own path map, with no direction to keep off it. It stands
// within the least distance, walks out to the most, and runs beyond, each bound given a tenth of
// the least distance's way while in its state, the least never under 0.01; a most below 0 is
// none. Turning on the spot, it starts when more than 10 degrees off and stops within 2, turning
// its turn step at most, toward a NaN heading the least, with its motion's move dropped.
// An actor that is none, or too far off, is noted on the console. The original also gave up on a
// walk with no way, which a path map never answers.
// deferred: BW1-3's spectral character never too far off, with BW's characters
// nocedit 0x0042c5f0
// nocturne 0x00428780
void CCharacter::followActor(CDemonActor *actor, float min_distance, float max_distance,
                             EWalkState &walk_state) {
    if (actor == nullptr) {
        classes_.getConsole().printf(
            std::format("{} tried to follow NULL actor!\n", getActorName()));
        walk_state = EWalkState::kNoPath;
        return;
    }
    const common::CVector3f &there = actor->getLocation().position;
    const common::CVector3f &here = getLocation().position;
    common::CVector3f offset{.x = there.x - here.x, .y = there.y - here.y, .z = there.z - here.z};
    if (min_distance < 0.0F) {
        offset.y = 0.0F;
        common::CVector3f local;
        inverseTransformVector(&local, &offset);
        turn_angle_accumulator_ = convertDirectionVectorToEulerAngles(local).y;
        const float off = std::abs(turn_angle_accumulator_);
        const bool turning =
            walk_state == EWalkState::kIdle ? off > kStartTurning : off >= kStopTurning;
        if (turning) {
            walk_state = EWalkState::kWalking;
            turn_angle_accumulator_ =
                holdTo(normalizeAngleToPi(turn_angle_accumulator_), turn_step_);
        } else {
            walk_state = EWalkState::kIdle;
            turn_angle_accumulator_ = 0.0F;
        }
        model_.setAccumulatedRootMotion({});
        return;
    }
    if (std::abs(offset.y) > kMostFollowHeight || std::abs(offset.x) > kMostFollowAcross ||
        std::abs(offset.z) > kMostFollowAcross) {
        classes_.getConsole().printf(
            std::format("{} confused while following {}\n", getActorName(), actor->getActorName()));
        walk_state = EWalkState::kNoPath;
        return;
    }
    const float across = ((CExtendedFloat(offset.x) * CExtendedFloat(offset.x)) +
                          (CExtendedFloat(offset.z) * CExtendedFloat(offset.z)))
                             .sqrt()
                             .toFloat();
    float least = min_distance;
    float most = max_distance < 0.0F ? kNoWalkMaxDistance : max_distance;
    const float give = (CExtendedFloat(least) * CExtendedFloat(kFollowGiveShare)).toFloat();
    if (walk_state == EWalkState::kIdle) {
        least += give;
    } else if (walk_state == EWalkState::kWalking) {
        most += give;
        least -= give;
    } else if (walk_state == EWalkState::kRunning) {
        most -= give;
    }
    if (!(least >= kLeastFollowDistance)) {
        least = kLeastFollowDistanceSet;
    }
    if (!(across >= least)) {
        walk_state = EWalkState::kIdle;
        return;
    }
    common::CVector3f target = there;
    common::CVector3f no_direction;
    static_cast<void>(walkToPoint(&target, actor->getPathMap(), &no_direction, 0.0F, 0.0F));
    walk_state = across > most ? EWalkState::kRunning : EWalkState::kWalking;
}

// Two steps along the walk to a door: to stand 2 in front of where it is reached for, on the
// walker's side, along the door's own path map; then turning to face it, and once within about
// 36 degrees, or turned the other way, the door is opened and the walk is done. The original also
// gave up on a walk with no way, which a path map never answers.
int CCharacter::walkToDoor() {
    common::CVector3f stand;
    common::CVector3f offset = kDoorStandOffset;
    common::CVector3f position = getLocation().position;
    door_target_->getOpenStandPos(&stand, &offset, &position);
    common::CVector3f no_direction;
    if (walkToPoint(&stand, door_target_->getPathMap(), &no_direction, 0.0F, 0.0F) == 0) {
        walk_state_ = EWalkState::kWalking;
        return 1;
    }
    common::CVector3f reach = door_target_->getOpenPosition();
    common::CVector3f local;
    worldToLocalPoint(&local, &reach);
    turn_angle_accumulator_ = convertDirectionVectorToEulerAngles(local).y;
    if (turn_angle_accumulator_ >= kDoorFacedTurn) {
        walk_state_ = EWalkState::kWalking;
    } else {
        walk_state_ = EWalkState::kIdle;
        clearDoorTarget();
    }
    turn_angle_accumulator_ = holdTo(normalizeAngleToPi(turn_angle_accumulator_), turn_step_);
    return 1;
}

void CCharacter::noteLostWalk() const {
    classes_.getConsole().printf(
        std::format("{} confused while walking to scriptDest!\n", getActorName()));
}

// A walk to a waypoint heads for the nearest waypoint on the way to it that can be reached, and
// with none goes nowhere this frame, noted on the console; turning on the spot, it turns to the
// waypoint itself.
int CCharacter::walkToWaypointOrTarget() {
    CDemonActor *next = walk_to_target_;
    if (!(walk_min_distance_ < 0.0F)) {
        if (auto *waypoint = castToClass<CWayPoint>(walk_to_target_)) {
            next = waypoint->findNearestReachable(getLocation().position);
            if (next == nullptr) {
                classes_.getConsole().printf(
                    std::format("{} can't figure out next waypoint trying to reach {}\n",
                                getActorName(), walk_to_target_->getActorName()));
                return 1;
            }
        }
    }
    followActor(next, walk_min_distance_, walk_max_distance_, walk_state_);
    return 1;
}

// With no walk or door to go on, nothing, and the character's own controls move it. A walk whose
// timeout runs out ends, standing, its door opened: put on its target and turned as it is, unless
// it was a turn on the spot. The original set no timeout and, had one run out, kept the target and
// put it there again each frame; BW1-3 end it once. Each left the timeout at 0, so a door given
// alone after it timed out at once and crashed; here none is left, and one that times out anyway
// is fatal. A walker pinned too long is put on its target by unpinWalk (the decomp's
// NOCTURNE_AUTHENTIC_WALK_UNPIN).
// deferred: BW1-3's spectral character following its target straight rather than along the
//   waypoints, with BW's characters
// nocedit 0x0042ca70
// nocturne 0x00428c00
// bw1 0x00432240
// bw2 0x004287f0
// bw3 0x00431660
int CCharacter::processWalking(float delta_time) {
    if (walk_to_target_ == nullptr && door_target_ == nullptr) {
        return 0;
    }
    if (!(walk_timeout_ < 0.0F)) {
        walk_timeout_ -= delta_time;
        if (walk_timeout_ <= 0.0F) {
            walk_timeout_ = kNoWalkTimeout;
            walk_state_ = EWalkState::kIdle;
            if (!walk_immediate_) {
                if (walk_to_target_ == nullptr) {
                    common::displayErrorAndQuit(
                        std::format("CCharacter::processWalking - {}'s walk to a door timed out",
                                    getActorName()));
                }
                setLocation(walk_to_target_->getLocation());
                setOrientation(walk_to_target_->getOrientation());
            }
            walk_to_target_ = nullptr;
            walk_immediate_ = false;
            clearDoorTarget();
            return 1;
        }
    }
    if (unpinWalk(delta_time)) {
        return 1;
    }
    return door_target_ == nullptr ? walkToWaypointOrTarget() : walkToDoor();
}

} // namespace nocturne::core
