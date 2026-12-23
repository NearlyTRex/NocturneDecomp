#include "core/fire/spark.h"

#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/fire/billboard.h"
#include "core/game/game.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <cstddef>

namespace nocturne::core {
namespace {

constexpr float kReach = 0.4F;
constexpr std::size_t kCorners = 4;
constexpr int kWhite = 0xffff;
// Each step of the tail goes back seven tenths the time of the one before it, and is seven tenths
// its size.
constexpr int kTailSteps = 3;
constexpr float kTailSeconds = 0.025F;
constexpr double kTailShrink = 0.7;

float scaled(float value, double by) {
    return static_cast<float>(static_cast<double>(value) * by);
}

// The least and most of its intensity scale a spark starts at, 16.16.
constexpr int kLeastShare = 0xc000;
constexpr int kMostShare = 0xffff;
constexpr float kFixedToFloat = 1.0F / 65536.0F;

} // namespace

// nocedit 0x004c9710
CSpark::CSpark() = default;

CSpark::~CSpark() = default;

void CSpark::light(const SSparkBurn &burn, platform::SMRGLTextureBasic &texture, CActor &classes) {
    intensity_current_ = common::fixedMultiply(burn.intensity_scale,
                                               classes.getCosmeticInt(kLeastShare, kMostShare));
    intensity_target_ = burn.intensity_target;
    fade_rate_ = burn.fade_rate;
    texture_ = &texture;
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

// deferred: BW3's sparks a quarter the size, with its type 6
// nocedit 0x004c0420
// nocturne 0x004838c0
// bw1 0x004ad140
// bw2 0x004947a0
// bw3 0x004980b0
void CSpark::render(const SActorRenderOwners &owners) {
    if (texture_ == nullptr || !isPointVisible(owners, getPosition())) {
        return;
    }
    owners.renderer.captureTexture(*texture_);
    renderAt(owners, getPosition(), kReach);
    common::CVector3f position = getPosition();
    common::CVector3f velocity = getVelocity();
    float seconds = kTailSeconds;
    float scale = 1.0F;
    for (int step = 0; step < kTailSteps; ++step) {
        seconds = scaled(seconds, kTailShrink);
        scale = scaled(scale, kTailShrink);
        const auto back = static_cast<double>(seconds);
        velocity.y = static_cast<float>(static_cast<double>(velocity.y) - (back * kGravity));
        position = {.x = position.x - scaled(velocity.x, back),
                    .y = position.y - scaled(velocity.y, back),
                    .z = position.z - scaled(velocity.z, back)};
        renderAt(owners, position, kReach * scale);
    }
}

// The tail is as bright as the spark, fogged where the spark is.
void CSpark::renderAt(const SActorRenderOwners &owners, const common::CVector3f &position,
                      float reach) const {
    engine::CDemonRenderer &renderer = owners.renderer;
    renderer.processCameraRelativeVertex(position);
    renderer.applyDirectTransform(getBillboardView(owners).angles);
    placeBillboard(owners, reach);
    const int alpha =
        common::fixedMultiply(getShareThroughFog(owners, getPosition()), intensity_current_);
    for (platform::SRenderVertex &corner : renderer.getVertexBuffer().first(kCorners)) {
        corner.r = kWhite;
        corner.g = kWhite;
        corner.b = kWhite;
        corner.a = alpha;
    }
    renderer.setBlendMode(engine::C3d::kAdditiveBlend);
    renderer.renderVertexAlphaDirect(getBillboardPrimitive());
    renderer.setBlendMode(engine::C3d::kMixedBlend);
    renderer.matrixPop();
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

const platform::SMRGLTextureBasic *CSpark::getTexture() const {
    return texture_;
}

} // namespace nocturne::core
