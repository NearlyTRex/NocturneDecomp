#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/actor/demonactor.h"
#include "core/actor/notported.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/haystack/haystack.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herosteering.h"
#include "core/hero/herotask.h"
#include "core/location.h"
#include "core/motion/motionlist.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"
#include "sound/sndmain/sfxplayer.h"

#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// Of his motions' states, as HAYSTACK.SKL numbers them.
constexpr int kStandState = 0;
constexpr int kWalkState = 1;
constexpr int kRunState = 2;
constexpr int kBackUpState = 3;
constexpr int kDeadState = 9;
constexpr int kFightingStanceState = 10;
constexpr int kFirstAttackState = 14;
constexpr int kSecondAttackState = 15;
constexpr int kSparState = 19;
// The signals of his blows, of his left hand and his right, and of the swings and punches his
// sparring gives.
constexpr int kLeftBlowSignal = 101;
constexpr int kRightBlowSignal = 102;
constexpr int kFirstSwingSignal = 103;
constexpr int kFirstPunchSignal = 104;
constexpr int kSecondSwingSignal = 105;
constexpr int kSecondPunchSignal = 106;
constexpr int kThirdSwingSignal = 107;
constexpr int kThirdPunchSignal = 108;
constexpr std::string_view kSparName = "SPAR";
constexpr std::string_view kSwingSound = "box-swing?.wav";
constexpr std::string_view kPunchSound = "box-punch?.wav";
constexpr double kHearingRadius = 40.0;
constexpr float kPunchSoundChance = 0.4F;
// What a blow deals, and how near its hand it reaches.
constexpr float kBlowDamage = 10.0F;
constexpr float kBlowReach = 0.5F;
// Two full turns a second at full control, a third of it while the letterbox is up, and his fall
// in units a second squared.
constexpr double kTurnRate = 12.566370614;
constexpr double kLetterboxTurnShare = 0.33333333333333298;
constexpr float kGravity = 32.0F;
constexpr float kHeadBlendWeight = 1.0F;

// How near the leading hero an enemy is fought; closestEnemy's distance when it finds none; how
// near whom he heads for he stops following, and how far he runs from; and his controls' most turn
// each way.
constexpr float kFollowRange = 20.0F;
constexpr float kNoEnemyDistance = 9999.9F;
constexpr double kNearLeader = 6.0;
constexpr float kRunFrom = 10.0F;
constexpr float kMostSteer = 0.25F;

} // namespace

// Once the frame is his, the game steers him when it controls him, and his motion plays on. On
// the ground he stands, walks, runs, backs up, raises or drops his fists or throws a punch as his
// controls say, turning two full turns a second, a third of that while the letterbox is up. Dead,
// he lies still. He falls, moved by his motion, what pushed him and his velocity, standing his
// ground while throwing a punch. Alive and not sparring, his head turns as his AI last turned it;
// his gestures follow.
// deferred: the invincibility left after a hit running down, with CHero::isInvulnerable and
//   CHero::kill
// deferred: the walk toward a walk or door target, standing, walking or running as it goes, and
//   saying he is confused when it finds no path, with CCharacter::processWalking, which
//   setWalkTarget and setDoorTarget start
// deferred: a player's fire with his fists down interacting with an actor, a door, someone to talk
//   to or a lever near him, and punching when there is none, where the enhancements never punch
//   (the decomp's NOCTURNE_AUTHENTIC_HERO_ACTIONS), with CHero::tryInteract, tryOpenNearbyDoor,
//   tryOpenDoor, tryTalkToNearbyCharacter, tryPullLever and executeLeverPull
// deferred: while held, turning toward his grabber at half a turn a second, pulled to it at his
//   root, standing when it lets go and pushing off on fire, with CCharacter::attractActorToward
//   and CDeformableModelInstance::getBoneCachedModelPosition
// deferred: BW1's and BW2's turn rate by character, in a cutscene and as a ghost, and a spectral
//   character's velocity dropped, with BW's characters
// nocedit 0x004f0e40
// nocturne 0x004b32d0
// bw1 0x004e9250
// bw2 0x004cc990
void CHaystack::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    if (getControlType() == EHeroControlType::kAi) {
        updateAI(delta_time);
    }
    float turn_speed = (CExtendedFloat(delta_time) * CExtendedFloat(kTurnRate)).toFloat();
    if (classes_.getGame().letterbox_mode != ELetterbox::Off) {
        turn_speed = (CExtendedFloat(turn_speed) * CExtendedFloat(kLetterboxTurnShare)).toFloat();
    }
    CDeformableModelInstance &model = getModel();
    model.setAccumulatedRootMotion({});
    advanceMotion(delta_time);
    if (!chooseMove(turn_speed)) {
        return;
    }
    if (getGrabber() != nullptr) {
        quitNotPorted("CHaystack", "being dragged");
    }
    moveForFrame(delta_time);
    preProcess();
    model.updateAnimation();
    if (getDeathState() == EDeathState::DEATH_STATE_ALIVE &&
        model.getCurrentMotion().state_index != kSparState) {
        model.blendBoneRotations(eulerToQuaternion({.x = 0.0F, .y = head_turn_, .z = 0.0F}),
                                 kHeadBlendWeight, bones_.head, blendWeightCallback);
    }
    applyGestureLookAt(delta_time);
}

// A blow of his left or right hand strikes, and his next punch is the other attack. His
// sparring's swings sound where they can be heard, and its punches two in five times. A NaN time
// stops after one step, where the original's loop never ends. The punch's chance is a cosmetic
// draw, the enhanced game's fx door (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004f1970
// nocturne 0x004b3e00
// bw1 0x004e9f20
// bw2 0x004cd660
void CHaystack::advanceMotion(float delta_time) {
    float remaining = delta_time;
    do {
        const int signal = getModel().advance(remaining);
        switch (signal) {
        case kLeftBlowSignal:
            checkMeleeHit(bones_.left_hand);
            first_attack_next_ = !first_attack_next_;
            break;
        case kRightBlowSignal:
            checkMeleeHit(bones_.right_hand);
            first_attack_next_ = !first_attack_next_;
            break;
        case kFirstSwingSignal:
        case kSecondSwingSignal:
        case kThirdSwingSignal:
            if (isHeard()) {
                playNamedSound(kSwingSound);
            }
            break;
        case kFirstPunchSignal:
        case kSecondPunchSignal:
        case kThirdPunchSignal:
            if (isHeard() && classes_.getCosmeticFloatFromRange(0.0F, 1.0F) < kPunchSoundChance) {
                playNamedSound(kPunchSound);
            }
            break;
        default:
            static_cast<void>(processMotion(signal));
        }
    } while (0.0F < remaining);
}

// Each other character within half a unit of the hand takes 10 from him. A blow that lands
// outside his sparring sounds, where the original's never does (the decomp's
// NOCTURNE_AUTHENTIC_HERO_ACTIONS).
// nocedit 0x004f1ab0
// nocturne 0x004b3f40
// bw1 0x004ea060
// bw2 0x004cd7a0
void CHaystack::checkMeleeHit(int bone_index) {
    common::CVector3f in_model;
    common::CVector3f hand;
    localToWorldPoint(&hand, getModel().getBoneCachedModelPosition(&in_model, bone_index));
    bool landed = false;
    for (CCharacter *character : classes_.getSet().getCharacters()) {
        if (character == this) {
            continue;
        }
        SDamageInfo damage;
        damage.damage_amount = kBlowDamage;
        damage.attacker = this;
        damage.wielder = this;
        landed = character->checkCylinderCollisionWorld(&hand, kBlowReach, &damage) != 0 || landed;
    }
    if (landed && !common::equalsIgnoringAsciiCase(getModel().getCurrentStateName(), kSparName)) {
        playNamedSound(kPunchSound);
    }
}

bool CHaystack::isHeard() const {
    const common::CVector3f &position = getLocation().position;
    return classes_.getSfx().isWithinListenerRadius(position.x, position.y, position.z,
                                                    kHearingRadius);
}

void CHaystack::playNamedSound(std::string_view sound_name) {
    std::string name(sound_name);
    static_cast<void>(playSound(name.data()));
}

bool CHaystack::chooseMove(float turn_speed) {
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

// Standing, or in his fighting stance with his fists up, unless he walks, runs or backs up; draw
// raises or drops his fists, and fire throws his next punch. The original interacts only for a
// player's fire, but the game's own sets fire only with his fists up.
void CHaystack::moveByControls(float turn_speed) {
    SPlayerInput &input = getPlayerInput();
    SPlayerActionState &action = input.action_state;
    int move = fists_raised_ ? kFightingStanceState : kStandState;
    if (action.walk) {
        move = action.run ? kRunState : kWalkState;
    }
    if (action.backup) {
        move = kBackUpState;
    }
    if (action.draw) {
        action.draw = false;
        fists_raised_ = !fists_raised_;
        move = fists_raised_ ? kFightingStanceState : kStandState;
    }
    if (action.fire) {
        if (!fists_raised_) {
            quitNotPorted("CHero", "tryInteract");
        }
        action.fire = false;
        move = first_attack_next_ ? kFirstAttackState : kSecondAttackState;
    }
    setTurnAngleAccumulator(input.turn_speed * turn_speed);
    CDeformableModelInstance &model = getModel();
    if (move != model.getCurrentMotion().state_index) {
        model.setDesiredState(move, true);
    }
}

// Moved by his motion and what pushed him, both then spent, unless punching, and by his velocity,
// his fall gathering.
void CHaystack::moveForFrame(float delta_time) {
    CDeformableModelInstance &model = getModel();
    common::CVector3f velocity = getVelocity();
    velocity.y -= delta_time * kGravity;
    setVelocity(velocity);
    const common::CVector3f &root = model.getAccumulatedRootMotion();
    const common::CVector3f &delta = getPositionDelta();
    common::CVector3f move{.x = root.x + delta.x, .y = root.y + delta.y, .z = root.z + delta.z};
    model.setAccumulatedRootMotion({});
    setPositionDelta({});
    const int state = model.getCurrentMotion().state_index;
    if (state == kFirstAttackState || state == kSecondAttackState) {
        move = {};
    }
    move.x += velocity.x * delta_time;
    move.y += velocity.y * delta_time;
    move.z += delta_time * velocity.z;
    moveAndCollide(move);
}

// Unless told to stand, he follows the leading hero, or fights an enemy near him, and turns his
// head toward whom he heads for. 6 units off or more he follows the path to them, along the
// leader's path map, or the one kept at the enemy's place while fighting, running 10 units off or
// more or while fighting.
// deferred: the netplay leader the simulation picks, the first targetable hero (the decomp's
//   nocturne_net_sim_leader_hero, NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame
// unverified: BW1 and BW2 hold 1/pi and pi as floats, nocedit as doubles; which lands nearer the
//   exact steering and head turn, with the machine-code oracle
// nocedit 0x004f13f0
// nocturne 0x004b3880
// bw1 0x004e98b0
// bw2 0x004ccff0
void CHaystack::updateAI(float delta_time) {
    getPlayerInput() = {};
    if (getAiTask() == EHeroTask::kStand) {
        return;
    }
    CHero &leader = *classes_.getMission().getHeroes().front();
    const STarget target = chooseTarget(leader);
    const common::CVector3f to_target = towards(*this, *target.actor);
    const float distance = lengthOf(to_target);
    if (static_cast<double>(distance) >= kNearLeader) {
        followPath(*this, target.fighting ? nullptr : leader.getPathMap(), classes_.getPathMaps(),
                   *target.actor, distance >= kRunFrom || target.fighting);
    } else if (target.fighting) {
        fightNear(to_target);
    } else if (getModel().getCurrentMotion().state_index == kFightingStanceState && fists_raised_) {
        getPlayerInput().action_state.draw = true;
    }
    head_turn_ = headTurnToward(head_turn_, to_target, getOrientation().y, delta_time);
}

// Guarding, he counts as beside him. Within 20 units of him, and set to kill or guard, he fights
// the nearest enemy that near; with none, he drops his fists.
CHaystack::STarget CHaystack::chooseTarget(CHero &leader) {
    const float apart = distanceApart(getLocation().position, leader.getLocation().position);
    const EHeroTask task = getAiTask();
    const float distance = task == EHeroTask::kGuard ? 0.0F : apart;
    if (!(distance >= kFollowRange) && (task == EHeroTask::kKill || task == EHeroTask::kGuard)) {
        float enemy_distance = kNoEnemyDistance;
        const CDemonActor *enemy = closestEnemy(&enemy_distance);
        if (enemy != nullptr && !(enemy_distance >= kFollowRange)) {
            return {.actor = enemy, .fighting = true};
        }
        if (fists_raised_) {
            getPlayerInput().action_state.draw = true;
        }
    }
    return {.actor = &leader, .fighting = false};
}

// His fists up, and punching unless walking or running; turned toward the enemy, and held still to
// strike once nearly facing it.
void CHaystack::fightNear(const common::CVector3f &to_target) {
    SPlayerInput &input = getPlayerInput();
    if (!fists_raised_) {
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

} // namespace nocturne::core
