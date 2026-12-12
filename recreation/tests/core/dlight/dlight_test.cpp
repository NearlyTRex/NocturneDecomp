#include "common/error/fatalerror.h"
#include "core/actor/actorrenderowners.h"
#include "core/dcamera/cameratables.h"
#include "core/dlight/dlight.h"
#include "core/dlight/lightglow.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/actorrenderfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

// The pool holds 0x300060 depths and a 256 by 256 map takes 8 over its 65536: 47 maps fit, and the
// 48th is refused.
TEST(CoreDlightRestoreMemory, TheBudgetHoldsFortySevenMapsOf256By256) {
    SCameraTables tables;
    constexpr std::size_t kMap = std::size_t{256} * 256;
    for (int map = 0; map < 47; ++map) {
        getRestoreMemory(tables, kMap);
    }
    EXPECT_EQ(tables.restore_memory_used, 47 * (kMap + 8));
    EXPECT_THAT(
        [&tables] { getRestoreMemory(tables, kMap); },
        ThrowsMessage<common::CFatalError>(StrEq("getRestoreMemory - Need more static memory")));
    resetRestoreMemoryAllocator(tables);
    EXPECT_EQ(tables.restore_memory_used, 0U);
    getRestoreMemory(tables, kMap);
}

TEST(CoreDlightRestoreMemory, MoreThanTheWholePoolIsFatal) {
    SCameraTables tables;
    EXPECT_THAT(
        [&tables] { getRestoreMemory(tables, 0x300061); },
        ThrowsMessage<common::CFatalError>(StrEq("getRestoreMemory - Need more static memory")));
}

TEST(CoreDlightFunctions, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&resetRestoreMemoryAllocator), void (*)(SCameraTables &)>);
    static_assert(
        std::is_same_v<decltype(&getRestoreMemory), void (*)(SCameraTables &, std::size_t)>);
    static_assert(std::is_same_v<decltype(&captureLightTextures),
                                 void (*)(engine::CDemonRenderer &, SLightGlowTextures &)>);
    static_assert(std::is_same_v<decltype(&renderConeLightGeometry),
                                 void (*)(const SActorRenderOwners &, const common::CVector3f &,
                                          const common::CVector3f &, float, float)>);
}

// A cone a unit in front of the eye, its fuzz texture on disk; a slice drawn marks its first
// corner opaque.
class CoreDlightConeTest : public CActorRenderFixture {
protected:
    static constexpr int kUndrawn = -1;
    static constexpr int kOpaque = 1024;
    static constexpr float kFov = 56.0F;
    static constexpr float kFalloff = 6.0F;

    CoreDlightConeTest() {
        givenTexture("LITEFUZZ.RAW");
        vertex_buffer_[0].a = kUndrawn;
    }

    void render() {
        renderConeLightGeometry(render_owners_, {.x = 0.0F, .y = 0.0F, .z = 1.0F}, {}, kFov,
                                kFalloff);
    }
};

// Each slice runs from the light, opaque, out to its ring, fading; the last slice drawn is the
// outer ring's last, its corners at the fuzz texture's, eight texels in.
TEST_F(CoreDlightConeTest, EachSliceFadesFromTheLightOutToItsRing) {
    render();
    EXPECT_EQ(vertex_buffer_[0].a, kOpaque);
    EXPECT_EQ(vertex_buffer_[1].a, kOpaque);
    EXPECT_EQ(vertex_buffer_[2].a, vertex_buffer_[3].a);
    EXPECT_GT(vertex_buffer_[2].a, 0);
    EXPECT_LT(vertex_buffer_[2].a, kOpaque);
    EXPECT_EQ(vertex_buffer_[0].r, 0xffff);
    EXPECT_EQ(vertex_buffer_[3].b, 0xffff);
    EXPECT_EQ(vertex_buffer_[0].u, 248 << 16);
    EXPECT_EQ(vertex_buffer_[1].u, 8 << 16);
    EXPECT_EQ(vertex_buffer_[2].v, 8 << 16);
    EXPECT_EQ(vertex_buffer_[3].v, 8 << 16);
    EXPECT_GE(render_owners_.glow.fuzz.cache_index, 0);
}

TEST_F(CoreDlightConeTest, NoConeIsDrawnInTheShadowPass) {
    demon_renderer_.setShadowPass(1);
    render();
    EXPECT_EQ(vertex_buffer_[0].a, kUndrawn);
}

// On the hardware path each slice is a four-cornered polygon blended by its corners.
TEST_F(CoreDlightConeTest, EachSliceIsBlendedByItsCorners) {
    startRenderer();
    std::vector<int> flags;
    ON_CALL(renderer_, drawPolygon2(::testing::_, 4, ::testing::_))
        .WillByDefault([&flags](platform::SRenderVertex **, int, int render_flags) {
            flags.push_back(render_flags);
            return 1;
        });
    render();
    ASSERT_FALSE(flags.empty());
    EXPECT_EQ(flags.front(), 0x367);
}

} // namespace
} // namespace nocturne::core
