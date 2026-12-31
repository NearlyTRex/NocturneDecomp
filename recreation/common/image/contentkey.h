#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace nocturne::common {

// A 64-bit key for data from its contents, so equal data shares a key and changed data has
// another. Data in parts takes the key so far as the seed for the next part.
[[nodiscard]] std::uint64_t getContentKey(std::span<const std::byte> data, std::uint64_t seed = 0);

template <typename T, std::size_t kExtent>
[[nodiscard]] std::uint64_t getContentKey(std::span<T, kExtent> data, std::uint64_t seed = 0) {
    static_assert(std::has_unique_object_representations_v<T>);
    return getContentKey(std::span<const std::byte>(std::as_bytes(data)), seed);
}

} // namespace nocturne::common
