#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/actor/actorsounds.h"
#include "core/ammo/ammotype.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/fire/fireeffects.h"
#include "core/fire/spark.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/werewolf/werewolf.h"
#include "core/werewolf/werewolftype.h"

#include <optional>
#include <string>

namespace nocturne::core {
namespace {

// Of its motions' states: those it stands and moves in, those it is hurt in then, those it eats
// in and is hurt in then, each three to choose from, and burning, dying and dead.
constexpr int kLastMovingState = 4;
constexpr int kStalkState = 19;
constexpr int kFirstHurtState = 16;
constexpr int kFirstEatingState = 14;
constexpr int kSecondEatingState = 15;
constexpr int kFirstHurtEatingState = 9;
constexpr int kLastHurtChoice = 2;
constexpr int kBurningState = 22;
constexpr int kDyingState = 12;
constexpr int kDeadState = 13;
// How much worse silver hurts it, and what flies off then.
constexpr float kSilverHarm = 2.0F;
constexpr int kSilverSparks = 5;
constexpr SSparkBurn kSilverSpark{
    .intensity_target = 0x4000, .intensity_scale = 0x4000, .fade_rate = 0xffff};
// How far to a side of the train it is off it, and the quarter turn that faces it back.
constexpr float kTrainHalfWidth = 5.0F;
constexpr float kQuarterTurn = 1.5707964F;
// How long after a howl before the next, or before it tries again.
constexpr float kHowlSeconds = 20.0F;
constexpr float kRetryHowlSeconds = 10.0F;

} // namespace

// Its howl stops. Burning only sets it howling and running; silver hurts it twice as much, with
// sparks. Hurt, it cries out; it dies once.
// nocedit 0x005f1ac0
// nocturne 0x00557940
// bw1 0x005b1470
// bw2 0x0058d920
// bw3 0x0057f6f0
void CWerewolf::processDamage(SDamageInfo *damage_info) {
    classes_.getSounds().killSound(howl_sound_);
    if (damage_info->damage_type == EDamageType::kBurn) {
        playHowl();
        getModel().setDesiredState(kBurningState, true);
        CEnemy::processDamage(damage_info);
        return;
    }
    if (damage_info->ammo_type == EAmmoType::kSilver) {
        damage_info->damage_amount *= kSilverHarm;
        common::CVector3f at;
        localToWorldPoint(&at, &damage_info->impact_direction);
        for (int spark = 0; spark < kSilverSparks; ++spark) {
            classes_.getFireEffects().createSpark(at, std::nullopt, kSilverSpark, 0);
        }
    }
    setHitPoints(getHitPoints() - damage_info->damage_amount);
    if (!(0.0F < getHitPoints())) {
        setHitPoints(0.0F);
        if (!isInEitherState(kDeadState, kDyingState)) {
            die();
        }
    } else {
        flinch();
        cryOut("werewolf-hurt?.wav");
    }
    CEnemy::processDamage(damage_info);
}

// A train's werewolf beside it falls facing it, if the last camera switch was from outside every
// box.
void CWerewolf::die() {
    getModel().setDesiredState(kDyingState, true);
    if (werewolf_type_ == EWerewolfType::kTrain && classes_.getSet().wasLastSwitchAreaInvalid()) {
        const float across = getLocation().position.x;
        common::CVector3f turn = getOrientation();
        if (kTrainHalfWidth < across) {
            turn.y = -kQuarterTurn;
        } else if (across < -kTrainHalfWidth) {
            turn.y = kQuarterTurn;
        }
        setOrientation(turn);
    }
    cryOutOver("werewolf-die?.wav");
    spawnFlies(kDeathFlies, kDeathFliesPerMinute);
}

// One of three ways, as it moves or eats; a forest's werewolf doesn't, nor one doing anything else.
void CWerewolf::flinch() {
    if (werewolf_type_ == EWerewolfType::kForest) {
        return;
    }
    const int state = getModel().getCurrentMotion().state_index;
    int first = 0;
    if (state == kFirstEatingState || state == kSecondEatingState) {
        first = kFirstHurtEatingState;
    } else if (state <= kLastMovingState || state == kStalkState) {
        first = kFirstHurtState;
    } else {
        return;
    }
    getModel().setDesiredState(first + classes_.getRandomInt(0, kLastHurtChoice), true);
}

// Unless it is howling.
// nocedit 0x005f11e0
// nocturne 0x00557060
// bw1 0x005b0bb0
// bw2 0x0058d060
// bw3 0x0057ee30
void CWerewolf::playHowl() {
    howl_cooldown_ = kRetryHowlSeconds;
    if (classes_.getSounds().isSoundPlaying(howl_sound_)) {
        return;
    }
    std::string sound = "were?.wav";
    howl_sound_ = playSound(sound.data());
    howl_cooldown_ = kHowlSeconds;
}

} // namespace nocturne::core
