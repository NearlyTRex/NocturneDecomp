#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"
#include "platform/fwd.h"

#include <cstddef>
#include <span>

namespace nocturne::core {

// A puff of smoke, rising and drifting on the wind until it has thinned away.
class CSmokeParticle {
public:
    // The age it is gone at, thirty to a second.
    static constexpr float kLastAge = 40.0F;
    // The frames it thins away through, one for each step of its age.
    static constexpr std::size_t kFrameCount = 40;

    void reset();
    // It rises by the drag factor, near enough, in units a second, and moves with the wind in
    // units a second too. Its opacity is 16.16, 0xffff whole.
    void init(const common::CVector3f &position, float drag_factor,
              const common::CVector3f &wind_influence, int alpha_value, CActor &classes);
    // Moved on by the game's frame.
    void process(CActor &classes);
    // Its age's frame facing the camera, lit where it is, thinned by the fog; nothing while its
    // middle is hidden. A frame past the last is fatal.
    void render(const SActorRenderOwners &owners,
                std::span<platform::SMRGLTextureBasic, kFrameCount> frames) const;

    [[nodiscard]] bool isActive() const;
    [[nodiscard]] const common::CVector3f &getPosition() const;
    [[nodiscard]] float getAge() const;
    [[nodiscard]] int getAlphaValue() const;

private:
    common::CVector3f position_;
    common::CVector3f wind_influence_;
    float drag_factor_ = 0.0F;
    float vertical_accel_ = 0.0F;
    float age_ = 0.0F;
    int alpha_value_ = 0;
    bool active_ = false;
};

} // namespace nocturne::core
