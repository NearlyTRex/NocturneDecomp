#include "common/image/contentkey.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <span>
#include <string_view>

namespace nocturne::common {
namespace {

TEST(GetContentKey, EqualContentsShareAKeyAndOthersHaveTheirOwn) {
    const std::array<std::uint32_t, 2> first{1, 2};
    const std::array<std::uint32_t, 2> same{1, 2};
    const std::array<std::uint32_t, 2> swapped{2, 1};
    EXPECT_EQ(getContentKey(std::span(first)), getContentKey(std::span(same)));
    EXPECT_NE(getContentKey(std::span(first)), getContentKey(std::span(swapped)));
}

TEST(GetContentKey, TheSeedCarriesThePartsBefore) {
    const std::string_view text = "part";
    EXPECT_NE(getContentKey(std::span(text), 1), getContentKey(std::span(text), 2));
    EXPECT_EQ(getContentKey(std::span(text)), getContentKey(std::as_bytes(std::span(text)), 0));
}

} // namespace
} // namespace nocturne::common
