#pragma once

#include "common/text/ascii.h"
#include "core/actor/actormission.h"
#include "core/actor/demonactor.h"
#include "core/fwd.h"

#include <algorithm>
#include <memory>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {

// A mission that holds only the heroes and named actors a test gives it.
class CFakeActorMission : public IActorMission {
public:
    [[nodiscard]] std::span<CHero *const> getHeroes() const override {
        return heroes_;
    }

    // The first hero, as a mission's is.
    [[nodiscard]] CHero *getLocalHero() const override {
        return heroes_.empty() ? nullptr : heroes_.front();
    }

    [[nodiscard]] CDemonActor *findActorByName(std::string_view name) const override {
        const auto found = std::ranges::find_if(actors_, [name](const CDemonActor *actor) {
            return common::equalsIgnoringAsciiCase(actor->getActorName(), name);
        });
        return found == actors_.end() ? nullptr : *found;
    }

    // Kept, the latest last.
    void releaseSpeaker(const CDemonActor &actor) override {
        released_speakers_.push_back(&actor);
    }

    // Kept, the latest last.
    void addActorToList(std::unique_ptr<CDemonActor> actor) override {
        added_actors_.push_back(std::move(actor));
    }

    // Kept, the latest last.
    void markActorToDelete(CDemonActor &actor) override {
        marked_actors_.push_back(&actor);
    }

    [[nodiscard]] const std::vector<const CDemonActor *> &getMarkedActors() const {
        return marked_actors_;
    }

    [[nodiscard]] std::span<const std::unique_ptr<CDemonActor>> getAddedActors() const {
        return added_actors_;
    }

    [[nodiscard]] std::span<const CDemonActor *const> getReleasedSpeakers() const {
        return released_speakers_;
    }

    void setHeroes(std::vector<CHero *> heroes) {
        heroes_ = std::move(heroes);
    }

    void setActors(std::vector<CDemonActor *> actors) {
        actors_ = std::move(actors);
    }

private:
    std::vector<CHero *> heroes_;
    std::vector<CDemonActor *> actors_;
    std::vector<std::unique_ptr<CDemonActor>> added_actors_;
    std::vector<const CDemonActor *> released_speakers_;
    std::vector<const CDemonActor *> marked_actors_;
};

} // namespace nocturne::core
