#include "common/image/contentkey.h"

#include <xxhash.h>

namespace nocturne::common {

std::uint64_t getContentKey(std::span<const std::byte> data, std::uint64_t seed) {
    return XXH3_64bits_withSeed(data.data(), data.size(), seed);
}

} // namespace nocturne::common
