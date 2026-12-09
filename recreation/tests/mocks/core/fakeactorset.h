#pragma once

#include "common/math/vector3f.h"
#include "core/actor/actorset.h"
#include "core/charactr/damageinfo.h"
#include "core/fwd.h"
#include "tests/mocks/core/floorgeometry.h"

#include <span>
#include <utility>
#include <vector>

namespace nocturne::core {

// A blow the set was told of, along the line it was dealt.
struct SFakeBlow {
    common::CVector3f start;
    common::CVector3f end;
    SDamageInfo damage_info;
};

// A set that holds only the actors a test gives it, over a floor, and keeps which actors cast
// and cleared shadows, in turn, and the blows it was told of.
class CFakeActorSet : public IActorSet {
public:
    [[nodiscard]] std::span<CDemonActor *const> getActors() const override {
        return actors_;
    }

    [[nodiscard]] const IRayGeometry &getGeometry() const override {
        return floor_;
    }

    void notifyDamageListeners(const common::CVector3f &start, const common::CVector3f &end,
                               const SDamageInfo &damage_info) override {
        blows_.push_back({.start = start, .end = end, .damage_info = damage_info});
    }

    void castVoxelShadow(CDemonActor &actor) override {
        cast_.push_back(&actor);
    }

    void transferVoxelShadow(CDemonActor &actor) override {
        transferred_.push_back(&actor);
    }

    void setActors(std::vector<CDemonActor *> actors) {
        actors_ = std::move(actors);
    }

    [[nodiscard]] CFloorGeometry &getFloor() {
        return floor_;
    }

    [[nodiscard]] const std::vector<CDemonActor *> &getCast() const {
        return cast_;
    }

    [[nodiscard]] const std::vector<CDemonActor *> &getTransferred() const {
        return transferred_;
    }

    [[nodiscard]] const std::vector<SFakeBlow> &getBlows() const {
        return blows_;
    }

private:
    std::vector<CDemonActor *> actors_;
    CFloorGeometry floor_;
    std::vector<CDemonActor *> cast_;
    std::vector<CDemonActor *> transferred_;
    std::vector<SFakeBlow> blows_;
};

} // namespace nocturne::core
