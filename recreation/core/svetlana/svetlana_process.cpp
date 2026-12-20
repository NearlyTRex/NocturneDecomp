#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/actor/demonactor.h"
#include "core/actor/notported.h"
#include "core/charactr/deathstate.h"
#include "core/dcamera/fog.h"
#include "core/enemy/enemy.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herosteering.h"
#include "core/hero/herotask.h"
#include "core/location.h"
#include "core/motion/motionlist.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/svetlana/svetlana.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// Of her motions' states, those she moves by her controls in, attacks with her right hand in,
// lies dead in, sits in and long jumps in.
constexpr int kStandState = 0;
constexpr int kWalkState = 1;
constexpr int kRunState = 2;
constexpr int kBackUpState = 3;
constexpr int kDeadState = 9;
constexpr int kFightingStanceState = 10;
constexpr int kRightAttackState = 15;
constexpr int kStandToSitState = 23;
constexpr int kSitToStandState = 25;
constexpr int kLongJumpState = 26;
constexpr int kCastleJumpState = 27;
constexpr int kFirstSeatedTalkState = 37;
constexpr int kLastSeatedTalkState = 40;
// The signals of her blows: of her left blade, and of her right.
constexpr int kLeftBladeBlowSignal = 100;
constexpr int kRightBladeBlowSignal = 101;
// Two full turns a second at full control, her fall in units a second squared, and how fast a
// long jump lifts her.
constexpr double kTurnRate = 12.566370614;
constexpr float kGravity = 32.0F;
constexpr double kLongJumpRise = 3.0;
constexpr float kHeadBlendWeight = 1.0F;

// How near the leading hero an enemy is fought, with his weapon away and drawn; closestEnemy's
// distance when it finds none; and how near whom she heads for she stops following, and how far
// she runs from.
constexpr float kFollowRange = 20.0F;
constexpr float kArmedFollowRange = 30.0F;
constexpr float kNoEnemyDistance = 9999.9F;
constexpr double kNearLeader = 6.0;
constexpr float kRunFrom = 10.0F;
// Her controls turn her at most a quarter each way.
constexpr float kMostSteer = 0.25F;

[[nodiscard]] bool isSitting(int state) {
    return (state >= kStandToSitState && state <= kSitToStandState) ||
           (state >= kFirstSeatedTalkState && state <= kLastSeatedTalkState);
}

} // namespace

// She heals a hit point a second, even far from the heroes. With no hero near, or while her task
// holds her where she is, she waits. Otherwise her motion plays on, the game steers her when it
// controls her, and on the ground she stands, walks, runs, backs up, draws or puts away her
// blades or attacks as her controls say, turning two full turns a second. Dead, she lies still.
// On a walk she is given, she stands, walks or runs as it goes in place of her AI and controls,
// and stands with no way, noting it on the console, her motion's move dropped outside a long or
// castle jump.
// She falls, rises in a long jump, and stays where she is while sitting. Alive, her head turns
// as her AI last turned it; her gestures, cape and hair follow.
// deferred: the invincibility left after a hit running down, with CHero::isInvulnerable and
//   CHero::kill
// deferred: a player's fire with her blades away interacting with an actor, a door, someone to
//   talk to or a lever near her, and attacking when there is none, where the enhancements never
//   attack (the decomp's NOCTURNE_AUTHENTIC_HERO_ACTIONS), with CHero::tryInteract,
//   tryOpenNearbyDoor, tryOpenDoor, tryTalkToNearbyCharacter, tryPullLever and executeLeverPull
// deferred: while held, turning toward her grabber at half a turn a second, pulled to it at her
//   root, standing when it lets go and pushing off on fire, with CCharacter::attractActorToward
//   and CDeformableModelInstance::getBoneCachedModelPosition
// deferred: BW1's and BW2's turn rate by character, in a cutscene and as a ghost, and a spectral
//   character's velocity dropped, with BW's characters
// nocedit 0x005d8ba0
// nocturne 0x00541d00
// bw1 0x00593150
// bw2 0x00570510
void CSvetlana::process(float delta_time) {
    regainHitPoints(delta_time);
    if (!processCharacter(delta_time) || getAiTask() == EHeroTask::kSuspend) {
        return;
    }
    processSmoking(delta_time);
    const float turn_speed = (CExtendedFloat(delta_time) * CExtendedFloat(kTurnRate)).toFloat();
    CDeformableModelInstance &model = getModel();
    model.setAccumulatedRootMotion({});
    advanceMotion(delta_time);
    setWalkSteps(model.getAccumulatedRootMotion().z, turn_speed);
    if (processWalking(delta_time) != 0) {
        walkAsScripted();
    } else {
        if (getControlType() == EHeroControlType::kAi) {
            processAI(delta_time);
        }
        if (!chooseMove(turn_speed)) {
            return;
        }
    }
    if (getGrabber() != nullptr) {
        quitNotPorted("CSvetlana", "being dragged");
    }
    moveForFrame(delta_time);
    preProcess();
    model.updateAnimation();
    if (getDeathState() == EDeathState::DEATH_STATE_ALIVE) {
        model.blendBoneRotations(eulerToQuaternion({.x = 0.0F, .y = head_turn_, .z = 0.0F}),
                                 kHeadBlendWeight, bones_.head, blendWeightCallback);
    }
    applyGestureLookAt(delta_time);
    const common::CVector3f &position = getLocation().position;
    const common::CVector3f &orientation = getOrientation();
    const common::CVector3f &wind = classes_.getSet().getActiveFog().scroll;
    cape_.process(position, orientation, delta_time, getGroundHeight(), &model, wind);
    hair_.process(position, orientation, delta_time, getGroundHeight(), &model, wind);
}

// A NaN time stops after one step, where the original's loop never ends.
// deferred: a blow of her left or right blade, the other hand attacking next, with
//   CSvetlana::performBladeAttack
// nocedit 0x005d9970
// bw1 0x005940a0
// bw2 0x00571460
void CSvetlana::advanceMotion(float delta_time) {
    float remaining = delta_time;
    do {
        const int signal = getModel().advance(remaining);
        if (signal == kLeftBladeBlowSignal || signal == kRightBladeBlowSignal) {
            quitNotPorted("CSvetlana", "performBladeAttack");
        }
        static_cast<void>(processMotion(signal));
    } while (0.0F < remaining);
}

void CSvetlana::walkAsScripted() {
    CDeformableModelInstance &model = getModel();
    const int state = model.getCurrentMotion().state_index;
    if (state != kLongJumpState && state != kCastleJumpState) {
        model.setAccumulatedRootMotion({});
    }
    switch (getWalkState()) {
    case EWalkState::kWalking:
        model.setDesiredState(kWalkState, true);
        break;
    case EWalkState::kRunning:
        model.setDesiredState(kRunState, true);
        break;
    case EWalkState::kNoPath:
        model.setDesiredState(kStandState, true);
        noteLostWalk();
        break;
    default:
        model.setDesiredState(kStandState, true);
        break;
    }
}

bool CSvetlana::chooseMove(float turn_speed) {
    switch (getModel().getCurrentMotion().state_index) {
    case kStandState:
    case kWalkState:
    case kRunState:
    case kBackUpState:
    case kFightingStanceState:
        if (isOnGround()) {
            moveByControls(turn_speed);
        }
        return true;
    case kDeadState:
        return false;
    default:
        return true;
    }
}

// Standing, or in her fighting stance with her blades drawn, unless she walks, runs or backs up;
// draw puts her blades away or draws them, and fire attacks with her right hand until
// performBladeAttack swaps hands. The original interacts only for a player's fire, but the game's
// own sets fire only with her blades drawn.
void CSvetlana::moveByControls(float turn_speed) {
    SPlayerInput &input = getPlayerInput();
    SPlayerActionState &action = input.action_state;
    int move = blades_drawn_ ? kFightingStanceState : kStandState;
    if (action.walk) {
        move = action.run ? kRunState : kWalkState;
    }
    if (action.backup) {
        move = kBackUpState;
    }
    if (action.draw) {
        action.draw = false;
        blades_drawn_ = !blades_drawn_;
        move = blades_drawn_ ? kFightingStanceState : kStandState;
    }
    if (action.fire) {
        if (!blades_drawn_) {
            quitNotPorted("CHero", "tryInteract");
        }
        action.fire = false;
        move = kRightAttackState;
    }
    setTurnAngleAccumulator(input.turn_speed * turn_speed);
    CDeformableModelInstance &model = getModel();
    if (move != model.getCurrentMotion().state_index) {
        model.setDesiredState(move, true);
    }
}

// Moved by her motion, her velocity and what pushed her, her fall gathering outside a long jump;
// a long jump lifts her 3 units a second. The push is kept.
void CSvetlana::moveForFrame(float delta_time) {
    const CDeformableModelInstance &model = getModel();
    common::CVector3f velocity = getVelocity();
    if (model.getCurrentMotion().state_index != kLongJumpState) {
        velocity.y -= delta_time * kGravity;
        setVelocity(velocity);
    }
    const common::CVector3f &root = model.getAccumulatedRootMotion();
    const common::CVector3f &delta = getPositionDelta();
    const common::CVector3f move{.x = root.x + ((velocity.x * delta_time) + delta.x),
                                 .y = root.y + ((velocity.y * delta_time) + delta.y),
                                 .z = root.z + ((delta_time * velocity.z) + delta.z)};
    if (!isSitting(model.getCurrentMotion().state_index)) {
        moveAndCollide(move);
    }
    if (model.getCurrentMotion().state_index == kLongJumpState) {
        CLocation location = getLocation();
        location.position.y = ((CExtendedFloat(delta_time) * CExtendedFloat(kLongJumpRise)) +
                               CExtendedFloat(location.position.y))
                                  .toFloat();
        setLocation(location);
    }
}

// Unless told to stand, she follows the leading hero, or fights an enemy near him, and turns her
// head toward whom she heads for. 6 units off or more she follows the path to them, along the
// leader's path map, or the one kept at the enemy's place while fighting, running 10 units off or
// more or while fighting.
// deferred: the netplay leader the simulation picks, the first targetable hero (the decomp's
//   nocturne_net_sim_leader_hero, NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame
// deferred: walking, or running too, as moving out of his way says, with
//   CCharacter::moveOutOfHeroWay's walk aside
// deferred: steering a quarter toward any turn moving out of his way leaves, with
//   CCharacter::moveOutOfHeroWay's walk aside
// unverified: BW1 and BW2 hold 1/pi and pi as floats, nocedit as doubles; which lands nearer the
//   exact steering and head turn, with the machine-code oracle
// nocedit 0x005d9260
// nocturne 0x005423c0
// bw1 0x005938c0
// bw2 0x00570c80
void CSvetlana::processAI(float delta_time) {
    getPlayerInput() = {};
    if (getAiTask() == EHeroTask::kStand) {
        return;
    }
    CHero &leader = *classes_.getMission().getHeroes().front();
    const STarget target = chooseTarget(leader);
    const common::CVector3f to_target = towards(*this, *target.actor);
    setTurnAngleAccumulator(0.0F);
    const float distance = lengthOf(to_target);
    if (static_cast<double>(distance) >= kNearLeader) {
        CPathMap *path_map = nullptr;
        if (target.fighting) {
            resetHeroProximityTimer();
        } else {
            path_map = leader.getPathMap();
            if (leader.isWeaponDrawn() == 0) {
                static_cast<void>(moveOutOfHeroWay(delta_time));
            }
        }
        followPath(*this, path_map, classes_.getPathMaps(), *target.actor,
                   distance >= kRunFrom || target.fighting);
    } else if (target.fighting) {
        fightNear(to_target);
        resetHeroProximityTimer();
    } else {
        keepNearLeader(leader, delta_time);
    }
    head_turn_ = headTurnToward(head_turn_, to_target, getOrientation().y, delta_time);
}

// Guarding, she counts as beside him. Within 20 units of him, or 30 with his weapon drawn, and
// set to kill or guard, she fights the nearest enemy that near; with none, she puts her blades
// away.
CSvetlana::STarget CSvetlana::chooseTarget(CHero &leader) {
    const float apart = distanceApart(getLocation().position, leader.getLocation().position);
    const EHeroTask task = getAiTask();
    const float distance = task == EHeroTask::kGuard ? 0.0F : apart;
    const float range = leader.isWeaponDrawn() != 0 ? kArmedFollowRange : kFollowRange;
    if (!(distance >= range) && (task == EHeroTask::kKill || task == EHeroTask::kGuard)) {
        float enemy_distance = kNoEnemyDistance;
        const CDemonActor *enemy = closestEnemy(&enemy_distance);
        if (enemy != nullptr && !(enemy_distance >= range)) {
            return {.actor = enemy, .fighting = true};
        }
        if (blades_drawn_) {
            getPlayerInput().action_state.draw = true;
        }
    }
    return {.actor = &leader, .fighting = false};
}

// Her blades drawn, and attacking unless walking or running; turned toward the enemy, and held
// still to strike once nearly facing it.
void CSvetlana::fightNear(const common::CVector3f &to_target) {
    SPlayerInput &input = getPlayerInput();
    if (!blades_drawn_) {
        input.action_state.draw = true;
    } else {
        const int state = getModel().getCurrentMotion().state_index;
        if (state != kRunState && state != kWalkState) {
            input.action_state.fire = true;
        }
    }
    input.turn_speed =
        steeringToward(convertDirectionVectorToEulerAngles(to_target).y, getOrientation().y);
    if (-kMostSteer < input.turn_speed && input.turn_speed < kMostSteer &&
        input.action_state.fire) {
        input.turn_speed = 0.0F;
    }
}

// Her blades put away from her fighting stance, and out of his way while his weapon is away.
void CSvetlana::keepNearLeader(CHero &leader, float delta_time) {
    if (getModel().getCurrentMotion().state_index == kFightingStanceState && blades_drawn_) {
        getPlayerInput().action_state.draw = true;
    }
    if (leader.isWeaponDrawn() == 0) {
        static_cast<void>(moveOutOfHeroWay(delta_time));
    }
}

} // namespace nocturne::core
