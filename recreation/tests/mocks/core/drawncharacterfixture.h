#pragma once

#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/box/boundingbox3d.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>

#include <span>
#include <string_view>

namespace nocturne::core {

// A character of the class whose box is the unit one a unit in front of the eye.
template <class TCharacter>
class CUnitBoxed : public TCharacter {
public:
    using TCharacter::TCharacter;

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = {.min = {.x = -0.5F, .y = -0.5F, .z = 1.0F},
                    .max = {.x = 0.5F, .y = 0.5F, .z = 2.0F}};
        return out_box;
    }
};

// A character of the class in view on the default test model, drawn over the fixture's renderer.
template <class TCharacter>
class CDrawnCharacterFixture : public CActorRenderFixtureOn<CDeformableModelFixture> {
protected:
    CDrawnCharacterFixture() {
        givenModel("test.dfm", SDfmFile{});
        character_.getModel().init("test.dfm");
        character_.getModel().preCache();
    }

    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    CActor classes_{game_parts_.getGame(),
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
    CUnitBoxed<TCharacter> character_{classes_};
};

// A character of the class in view, on a model givenCharacterModel puts on disk, drawn over the
// fixture's renderer.
template <class TCharacter>
class CDrawnModelledCharacterFixture : public CActorRenderFixtureOn<CCharacterModelFixture> {
protected:
    // As givenCharacterModel, but with a triangle on the root, a face to light.
    void givenDrawableModel(std::string_view model, std::span<const std::string_view> bones,
                            std::span<const std::string_view> motions = kStandMotion,
                            std::span<const std::string_view> parts = kOnePart) {
        SDfmFile file = characterModelFile(bones, parts, "", motions);
        file.lods = "3,1,0,100,0\n";
        file.vertices = "1\n0,1,0,0,0\n1\n0,1,1,0,0\n1\n0,1,0,1,0\n";
        file.tris = "0,0,0,0,1,0,0,2,0,0\n";
        givenModel(model, file);
    }

    CUnitBoxed<TCharacter> character_{classes_};
};

} // namespace nocturne::core
