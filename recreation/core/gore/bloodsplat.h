#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/fwd.h"
#include "core/gore/bloodtype.h"
#include "engine/fwd.h"
#include "platform/fwd.h"

#include <cstddef>
#include <span>

namespace nocturne::core {

// A splat's textures: one of each shape for the ground, and for a wall each shape's frames in
// turn.
struct SSplatTextures {
    std::span<platform::SMRGLTextureBasic> ground;
    std::span<platform::SMRGLTextureBasic> wall_frames;
};

// Blood where a drop landed: on the ground, or running down a wall.
class CBloodSplat {
public:
    static constexpr std::size_t kShapeCount = 4;
    static constexpr std::size_t kFrameCount = 16;

    void initGroundSplat(const common::CVector3f &position, EBloodType blood_type, CActor &classes);
    void initWallSplat(const common::CVector3f &position, const common::CVector3f &normal,
                       EBloodType blood_type, CActor &classes);
    // Its place, kind and look on four lines, as it reads them; one of BW3's may say more about
    // its place.
    void load(common::CTextScanner &scanner);
    void save(CSaveText &save) const;
    void processAge(float seconds);
    // How solid they are drawn, up to 0xffff.
    static void setupRenderState(engine::CDemonRenderer &renderer, int opacity);
    // Into the backdrop, which holds it for good once it has run all the way.
    void render(const SActorRenderOwners &owners, const SSplatTextures &textures,
                const engine::SBlood &blood);

    [[nodiscard]] bool isOnWall() const;
    [[nodiscard]] EBloodType getBloodType() const;
    // Whether the shown camera's backdrop holds it as it will stay.
    [[nodiscard]] bool isInBackdrop() const;
    [[nodiscard]] const common::CVector3f &getPosition() const;
    // The turn that faces it along its normal, in radians.
    [[nodiscard]] const common::CVector3f &getRotation() const;
    // Which of the four shapes it takes.
    [[nodiscard]] std::size_t getShape() const;
    // The seconds it has run for, up to all it runs for.
    [[nodiscard]] float getAge() const;

private:
    void init(const common::CVector3f &position, EBloodType blood_type, CActor &classes);

    bool on_wall_ = false;
    EBloodType blood_type_ = EBloodType::kRed;
    bool in_backdrop_ = false;
    common::CVector3f position_;
    common::CVector3f rotation_;
    // In 16.16, which only a save reads.
    common::CVector3i normal_;
    std::size_t shape_ = 0;
    float age_ = 0.0F;
};

} // namespace nocturne::core
