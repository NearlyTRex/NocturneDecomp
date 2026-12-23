#pragma once

#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/game/game.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorlookup.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>

#include <algorithm>
#include <format>
#include <string_view>
#include <vector>

namespace nocturne::core {

// An archive reading the actor's fields from the text, which must outlive it, with the ported
// classes registered and a lookup that finds the actors added to it by quoted name, after any
// whitespace, and no others.
class CTestArchive {
public:
    explicit CTestArchive(const CDemonActor &actor, std::string_view text = "")
        : scanner_(text),
          archive_(scanner_, actor,
                   {.actor_classes = classes_, .actors = actors_, .crt_random = crt_}) {
        ON_CALL(actors_, loadActor)
            .WillByDefault([this](common::CTextScanner &reference, const CDemonActor &,
                                  std::string_view) -> CDemonActor * {
                reference.skipWhitespace();
                const std::string_view line = reference.readLine();
                const auto found = std::ranges::find_if(known_, [line](const CDemonActor *known) {
                    return line.starts_with(std::format("\"{}\"", known->getActorName()));
                });
                return found == known_.end() ? nullptr : *found;
            });
    }

    [[nodiscard]] CActorArchive &get() {
        return archive_;
    }

    // Where the test says which version each class's fields are in.
    [[nodiscard]] CActor &getClasses() {
        return classes_;
    }

    [[nodiscard]] common::CTextScanner &getScanner() {
        return scanner_;
    }

    // The actor must outlive the archive.
    void addActor(CDemonActor &actor) {
        known_.push_back(&actor);
    }

private:
    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    CGame &game_ = game_parts_.getGame();
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    CActor classes_{game_,
                    crt_,
                    models_,
                    keyframed_models_,
                    actor_events_,
                    actor_set_,
                    actor_mission_,
                    actor_sfx_,
                    actor_sounds_,
                    fire_effects_,
                    game_parts_.getConsole()};
    ::testing::NiceMock<MockActorLookup> actors_;
    std::vector<CDemonActor *> known_;
    common::CTextScanner scanner_;
    CActorArchive archive_;
};

} // namespace nocturne::core
