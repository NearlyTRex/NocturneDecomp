#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "tests/mocks/core/drawncharacterfixture.h"

#include <gtest/gtest.h>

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

} // namespace
} // namespace nocturne::core
