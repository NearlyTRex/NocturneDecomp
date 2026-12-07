#pragma once

#include "core/actor/actorset.h"
#include "core/fwd.h"

#include <span>
#include <utility>
#include <vector>

namespace nocturne::core {

// A set that holds only the actors a test gives it.
class CFakeActorSet : public IActorSet {
public:
    [[nodiscard]] std::span<CDemonActor *const> getActors() const override {
        return actors_;
    }

    void setActors(std::vector<CDemonActor *> actors) {
        actors_ = std::move(actors);
    }

private:
    std::vector<CDemonActor *> actors_;
};

} // namespace nocturne::core
