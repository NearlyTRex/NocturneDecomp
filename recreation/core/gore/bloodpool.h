#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/fwd.h"
#include "core/gore/bloodtype.h"
#include "engine/fwd.h"
#include "platform/fwd.h"

#include <cstddef>
#include <span>

namespace nocturne::core {

// Blood spreading on the ground under a body.
class CBloodPool {
public:
    static constexpr std::size_t kShapeCount = 4;
    static constexpr std::size_t kFrameCount = 29;

    // On the ground under the position.
    void init(const common::CVector3f &position, EBloodType blood_type, CActor &classes);
    // Its place, kind and look on three lines, as it reads them; one of BW3's may say more about
    // its place.
    void load(common::CTextScanner &scanner);
    void save(CSaveText &save) const;
    void processAge(float seconds);
    static void setupRenderState(engine::CDemonRenderer &renderer);
    // Into the backdrop, which holds it for good once it has spread all the way. The textures are
    // each shape's frames in turn.
    void render(const SActorRenderOwners &owners, std::span<platform::SMRGLTextureBasic> frames,
                const engine::SBlood &blood);

    [[nodiscard]] EBloodType getBloodType() const;
    // Whether the shown camera's backdrop holds it as it will stay.
    [[nodiscard]] bool isInBackdrop() const;
    [[nodiscard]] const common::CVector3f &getPosition() const;
    // Which of the four shapes it takes.
    [[nodiscard]] std::size_t getShape() const;
    // The seconds it has spread for, up to all it spreads for.
    [[nodiscard]] float getAge() const;

private:
    EBloodType blood_type_ = EBloodType::kRed;
    bool in_backdrop_ = false;
    common::CVector3f position_;
    std::size_t shape_ = 0;
    float age_ = 0.0F;
};

} // namespace nocturne::core
