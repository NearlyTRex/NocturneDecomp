#include "core/game/savefile.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

constexpr std::string_view kText = "// .NOC file version\n9\n// Root name of mission\nhq-act1\n";

std::span<const std::byte> bytesOf(std::string_view text) {
    return std::as_bytes(std::span(text));
}

// The magic, its terminator and all, then a stream that gives the text back.
TEST(SaveFile, ASaveIsCompressedBehindItsMagic) {
    const std::vector<std::byte> save = compressSave(kText);
    ASSERT_GT(save.size(), 4U);
    EXPECT_TRUE(
        std::ranges::equal(std::span(save).first(4), bytesOf(std::string_view("EFD\0", 4))));
    EXPECT_EQ(decompressSave(save), kText);
}

// The older magic reads the same stream after it.
TEST(SaveFile, TheOlderMagicIsReadToo) {
    std::vector<std::byte> save = compressSave(kText);
    const std::span<const std::byte> old_magic = bytesOf(std::string_view("LZW\0", 4));
    std::ranges::copy(old_magic, save.begin());
    EXPECT_EQ(decompressSave(save), kText);
}

// A save without either magic is its own text, however short.
TEST(SaveFile, AnUncompressedSaveIsItsText) {
    EXPECT_EQ(decompressSave(bytesOf(kText)), kText);
    EXPECT_EQ(decompressSave(bytesOf("LZ")), "LZ");
    EXPECT_EQ(decompressSave({}), "");
}

// A stream cut short gives the start of the text.
TEST(SaveFile, AStreamCutShortGivesTheTextOfItsWholeCodes) {
    const std::vector<std::byte> save = compressSave(kText);
    const std::string head = decompressSave(std::span(save).first(save.size() / 2));
    EXPECT_FALSE(head.empty());
    EXPECT_TRUE(kText.starts_with(head));
}

} // namespace
} // namespace nocturne::core
