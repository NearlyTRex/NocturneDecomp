#include "savegame/container.h"

#include "savegame/lzw.h"
#include "savegame/recreationformat.h"

#include <limits>
#include <string>
#include <string_view>

namespace nocturne::savegame {
namespace {

constexpr std::string_view kOriginalMagic{"EFD\0", 4};
constexpr std::string_view kRecreationMagic = "NSAV";
// An older magic every original game reads; the text still starts after four bytes.
constexpr std::string_view kOldMagic = "LZW";
constexpr std::string_view::size_type kMagicSize = 4;

bool startsWith(std::string_view text, std::string_view start) {
    return text.substr(0, start.size()) == start;
}

} // namespace

std::string pack(std::string_view text, EContainer container) {
    std::string bytes(container == EContainer::Recreation ? kRecreationMagic : kOriginalMagic);
    bytes += compress(text);
    return bytes;
}

std::string unpack(std::string_view bytes) {
    return unpackHead(bytes, std::numeric_limits<std::string::size_type>::max());
}

std::string unpackHead(std::string_view bytes, std::string::size_type most) {
    const bool compressed = bytes.size() >= kMagicSize &&
                            (startsWith(bytes, kOriginalMagic) ||
                             startsWith(bytes, kRecreationMagic) || startsWith(bytes, kOldMagic));
    return compressed ? decompress(bytes.substr(kMagicSize), most)
                      : std::string(bytes.substr(0, most));
}

bool isRecreationSave(std::string_view bytes) {
    return startsWith(bytes, kRecreationMagic) || startsWith(bytes, kRecreationTextStart);
}

} // namespace nocturne::savegame
