#pragma once

#include <string>
#include <string_view>

namespace nocturne::savegame {

// The original games' LZW over bytes, bit for bit as CLZWCompress(0x8000, 8) writes it. It is
// described in research/30-save_games/container.md.
std::string compress(std::string_view text);
// The text of every whole code, stopping once there are this many characters.
std::string decompress(std::string_view stream, std::string::size_type most);

} // namespace nocturne::savegame
