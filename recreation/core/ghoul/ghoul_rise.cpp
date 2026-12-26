#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/chain/chain_functions.h"
#include "core/charactr/character.h"
#include "core/game/game.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/hero/herosteering.h"
#include "core/skeleton/deformablemodelinstance.h"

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

} // namespace nocturne::core
