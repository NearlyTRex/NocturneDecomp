#pragma once

#include "common/fwd.h"
#include "core/color3i.h"
#include "core/fwd.h"
#include "core/gore/bloodtype.h"
#include "core/particle/particle.h"
#include "platform/fwd.h"

namespace nocturne::core {

// What a drop is made of, and the pictures it is drawn with.
struct SBloodDrop {
    EBloodType blood_type = EBloodType::kRed;
    CColor3i color;
    platform::SMRGLTextureBasic *texture = nullptr;
};

// A drop of blood: it falls until it meets the geometry, and leaves a splat there.
class CBloodParticle : public CParticle {
public:
    // Its texture holds sixteen pictures, four by four.
    static constexpr int kPictureCount = 16;

    CBloodParticle();
    ~CBloodParticle() override;
    CBloodParticle(const CBloodParticle &) = delete;
    CBloodParticle &operator=(const CBloodParticle &) = delete;
    CBloodParticle(CBloodParticle &&) = delete;
    CBloodParticle &operator=(CBloodParticle &&) = delete;

    // One of the pictures at random, once it is thrown.
    void fill(const SBloodDrop &drop, CActor &classes);
    // Facing the camera, lit where it is, with a tail of three smaller ones back the way it came;
    // nothing unfilled or while its middle is off the screen.
    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    [[nodiscard]] EBloodType getBloodType() const;
    [[nodiscard]] int getPictureIndex() const;

private:
    void renderAt(const SActorRenderOwners &owners, const common::CVector3f &position,
                  float reach) const;

    SBloodDrop drop_;
    int picture_index_ = 0;
};

} // namespace nocturne::core
