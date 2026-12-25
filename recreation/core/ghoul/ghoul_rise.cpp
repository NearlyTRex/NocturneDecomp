#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/chain/chain_functions.h"
#include "core/charactr/character.h"
#include "core/game/game.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/hero/herosteering.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <cmath>

namespace nocturne::core {

// Down for good, it leaves a pool of blood; with a life left, it rises again in its time.
void CGhoul::lieDead(float delta_time) {
    if (lives_left_ < 1) {
        leaveBloodPool();
    }
    berserk_ = false;
    spasm();
    if (lives_left_ > 0) {
        tryToRise(delta_time);
    }
}

// Down for good, only so many times.
void CGhoul::spasm() {
    constexpr float kSoonest = 1.0F;
    constexpr float kLatest = 12.0F;
    if (spasm_count_ <= 0 && lives_left_ <= 0) {
        return;
    }
    spasm_timer_ -= classes_.getGame().getDeltaTimeInt();
    if (spasm_timer_ > 0) {
        return;
    }
    if (lives_left_ < 1) {
        --spasm_count_;
    }
    if (spasm_count_ > 0 || lives_left_ > 0) {
        spasm_timer_ = ghoul::drawFixedSeconds(classes_, kSoonest, kLatest);
        sendTo(ghoul::kSpasmState);
    }
}

// Its rise's time runs down to nothing, then up from as much as 30 seconds below, while it rises
// early for a victim near it.
void CGhoul::tryToRise(float delta_time) {
    constexpr float kLongestWait = 30.0F;
    constexpr double kNearVictim = 8.0;
    const int frame = classes_.getGame().getDeltaTimeInt();
    if (arise_timer_ > 0) {
        arise_timer_ -= frame;
        if (arise_timer_ <= 0) {
            arise_timer_ = -ghoul::drawFixedSeconds(classes_, 0.0F, kLongestWait);
        }
        return;
    }
    arise_timer_ += frame;
    if (arise_timer_ >= 0) {
        arise_timer_ = 0;
        rise();
        return;
    }
    updateVictim(delta_time);
    const CCharacter *victim = getVictimCharacter();
    if (victim == nullptr) {
        return;
    }
    const common::CVector3f way = towards(*victim, *this);
    if (static_cast<double>(fastSqrt((way.z * way.z) + (way.x * way.x) + (way.y * way.y))) <
        kNearVictim) {
        rise();
    }
}

// With something in its way it waits a moment more; otherwise it has up to 10 hit points for each
// life left and one more.
void CGhoul::rise() {
    constexpr int kMomentMore = 3;
    constexpr float kFewestHitPoints = 10.0F;
    constexpr int kHitPointsPerLife = 10;
    if (!hasRoomToRise()) {
        arise_timer_ = kMomentMore;
        clearVictim();
        return;
    }
    setHitPoints(classes_.getRandomFloatFromRange(
        kFewestHitPoints, static_cast<float>((lives_left_ + 1) * kHitPointsPerLife)));
    sendTo(ghoul::kRiseState);
}

// Its cylinder, moved a little each of four ways, meets nothing.
bool CGhoul::hasRoomToRise() {
    constexpr int kWays = 4;
    constexpr double kFullTurn = 6.283185307;
    constexpr double kTurnPerWay = 0.25;
    constexpr double kALittle = 0.05;
    constexpr float kLeastHeight = 0.5F;
    const SCollisionCylinder &cylinder = getCollisionCylinder();
    float top = cylinder.top;
    if (top < cylinder.bottom) {
        top = getModel().getBoundingBox().max.y;
    }
    if (top < cylinder.bottom) {
        top = cylinder.bottom + kLeastHeight;
    }
    IActorSet &set = classes_.getSet();
    const common::CVector3f &here = getLocation().position;
    for (int way = 0; way < kWays; ++way) {
        const auto angle = static_cast<float>(way * kFullTurn * kTurnPerWay);
        set.init();
        set.ignore(this);
        const float along = set.testCylinderCollision(
            here.x, here.z, static_cast<float>(std::sin(static_cast<double>(angle)) * kALittle),
            static_cast<float>(std::cos(static_cast<double>(angle)) * kALittle), cylinder.radius,
            here.y + cylinder.bottom, here.y + top);
        set.init();
        if (along < 1.0F) {
            return false;
        }
    }
    return true;
}

} // namespace nocturne::core
