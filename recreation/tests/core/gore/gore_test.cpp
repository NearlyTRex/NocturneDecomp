#include "common/math/vector3f.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/savetext.h"
#include "core/gore/gore.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CGore, IsConcrete) {
    static_assert(!std::is_abstract_v<CGore>);
    static_assert(std::is_base_of_v<IGoreEffects, CGore>);
}

TEST(CGore, Constructors) {
    static_assert(std::is_constructible_v<CGore, const SGoreOwners &>);
}

TEST(CGore, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CGore::reset), void (CGore::*)()>);
    static_assert(std::is_same_v<decltype(&CGore::renderParticles),
                                 void (CGore::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CGore::renderDecals),
                                 void (CGore::*)(const SActorRenderOwners &, bool)>);
    static_assert(std::is_same_v<decltype(&CGore::process), void (CGore::*)()>);
    static_assert(
        std::is_same_v<decltype(&CGore::spawnBloodParticles),
                       void (CGore::*)(const common::CVector3f &,
                                       const std::optional<common::CVector3f> &, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::createGroundBloodSplat),
                                 void (CGore::*)(const common::CVector3f &, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::createWallBloodSplat),
                                 void (CGore::*)(const common::CVector3f &,
                                                 const common::CVector3f &, EBloodType)>);
    static_assert(
        std::is_same_v<decltype(&CGore::spawnBloodBurst),
                       void (CGore::*)(const common::CVector3f &,
                                       const std::optional<common::CVector3f> &, int, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::createBloodPool),
                                 void (CGore::*)(const common::CVector3f &, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::loadAssets), void (CGore::*)()>);
    static_assert(std::is_same_v<decltype(&CGore::spawnFliesOnActor),
                                 void (CGore::*)(CDemonActor *, int, float, common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CGore::createFootstep),
                                 void (CGore::*)(common::CVector3f *, common::UOrientationVector *,
                                                 int, int, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::findBloodTypeAtPosition),
                                 int (CGore::*)(common::CVector3f *, int *)>);
    static_assert(std::is_same_v<decltype(&CGore::load), void (CGore::*)(common::CTextScanner &)>);
    static_assert(std::is_same_v<decltype(&CGore::save), void (CGore::*)(CSaveText &) const>);
}

class CGoreSaveTest : public engine::CDemonRendererFixture {
protected:
    // What is left of the text once the gore is read from it.
    std::string_view load(const std::string &text) {
        common::CTextScanner scanner(text);
        gore_.load(scanner);
        rest_ = scanner.atEnd() ? "" : std::string(scanner.readLine());
        return rest_;
    }

    [[nodiscard]] std::string save() const {
        CSaveText text;
        gore_.save(text);
        return text.getText();
    }

    CTestClasses classes_;
    CGore gore_{{.renderer = demon_renderer_, .actor = classes_.get()}};
    std::string rest_;
};

TEST_F(CGoreSaveTest, WithNoBloodBothListsAreEmpty) {
    EXPECT_EQ(save(), "--- Gore ---\n0\n0\n");
}

// The heading, the pools' count and each pool's three lines, then the splats' count and each
// splat's four; the drops in the air aren't saved.
TEST_F(CGoreSaveTest, ThePoolsAndTheSplatsAreReadBackAsTheyWere) {
    gore_.createBloodPool({.x = 1.0F}, EBloodType::kRed);
    gore_.createBloodPool({.x = 2.0F}, EBloodType::kIchor);
    gore_.createGroundBloodSplat({.x = 3.0F}, EBloodType::kRed);
    gore_.createWallBloodSplat({.x = 4.0F}, {.z = 1.0F}, EBloodType::kIchor);
    gore_.spawnBloodParticles({}, std::nullopt, EBloodType::kRed);
    const std::string saved = save();
    gore_.reset();
    EXPECT_EQ(load(saved + "next\n"), "next");
    EXPECT_EQ(gore_.getPools().size(), 2U);
    EXPECT_EQ(gore_.getSplats().size(), 2U);
    EXPECT_TRUE(gore_.getParticles().empty());
    EXPECT_EQ(save(), saved);
}

// BW3's pools and splats carry one more number on their first line.
TEST_F(CGoreSaveTest, BlairWitch3sLongerFirstLinesAreRead) {
    EXPECT_EQ(load("--- Gore ---\n1\n1,2,3,4\n0,1\n2,0.5,1,2,3\n"
                   "1\n1,2,3,4\n0,1,0\n0,0,0\n1,1,2,3,0,0,1\nnext\n"),
              "next");
    ASSERT_EQ(gore_.getPools().size(), 1U);
    EXPECT_EQ(gore_.getPools().front().getShape(), 2U);
    ASSERT_EQ(gore_.getSplats().size(), 1U);
    EXPECT_EQ(gore_.getSplats().front().getShape(), 1U);
}

TEST_F(CGoreSaveTest, ACountThatCantBeReadIsNone) {
    EXPECT_EQ(load("--- Gore ---\n0\nnone\nnext\n"), "next");
    EXPECT_TRUE(gore_.getPools().empty());
    EXPECT_TRUE(gore_.getSplats().empty());
}

TEST_F(CGoreSaveTest, ACountPastWhatTheTextHoldsStopsAtItsEnd) {
    EXPECT_EQ(load("--- Gore ---\n2147483647\n1,2,3\n0,0\n0,0,0,0,0\n"), "");
    EXPECT_EQ(gore_.getPools().size(), 1U);
}

// The original wrote past the last of them.
TEST_F(CGoreSaveTest, OfMorePoolsThanThereCanBeTheLastAreKept) {
    std::string text = "--- Gore ---\n33\n";
    for (int pool = 0; pool < 33; ++pool) {
        text += std::to_string(pool) + ",0,0\n0,0\n0,0,0,0,0\n";
    }
    EXPECT_EQ(load(text + "0\nnext\n"), "next");
    ASSERT_EQ(gore_.getPools().size(), CGore::kMaxPools);
    EXPECT_EQ(gore_.getPools().front().getPosition().x, 32.0F);
    EXPECT_EQ(gore_.getPools().back().getPosition().x, 31.0F);
}

// The original put it in the place of the first it read.
TEST_F(CGoreSaveTest, NewBloodGoesAfterWhatWasRead) {
    load("--- Gore ---\n1\n7,0,0\n0,0\n0,0,0,0,0\n0\n");
    gore_.createBloodPool({.x = 8.0F}, EBloodType::kRed);
    ASSERT_EQ(gore_.getPools().size(), 2U);
    EXPECT_EQ(gore_.getPools().front().getPosition().x, 7.0F);
}

} // namespace
} // namespace nocturne::core
