#pragma once

#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/game/game.h"
#include "engine/dosio/dosio.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>

namespace nocturne::core {

// The actor classes, with the ported ones registered, that make actors and give them their
// random numbers and models. Every keyframed model asked for is the one empty model.
class CTestClasses {
public:
    CTestClasses() : game_parts_(clock_) {
        returnTheOneModel();
    }

    // The game reads its files, and the one model loads, from the given disk.
    explicit CTestClasses(const engine::CDosIo &dosio) : game_parts_(clock_, dosio) {
        returnTheOneModel();
    }

    [[nodiscard]] CActor &get() {
        return classes_;
    }

    // Where a test opens a sim frame.
    [[nodiscard]] CGame &getGame() {
        return game_parts_.getGame();
    }

    // The game's content, which a test may change before making an actor.
    [[nodiscard]] engine::SGameContent &getContent() {
        return game_parts_.getContent();
    }

    // The game's clock, whose time the game's frame time follows.
    [[nodiscard]] engine::MockGameClock &getClock() {
        return clock_;
    }

    [[nodiscard]] MockDeformableModels &getModels() {
        return models_;
    }

    [[nodiscard]] MockKeyFramedModels &getKeyFramedModels() {
        return keyframed_models_;
    }

    [[nodiscard]] CKeyFramedModel &getKeyFramedModel() {
        return keyframed_model_;
    }

    // What the actors ask about the events; every condition is false unless a test says.
    [[nodiscard]] MockEventConditions &getEvents() {
        return actor_events_;
    }

    // The set the actors are in, which holds none until a test gives it some.
    [[nodiscard]] CFakeActorSet &getSet() {
        return actor_set_;
    }

    // The mission the actors are in, which holds no heroes or actors until a test gives it some.
    [[nodiscard]] CFakeActorMission &getMission() {
        return actor_mission_;
    }

    // Where the actors play their sounds; none play unless a test says.
    [[nodiscard]] sound::MockSfxPlayer &getSfx() {
        return actor_sfx_;
    }

    // Where they play sounds by name; none play unless a test says.
    [[nodiscard]] MockActorSounds &getSounds() {
        return actor_sounds_;
    }

    // Where the actors show their shots and flames.
    [[nodiscard]] MockFireEffects &getFireEffects() {
        return fire_effects_;
    }

    // Where the actors bleed.
    [[nodiscard]] MockGoreEffects &getGoreEffects() {
        return gore_effects_;
    }

    // Where the actors write their notes.
    [[nodiscard]] engine::CConsole &getConsole() {
        return game_parts_.getConsole();
    }

private:
    void returnTheOneModel() {
        ON_CALL(keyframed_models_, loadModel(::testing::_))
            .WillByDefault(::testing::ReturnRef(keyframed_model_));
    }

    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_;
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    CKeyFramedModel keyframed_model_{game_parts_.getDosIo()};
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor classes_{game_parts_.getGame(), crt_,          models_,        keyframed_models_,
                    actor_events_,         actor_set_,    actor_mission_, actor_sfx_,
                    actor_sounds_,         fire_effects_, gore_effects_,  game_parts_.getConsole()};
};

} // namespace nocturne::core
