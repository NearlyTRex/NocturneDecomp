#include "core/fire/bullethole.h"

#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactor.h"
#include "core/dcamera/demoncamera.h"
#include "core/fire/billboard.h"
#include "core/set/demonset.h"
#include "core/xform/xform.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <cmath>
#include <cstddef>

namespace nocturne::core {
namespace {

// How far off the surface it is drawn.
constexpr double kOffSurface = 0.1;
constexpr int kLastTexture = 3;
constexpr float kReach = 0.17F;
constexpr std::size_t kCorners = 4;
// From one picture of a hole to the next across or down the texture, and a picture's edges.
constexpr int kPictureStep = 0x800000;
constexpr int kPictureNearEdge = 0x80000;
constexpr int kPictureFarEdge = 0x780000;
// A vertex's full colour, and a normal's length.
constexpr int kWhite = 0xffff;
constexpr int kFacing = 0xffff;
constexpr double kFixedOne = 65536.0;

common::CVector3i toFixed16(const common::CVector3f &vector) {
    const auto fixed = [](float along) {
        return static_cast<int>(std::nearbyint(static_cast<double>(along) * kFixedOne));
    };
    return {.x = fixed(vector.x), .y = fixed(vector.y), .z = fixed(vector.z)};
}

} // namespace

// The picture's draw is cosmetic, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// deferred: BW3's decal type, the picture a hole of another kind is drawn with, with BW3's
//   weapons that leave them
// nocedit 0x004bf7f0
// nocturne 0x00482c80
// bw1 0x004ac3e0
// bw2 0x00493a40
// bw3 0x00497290
void CBulletHole::init(const common::CVector3f &hit_position,
                       const common::CVector3f &surface_normal, CDemonActor *hit_actor,
                       CActor &classes) {
    const auto off = [](float from, float facing) {
        return static_cast<float>(static_cast<double>(from) +
                                  (static_cast<double>(facing) * kOffSurface));
    };
    position_ = {.x = off(hit_position.x, surface_normal.x),
                 .y = off(hit_position.y, surface_normal.y),
                 .z = off(hit_position.z, surface_normal.z)};
    const auto x = static_cast<double>(surface_normal.x);
    const auto y = static_cast<double>(surface_normal.y);
    const auto z = static_cast<double>(surface_normal.z);
    euler_angles_ = {.x = static_cast<float>(-std::atan2(y, std::sqrt((x * x) + (z * z)))),
                     .y = static_cast<float>(std::atan2(x, z)),
                     .z = 0.0F};
    texture_index_ = classes.getCosmeticInt(0, kLastTexture);
    active_ = true;
    in_backdrop_ = false;
    actor_ = hit_actor;
    if (actor_ == nullptr) {
        return;
    }
    const common::CMatrix3x4f in_actor = multiplyMatrix3x4(
        buildMatrixFromEulerAndPositionDirect(position_, euler_angles_),
        buildMatrixFromEulerAndPosition(actor_->getLocation().position, actor_->getOrientation()));
    position_in_actor_ = getTranslation(in_actor);
    euler_angles_ = matrixToEulerAngles(in_actor);
    common::CVector3f normal = surface_normal;
    actor_->inverseTransformVector(&normal_in_actor_, &normal);
}

// nocedit 0x004bfa00
// nocturne 0x00482e90
// bw1 0x004ac690
// bw2 0x00493cf0
// bw3 0x00497540
void CBulletHole::process() {
    if (actor_ != nullptr) {
        actor_->localToWorldPoint(&position_, &position_in_actor_);
    }
}

// deferred: BW3's textures by decal type, captured by render, with BW3's weapons that leave them
// nocedit 0x004bfa40
// nocturne 0x00482ed0
// bw1 0x004ac6f0
// bw2 0x00493d50
// bw3 0x004975a0
void CBulletHole::setupRenderState(engine::CDemonRenderer &renderer,
                                   platform::SMRGLTextureBasic &texture, int opacity) {
    renderer.captureTexture(texture);
    static_cast<void>(renderer.setRenderAlpha(opacity));
}

// The texture holds four pictures, two by two, each drawn within its border.
SBillboardTexture CBulletHole::getPicture() const {
    const int left = (texture_index_ & 1) * kPictureStep;
    const int top = (texture_index_ >> 1) * kPictureStep;
    return {.left = left + kPictureNearEdge,
            .right = left + kPictureFarEdge,
            .top = top + kPictureNearEdge,
            .bottom = top + kPictureFarEdge};
}

// deferred: BW3's holes of other decal types, each with its size, texture and the whole of it
//   drawn, with BW3's weapons that leave them
// nocedit 0x004bfac0
// nocturne 0x00482f50
// bw1 0x004ac770
// bw2 0x00493dd0
// bw3 0x00497610
void CBulletHole::render(const SActorRenderOwners &owners, bool tinted_by_backdrop) const {
    engine::CDemonRenderer &renderer = owners.renderer;
    if (actor_ != nullptr) {
        actor_->setupRenderState(renderer);
        renderer.applyScaledTransform(euler_angles_, &position_in_actor_);
    } else {
        renderer.processCameraRelativeVertex(position_);
        renderer.applyScaledTransform(euler_angles_, nullptr);
    }
    placeBillboard(owners, kReach, getPicture());
    if (actor_ != nullptr) {
        common::CVector3f in_actor = normal_in_actor_;
        common::CVector3f normal;
        actor_->transformVector(&normal, &in_actor);
        owners.set.computeLighting(position_.toFixed8(), toFixed16(normal), 0, kCorners);
    } else {
        for (platform::SRenderVertex &corner : renderer.getVertexBuffer().first(kCorners)) {
            if (tinted_by_backdrop) {
                getSceneCamera(owners).sampleFramebufferPixel(corner);
            } else {
                corner.r = kWhite;
                corner.g = kWhite;
                corner.b = kWhite;
            }
        }
    }
    renderer.renderBlendedDirect(getBillboardPrimitive({.z = kFacing}));
    renderer.matrixPop();
    if (actor_ != nullptr) {
        CDemonActor::restoreRenderState(renderer);
    }
}

void CBulletHole::markInBackdrop() {
    in_backdrop_ = true;
}

void CBulletHole::forgetActor(const CDemonActor &actor) {
    if (actor_ == &actor) {
        actor_ = nullptr;
        active_ = false;
    }
}

bool CBulletHole::isActive() const {
    return active_;
}

bool CBulletHole::isInActor() const {
    return actor_ != nullptr;
}

bool CBulletHole::isInBackdrop() const {
    return in_backdrop_;
}

const common::CVector3f &CBulletHole::getPosition() const {
    return position_;
}

const common::CVector3f &CBulletHole::getEulerAngles() const {
    return euler_angles_;
}

const common::CVector3f &CBulletHole::getNormalInActor() const {
    return normal_in_actor_;
}

int CBulletHole::getTextureIndex() const {
    return texture_index_;
}

} // namespace nocturne::core
