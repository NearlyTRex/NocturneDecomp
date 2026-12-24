#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/particle/particle.h"
#include "platform/fwd.h"

namespace nocturne::core {

// How a spark burns, each value 16.16.
struct SSparkBurn {
    // What it burns down by, in brightness a second.
    int intensity_target = 0;
    // The most it can start at; it starts at three quarters of it or more.
    int intensity_scale = 0;
    // How fast its own time runs beside the game's.
    int fade_rate = 0;
};

// A spark: it bounces off the geometry until it has burnt down.
class CSpark : public CParticle {
public:
    CSpark();
    ~CSpark() override;
    CSpark(const CSpark &) = delete;
    CSpark &operator=(const CSpark &) = delete;
    CSpark(CSpark &&) = delete;
    CSpark &operator=(CSpark &&) = delete;

    // Lit, once it is thrown, to be drawn with the texture.
    void light(const SSparkBurn &burn, platform::SMRGLTextureBasic &texture, CActor &classes);
    void process(CActor &classes) override;
    // Facing the camera, added to the screen by its brightness less the fog's, with a tail of
    // three smaller ones back the way it came; nothing unlit or while its middle is hidden.
    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    // Its brightness now, 16.16.
    [[nodiscard]] int getIntensity() const;
    // Null until it is lit.
    [[nodiscard]] const platform::SMRGLTextureBasic *getTexture() const;

private:
    void renderAt(const SActorRenderOwners &owners, const common::CVector3f &position,
                  float reach) const;

    int intensity_current_ = 0;
    int intensity_target_ = 0;
    int fade_rate_ = 0;
    platform::SMRGLTextureBasic *texture_ = nullptr;
    // Its first frame moves it at its full brightness.
    bool first_update_done_ = false;
};

} // namespace nocturne::core
