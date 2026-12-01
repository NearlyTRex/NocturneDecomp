#pragma once

#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// Where the saves are, and what they end in.
inline constexpr std::string_view kSaveDirectory = "save";
inline constexpr std::string_view kSaveExtension = ".noc";

// A save as saveGame writes it: the magic, then the text compressed.
[[nodiscard]] std::vector<std::byte> compressSave(std::string_view text);
// A save's text: decompressed after either magic, as it is otherwise. A stream cut short gives
// the text of its whole codes.
[[nodiscard]] std::string decompressSave(std::span<const std::byte> bytes);

} // namespace nocturne::core
