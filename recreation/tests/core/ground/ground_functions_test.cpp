#include "core/actor/groundtype.h"
#include "core/ground/ground_functions.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <string_view>
#include <type_traits>
#include <utility>

namespace nocturne::core {
namespace {

// Grass sounds as dirt; the default, and a type past the last, as "df".
TEST(CoreGroundFunctions, EachGroundHasItsFootstepCode) {
    constexpr std::pair<EGroundType, std::string_view> kCodes[] = {
        {EGroundType::kDefault, "df"},        {EGroundType::kNone, "no"},
        {EGroundType::kConcrete, "ct"},       {EGroundType::kDirt, "dt"},
        {EGroundType::kGrass, "dt"},          {EGroundType::kMetal, "mt"},
        {EGroundType::kWater, "wt"},          {EGroundType::kWood, "wd"},
        {EGroundType::kMarble, "mb"},         {EGroundType::kMud, "md"},
        {EGroundType::kCarpet, "cp"},         {EGroundType::kBlood, "bd"},
        {EGroundType::kGlass, "gl"},          {EGroundType::kGravel, "gr"},
        {static_cast<EGroundType>(14), "df"},
    };
    for (const auto &[type, code] : kCodes) {
        EXPECT_EQ(getGroundTypeCode(type), code);
    }
}

TEST(CoreGroundFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&getGroundTypeCode), std::string_view (*)(EGroundType)>);
    static_assert(std::is_same_v<decltype(&getGroundTypeColor), std::uint32_t (*)(EGroundType)>);
}

} // namespace
} // namespace nocturne::core
