#pragma once

#include "common/text/ascii.h"
#include "core/actor/actormission.h"
#include "core/actor/demonactor.h"
#include "core/fwd.h"

#include <algorithm>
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
    std::vector<const CDemonActor *> released_speakers_;
};

} // namespace nocturne::core
