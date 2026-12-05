#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/engine/mockgameclock.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

// A character of the default test model, its box a unit across in front of the eye.
class CModelledCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = {.min = {.x = -0.5F, .y = -0.5F, .z = 1.0F},
                    .max = {.x = 0.5F, .y = 0.5F, .z = 2.0F}};
        return out_box;
    }
};

class CCharacterRenderTest : public CActorRenderFixtureOn<CDeformableModelFixture> {
protected:
    CCharacterRenderTest() {
        givenModel("test.dfm", SDfmFile{});
        character_.getModel().init("test.dfm");
        character_.getModel().preCache();
    }

    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CActor classes_{game_parts_.getGame(), crt_, models_, keyframed_models_, actor_events_};
    CModelledCharacter character_{classes_};
};

// Drawn with the opaque actors, the body is skinned at a level its size picks; the transparent
// pass then knows the opaque pass drew it.
TEST_F(CCharacterRenderTest, AVisibleCharacterIsDrawnInTheOpaquePass) {
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_GE(character_.getModel().getCachedSkinnedLodIndex(), 0);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
}

} // namespace
} // namespace nocturne::core
