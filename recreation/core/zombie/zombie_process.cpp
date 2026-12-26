#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/walkstate.h"
#include "core/door/door.h"
#include "core/location.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/vecdir/vecdir.h"
#include "core/zombie/zombie.h"
#include "core/zombie/zombiestates.h"
#include "engine/console/console.h"

#include <cmath>
#include <cstddef>
#include <format>
#include <optional>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

} // namespace

// Held, it is only dragged. Otherwise its motion plays on at its own speed, each signal acted on;
// on a walk it is given it walks as that goes, and with none it does what its state has it do.
// deferred: what its club strikes, which quits, with CDemonActor::processMeleeHit
// deferred: its grave opening as it rises, which quits, with CGrave::startAnimation
// deferred: chasing the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY), with netplay's sim targets
// deferred: BW1-2's turn rate by character (updateTurnSpeed), and BW3's own zombie: its states one
//   later, its standing by where it guards from, its attack's damage, its failed grab left
//   standing, its doors banged without a signal, and its victim let go of when bound, with BW's
//   characters
// dropped: the game's flag that a hero was hit, which nothing reads
// dropped: giving up a chase with no way there, which walkToPoint never says
// dropped: the fatal "WTF!" for a hand it hasn't, as a zombie without one is never sent to toss
// nocedit 0x005f9470
// nocturne 0x0055ef50
// bw1 0x005bafb0
// bw2 0x00595f30
// bw3 0x00588ee0
void CZombie::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    if (CDemonActor *grabber = getGrabber(); grabber != nullptr) {
        beDragged(*grabber);
        return;
    }
    if (0.0F < pain_cooldown_) {
        pain_cooldown_ -= delta_time;
    }
    advanceMotion(delta_time);
    constexpr double kHalfTurn = 3.1415926535;
    constexpr double kTurnShare = 0.5;
    setWalkSteps(getModel().getAccumulatedRootMotion().z,
                 (CExtendedFloat(delta_time) * CExtendedFloat(kHalfTurn) *
                  CExtendedFloat(getSpeed()) * CExtendedFloat(kTurnShare))
                     .toFloat());
    bleedOut(delta_time);
    const int state = getModel().getCurrentMotion().state_index;
    std::optional<SAttack> attack;
    if (processWalking(delta_time) != 0) {
        walkAsScripted(state);
    } else {
        attack = act(delta_time);
        if (attack) {
            keepReach(*attack, delta_time);
        }
    }
    passAttackCooldown(delta_time);
    moveInState(delta_time);
    preProcess();
    poseForFrame(delta_time);
    if (!hasLeftBloodPool()) {
        bleed();
    }
    if (attack && attack->club != nullptr) {
        // How a zombie strikes, among the ways a thing is swung.
        constexpr int kZombieSwing = 2;
        static_cast<void>(attack->club->processMeleeHit(kZombieSwing));
    }
}

void CZombie::beDragged(CDemonActor &grabber) {
    common::CVector3f root;
    getModel().getBoneCachedModelPosition(&root, kRootBone);
    auto *holder = castToClass<CCharacter>(&grabber);
    if (holder == nullptr || holder->attractActorToward(this, &root) == 0) {
        clearGrabbedBy();
    }
}

// Without its head, or either forearm, it dies in 6 seconds.
void CZombie::bleedOut(float delta_time) {
    constexpr float kSecondsToLive = 6.0F;
    constexpr float kDeadlyHarm = 9999.9F;
    const bool maimed =
        !isPartShown(kHead) || (!isPartShown(kLeftForearm) && !isPartShown(kRightForearm));
    if (!maimed || bleedout_timer_ < 0.0F) {
        return;
    }
    bleedout_timer_ += delta_time;
    if (bleedout_timer_ < kSecondsToLive) {
        return;
    }
    SDamageInfo damage;
    damage.damage_amount = kDeadlyHarm;
    damage.attacker = this;
    damage.wielder = this;
    processDamage(&damage);
    bleedout_timer_ = kBledOut;
}

// Its motion's move is dropped: the walk moves it.
void CZombie::walkAsScripted(int state) {
    const EWalkState walk_state = getWalkState();
    if (walk_state == EWalkState::kWalking || walk_state == EWalkState::kRunning) {
        if (state != zombie::kChaseState) {
            resetChaseState();
        }
    } else {
        sendTo(zombie::kStandState);
        if (walk_state == EWalkState::kNoPath) {
            noteLostWalk();
        }
    }
    getModel().setAccumulatedRootMotion({});
}

std::optional<CZombie::SAttack> CZombie::act(float delta_time) {
    switch (getModel().getCurrentMotion().state_index) {
    case zombie::kStandState:
        stand(delta_time);
        break;
    case zombie::kChaseState:
        chase(delta_time);
        break;
    case zombie::kSwingState:
        return swing();
    case zombie::kGrabState:
        return grab();
    case zombie::kDeadState:
        leaveBloodPool();
        break;
    case zombie::kInGraveState:
        waitInGrave(delta_time);
        break;
    case zombie::kEatJohnState:
        eatJohn(delta_time);
        break;
    case zombie::kFirstMunchState:
    case zombie::kSecondMunchState:
        munch(delta_time);
        break;
    case zombie::kWaitToGetUpState:
        waitToGetUp(delta_time);
        break;
    default:
        break;
    }
    return std::nullopt;
}

// Out of place for its attack, it gives it up.
void CZombie::keepReach(const SAttack &attack, float delta_time) {
    constexpr float kNearEnough = 3.0F;
    constexpr float kFacing = 0.7853982F;
    constexpr double kTurnRate = 1.57079632675;
    const CExtendedFloat speed(getSpeed());
    const CExtendedFloat time(delta_time);
    setWalkSteps((CExtendedFloat(attack.step_rate) * speed * time).toFloat(),
                 (time * speed * CExtendedFloat(kTurnRate)).toFloat());
    CCharacter &victim = *getVictimCharacter();
    common::CVector3f there = victim.getLocation().position;
    common::CVector3f off{.z = attack.reach};
    if (walkToPoint(&there, victim.getPathMap(), &off, kNearEnough, kFacing) != 1) {
        classes_.getConsole().printf(std::format("{} giving up attack\n", getActorName()));
        resetChaseState();
        setTurnAngleAccumulator(0.0F);
    }
}

// In its grave it stays put, and rising from it, it goes where its motion takes it, through the
// ground.
void CZombie::moveInState(float delta_time) {
    CDeformableModelInstance &model = getModel();
    const int state = model.getCurrentMotion().state_index;
    if (state == zombie::kInGraveState) {
        model.setAccumulatedRootMotion({});
    } else if (state == zombie::kRiseState) {
        common::CVector3f root = model.getAccumulatedRootMotion();
        common::CVector3f move;
        transformVector(&move, &root);
        CLocation location = getLocation();
        location.position.x += move.x;
        location.position.y += move.y;
        location.position.z += move.z;
        setLocation(location);
        model.setAccumulatedRootMotion({});
    } else if (needsPhysicsUpdate()) {
        moveForFrame(delta_time);
        if (state == zombie::kChaseState) {
            noticeDoor();
        }
    }
}

void CZombie::noticeDoor() {
    constexpr double kFacing = 0.34906585038888899;
    auto *door = castToClass<CDoor>(getLastCollisionActor());
    if (door == nullptr) {
        return;
    }
    CBoundingBox3D box;
    common::CVector3f middle = door->getBoundingBox(&box)->getCentre();
    common::CVector3f there;
    door->localToWorldPoint(&there, &middle);
    if (isFacing(there, kFacing)) {
        sendTo(classes_.randomChance(0.5F) != 0 ? zombie::kSecondBangDoorState
                                                : zombie::kFirstBangDoorState);
        target_door_ = door;
    }
}

bool CZombie::isFacing(const common::CVector3f &point, double most_off) {
    common::CVector3f there = point;
    common::CVector3f way;
    worldToLocalPoint(&way, &there);
    return std::abs(static_cast<double>(convertDirectionVectorToEulerAngles(way).y)) < most_off;
}

void CZombie::poseForFrame(float delta_time) {
    if (getModel().getCurrentMotion().state_index != zombie::kInGraveState) {
        getModel().updateAnimation();
        applyGestureLookAt(delta_time);
    }
}

// Half a zombie, without a waist, bleeds from under its torso too.
void CZombie::bleed() {
    constexpr float kTorsoChance = 0.2F;
    bleedFromStumps(getLimbs(), bones_);
    if (parts_[kWaist] < 0 && isPartShown(kTorso)) {
        const auto torso = static_cast<std::size_t>(parts_[kTorso]);
        getModel().setPartVisibility(torso, EPartVisibility::kHidden);
        spawnGoreAtBone(parts_[kTorso], bones_.spine2, kTorsoChance);
        getModel().setPartVisibility(torso, EPartVisibility::kShown);
    }
    processDamageDecals();
}

} // namespace nocturne::core
