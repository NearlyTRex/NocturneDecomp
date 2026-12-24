#include "core/gore/bloodtype.h"
#include "engine/package/gamecontent.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

TEST(BloodType, PublicInterface) {
    static_assert(std::is_same_v<decltype(&toBloodType), EBloodType (*)(int)>);
    static_assert(
        std::is_same_v<decltype(&getBloodColor), CColor3i (*)(EBloodType, const engine::SBlood &)>);
}

TEST(BloodType, ANumberASaveHoldsIsItsType) {
    EXPECT_EQ(toBloodType(0), EBloodType::kRed);
    EXPECT_EQ(toBloodType(1), EBloodType::kIchor);
    EXPECT_EQ(toBloodType(2), EBloodType::kNone);
}

TEST(BloodType, ANumberOfNoTypeIsRed) {
    EXPECT_EQ(toBloodType(3), EBloodType::kRed);
    EXPECT_EQ(toBloodType(-1), EBloodType::kRed);
}

TEST(BloodType, OnlyIchorIsTheColourTheGameHasIt) {
    const engine::SBlood blood{.ichor_colour = {1, 2, 3}};
    EXPECT_EQ(getBloodColor(EBloodType::kRed, blood), (CColor3i{.r = 0x2000}));
    EXPECT_EQ(getBloodColor(EBloodType::kIchor, blood), (CColor3i{.r = 1, .g = 2, .b = 3}));
    EXPECT_EQ(getBloodColor(EBloodType::kNone, blood), CColor3i{});
}

} // namespace
} // namespace nocturne::core
