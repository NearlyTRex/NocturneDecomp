#include "core/fire/muzzleflash.h"

#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/actor/actorset.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/fire/fireeffects.h"

#include <cstdint>

namespace nocturne::core {
namespace {

constexpr int kFrames = 2;
constexpr int kLastFrame = 1;
// Half a light, reaching 8 units.
constexpr int kLight = 0x8000;
constexpr float kReach = 8.0F;
constexpr std::uint8_t kCoronaIntensity = 32;

} // namespace

// nocedit 0x004c1940
// nocturne 0x00484e10
// bw1 0x004af340
// bw2 0x004969a0
// bw3 0x0049a390
void CMuzzleFlash::init(const common::CVector3f &position,
                        const common::CMatrix3x3f &rotation_matrix, IActorSet &set) {
    light_.setPosition(position);
    light_.setIntensityMultiplier(kLight);
    light_.setIntensity(kCoronaIntensity);
    light_.precomputeAttenuation(kReach);
    light_.setCoronaMode(EGlobeCorona::kWithHalos);
    set.addCoronaGlobe(light_);
    position_ = position;
    rotation_ = rotation_matrix.getEulerAngles();
    frames_remaining_ = kFrames;
}

// nocedit 0x004c1a00
// nocturne 0x00484ed0
// bw1 0x004af400
// bw2 0x00496a60
// bw3 0x0049a450
void CMuzzleFlash::process(IFireEffects &effects) {
    if (!isLit()) {
        return;
    }
    --frames_remaining_;
    if (isInLastFrame()) {
        effects.createDefaultSmoke(position_);
    }
}

void CMuzzleFlash::putOut() {
    frames_remaining_ = 0;
}

bool CMuzzleFlash::isLit() const {
    return frames_remaining_ > 0;
}

bool CMuzzleFlash::isInLastFrame() const {
    return frames_remaining_ == kLastFrame;
}

const common::CVector3f &CMuzzleFlash::getPosition() const {
    return position_;
}

const common::CVector3f &CMuzzleFlash::getRotation() const {
    return rotation_;
}

} // namespace nocturne::core
