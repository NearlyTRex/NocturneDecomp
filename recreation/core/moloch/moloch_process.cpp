#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/notported.h"
#include "core/event/eventconditions.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herosteering.h"
#include "core/hero/herotask.h"
#include "core/moloch/moloch.h"
#include "core/motion/motionlist.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// Of his motions' states, those he moves by his controls in.
constexpr int kStandState = 0;
constexpr int kWalkState = 1;
constexpr int kBackUpState = 2;
// Two full turns a second at full control, a third of it while the letterbox is up, and his fall
// in units a second squared.
constexpr double kTurnRate = 12.566370614;
constexpr double kLetterboxTurnShare = 0.33333333333333298;
constexpr float kGravity = 32.0F;
// How long a morph takes, in seconds.
constexpr float kMorphTime = 2.0F;
constexpr std::string_view kToDemonSound = "moloch-morph-todemon.wav";
constexpr std::string_view kToHumanSound = "moloch-morph-tohuman.wav";
// How near the leading hero he stops following him.
constexpr double kNearLeader = 6.0;

} // namespace

// Unless the game holds him, the frame is his: his motion plays on, the game steers him when it
// controls him, and on the ground he stands, walks or backs up as his controls say, turning two
// full turns a second, a third of that while the letterbox is up, and draw starts a morph. He
// falls, moved by his motion, what pushed him and his velocity. On a walk he is given he stands or
// walks as it goes in place of his AI and controls, walking where it runs, and stands with no
// way. His gestures follow. Out of a morph, the event condition for leaving his form starts one;
// in one, it plays on.
// The original also asks his death state, and drops the answer.
// deferred: the invincibility left after a hit running down, with CHero::isInvulnerable and
//   CHero::kill
// deferred: the console's note that he's confused on a walk with no way, with a console the actor
//   classes reach
// deferred: while held, turning toward his grabber at half a turn a second, pulled to it at his
//   root, standing when it lets go and pushing off on fire, with CCharacter::attractActorToward
//   and CDeformableModelInstance::getBoneCachedModelPosition
// deferred: a player's fire interacting with an actor, a door, someone to talk to or a lever near
//   him, which the original never does (the decomp's hero_interact.h
//   nocturne_hero_fire_interact, NOCTURNE_AUTHENTIC_HERO_ACTIONS), with CHero::tryInteract,
//   tryOpenNearbyDoor, tryTalkToNearbyCharacter and tryPullLever
// deferred: a player's fire with nothing to interact with attacking in demon form, alternating
//   PUNCH and OVERHEADSMASH from the stand with the hit landing at a fixed frame from either hand
//   bone, and morphs held off while attacking (the decomp's nocturne_moloch_fire, _attack_hit and
//   _is_attacking, NOCTURNE_AUTHENTIC_HERO_ACTIONS), with CHero::tryInteract
// deferred: a player's Moloch's per-frame hero additions, the death check, health items and
//   regeneration (the decomp's hero_frame.h nocturne_hero_frame,
//   NOCTURNE_AUTHENTIC_HERO_ACTIONS), with the heroes' per-frame update
// deferred: breaking out of a grab on the Stranger's 1.5 second timer, through
//   CHero::releaseFromGrab with GETGRABBED and ESCAPEGRAB or PUSHOFF (the decomp's hero_grab.h
//   nocturne_hero_grab_escape, NOCTURNE_AUTHENTIC_HERO_ACTIONS), with the held branch above
// deferred: the morph made ready between the forms once they swap, with
//   CMorph::setupModelFromDeformable and CMorph::getReady
// dropped: getBoneTransform, its copy of the other form's pose went to a local nothing reads
// deferred: BW1's and BW2's turn rate by character, in a cutscene and as a ghost, and a spectral
//   character's velocity dropped, with BW's characters
// nocedit 0x00528d20
// nocturne 0x004ddb20
// bw1 0x005204e0
// bw2 0x00501530
void CMoloch::process(float delta_time) {
    if (getAiTask() == EHeroTask::kSuspend || !processCharacter(delta_time)) {
        return;
    }
    CDeformableModelInstance &model = getModel();
    model.setAccumulatedRootMotion({});
    advanceMotion(delta_time);
    float turn_speed = (CExtendedFloat(delta_time) * CExtendedFloat(kTurnRate)).toFloat();
    if (classes_.getGame().letterbox_mode != ELetterbox::Off) {
        turn_speed = (CExtendedFloat(turn_speed) * CExtendedFloat(kLetterboxTurnShare)).toFloat();
    }
    setWalkSteps(model.getAccumulatedRootMotion().z, turn_speed);
    if (processWalking(delta_time) != 0) {
        walkAsScripted();
    } else {
        if (getControlType() == EHeroControlType::kAi) {
            processAI(delta_time);
        }
        if (model.getCurrentMotion().state_index <= kBackUpState && isOnGround()) {
            moveByControls(turn_speed);
        }
    }
    if (getGrabber() != nullptr) {
        quitNotPorted("CMoloch", "being dragged");
    }
    moveForFrame(delta_time);
    preProcess();
    model.updateAnimation();
    applyGestureLookAt(delta_time);
    if (morphing_) {
        continueMorph(delta_time);
    } else if (wantsOtherForm()) {
        startMorph();
    }
}

void CMoloch::advanceMotion(float delta_time) {
    float remaining = delta_time;
    while (0.0F < remaining) {
        static_cast<void>(processMotion(getModel().advance(remaining)));
    }
}

void CMoloch::walkAsScripted() {
    const EWalkState walk_state = getWalkState();
    const bool walking = walk_state == EWalkState::kWalking || walk_state == EWalkState::kRunning;
    getModel().setDesiredState(walking ? kWalkState : kStandState, true);
}

// Standing unless he walks or backs up. Draw starts a morph unless one is under way. Fire is only
// ever a player's: the game's steering sets none.
void CMoloch::moveByControls(float turn_speed) {
    SPlayerInput &input = getPlayerInput();
    SPlayerActionState &action = input.action_state;
    int move = action.walk ? kWalkState : kStandState;
    if (action.backup) {
        move = kBackUpState;
    }
    if (action.draw) {
        if (!morphing_) {
            startMorph();
        }
        action.draw = false;
    }
    if (action.fire) {
        quitNotPorted("CHero", "tryInteract");
    }
    setTurnAngleAccumulator(input.turn_speed * turn_speed);
    CDeformableModelInstance &model = getModel();
    if (move != model.getCurrentMotion().state_index) {
        model.setDesiredState(move, true);
    }
}

// Moved by his motion and what pushed him, both then spent, and by his velocity, his fall
// gathering.
void CMoloch::moveForFrame(float delta_time) {
    CDeformableModelInstance &model = getModel();
    common::CVector3f velocity = getVelocity();
    velocity.y -= delta_time * kGravity;
    setVelocity(velocity);
    const common::CVector3f &root = model.getAccumulatedRootMotion();
    const common::CVector3f &delta = getPositionDelta();
    common::CVector3f move{.x = root.x + delta.x, .y = root.y + delta.y, .z = root.z + delta.z};
    model.setAccumulatedRootMotion({});
    setPositionDelta({});
    move.x += velocity.x * delta_time;
    move.y += velocity.y * delta_time;
    move.z += delta_time * velocity.z;
    moveAndCollide(move);
}

// Only following does anything: more than 6 units from the leading hero he walks the leader's
// path map toward him, never running; nearer, he moves out of his way while his weapon is away.
// The original also turns a head angle toward the leader that nothing reads.
// deferred: the netplay leader the simulation picks, the first targetable hero (the decomp's
//   nocturne_net_sim_leader_hero, NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame
// deferred: walking, or running too, as moving out of his way says, with
//   CCharacter::moveOutOfHeroWay's walk aside
// deferred: steering a quarter toward any turn moving out of his way leaves, with
//   CCharacter::moveOutOfHeroWay's walk aside
// unverified: BW1 and BW2 hold 1/pi as a float, nocedit as a double; which lands nearer the exact
//   steering, with the machine-code oracle
// nocedit 0x005293b0
// nocturne 0x004de1b0
// bw1 0x00520c10
// bw2 0x00501c60
void CMoloch::processAI(float delta_time) {
    getPlayerInput() = {};
    if (getAiTask() != EHeroTask::kFollow) {
        return;
    }
    CHero &leader = *classes_.getMission().getHeroes().front();
    setTurnAngleAccumulator(0.0F);
    // Compared before it is stored as a float.
    if (extendedLengthOf(towards(*this, leader)) > CExtendedFloat(kNearLeader)) {
        followPath(*this, leader.getPathMap(), classes_.getPathMaps(), leader, false);
        resetHeroProximityTimer();
        return;
    }
    if (leader.isWeaponDrawn() == 0) {
        static_cast<void>(moveOutOfHeroWay(delta_time));
    }
}

// The morph's sound is the form he leaves for.
// nocedit 0x00529900
// nocturne 0x004de700
// bw1 0x00521230
// bw2 0x00502280
void CMoloch::startMorph() {
    morph_timer_ = 0.0F;
    morphing_ = true;
    std::string sound(in_human_form_ ? kToDemonSound : kToHumanSound);
    static_cast<void>(playSound(sound.data()));
}

// Once the morph has run its time his form swaps, his own model and the other's trading places,
// his new one carrying on the motion and frame the other was at.
// The original also copies the other form's pose into a local nothing reads.
void CMoloch::continueMorph(float delta_time) {
    const CDeformableModelInstance &model = getModel();
    other_form_model_.jumpToMotionByName(model.getCurrentMotion().motion_name,
                                         model.getCurrentFrameNumber());
    other_form_model_.updateAnimationAndTransforms();
    morph_timer_ += delta_time;
    if (!(morph_timer_ > kMorphTime)) {
        return;
    }
    in_human_form_ = !in_human_form_;
    morphing_ = false;
    morph_timer_ = 0.0F;
    const std::string motion_name = other_form_model_.getCurrentMotion().motion_name;
    const float frame_number = other_form_model_.getCurrentFrameNumber();
    initFormModels();
    getModel().jumpToMotionByName(motion_name, frame_number);
    quitNotPorted("CMorph", "setupModelFromDeformable");
}

bool CMoloch::wantsOtherForm() const {
    return classes_.getEvents().evaluateCondition(in_human_form_ ? human_to_demon_condition_
                                                                 : demon_to_human_condition_);
}

} // namespace nocturne::core
