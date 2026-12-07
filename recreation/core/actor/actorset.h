#pragma once

#include "core/fwd.h"

#include <span>

namespace nocturne::core {

// Where an actor finds the other actors in the set it is in.
class IActorSet {
public:
    virtual ~IActorSet() = default;

    [[nodiscard]] virtual std::span<CDemonActor *const> getActors() const = 0;
};

} // namespace nocturne::core
