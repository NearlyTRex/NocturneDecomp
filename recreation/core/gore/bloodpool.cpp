#include "core/gore/bloodpool.h"

#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/actor/savetext.h"
#include "core/fire/billboard.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/mrgltexturebasic.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <utility>

namespace nocturne::core {
namespace {

constexpr float kReach = 1.333F;
constexpr float kOffGround = 0.1F;
// It spreads through its frames eight a second.
constexpr double kFramesASecond = 8.0;
constexpr float kWholeAge = 3.625F;
constexpr int kOpaque = 0xffff;
// The normal's length, facing up.
constexpr int kFacing = 0xffff;

} // namespace

// The shape's draw is cosmetic, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG). The original left a pool taking a finished one's place marked as in the
// backdrop, so it wasn't seen until the camera changed.
// deferred: BW3's pools kept to the area of the local hero as they were made, drawn only while
//   that hero is in it and saved with it, with BW3's areas
// nocedit 0x004ed0d0
// nocturne 0x004af730
// bw1 0x004e5570
// bw2 0x004c8d10
// bw3 0x004cdff0
void CBloodPool::init(const common::CVector3f &position, EBloodType blood_type, CActor &classes) {
    shape_ = static_cast<std::size_t>(classes.getCosmeticInt(0, static_cast<int>(kShapeCount) - 1));
    position_ = {.x = position.x,
                 .y = classes.getSet().processCollisionTypes(position, 0.0F) + kOffGround,
                 .z = position.z};
    blood_type_ = blood_type;
    in_backdrop_ = false;
    age_ = 0.0F;
}

// nocedit 0x004ed160
// nocturne 0x004af7c0
// bw1 0x004e5600
// bw2 0x004c8da0
// bw3 0x004ce090
void CBloodPool::load(common::CTextScanner &scanner) {
    int blood_type = 0;
    int in_backdrop = 0;
    int shape = 0;
    common::CVector3i fixed_position;
    scanFormat(scanner, "%f,%f,%f", position_.x, position_.y, position_.z);
    scanner.skipLine();
    scanFormat(scanner, "%d,%d\n", in_backdrop, blood_type);
    scanFormat(scanner, "%d,%f,%d,%d,%d\n", shape, age_, fixed_position.x, fixed_position.y,
               fixed_position.z);
    blood_type_ = toBloodType(blood_type);
    in_backdrop_ = in_backdrop != 0;
    shape_ = static_cast<std::size_t>(std::clamp(shape, 0, static_cast<int>(kShapeCount) - 1));
    age_ = std::clamp(age_, 0.0F, kWholeAge);
}

// nocedit 0x004ed1c0
// nocturne 0x004af820
// bw1 0x004e5660
// bw2 0x004c8e00
// bw3 0x004ce0f0
void CBloodPool::save(CSaveText &save) const {
    const common::CVector3i fixed_position = position_.toFixed8();
    save.write(std::format("{:f},{:f},{:f}\n{:d},{}\n{},{:f},{},{},{}\n", position_.x, position_.y,
                           position_.z, in_backdrop_, std::to_underlying(blood_type_), shape_, age_,
                           fixed_position.x, fixed_position.y, fixed_position.z));
}

// nocedit 0x004ed0a0
// nocturne 0x004af700
// bw1 0x004e5540
// bw2 0x004c8ce0
// bw3 0x004cdfc0
void CBloodPool::processAge(float seconds) {
    age_ = std::min(age_ + seconds, kWholeAge);
}

// nocedit 0x004ecc40
// nocturne 0x004af2a0
// bw1 0x004e50e0
// bw2 0x004c8800
// bw3 0x004cdc90
void CBloodPool::setupRenderState(engine::CDemonRenderer &renderer) {
    static_cast<void>(renderer.setRenderAlpha(kOpaque));
}

// dropped: the flag every caller passes set, which retail doesn't read
// dropped: BW2's four random draws, which it doesn't use
// nocedit 0x004ecce0
// nocturne 0x004af340
// bw1 0x004e5180
// bw2 0x004c88a0
// bw3 0x004cdd30
void CBloodPool::render(const SActorRenderOwners &owners,
                        std::span<platform::SMRGLTextureBasic> frames,
                        const engine::SBlood &blood) {
    engine::CDemonRenderer &renderer = owners.renderer;
    const auto due =
        static_cast<std::size_t>(common::truncateToInt(static_cast<double>(age_) * kFramesASecond));
    in_backdrop_ = in_backdrop_ || due >= kFrameCount;
    renderer.processCameraRelativeVertex(position_);
    renderer.captureTexture(frames[(shape_ * kFrameCount) + std::min(due, kFrameCount - 1)]);
    placeGroundSquare(owners, kReach);
    colorBillboard(owners, getBloodColor(blood_type_, blood));
    renderer.renderBlendedDirect(getBillboardPrimitive({.y = kFacing}));
}

EBloodType CBloodPool::getBloodType() const {
    return blood_type_;
}

bool CBloodPool::isInBackdrop() const {
    return in_backdrop_;
}

const common::CVector3f &CBloodPool::getPosition() const {
    return position_;
}

std::size_t CBloodPool::getShape() const {
    return shape_;
}

float CBloodPool::getAge() const {
    return age_;
}

} // namespace nocturne::core
