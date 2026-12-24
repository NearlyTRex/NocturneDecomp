#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"
#include "core/event/eventconditions.h"
#include "core/game/game.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"
#include "core/path/pathmap.h"
#include "engine/console/console.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <optional>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using common::CExtendedFloat;

// Raised while a hero is being caught, when no enemy hunts or patrols.
constexpr std::string_view kCaptureEvent = "Capture";
// How far off an enemy finds a victim, and how much more a difference in height counts than one
// across.
constexpr float kVictimSearchRadius = 50.0F;
constexpr double kHeightWeight = 3.0;
// How long before it looks again.
constexpr float kShortestSearchWait = 0.5F;
constexpr float kLongestSearchWait = 1.5F;

// How far the character is from the place, squared; none when it is too far above or below.
std::optional<float> getHuntDistance(const CCharacter &character, const common::CVector3f &place,
                                     float most_height) {
    const common::CVector3f &there = character.getLocation().position;
    const CExtendedFloat across((CExtendedFloat(there.x) - CExtendedFloat(place.x)).toFloat());
    const CExtendedFloat depth((CExtendedFloat(there.z) - CExtendedFloat(place.z)).toFloat());
    const float height = (CExtendedFloat(there.y) - CExtendedFloat(place.y)).toFloat();
    if (std::abs(height) > most_height) {
        return std::nullopt;
    }
    const CExtendedFloat weighed = CExtendedFloat(height) * CExtendedFloat(kHeightWeight);
    return ((weighed * CExtendedFloat(weighed.toFloat())) + (across * across) + (depth * depth))
        .toFloat();
}

bool isAlive(CCharacter &character) {
    return character.getDeathState() == EDeathState::DEATH_STATE_ALIVE;
}

} // namespace

// One, up from the middle of its box by three tenths of its height.
// nocedit 0x004a97c0
// nocturne 0x00479820
// bw1 0x004a0680
// bw2 0x00488020
// bw3 0x00489300
int CEnemy::getTargetPoints(common::CVector3f *out_points_array) {
    constexpr double kUpFromMiddle = 0.3;
    CBoundingBox3D box;
    getBoundingBox(&box);
    *out_points_array = box.getCentre();
    out_points_array->y = static_cast<float>(
        (static_cast<double>(box.max.y - box.min.y) * kUpFromMiddle) + out_points_array->y);
    return 1;
}

// A sixth of the way down the middle of its box.
// nocedit 0x004a99d0
// nocturne 0x00479a30
// bw1 0x004a08b0
// bw2 0x00488250
// bw3 0x00489530
common::CVector3f *CEnemy::getTargetPoint(common::CVector3f *out_point) {
    constexpr double kDownFromTop = 1.0 / 6.0;
    CBoundingBox3D box;
    getBoundingBox(&box);
    *out_point = box.getCentre();
    out_point->y =
        static_cast<float>(box.max.y - (static_cast<double>(box.max.y - box.min.y) * kDownFromTop));
    return out_point;
}

// Its own point against the nearest point of the target's box to it.
// nocedit 0x004a9a50
// nocturne 0x00479ab0
// bw1 0x004a0980
// bw2 0x00488320
// bw3 0x00489600
bool CEnemy::canSeeTarget(CDemonActor *target) {
    if (target == nullptr) {
        return false;
    }
    common::CVector3f eye;
    getTargetPoint(&eye);
    common::CVector3f from;
    localToWorldPoint(&from, &eye);
    CBoundingBox3D box;
    target->getBoundingBox(&box);
    common::CVector3f local;
    target->worldToLocalPoint(&local, &from);
    common::CVector3f nearest = box.clampPoint(local);
    common::CVector3f to;
    target->localToWorldPoint(&to, &nearest);
    return !classes_.getSet().testVoxelRaycast(from, to);
}

void CEnemy::standDown() {
    in_combat_ = false;
    victim_search_timer_ = 0.0F;
}

// Whether every enemy leaves the heroes be.
bool CEnemy::areEnemiesHeld() const {
    return classes_.getEvents().evaluateCondition(kCaptureEvent);
}

// A script's victim comes first. Otherwise it looks about every second, and holds a victim that
// lives until then; one it can then neither see nor find a way to is dropped (the decomp's
// NOCTURNE_AUTHENTIC_ENEMY_RETAIN).
// deferred: BW2's spectral enemy, to which a difference in height counts no more than one across,
//   with the spectralFlag CCharacter::archive reads from BW2's files
// deferred: the cheat that freezes enemies, which also stops their patrols
//   (freeze_enemies_enabled), with CGame::processCheatCodes
// nocedit 0x004a9b00
// nocturne 0x00479b60
// bw1 0x004a0ab0
// bw2 0x00488450
// bw3 0x00489730
void CEnemy::updateVictim(float delta_time) {
    if (kept_from_victims_ || script_victim_ != nullptr) {
        victim_ = script_victim_;
        standDown();
        return;
    }
    if (!classes_.getGame().allow_enemy_attack || areEnemiesHeld()) {
        victim_ = nullptr;
        standDown();
        return;
    }
    victim_search_timer_ -= delta_time;
    if (victim_search_timer_ > 0.0F) {
        auto *const victim = castToClass<CCharacter>(victim_);
        if (victim != nullptr && !isAlive(*victim)) {
            victim_ = nullptr;
            standDown();
        }
        return;
    }
    in_combat_ = false;
    victim_search_timer_ =
        classes_.getRandomFloatFromRange(kShortestSearchWait, kLongestSearchWait);
    victim_ = findVictim();
}

// The nearest it can see or find a way to, or none. The original kept the victim it had when it
// could do neither, holding on to a hero two floors away.
CCharacter *CEnemy::findVictim() {
    struct SCandidate {
        CCharacter *character = nullptr;
        float distance = 0.0F;
    };
    const float radius =
        victim_ == nullptr ? std::min(guard_distance_, kVictimSearchRadius) : kVictimSearchRadius;
    std::vector<SCandidate> candidates;
    for (CCharacter *character : classes_.getSet().getCharacters()) {
        if (character == this || character->isGrabbable(this) == 0 || !isAlive(*character) ||
            character->shouldIgnoreForTargeting() != 0 || character->getSpeechTimer() > 0.0F) {
            continue;
        }
        const std::optional<float> distance =
            getHuntDistance(*character, getLocation().position, victim_height_);
        if (distance && *distance <= radius * radius) {
            candidates.push_back({.character = character, .distance = *distance});
        }
    }
    std::ranges::stable_sort(candidates, {}, &SCandidate::distance);
    for (const SCandidate &candidate : candidates) {
        if (canSeeTarget(candidate.character)) {
            classes_.getConsole().printf(std::format("{} can see hero\n", getActorName()));
            return candidate.character;
        }
        if ((paths_to_new_targets_ || candidate.character == victim_) &&
            canReach(*candidate.character)) {
            return candidate.character;
        }
    }
    return nullptr;
}

bool CEnemy::canReach(CCharacter &target) {
    CPathMap *path_map = target.getPathMap();
    common::CVector3f heading;
    return path_map != nullptr &&
           path_map->findPathWithRetry(getLocation().position, &heading, getListIndex()) ==
               CPathMap::kPathFound;
}

// nocedit 0x004a9ef0
// nocturne 0x00479f50
// bw1 0x004a0ee0
// bw2 0x00488850
// bw3 0x00489b60
void CEnemy::setVictim(CDemonActor *victim) {
    victim_search_timer_ = 0.0F;
    script_victim_ = victim;
    kept_from_victims_ = false;
}

void CEnemy::keepFromVictims() {
    setVictim(nullptr);
    kept_from_victims_ = true;
}

// nocedit 0x004a9fd0
// nocturne 0x0047a030
// bw1 0x004a0fe0
// bw2 0x00488970
// bw3 0x00489ff0
bool CEnemy::updatePatrol(float delta_time) {
    return updateWanderToWaypoint(delta_time,
                                  areEnemiesHeld() ? std::string_view() : patrol_name_pattern_);
}

// nocedit 0x004a9880
// nocturne 0x004798e0
// bw1 0x004a0770
// bw2 0x00488110
// bw3 0x004893f0
bool CEnemy::testAttackRadius(common::CVector3f *point, float radius, SDamageInfo *damage_info) {
    auto *const victim = castToClass<CCharacter>(victim_);
    if (victim == nullptr) {
        return false;
    }
    victim->checkCylinderCollisionWorld(point, radius, damage_info);
    return drawBlood(*point, *damage_info);
}

// nocedit 0x004a9930
// nocturne 0x00479990
// bw1 0x004a0810
// bw2 0x004881b0
// bw3 0x00489490
bool CEnemy::testAttackLine(common::CVector3f *start, common::CVector3f *end,
                            SDamageInfo *damage_info) {
    auto *const victim = castToClass<CCharacter>(victim_);
    if (victim == nullptr) {
        return false;
    }
    common::CVector3f hit;
    victim->testDamageLine(start, end, damage_info, &hit);
    return drawBlood(hit, *damage_info);
}

// Three drops for each ten of harm, up and outward; false for a blow that did none.
bool CEnemy::drawBlood(const common::CVector3f &at, const SDamageInfo &damage_info) {
    constexpr double kGore = 1.2;
    constexpr double kDropsPerGore = 0.25;
    if (!(0.0F < damage_info.damage_amount)) {
        return false;
    }
    classes_.getGoreEffects().spawnBloodBurst(
        at, std::nullopt,
        common::truncateToInt(static_cast<double>(damage_info.damage_amount) * kGore *
                              kDropsPerGore),
        EBloodType::kRed);
    return true;
}

} // namespace nocturne::core
