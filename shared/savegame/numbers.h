#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::savegame {

// The whole of the text, spaces around it aside, as a number; nothing when it isn't one.
std::optional<std::int64_t> parseWhole(std::string_view text);
std::optional<double> parseReal(std::string_view text);
// The fewest digits that read back as the same number.
std::string formatReal(double value);
// As the originals' "%f" writes it.
std::string formatFixed(double value);

} // namespace nocturne::savegame
