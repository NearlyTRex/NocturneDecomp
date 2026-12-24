#include "common/math/extendedfloat.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/actor/collisioninfo.h"
#include "core/charactr/character.h"
#include "core/charactr/deathstate.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/stranger/stranger.h"
#include "core/vecdir/vecdir.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weapontype.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using common::CVector3f;

constexpr float kPi = 3.14159265F;
// His look pitches an arm no lower or higher than these.
constexpr float kLowestPitch = -1.047198F;
constexpr float kHighestPitch = 1.22173F;
// How far an arm turns out from ahead, and in across him; a pistol in his right hand turns out
// further.
constexpr float kArmInward = 0.5235988F;
constexpr float kArmOutward = 1.3089969F;
// A threat is aimed at from beyond his arm up to so far ahead, and within so much pitch: wider
// nearer than kNearThreat.
constexpr float kFarthestThreat = 30.0F;
constexpr float kNearThreat = 10.0F;
constexpr float kNearPitchLimit = 1.5707964F;
constexpr float kFarPitchLimit = 0.5235988F;
// A threat's score: its distance by this, plus 2 less how squarely the arm points at it.
constexpr float kDistanceScore = 0.033333333333333298F;
constexpr float kSquareScore = 2.0F;
constexpr float kNoScore = 1e+30F;
// His arms turn by so many half turns a second: a pistol quicker.
constexpr float kPistolTurnRate = 1.5F;
constexpr float kTurnRate = 0.5F;
// An arm's aim has reached its threat nearer than this.
constexpr float kLockReach = 0.01F;
// Most points a threat gives to aim at.
constexpr int kMostTargetPoints = 10;

float clampTurn(float turn, float most) {
    return std::clamp(turn, -most, most);
}

// False for a NaN, as the original's tests are.
bool within(float value, float lowest, float highest) {
    return value >= lowest && value <= highest;
}

// Whether an arm's aim angle has reached what it turns to, nearer than kLockReach, at the x87's
// precision.
bool isWithinReach(float angle, float wanted) {
    const CExtendedFloat apart = CExtendedFloat(angle) - CExtendedFloat(wanted);
    return apart < CExtendedFloat(kLockReach) && apart > CExtendedFloat(-kLockReach);
}

// A character is aimed at only while alive and not ignored for targeting.
bool isAimable(CDemonActor &threat) {
    auto *character = castToClass<CCharacter>(&threat);
    return character == nullptr || (character->getDeathState() == EDeathState::DEATH_STATE_ALIVE &&
                                    character->shouldIgnoreForTargeting() == 0);
}

// The score of a point toward and at the angles from the arm: none if it isn't ahead within reach
// and the arm's limits.
std::optional<float> scorePoint(const CVector3f &toward, const CVector3f &angles,
                                const CVector3f &ahead, float lowest_yaw, float highest_yaw) {
    if (!(toward.z > 0.0F) || toward.z > kFarthestThreat) {
        return std::nullopt;
    }
    const float pitch_limit = toward.z < kNearThreat ? kNearPitchLimit : kFarPitchLimit;
    if (!(std::abs(angles.x) <= pitch_limit) || !within(angles.y, lowest_yaw, highest_yaw)) {
        return std::nullopt;
    }
    const float distance = ((CExtendedFloat(toward.z) * CExtendedFloat(toward.z)) +
                            (CExtendedFloat(toward.x) * CExtendedFloat(toward.x)) +
                            (CExtendedFloat(toward.y) * CExtendedFloat(toward.y)))
                               .sqrt()
                               .toFloat();
    const float inverse = 1.0F / distance;
    const CExtendedFloat squarely = (CExtendedFloat(toward.z * inverse) * CExtendedFloat(ahead.z)) +
                                    (CExtendedFloat(toward.x * inverse) * CExtendedFloat(ahead.x)) +
                                    (CExtendedFloat(toward.y * inverse) * CExtendedFloat(ahead.y));
    return ((CExtendedFloat(distance) * CExtendedFloat(kDistanceScore)) +
            (CExtendedFloat(kSquareScore) - squarely))
        .toFloat();
}

} // namespace

// His look pitches the arm by its speed, a whole turn a second at full, within its limits; his
// arm's yaw is held within how far it turns out and in. With dynamite he aims ahead. Otherwise of
// each point of each threat (a character only while alive and not ignored for targeting) ahead
// within reach and the arm's limits, the one scoring least, with no line to it blocked from his
// arm, is aimed at; the arm locks on it, and once turned there has reached it. Calculations
// x87-precise where they're summed.
// deferred: his look's pitch while he holds no weapon and the goggles are on, and a dead hero's
//   look not turning it then (the decomp's NOCTURNE_AUTHENTIC_GOGGLE_LOOK), with the goggles
// deferred: an actor carried he can stab with (attack type 4) aimed with as dynamite is, with the
//   code that carries
// deferred: the manual and semi-automatic aim modes, aiming ahead and his left pistol left to
//   CStranger::aimLeftPistol, with the hero's aim mode, which CDemonMission::createHeros gives
// dropped: the weapon's muzzle point (getMuzzlePoint), which it reads into nothing
// nocedit 0x005c3960
// nocturne 0x0053d910
// bw1 0x0058eb50
// bw2 0x0056bf00
void CStranger::autoAimAtThreat(EArmSide side, float delta_time) {
    const bool left = side == EArmSide::kLeft;
    SArmAim &aim = left ? left_arm_aim_ : right_arm_aim_;
    if (weapon_ == nullptr) {
        aim.target_yaw = 0.0F;
        aim.target_pitch = 0.0F;
        aim.aim_pitch = 0.0F;
        return;
    }
    const EWeaponType kind = weapon_->getWeaponType();
    const bool pistol = kind == EWeaponType::kGun;
    float lowest_yaw = -kArmInward;
    float highest_yaw = kArmInward;
    if (left) {
        lowest_yaw = -kArmOutward;
    } else if (pistol) {
        highest_yaw = kArmOutward;
    }
    aim.aim_pitch = ((CExtendedFloat(getPlayerInput().look_up_down_speed) * CExtendedFloat(kPi) *
                      CExtendedFloat(2.0F) * CExtendedFloat(delta_time)) +
                     CExtendedFloat(aim.aim_pitch))
                        .toFloat();
    aim.aim_pitch = std::min(std::max(aim.aim_pitch, kLowestPitch), kHighestPitch);
    aim.target_yaw = std::min(std::max(aim.target_yaw, lowest_yaw), highest_yaw);
    SAimSearch search{.from = {},
                      .world_from = {},
                      .ahead = {},
                      .lowest_yaw = lowest_yaw,
                      .highest_yaw = highest_yaw,
                      .best_score = kNoScore,
                      .wanted = {.x = aim.aim_pitch, .y = 0.0F, .z = 0.0F},
                      .found = false};
    if (kind == EWeaponType::kDynamite) {
        aim.target_yaw = 0.0F;
    } else {
        const int upper_arm = left ? bones_.bones.left_upper_arm : bones_.bones.right_upper_arm;
        const int hand = left ? bones_.bones.left_hand : bones_.bones.right_hand;
        static_cast<void>(getModel().getBoneModelPosition(&search.from, pistol ? upper_arm : hand));
        static_cast<void>(localToWorldPoint(&search.world_from, &search.from));
        common::CMatrix3x3f look;
        look.buildRotationMatrix({.x = aim.aim_pitch, .y = 0.0F, .z = 0.0F});
        search.ahead = look.transformVector({.x = 0.0F, .y = 0.0F, .z = 1.0F});
        for (CDemonActor *threat : classes_.getSet().getThreats()) {
            if (isAimable(*threat)) {
                searchThreatsPoints(*threat, search);
            }
        }
    }
    const float wanted_pitch = search.wanted.x;
    const float wanted_yaw = search.wanted.y;
    const float most = (CExtendedFloat(delta_time) * CExtendedFloat(kPi) *
                        CExtendedFloat(pistol ? kPistolTurnRate : kTurnRate))
                           .toFloat();
    const float yaw_turn = clampTurn(
        normalizeAngleToPi((CExtendedFloat(wanted_yaw) - CExtendedFloat(aim.target_yaw)).toFloat()),
        most);
    const float pitch_turn =
        clampTurn(normalizeAngleToPi(
                      (CExtendedFloat(wanted_pitch) - CExtendedFloat(aim.target_pitch)).toFloat()),
                  most);
    aim.target_yaw =
        normalizeAngleToPi((CExtendedFloat(aim.target_yaw) + CExtendedFloat(yaw_turn)).toFloat());
    aim.target_pitch = normalizeAngleToPi(
        (CExtendedFloat(aim.target_pitch) + CExtendedFloat(pitch_turn)).toFloat());
    aim.kickback_factor = 1.0F;
    aim.lock = search.found ? EAimLock::kTurning : EAimLock::kNone;
    if (search.found && isWithinReach(aim.target_yaw, wanted_yaw) &&
        isWithinReach(aim.target_pitch, wanted_pitch)) {
        aim.lock = EAimLock::kReached;
    }
}

// Part of autoAimAtThreat in the original. The line is one of sight, which passes through
// characters, tested ignoring him and the threat.
void CStranger::searchThreatsPoints(CDemonActor &threat, SAimSearch &search) {
    IActorSet &set = classes_.getSet();
    std::array<CVector3f, kMostTargetPoints> points{};
    const int count = threat.getTargetPoints(points.data());
    for (int i = 0; i < count; ++i) {
        CVector3f world;
        static_cast<void>(
            threat.localToWorldPoint(&world, &points.at(static_cast<std::size_t>(i))));
        CVector3f local;
        static_cast<void>(worldToLocalPoint(&local, &world));
        const CVector3f toward{.x = local.x - search.from.x,
                               .y = local.y - search.from.y,
                               .z = local.z - search.from.z};
        const CVector3f angles = convertDirectionVectorToEulerAngles(toward);
        const std::optional<float> score =
            scorePoint(toward, angles, search.ahead, search.lowest_yaw, search.highest_yaw);
        if (!score.has_value() || !(*score < search.best_score)) {
            continue;
        }
        set.init();
        set.setRayType(ERayType::kSight);
        set.ignore(this);
        set.ignore(&threat);
        const bool blocked = set.testLineOcclusion(search.world_from, world);
        set.init();
        if (!blocked) {
            search.wanted = {.x = angles.x, .y = angles.y, .z = 0.0F};
            search.best_score = *score;
            search.found = true;
        }
    }
}

} // namespace nocturne::core
