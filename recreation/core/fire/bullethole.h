#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"

namespace nocturne::core {

// A bullet's hole in the set's geometry, or in an actor, which it moves with.
class CBulletHole {
public:
    // Just off the surface, facing along its normal; the actor is null for the set's geometry.
    void init(const common::CVector3f &hit_position, const common::CVector3f &surface_normal,
              CDemonActor *hit_actor, CActor &classes);
    void process();
    void setupRenderState();
    void render();
    // As the actor goes, a hole in it goes too.
    void forgetActor(const CDemonActor &actor);

    [[nodiscard]] bool isActive() const;
    [[nodiscard]] const common::CVector3f &getPosition() const;
    // In radians, as the actor it is in is turned when it is in one.
    [[nodiscard]] const common::CVector3f &getEulerAngles() const;
    // The way it faces, in the space of the actor it is in.
    [[nodiscard]] const common::CVector3f &getNormalInActor() const;
    // Which of the four pictures of a hole it is drawn with.
    [[nodiscard]] int getTextureIndex() const;

private:
    common::CVector3f position_;
    common::CVector3f euler_angles_;
    int texture_index_ = 0;
    bool active_ = false;
    CDemonActor *actor_ = nullptr;
    // Where it is in the actor's own space.
    common::CVector3f position_in_actor_;
    common::CVector3f normal_in_actor_;
};

} // namespace nocturne::core
