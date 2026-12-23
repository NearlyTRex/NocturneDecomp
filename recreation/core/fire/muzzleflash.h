#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/dglobe/demonglobe.h"
#include "core/fwd.h"

namespace nocturne::core {

// The flash of a shot: it lights the scene as it is fired, and leaves a puff of smoke.
class CMuzzleFlash {
public:
    // Its light goes to the set's corona globes, which keep it until the next frame's.
    void init(const common::CVector3f &position, const common::CMatrix3x3f &rotation_matrix,
              IActorSet &set);
    // A frame on. The smoke is made as its last frame begins.
    void process(IFireEffects &effects);
    // In its first frame, three of the model crossed about the barrel, turned and lit at random.
    void render(const SActorRenderOwners &owners, CKeyFramedModelInstance &model,
                CActor &classes) const;
    // Without the smoke.
    void putOut();

    // Whether it still shows, and whether it is in its last frame.
    [[nodiscard]] bool isLit() const;
    [[nodiscard]] bool isInLastFrame() const;
    [[nodiscard]] const common::CVector3f &getPosition() const;
    // In radians.
    [[nodiscard]] const common::CVector3f &getRotation() const;

private:
    CDemonGlobe light_;
    common::CVector3f position_;
    common::CVector3f rotation_;
    int frames_remaining_ = 0;
};

} // namespace nocturne::core
