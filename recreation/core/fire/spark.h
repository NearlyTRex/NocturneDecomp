#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/particle/particle.h"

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

    // Lit, once it is thrown. The type is the texture it is drawn with.
    void light(const SSparkBurn &burn, int spark_type, CActor &classes);
    void process(CActor &classes) override;
    void render() override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    void setupRenderState();

    // Its brightness now, 16.16.
    [[nodiscard]] int getIntensity() const;
    [[nodiscard]] int getSparkType() const;

private:
    int intensity_current_ = 0;
    int intensity_target_ = 0;
    int fade_rate_ = 0;
    int spark_type_ = 0;
    // Its first frame moves it at its full brightness.
    bool first_update_done_ = false;
};

} // namespace nocturne::core
