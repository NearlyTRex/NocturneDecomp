#include "core/gore/bloodsplat.h"

#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/savetext.h"
#include "core/fire/billboard.h"
#include "core/vecdir/vecdir.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/mrgltexturebasic.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <utility>

namespace nocturne::core {
namespace {

constexpr float kReach = 0.5F;
// A splat on a wall starts at its fifth frame and runs through the rest, eight a second.
constexpr double kFramesASecond = 8.0;
constexpr double kFirstFrame = 4.0;
constexpr float kWholeAge = 2.0F;
// The normal's length, facing out of the splat.
constexpr int kFacing = 0xffff;

} // namespace

// The shape's draw is cosmetic, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// deferred: BW3's splats, on a wall too, kept to the area of the local hero as they were made,
//   drawn only while that hero is in it and saved with it, with BW3's areas
// nocedit 0x004ec2f0
// nocturne 0x004ae960
// bw1 0x004e4790
// bw2 0x004c7e00
// bw3 0x004cd450
void CBloodSplat::initGroundSplat(const common::CVector3f &position, EBloodType blood_type,
                                  CActor &classes) {
    init(position, blood_type, classes);
    on_wall_ = false;
    rotation_ = {};
    normal_ = {.y = kFacing};
}

// The shape's draw is cosmetic too (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004ec390
// nocturne 0x004aea00
// bw1 0x004e4830
// bw2 0x004c7ea0
// bw3 0x004cd510
void CBloodSplat::initWallSplat(const common::CVector3f &position, const common::CVector3f &normal,
                                EBloodType blood_type, CActor &classes) {
    init(position, blood_type, classes);
    on_wall_ = true;
    rotation_ = convertDirectionVectorToEulerAngles(normal);
    normal_ = normal.toFixed16();
}

void CBloodSplat::init(const common::CVector3f &position, EBloodType blood_type, CActor &classes) {
    position_ = position;
    blood_type_ = blood_type;
    in_backdrop_ = false;
    shape_ = static_cast<std::size_t>(classes.getCosmeticInt(0, static_cast<int>(kShapeCount) - 1));
    age_ = 0.0F;
}

// A splat read has run all the way: the original left it the age of whatever was in its place,
// so one on a wall could start again.
// nocedit 0x004ecb00
// nocturne 0x004af160
// bw1 0x004e4fa0
// bw2 0x004c86c0
// bw3 0x004cdb50
void CBloodSplat::load(common::CTextScanner &scanner) {
    int on_wall = 0;
    int blood_type = 0;
    int in_backdrop = 0;
    int shape = 0;
    common::CVector3i fixed_position;
    scanFormat(scanner, "%f,%f,%f", position_.x, position_.y, position_.z);
    scanner.skipLine();
    scanFormat(scanner, "%d,%d,%d\n", on_wall, blood_type, in_backdrop);
    scanFormat(scanner, "%f,%f,%f\n", rotation_.x, rotation_.z, rotation_.y);
    scanFormat(scanner, "%d,%d,%d,%d,%d,%d,%d\n", shape, fixed_position.x, fixed_position.y,
               fixed_position.z, normal_.x, normal_.y, normal_.z);
    on_wall_ = on_wall != 0;
    blood_type_ = toBloodType(blood_type);
    in_backdrop_ = in_backdrop != 0;
    shape_ = static_cast<std::size_t>(std::clamp(shape, 0, static_cast<int>(kShapeCount) - 1));
    age_ = kWholeAge;
}

// nocedit 0x004ecb90
// nocturne 0x004af1f0
// bw1 0x004e5030
// bw2 0x004c8750
// bw3 0x004cdbe0
void CBloodSplat::save(CSaveText &save) const {
    const common::CVector3i fixed_position = position_.toFixed8();
    save.write(std::format("{:f},{:f},{:f}\n{:d},{},{:d}\n{:f},{:f},{:f}\n{},{},{},{},{},{},{}\n",
                           position_.x, position_.y, position_.z, on_wall_,
                           std::to_underlying(blood_type_), in_backdrop_, rotation_.x, rotation_.z,
                           rotation_.y, shape_, fixed_position.x, fixed_position.y,
                           fixed_position.z, normal_.x, normal_.y, normal_.z));
}

// nocedit 0x004ecad0
// nocturne 0x004af130
// bw1 0x004e4f70
// bw2 0x004c8690
// bw3 0x004cdb20
void CBloodSplat::processAge(float seconds) {
    age_ = std::min(age_ + seconds, kWholeAge);
}

// nocedit 0x004ec470
// nocturne 0x004aeae0
// bw1 0x004e4910
// bw2 0x004c7f80
// bw3 0x004cd600
void CBloodSplat::setupRenderState(engine::CDemonRenderer &renderer, int opacity) {
    static_cast<void>(renderer.setRenderAlpha(opacity));
}

// nocedit kept one drawn into a whole new backdrop out of it, so the next scene drew it over
// itself; retail did not.
// dropped: the flag every caller passes set, which retail doesn't read
// dropped: BW2's four random draws, which it doesn't use
// nocedit 0x004ec500
// nocturne 0x004aeb70
// bw1 0x004e49a0
// bw2 0x004c8010
// bw3 0x004cd690
void CBloodSplat::render(const SActorRenderOwners &owners, const SSplatTextures &textures,
                         const engine::SBlood &blood) {
    engine::CDemonRenderer &renderer = owners.renderer;
    const auto due = static_cast<std::size_t>(
        common::truncateToInt((static_cast<double>(age_) * kFramesASecond) + kFirstFrame));
    in_backdrop_ = in_backdrop_ || !on_wall_ || due >= kFrameCount;
    renderer.processCameraRelativeVertex(position_);
    if (on_wall_) {
        renderer.captureTexture(
            textures.wall_frames[(shape_ * kFrameCount) + std::min(due, kFrameCount - 1)]);
        renderer.applyScaledTransform(rotation_, nullptr);
        placeBillboard(owners, kReach);
    } else {
        renderer.captureTexture(textures.ground[shape_]);
        placeGroundSquare(owners, kReach);
    }
    colorBillboard(owners, getBloodColor(blood_type_, blood));
    if (on_wall_) {
        renderer.renderBlendedDirect(getBillboardPrimitive({.z = kFacing}));
        renderer.matrixPop();
    } else {
        renderer.renderBlendedDirect(getBillboardPrimitive({.y = kFacing}));
    }
}

bool CBloodSplat::isOnWall() const {
    return on_wall_;
}

EBloodType CBloodSplat::getBloodType() const {
    return blood_type_;
}

bool CBloodSplat::isInBackdrop() const {
    return in_backdrop_;
}

const common::CVector3f &CBloodSplat::getPosition() const {
    return position_;
}

const common::CVector3f &CBloodSplat::getRotation() const {
    return rotation_;
}

std::size_t CBloodSplat::getShape() const {
    return shape_;
}

float CBloodSplat::getAge() const {
    return age_;
}

} // namespace nocturne::core
