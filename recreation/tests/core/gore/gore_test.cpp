#include "common/text/textscanner.h"
#include "core/gore/gore.h"

#include <gtest/gtest.h>

#include <string>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CGore, IsConcrete) {
    static_assert(!std::is_abstract_v<CGore>);
}

TEST(CGore, Constructors) {
    static_assert(std::is_constructible_v<CGore, engine::CDemonRenderer &>);
}

TEST(CGore, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CGore::reset), void (CGore::*)()>);
    static_assert(std::is_same_v<decltype(&CGore::renderParticles), void (CGore::*)()>);
    static_assert(std::is_same_v<decltype(&CGore::renderDecals), void (CGore::*)(int, int)>);
    static_assert(std::is_same_v<decltype(&CGore::process), void (CGore::*)()>);
    static_assert(
        std::is_same_v<decltype(&CGore::spawnBloodParticles),
                       void (CGore::*)(common::CVector3f *, common::CVector3f *, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::createGroundBloodSplat),
                                 void (CGore::*)(common::CVector3f *, EBloodType)>);
    static_assert(
        std::is_same_v<decltype(&CGore::createWallBloodSplat),
                       void (CGore::*)(common::CVector3f *, common::CVector3f *, EBloodType)>);
    static_assert(
        std::is_same_v<decltype(&CGore::spawnBloodBurst),
                       void (CGore::*)(common::CVector3f *, common::CVector3f *, int, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::createBloodPool),
                                 void (CGore::*)(common::CVector3f *, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::loadAssets), void (CGore::*)()>);
    static_assert(std::is_same_v<decltype(&CGore::spawnFliesOnActor),
                                 void (CGore::*)(CDemonActor *, int, float, common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CGore::createFootstep),
                                 void (CGore::*)(common::CVector3f *, common::UOrientationVector *,
                                                 int, int, EBloodType)>);
    static_assert(std::is_same_v<decltype(&CGore::findBloodTypeAtPosition),
                                 int (CGore::*)(common::CVector3f *, int *)>);
    static_assert(std::is_same_v<decltype(&CGore::load), void (*)(common::CTextScanner &)>);
}

// The heading, the pools' count and each pool's three lines, then the splats' count and each
// splat's four, as CBloodPool::save and CBloodSplat::save write them.
TEST(CGore, LoadPassesOverThePoolsAndTheSplats) {
    const std::string text = "--- Gore ---\n2\n1,2,3\n0,1\n2,0.5,1,2,3\n1,2,3\n0,1\n2,0.5,1,2,3\n"
                             "1\n1,2,3\n0,1,0\n0,0,0\n1,1,2,3,0,0,1\nnext\n";
    common::CTextScanner scanner(text);
    CGore::load(scanner);
    EXPECT_EQ(scanner.readLine(), "next");
}

// BW3's pools and splats carry one more number on their first line.
TEST(CGore, LoadPassesOverBlairWitch3sLongerFirstLines) {
    const std::string text = "--- Gore ---\n1\n1,2,3,4\n0,1\n2,0.5,1,2,3\n"
                             "1\n1,2,3,4\n0,1,0\n0,0,0\n1,1,2,3,0,0,1\nnext\n";
    common::CTextScanner scanner(text);
    CGore::load(scanner);
    EXPECT_EQ(scanner.readLine(), "next");
}

// None of either, or a count that can't be read, is an empty list.
TEST(CGore, LoadTakesACountItCantReadAsNone) {
    const std::string text = "--- Gore ---\n0\nnone\nnext\n";
    common::CTextScanner scanner(text);
    CGore::load(scanner);
    EXPECT_EQ(scanner.readLine(), "next");
}

// A count past what the text holds stops at its end.
TEST(CGore, LoadStopsAtTheTextsEnd) {
    const std::string text = "--- Gore ---\n2147483647\n1,2,3\n";
    common::CTextScanner scanner(text);
    CGore::load(scanner);
    EXPECT_TRUE(scanner.atEnd());
}

} // namespace
} // namespace nocturne::core
