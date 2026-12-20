#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/notported.h"
#include "core/ammobox/ammobox.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/event/eventconditions.h"
#include "core/game/game.h"
#include "core/inv/inventory.h"
#include "core/motion/motionlist.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/weapon/weapon.h"
#include "engine/console/console.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using stranger::EStrangerState;
using stranger::kMeleeAction;
using stranger::kOpenDoorAction;
using stranger::kPickUpAction;
using stranger::kTakeUpLayerAction;
using enum stranger::EStrangerState;

// What has the console say what holds him back each frame.
constexpr std::string_view kDebugActionsCondition = "DebugActionPending";
// The console's line for each action that waits on a motion's signal.
constexpr std::array<std::pair<int, std::string_view>, 5> kActionNotes{{
    {stranger::kStashAction, "stashinventory\n"},
    {stranger::kPlaceAction, "placeobject\n"},
    {stranger::kPutDownAction, "putdownobject\n"},
    {stranger::kTossAction, "toss\n"},
    {kMeleeAction, "attackmelee\n"},
}};

// A finer motion's frame step, of the whole.
constexpr float kQuarter = 0.25F;
// Two full turns a second at full control.
constexpr float kTurnRate = 12.566370614F;
// Strafing, his motion's sideways step counts double.
constexpr float kStrafeStepScale = 2.0F;
// His controls' strafe moves him by so much of each state's motion: walking, running, backing up.
constexpr float kWalkStrafe = 2.5F;
constexpr float kRunStrafe = 3.5F;
constexpr float kBackUpStrafe = 1.5F;
// Strafe control within this either side of none doesn't strafe.
constexpr double kStrafeDeadZone = 0.01;

// His jumps' speeds forward, running and standing, and their slowing as he descends: half the
// speed each second.
constexpr float kRunJumpSpeed = 18.0F;
constexpr float kStandJumpSpeed = 10.0F;
constexpr float kRunJumpDeceleration = 0.5F * kRunJumpSpeed;
constexpr float kStandJumpDeceleration = 0.5F * kStandJumpSpeed;
// Units a second gained falling each second.
constexpr float kGravity = 32.0F;
// His time off the ground as he falls: long past any limit.
constexpr float kLongAirborne = 9999.9F;
// He is on his ground within so much above it.
constexpr double kLandingHeight = 0.1;
// So long off the ground and he falls, standing or walking, or running.
constexpr float kAirborneLimit = 0.5F;
constexpr float kRunAirborneLimit = 1.0F;
// A fall faster than so many units a second: he falls, and landing from it hurts.
constexpr float kFallingSpeed = 20.0F;
// A hurting fall's damage for each unit a second over, as a share of 100, and over so much
// it is fatal, dealing plenty.
constexpr double kFallDamageShare = 0.05;
constexpr double kFallDamageScale = 100.0;
constexpr float kFatalFallDamage = 100.0F;
constexpr float kFatalDamage = 9999.0F;
// A landing's footstep is louder by so much for each unit a second.
constexpr float kLandingLoudness = 0.025F;
constexpr std::string_view kSplatSound = "fall-?.wav";

// His jumps, falls, pick-ups and put-downs but at a shelf, and his rummaging.
bool takesQuarterSteps(EStrangerState state) {
    return (state >= kRunJumpStart && state <= kPickUpCrate) || state == kPutDownCrate ||
           state == kRummage;
}

// Stashing in his inventory, placing, tossing or putting something down, or attacking hand to
// hand.
bool isBusyWithAction(int action) {
    static constexpr auto kBusyActions =
        std::to_array({stranger::kStashAction, stranger::kPlaceAction, stranger::kTossAction,
                       stranger::kPutDownAction, kMeleeAction});
    return std::ranges::contains(kBusyActions, action);
}

} // namespace

// Once his character's frame lets him move, his frame is taken in quarters while he attacks hand
// to hand or is in a finer motion, then the game's step is put back as it was.
// nocedit 0x005bb830
// nocturne 0x005357d0
// bw1 0x00585a10
// bw2 0x00562f30
void CStranger::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    CGame &game = classes_.getGame();
    const float game_step = game.getDeltaTimeFloat();
    float step = delta_time;
    if (action_pending_ == kMeleeAction || takesQuarterSteps(currentState())) {
        step = delta_time * kQuarter;
        processFrame(step);
        processFrame(step);
        processFrame(step);
    }
    processFrame(step);
    game.slamDT(game_step);
}

// His controls move him while he stands, walks, runs, backs up or strafes on the ground, and his
// jumps are in the air; then he moves, unless sitting still. Steering, his draw and light
// controls work; his flashlight goes out whenever his selected weapon can't take it. Unless he
// sits or is hurt his arms play on toward their pose, and steering with no action under way his
// action button acts. Then he is posed. A weapon in his hands may be a gun he aims by hand. His
// coat is held and blown as his arms and climbing have it, and his pose finished for the frame.
// Then his inventory's frame. While DebugActionPending holds, the console says what holds him
// back each frame; it notes the speed he lands at, and a walk given him with no way.
// The original also eases a share of his guns being drawn in and out, and clears a field, which
// nothing reads.
// A hard landing is CStranger::land's, with the enhanced game's fatal fall and god mode fall (the
// decomp's NOCTURNE_AUTHENTIC_FATAL_FALL_HEAL and NOCTURNE_AUTHENTIC_GOD_MODE_FALL). His
// flashlight switch is his own, flashlight_on_, as the enhanced game keeps each hero's (the
// decomp's nocturne_hero_flashlight, NOCTURNE_AUTHENTIC_NETPLAY).
// deferred: letting go of his box once he no longer pushes, and a push past its motion's first
//   marker (frameToMarkerPosition) by the way his hands' midpoint went (getHandsMidpoint) pushing
//   it on, with the box's scrape (the decomp's nocturne_box_push_sound,
//   NOCTURNE_AUTHENTIC_PUSH_SOUND), with CHero::stopPushingBox and CBoxActor::resolveRayPush, his
//   frame quitting on pushing until then
// deferred: an ammo box he rummages in opened as far as his motion's marker (CAmmoBox::openBox,
//   frameToMarkerPosition), with CAmmoBox::openBox, his frame quitting on it until then
// deferred: his use button using the selected item (tryUseSelectedItem), with
//   CHero::tryUseSelectedItem, his steering quitting on it until then
// deferred: a manually aimed gun's left pistol aimed by hand (aimLeftPistol), with
//   CStranger::aimLeftPistol, his frame quitting on a weapon until then
// deferred: using the nearby actor he holds, turned and pitched by his controls within its limits
//   until it lets him go (stopNearbyInteraction), with CHero::tryApproachNearbyActor, which gives
//   him one
// deferred: his weapon moved to his hand, with CStranger::updateWeaponPosition, his frame quitting
//   on a weapon until then
// deferred: each arm's recoil dying away over a fifth of a second, with
//   CStranger::updateArmRecoilBlend
// deferred: the middle of what his right hand carries, kept the first frame after he takes it
//   up, with the code that carries it
// deferred: his invincibility and action times running down, and a hurting landing ending his
//   invincibility first, with CHero::isInvulnerable and the actions that wait on them
// deferred: the point between his hands (getHandsMidpoint), and the other permissions his frame
//   works out (to act and fire), with the parts of his frame that read them
// deferred: his turn on the spot blending in and out, with CStranger::updateTurnBlending
// deferred: the share he looks toward a nearby actor rising and falling, and his turning to use
//   it, with CHero::tryApproachNearbyActor
// deferred: his aims and turn angle turning with him, with his aiming
// deferred: each arm's aim turned toward the nearest threat in sight, or by his look controls,
//   with CStranger::autoAimAtThreat and the code that reads the aims (the decomp's GOGGLE_LOOK
//   aiming his look with the goggles on, with the goggles)
// deferred: his fire button swinging what his right hand carries, or firing his weapon, with
//   CStranger::handleFireButton, his frame quitting on a weapon and on carrying until then
// deferred: his weapon's own frame, and dynamite whose fuse has burned out going off in his hand,
//   with CStranger::processWeaponTick, and a see-through weapon making him see-through, his frame
//   quitting on a weapon until then
// deferred: the goggles' sounds, switched on and off with them, with the goggles
// deferred: BW1 and BW2's frames, whose permissions differ, and BW1's running and walking strafes,
//   with a read of their bodies
// nocedit 0x005bb960
// nocturne 0x00535900
// bw1 0x00585b00
// bw2 0x00563060
void CStranger::processFrame(float delta_time) {
    processSmoking(delta_time);
    classes_.getGame().slamDT(delta_time);
    CDeformableModelInstance &model = getModel();
    model.setAccumulatedRootMotion({});
    processMotionEvents(delta_time);
    noteWhatHoldsHim();
    const bool may_steer = maySteer();
    const float turn_speed = delta_time * kTurnRate;
    setWalkSteps(model.getAccumulatedRootMotion().z, turn_speed);
    const EStrangerState state = currentState();
    if (state == kStrafeLeft || state == kStrafeRight) {
        common::CVector3f root = model.getAccumulatedRootMotion();
        root.x *= kStrafeStepScale;
        model.setAccumulatedRootMotion(root);
    }
    if (getLadderToClimb() != nullptr) {
        quitNotPorted("CStranger", "climbing a ladder");
    }
    if (ladder_to_descend_ != nullptr) {
        quitNotPorted("CStranger", "descending a ladder");
    }
    if (getGrabber() != nullptr) {
        quitNotPorted("CStranger", "being dragged");
    }
    if (getPushedObject() != nullptr) {
        quitNotPorted("CStranger", "pushing a box");
    }
    if (processWalking(delta_time) != 0) {
        walkAsScripted();
    } else if (may_steer) {
        if (state <= kStrafeRight) {
            if (isOnGround()) {
                steerByControls(delta_time, turn_speed);
            }
        } else if (state >= kRunJumpStart && state <= kStandJumpEnd) {
            leaveGround();
        }
    }
    if (currentState() == kRummage &&
        castToClassHash(getObjectToPickUp(), CAmmoBox::kType.name_hash) != nullptr) {
        quitNotPorted("CAmmoBox", "openBox");
    }
    preProcess();
    if (movesThisFrame()) {
        moveForFrame(delta_time);
    }
    if (may_steer) {
        drawAndLight();
    }
    const CWeapon *selected = castToClass<CWeapon>(getInventory().getSelectedWeapon());
    if (selected == nullptr || !selected->canAttachLight()) {
        flashlight_on_ = false;
    }
    if (mayWield()) {
        updateWeaponLayerActions(delta_time);
    }
    if (may_steer && !isBusyWithAction(action_pending_)) {
        handleActionButton();
    }
    updateProceduralAnimation();
    if (weapon_ != nullptr) {
        quitNotPorted("CStranger", "aiming his gun by hand");
    }
    updateClothSimulation();
    applyGestureLookAt(delta_time);
    getInventory().updateInventory(delta_time);
}

bool CStranger::movesThisFrame() {
    return !isInState(kSitting) || getStandingPlatform() != nullptr ||
           std::islessgreater(getLocation().position.y, getGroundHeight());
}

// His motion's move and the move his controls gave are taken. Gravity pulls him at 32 units a
// second each second, but not as a jump starts or lands. He lands within 0.1 above his ground,
// or at a NaN height. Off the ground over half a second, or a second running, or falling faster
// than 20 units a second, he falls.
// The original also adds a pushed velocity, which its turn blending has always just cleared.
void CStranger::moveForFrame(float delta_time) {
    CDeformableModelInstance &model = getModel();
    const EStrangerState state = currentState();
    const common::CVector3f &root = model.getAccumulatedRootMotion();
    const common::CVector3f &delta = getPositionDelta();
    common::CVector3f move{.x = root.x + delta.x, .y = root.y + delta.y, .z = root.z + delta.z};
    model.setAccumulatedRootMotion({});
    setPositionDelta({});
    common::CVector3f velocity = getVelocity();
    const float run_jump_step = kRunJumpSpeed * delta_time;
    const float gravity_step = delta_time * kGravity;
    switch (state) {
    case kRunJumpStart:
        move = {.x = 0.0F, .y = 0.0F, .z = run_jump_step};
        jump_speed_ = kRunJumpSpeed;
        airborne_time_ = 0.0F;
        break;
    case kRunJumpMiddle:
        move = {.x = 0.0F, .y = 0.0F, .z = run_jump_step};
        jump_speed_ = kRunJumpSpeed;
        airborne_time_ = 0.0F;
        velocity.y -= gravity_step;
        break;
    case kRunJumpLand:
        descend(kRunJumpDeceleration, delta_time, move, velocity);
        break;
    case kRunJumpEnd:
        move = {.x = 0.0F, .y = 0.0F, .z = run_jump_step};
        break;
    case kStandJumpStart:
        airborne_time_ = 0.0F;
        jump_speed_ = kStandJumpSpeed;
        break;
    case kStandJumpMiddle:
        move = {.x = 0.0F, .y = 0.0F, .z = kStandJumpSpeed * delta_time};
        jump_speed_ = kStandJumpSpeed;
        airborne_time_ = 0.0F;
        velocity.y -= gravity_step;
        break;
    case kStandJumpLand:
        descend(kStandJumpDeceleration, delta_time, move, velocity);
        break;
    case kStandJumpEnd:
        move.y = 0.0F;
        break;
    case kFalling:
        move = {};
        airborne_time_ = kLongAirborne;
        velocity.y -= gravity_step;
        break;
    case kFallEnd:
        move = {};
        velocity.y -= gravity_step;
        break;
    default:
        velocity.y -= gravity_step;
        break;
    }
    setVelocity(velocity);
    move.x += velocity.x * delta_time;
    move.y += velocity.y * delta_time;
    move.z += delta_time * velocity.z;
    fall_speed_ = velocity.y;
    moveAndCollide(move);
    if (!(CExtendedFloat(getLocation().position.y) >=
          CExtendedFloat(getGroundHeight()) + CExtendedFloat(kLandingHeight))) {
        touchGround();
    }
    if ((state == kFalling || state == kRunJumpLand || state == kStandJumpLand) && isOnGround()) {
        classes_.getConsole().printf(std::format("Splat at {:3.2f} fps\n", getVelocity().y));
        land(state);
    }
    if (isOnGround()) {
        airborne_time_ = 0.0F;
        return;
    }
    airborne_time_ += delta_time;
    const float airborne_limit = state == kRun ? kRunAirborneLimit : kAirborneLimit;
    if (airborne_limit < airborne_time_ || !(fall_speed_ >= -kFallingSpeed)) {
        if (state != kFalling) {
            setDesiredState(kFalling, true);
        }
        leaveGround();
    }
}

// The slowing is held at the x87's precision until stored. At no speed left, he falls.
void CStranger::descend(float deceleration, float delta_time, common::CVector3f &move,
                        common::CVector3f &velocity) {
    move = {.x = 0.0F, .y = 0.0F, .z = jump_speed_ * delta_time};
    airborne_time_ = 0.0F;
    jump_speed_ =
        (CExtendedFloat(jump_speed_) - CExtendedFloat(deceleration) * CExtendedFloat(delta_time))
            .toFloat();
    velocity.y -= delta_time * kGravity;
    if (jump_speed_ < 0.0F) {
        jump_speed_ = 0.0F;
        setDesiredState(kFalling, true);
    }
}

// Landing slower than 20 units a second, or at a NaN speed, he finishes the jump or fall; faster,
// he takes 5 hit points for each unit a second over, worked at the x87's precision. Over 100 is
// fatal, and he lies splattered; otherwise he lands hurt. Unless splattered, his feet land as
// loud as 1 and a 40th for each unit a second.
// The fatal fall harms as a fall, where the original's harmed as an attack, which a health item
// was spent on (the decomp's NOCTURNE_AUTHENTIC_FATAL_FALL_HEAL). A fall his damage handling
// takes all the harm from, as god mode or a script allowing no damage does, is not fatal, where
// the original's still was (the decomp's NOCTURNE_AUTHENTIC_GOD_MODE_FALL).
void CStranger::land(EStrangerState state) {
    const float fall = -fall_speed_;
    if (!(fall >= kFallingSpeed)) {
        EStrangerState landing = kFallEnd;
        if (state == kStandJumpLand) {
            landing = kStandJumpEnd;
        } else if (state == kRunJumpLand) {
            landing = kRunJumpEnd;
        }
        setDesiredState(landing, true);
    } else {
        SDamageInfo damage;
        damage.damage_amount = ((CExtendedFloat(fall) - CExtendedFloat(kFallingSpeed)) *
                                CExtendedFloat(kFallDamageShare) * CExtendedFloat(kFallDamageScale))
                                   .toFloat();
        bool fatal = false;
        if (damage.damage_amount > kFatalFallDamage) {
            fatal = true;
            damage.damage_amount = kFatalDamage;
            damage.damage_type = EDamageType::kFall;
        }
        processDamage(&damage);
        if (damage.damage_amount == 0.0F) {
            fatal = false;
        }
        if (getHitPoints() <= 0.0F || fatal) {
            setDesiredState(kFallEndSplat, true);
            std::string sound(kSplatSound);
            static_cast<void>(playSound(sound.data()));
            return;
        }
        setDesiredState(kFallEndHurt, true);
    }
    const float volume =
        (CExtendedFloat(fall) * CExtendedFloat(kLandingLoudness) + CExtendedFloat(1.0)).toFloat();
    static_cast<void>(processFootstepAtOffset({}, volume));
}

bool CStranger::maySteer() {
    return !isPickingUp() && !isHurtOrDead() && !isOpeningDoor() && !isInState(kSitting);
}

bool CStranger::isPickingUp() const {
    return getObjectToPickUp() != nullptr || action_pending_ == kPickUpAction;
}

bool CStranger::isOpeningDoor() {
    return isInState(kOpenDoor) || isInState(kOpenDoorSlideLeft) ||
           isInState(kOpenDoorSlideRight) || action_pending_ == kOpenDoorAction ||
           getDoorToOpen() != nullptr;
}

// In the original's order; only one action waits at a time.
void CStranger::noteWhatHoldsHim() {
    if (!events_.evaluateCondition(kDebugActionsCondition)) {
        return;
    }
    engine::CConsole &console = classes_.getConsole();
    if (const CDemonActor *grabber = getGrabber()) {
        console.printf(std::format("grabbedBy={}\n", grabber->getActorName()));
    }
    if (const CDemonActor *pushed = getPushedObject()) {
        console.printf(std::format("pushedObject={}\n", pushed->getActorName()));
    }
    if (getLadderToClimb() != nullptr || ladder_to_descend_ != nullptr) {
        console.printf("ladder\n");
    }
    if (isPickingUp()) {
        console.printf("pickup\n");
    }
    if (isHurtOrDead()) {
        console.printf("hurt\n");
    }
    if (isOpeningDoor()) {
        console.printf("door\n");
    }
    if (isInState(kSitting)) {
        console.printf("sitting\n");
    }
    for (const auto &[action, note] : kActionNotes) {
        if (action_pending_ == action) {
            console.printf(note);
        }
    }
}

bool CStranger::mayWield() {
    return !isHurtOrDead() && !isInState(kSitting);
}

bool CStranger::isHurtOrDead() {
    return isInState(kHurt) || isInState(kDie) || isInState(kDead) || getHitPoints() <= 0.0F;
}

bool CStranger::isInState(EStrangerState state) {
    return !(stateBlendWeight(state) <= 0.0F);
}

int CStranger::stateIndex(EStrangerState state) const {
    return state_indices_.at(static_cast<std::size_t>(state));
}

EStrangerState CStranger::currentState() {
    const int current = getModel().getCurrentMotion().state_index;
    return static_cast<EStrangerState>(std::ranges::find(state_indices_, current) -
                                       state_indices_.begin());
}

float CStranger::stateBlendWeight(EStrangerState state) {
    return getModel().getStateBlendWeight(stateIndex(state));
}

void CStranger::setDesiredState(EStrangerState state, bool force_immediate) {
    getModel().setDesiredState(stateIndex(state), force_immediate);
}

void CStranger::walkAsScripted() {
    switch (getWalkState()) {
    case EWalkState::kWalking:
        setDesiredState(kWalk, true);
        break;
    case EWalkState::kRunning:
        setDesiredState(kRun, true);
        break;
    case EWalkState::kNoPath:
        setDesiredState(kStand, true);
        noteLostWalk();
        break;
    default:
        setDesiredState(kStand, true);
        break;
    }
    getModel().setAccumulatedRootMotion({});
}

// Each share of the motion's strafe is stored as a float as it is added; the rest is held at the
// x87's precision until it moves him. A NaN strafe strafes left.
void CStranger::steerByControls(float delta_time, float turn_speed) {
    const EStrangerState current = currentState();
    const SPlayerInput &input = getPlayerInput();
    const SPlayerActionState &action = input.action_state;
    EStrangerState move = kStand;
    if (action.walk) {
        move = action.run ? kRun : kWalk;
    } else if (action.backup) {
        move = kBackUp;
    } else if (!(static_cast<double>(input.strafe_speed) >= -kStrafeDeadZone)) {
        move = kStrafeLeft;
    } else if (static_cast<double>(input.strafe_speed) > kStrafeDeadZone) {
        move = kStrafeRight;
    }
    const float walk_share = stateBlendWeight(kWalk) * kWalkStrafe;
    const float run_share = (CExtendedFloat(stateBlendWeight(kRun)) * CExtendedFloat(kRunStrafe) +
                             CExtendedFloat(walk_share))
                                .toFloat();
    const CExtendedFloat strafe_scale =
        CExtendedFloat(stateBlendWeight(kBackUp)) * CExtendedFloat(kBackUpStrafe) +
        CExtendedFloat(run_share);
    setTurnAngleAccumulator(input.turn_speed * turn_speed);
    common::CVector3f delta = getPositionDelta();
    delta.x = (CExtendedFloat(input.strafe_speed) * CExtendedFloat(delta_time) * strafe_scale +
               CExtendedFloat(delta.x))
                  .toFloat();
    setPositionDelta(delta);
    if (action.jump && getLayerActionIndex() != kTakeUpLayerAction) {
        leaveGround();
        move = current == kRun ? kRunJumpStart : kStandJumpStart;
    }
    if (move != current) {
        setDesiredState(move, true);
    }
    if (action.use_item) {
        quitNotPorted("CHero", "tryUseSelectedItem");
    }
}

} // namespace nocturne::core
