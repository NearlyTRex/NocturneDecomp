#pragma once

#include "core/actor/actorset.h"
#include "core/fwd.h"

#include <span>
#include <utility>
#include <vector>

namespace nocturne::core {

// A set that holds only the actors a test gives it, and keeps which actors cast and cleared
// shadows, in turn.
class CFakeActorSet : public IActorSet {
public:
    [[nodiscard]] std::span<CDemonActor *const> getActors() const override {
        return actors_;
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

    [[nodiscard]] const std::vector<CDemonActor *> &getCast() const {
        return cast_;
    }

    [[nodiscard]] const std::vector<CDemonActor *> &getTransferred() const {
        return transferred_;
    }

private:
    std::vector<CDemonActor *> actors_;
    std::vector<CDemonActor *> cast_;
    std::vector<CDemonActor *> transferred_;
};

} // namespace nocturne::core
