#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"

#include <array>
#include <cstddef>
#include <optional>

namespace nocturne::core {

// Something small thrown through the set: it falls, and bounces off the geometry or ends there.
// Its draws are cosmetic, off the CRT's stream, as nothing it does reaches the simulation.
class CParticle {
public:
    CParticle();
    virtual ~CParticle();
    CParticle(const CParticle &) = delete;
    CParticle &operator=(const CParticle &) = delete;
    CParticle(CParticle &&) = delete;
    CParticle &operator=(CParticle &&) = delete;

    // Thrown at the velocity, or without one up and outward at random at 10 units a second, to
    // last five seconds.
    virtual void setup(const common::CVector3f &position,
                       const std::optional<common::CVector3f> &velocity, CActor &classes);
    // Moved on by the game's frame.
    virtual void process(CActor &classes);
    virtual void render(const SActorRenderOwners &owners);
    // As it meets geometry facing along the normal: whether it ends there, else it bounces.
    virtual bool onCollision(const common::CVector3f &collision_normal, CActor &classes);

    [[nodiscard]] const common::CVector3f &getPosition() const;
    // In units a second.
    [[nodiscard]] const common::CVector3f &getVelocity() const;
    // The seconds it has left.
    [[nodiscard]] float getLifetime() const;
    [[nodiscard]] bool isAlive() const;
    void setLifetime(float seconds);

protected:
    // What it falls by, in units a second a second.
    static constexpr double kGravity = -32.0;
    static constexpr std::size_t kTailSteps = 3;

    // Where a tail is drawn again, and how large beside the particle itself.
    struct STailStep {
        common::CVector3f position;
        float scale = 1.0F;
    };

    // Back the way it came, each step smaller and nearer the last than the one before it.
    [[nodiscard]] std::array<STailStep, kTailSteps> getTail() const;

    // Moved on by the time, falling and meeting the geometry.
    void move(CActor &classes, float delta_time);

private:
    void meetGeometry(CActor &classes, const common::CVector3f &previous);

    common::CVector3f position_;
    common::CVector3f velocity_;
    float lifetime_remaining_ = 0.0F;
    bool is_in_solid_ = false;
};

} // namespace nocturne::core
