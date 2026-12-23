#pragma once

#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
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

#include <string>

namespace nocturne::core {

// An archive writing the actor's fields into a save of its own, with the ported classes
// registered, at no indent until the test gives one.
class CTestSaveArchive {
public:
    explicit CTestSaveArchive(const CDemonActor &actor)
        : archive_(save_, actor,
                   {.actor_classes = classes_, .actors = actors_, .crt_random = crt_}) {}

    [[nodiscard]] CActorArchive &get() {
        return archive_;
    }

    [[nodiscard]] CSaveText &getSave() {
        return save_;
    }

    [[nodiscard]] const std::string &getText() const {
        return save_.getText();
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
    CSaveText save_;
    CActorArchive archive_;
};

} // namespace nocturne::core
