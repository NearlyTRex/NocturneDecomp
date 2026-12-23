#include "core/fire/spark.h"

#include "common/math/fixed.h"
#include "core/actor/actor.h"
#include "core/actor/notported.h"
#include "core/game/game.h"

namespace nocturne::core {
namespace {

// The least and most of its intensity scale a spark starts at, 16.16.
constexpr int kLeastShare = 0xc000;
constexpr int kMostShare = 0xffff;
constexpr float kFixedToFloat = 1.0F / 65536.0F;

} // namespace

// nocedit 0x004c9710
CSpark::CSpark() = default;

CSpark::~CSpark() = default;

void CSpark::light(const SSparkBurn &burn, int spark_type, CActor &classes) {
    intensity_current_ = common::fixedMultiply(burn.intensity_scale,
                                               classes.getCosmeticInt(kLeastShare, kMostShare));
    intensity_target_ = burn.intensity_target;
    fade_rate_ = burn.fade_rate;
    spark_type_ = spark_type;
    first_update_done_ = false;
}

// The original set the game's own frame time to the spark's while it moved.
// nocedit 0x004c0240
// nocturne 0x004836e0
// bw1 0x004acf50
// bw2 0x004945b0
// bw3 0x00497eb0
void CSpark::process(CActor &classes) {
    const int own_time = common::fixedMultiply(classes.getGame().getDeltaTimeInt(), fade_rate_);
    if (first_update_done_) {
        intensity_current_ = common::wrappingSubtract(
            intensity_current_, common::fixedMultiply(intensity_target_, own_time));
        if (intensity_current_ < 0) {
            setLifetime(0.0F);
            intensity_current_ = 0;
        }
    }
    first_update_done_ = true;
    move(classes, static_cast<float>(own_time) * kFixedToFloat);
}

void CSpark::render() {
    quitNotPorted("CSpark", "render");
}

// nocedit 0x004c0ac0
// nocturne 0x00483fe0
// bw1 0x004ad850
// bw2 0x00494eb0
// bw3 0x004988a0
bool CSpark::onCollision(const common::CVector3f & /*collision_normal*/, CActor & /*classes*/) {
    return false;
}

int CSpark::getIntensity() const {
    return intensity_current_;
}

int CSpark::getSparkType() const {
    return spark_type_;
}

} // namespace nocturne::core
