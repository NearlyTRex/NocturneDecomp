#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"
#include "core/particle/particle.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace nocturne::core {

// A spent shell, tumbling out of a gun and bouncing, each bounce turning it slower.
class CShell : public CParticle {
public:
    // The sounds of shells landing, which all share: no more play at once than there are handles.
    static constexpr std::size_t kLandingSounds = 3;
    using LandingSounds = std::array<std::uint32_t, kLandingSounds>;

    using CParticle::setup;

    CShell();
    ~CShell() override;
    CShell(const CShell &) = delete;
    CShell &operator=(const CShell &) = delete;
    CShell(CShell &&) = delete;
    CShell &operator=(CShell &&) = delete;

    void process(CActor &classes) override;
    // Its model, in the lights' maps too; nothing once its time is up or while its middle is
    // hidden.
    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    // To last three seconds, its landing heard through the sounds. Its angles are in radians.
    void setup(const common::CVector3f &position, const common::CVector3f &euler_angles,
               const common::CVector3f &velocity, CKeyFramedModel &model, LandingSounds &sounds,
               CActor &classes);

    [[nodiscard]] const common::CVector3f &getEulerAngles() const;

private:
    // Turning at random, less than a turn a second by the share.
    void tumble(double share, CActor &classes);
    void playLanding(CActor &classes);

    common::CVector3f euler_angles_;
    common::CVector3f angular_velocity_;
    CKeyFramedModel *model_ = nullptr;
    LandingSounds *sounds_ = nullptr;
    int bounce_count_ = 0;
};

} // namespace nocturne::core
