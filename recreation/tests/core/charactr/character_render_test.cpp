#include "core/actor/demonactortype.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/charactr/character.h"
#include "core/dmodel/keyframedmodel.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/oneframemodel.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <optional>

namespace nocturne::core {
namespace {

// A character of no class of its own.
class CPlainCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

using CCharacterRenderTest = CDrawnCharacterFixture<CPlainCharacter>;

// Drawn with the opaque actors, the body is skinned at a level its size picks; the transparent
// pass then knows the opaque pass drew it.
TEST_F(CCharacterRenderTest, AVisibleCharacterIsDrawnInTheOpaquePass) {
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_GE(character_.getModel().getCachedSkinnedLodIndex(), 0);
    EXPECT_TRUE(character_.wasRenderedOpaque());
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
}

// A stake lights its first vertex, marked unlit until then.
TEST_F(CCharacterRenderTest, AStakeIsDrawnWhileItsPartIsThere) {
    constexpr int kUnlit = -1;
    givenFile("models\\one.kfm", oneFrameModel());
    CKeyFramedModel stake{dosio_};
    stake.load("one.kfm");
    ON_CALL(keyframed_models_, loadModel).WillByDefault(::testing::ReturnRef(stake));
    vertex_buffer_[0].r = kUnlit;
    character_.renderAttachedModels(render_owners_);
    EXPECT_EQ(vertex_buffer_[0].r, kUnlit);

    actor_set_.setRayResults({{.impact = {.z = 2.0F}, .part = 0, .bone = 0}});
    static_cast<void>(actor_set_.raycast({}, {.z = 5.0F}));
    character_.addDamageDecal();
    character_.renderAttachedModels(render_owners_);
    EXPECT_NE(vertex_buffer_[0].r, kUnlit);

    character_.detachBodyPart(0, std::nullopt, EBodyPartBackground::kNotDrawn);
    vertex_buffer_[0].r = kUnlit;
    character_.renderAttachedModels(render_owners_);
    EXPECT_EQ(vertex_buffer_[0].r, kUnlit);
}

} // namespace
} // namespace nocturne::core
