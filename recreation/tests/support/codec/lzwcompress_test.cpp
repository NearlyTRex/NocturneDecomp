#include "support/codec/lzwcompress.h"
#include "support/codec/lzwdecompress.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::support {
namespace {

using ::testing::ElementsAre;
using ::testing::ElementsAreArray;
using ::testing::IsEmpty;

// The streams the original's compressor wrote, which lzwdecompress_test decodes. The first fills
// a table of six codes, which starts again.
constexpr std::uint8_t kRepeatValues[] = {0, 1, 0, 1, 0, 1, 0, 1, 2, 3, 3, 3, 3, 0, 1, 2};
constexpr std::byte kRepeats[] = {std::byte{0x38}, std::byte{0x94}, std::byte{0xdf},
                                  std::byte{0x30}};
constexpr std::byte kZeroRun[] = {std::byte{0x00}, std::byte{0xf0}, std::byte{0xfe},
                                  std::byte{0xfd}, std::byte{0xfb}, std::byte{0x7f},
                                  std::byte{0xff}, std::byte{0xfb}, std::byte{0xdf},
                                  std::byte{0x7f}, std::byte{0xff}, std::byte{0x57}};
constexpr std::size_t kZeroRunLength = 130;
constexpr int kSixCodes = 6;
constexpr int kTwoBits = 2;
constexpr int kRoom = 300;
constexpr int kFogBits = 6;
// What the saves are compressed with.
constexpr int kSaveRoom = 0x8000;
constexpr int kByteBits = 8;

TEST(CLZWCompress, WritesWhatTheOriginalWrote) {
    CLZWCompress compress(kSixCodes, kTwoBits);
    compress.init();
    std::vector<std::byte> output;
    compress.processBuffer(std::as_bytes(std::span(kRepeatValues)), output);
    compress.finalize(output);
    EXPECT_THAT(output, ElementsAreArray(kRepeats));
}

TEST(CLZWCompress, SixBitValuesAsTheFogsAre) {
    CLZWCompress compress(kRoom, kFogBits);
    compress.init();
    const std::vector<std::byte> zeros(kZeroRunLength);
    std::vector<std::byte> output;
    compress.processBuffer(zeros, output);
    compress.finalize(output);
    EXPECT_THAT(output, ElementsAreArray(kZeroRun));
}

TEST(CLZWCompress, OnlyTheValuesBitsAreKept) {
    CLZWCompress compress(kSixCodes, kTwoBits);
    compress.init();
    constexpr std::byte kHighValue[] = {std::byte{0b111}};
    std::vector<std::byte> output;
    compress.processBuffer(kHighValue, output);
    compress.finalize(output);
    EXPECT_THAT(output, ElementsAre(std::byte{0b11}));
}

TEST(CLZWCompress, NothingWritesNothing) {
    CLZWCompress compress(kSixCodes, kTwoBits);
    compress.init();
    std::vector<std::byte> output;
    compress.finalize(output);
    EXPECT_THAT(output, IsEmpty());
}

TEST(CLZWCompress, TheDecompressorReadsItBack) {
    constexpr std::string_view kText = "// .NOC file version\n9\n// .NOC file version\n9\n";
    const std::vector<std::uint8_t> values(kText.begin(), kText.end());
    CLZWCompress compress(kSaveRoom, kByteBits);
    compress.init();
    std::vector<std::byte> stream;
    compress.processBuffer(std::as_bytes(std::span(values)), stream);
    compress.finalize(stream);
    EXPECT_LT(stream.size(), kText.size());
    CLZWDecompress decompress(kSaveRoom, kByteBits);
    decompress.init();
    std::vector<std::uint8_t> output;
    decompress.processBuffer(stream, output);
    EXPECT_THAT(output, ElementsAreArray(values));
}

} // namespace
} // namespace nocturne::support
