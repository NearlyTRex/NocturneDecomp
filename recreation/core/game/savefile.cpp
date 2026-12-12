#include "core/game/savefile.h"

#include "support/codec/lzwcompress.h"
#include "support/codec/lzwdecompress.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

// What a compressed save starts with, its terminator and all, and the older magic loadGame still
// reads; the stream starts after the four bytes either way.
constexpr std::string_view kCompressedMagic{"EFD\0", 4};
constexpr std::string_view kOldCompressedMagic = "LZW";
constexpr std::size_t kMagicSize = 4;
// The compression's dictionary, and the bits of each value.
constexpr int kDictionarySize = 0x8000;
constexpr int kValueBits = 8;

std::string toText(std::span<const std::byte> bytes) {
    std::string text(bytes.size(), '\0');
    std::ranges::transform(bytes, text.begin(),
                           [](std::byte byte) { return static_cast<char>(byte); });
    return text;
}

} // namespace

std::vector<std::byte> compressSave(std::string_view text) {
    const std::span<const std::byte> magic = std::as_bytes(std::span(kCompressedMagic));
    std::vector<std::byte> bytes(magic.begin(), magic.end());
    support::CLZWCompress compress(kDictionarySize, kValueBits);
    compress.init();
    compress.processBuffer(std::as_bytes(std::span(text)), bytes);
    compress.finalize(bytes);
    return bytes;
}

std::string decompressSave(std::span<const std::byte> bytes) {
    if (bytes.size() < kMagicSize) {
        return toText(bytes);
    }
    const std::string magic = toText(bytes.first(kMagicSize));
    if (magic != kCompressedMagic && !magic.starts_with(kOldCompressedMagic)) {
        return toText(bytes);
    }
    support::CLZWDecompress decompress(kDictionarySize, kValueBits);
    decompress.init();
    std::vector<std::uint8_t> text;
    decompress.processBuffer(bytes.subspan(kMagicSize), text);
    return {text.begin(), text.end()};
}

} // namespace nocturne::core
