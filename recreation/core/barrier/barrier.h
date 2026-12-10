#pragma once

#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/fwd.h"

#include <memory>
#include <string>

namespace nocturne::core {

// An invisible box in the set that stops what moves into it.
class CBarrier : public CDemonActor {
public:
    static const CDemonActorType kType;

    // In the set the classes hold, which says what it is stopping.
    explicit CBarrier(CActor &classes);
    ~CBarrier() override;
    CBarrier(const CBarrier &) = delete;
    CBarrier &operator=(const CBarrier &) = delete;
    CBarrier(CBarrier &&) = delete;
    CBarrier &operator=(CBarrier &&) = delete;

    void setup() override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    // Its size about its foot, a tenth below and a tenth above.
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    // Met as its box by a body moving or standing, when the actor processing is of the classes it
    // stops; passed through by every other ray.
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    // Keeps paths out of the barrier when it is added to the path grid.
    void updateCollisionData(CDemonSet &set) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    // Width, height and depth.
    [[nodiscard]] const common::CVector3f &getSize() const;
    // The classes the barrier stops; empty for every class.
    [[nodiscard]] const std::string &getEffectClassNameList() const;
    // Whether the barrier also blocks the paths characters find.
    [[nodiscard]] bool isAddedToPathGrid() const;

private:
    static constexpr common::CVector3f kDefaultSize{.x = 5.0F, .y = 5.0F, .z = 5.0F};

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    common::CVector3f size_ = kDefaultSize;
    std::string effect_class_name_list_;
    bool add_to_path_grid_ = true;
};

} // namespace nocturne::core
