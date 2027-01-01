#include "savegame/container.h"
#include "savegame/lzw.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace {

using nocturne::savegame::compress;
using nocturne::savegame::decompress;
using nocturne::savegame::EContainer;
using nocturne::savegame::isRecreationSave;
using nocturne::savegame::pack;
using nocturne::savegame::unpack;
using nocturne::savegame::unpackHead;

constexpr std::string_view kText = "the same words, the same words, the same words again";

TEST(Lzw, TextComesBack) {
    const std::string stream = compress(kText);
    EXPECT_LT(stream.size(), kText.size());
    EXPECT_EQ(decompress(stream, std::string::npos), kText);
}

// As CLZWCompress writes them: single values take eight bits, highest first, packed from each
// byte's lowest, and nine once a 257th entry is there.
TEST(Lzw, TheFirstCodesAreTheOriginals) {
    EXPECT_EQ(compress(""), "");
    EXPECT_EQ(compress("a"), "\x86");
    EXPECT_EQ(compress("ab"), "\x86\x46");
}

TEST(Lzw, EveryByteAndAFullDictionaryComeBack) {
    // Enough that the dictionary fills and starts again more than once.
    constexpr std::size_t kLength = 200'000;
    // Bytes with no pattern to compress, the same on every run: a linear congruential generator's
    // high ones.
    std::uint32_t state = 1;
    std::string text;
    for (std::size_t index = 0; index < kLength; ++index) {
        state = (state * 1'664'525U) + 1'013'904'223U;
        text.push_back(static_cast<char>(state >> 24U));
    }
    text.append(kLength, 'a');
    EXPECT_EQ(decompress(compress(text), std::string::npos), text);
}

TEST(Lzw, AHeadStopsWhereItIsToldTo) {
    EXPECT_EQ(decompress(compress(kText), 20), kText.substr(0, 20));
    EXPECT_EQ(decompress(compress("aaaaaaaaaa"), 4), "aaaa");
}

TEST(Lzw, AStreamCutShortGivesItsWholeCodes) {
    const std::string stream = compress(kText);
    const std::string head = decompress(stream.substr(0, stream.size() / 2), std::string::npos);
    EXPECT_FALSE(head.empty());
    EXPECT_EQ(head, kText.substr(0, head.size()));
}

TEST(Container, EachMagicIsReadBack) {
    const std::string original = pack(kText, EContainer::Original);
    const std::string recreation = pack(kText, EContainer::Recreation);
    EXPECT_EQ(original.substr(0, 4), std::string_view("EFD\0", 4));
    EXPECT_EQ(recreation.substr(0, 4), "NSAV");
    EXPECT_EQ(unpack(original), kText);
    EXPECT_EQ(unpack(recreation), kText);
    EXPECT_EQ(unpack("LZW " + original.substr(4)), kText);
}

TEST(Container, TextWithNoMagicIsItself) {
    EXPECT_EQ(unpack(kText), kText);
    EXPECT_EQ(unpack("LZ"), "LZ");
    EXPECT_EQ(unpackHead(kText, 3), "the");
}

TEST(Container, TheRecreationsSavesAreKnown) {
    EXPECT_TRUE(isRecreationSave(pack(kText, EContainer::Recreation)));
    EXPECT_TRUE(isRecreationSave("nsav 1\n"));
    EXPECT_FALSE(isRecreationSave(pack(kText, EContainer::Original)));
    EXPECT_FALSE(isRecreationSave(""));
}

} // namespace
