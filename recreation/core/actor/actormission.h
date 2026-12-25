#pragma once

#include "core/fwd.h"

#include <memory>
#include <span>
#include <string_view>

namespace nocturne::core {

// The mission an actor is in: its heroes, and its actors by name.
class IActorMission {
public:
    virtual ~IActorMission() = default;

    // As many as the mission asked for, first to last; one not made yet is null.
    [[nodiscard]] virtual std::span<CHero *const> getHeroes() const = 0;
    // The hero this machine plays; null when it hasn't been made.
    [[nodiscard]] virtual CHero *getLocalHero() const = 0;
    // The first actor so named, ignoring case; null when none is.
    [[nodiscard]] virtual CDemonActor *findActorByName(std::string_view name) const = 0;
    // The line the script's speaker says cut off, when the actor is that speaker.
    virtual void releaseSpeaker(const CDemonActor &actor) = 0;
    // Takes the actor among its own, naming it first if it has no name.
    virtual void addActorToList(std::unique_ptr<CDemonActor> actor) = 0;
    // Has the actor destroyed as the next frame starts, so one may ask it for itself.
    virtual void markActorToDelete(CDemonActor &actor) = 0;
};

} // namespace nocturne::core
