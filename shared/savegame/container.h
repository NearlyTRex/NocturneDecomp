#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace nocturne::savegame {

enum class EContainer : std::uint8_t {
    // "EFD\0" and the compressed text, as every original game reads.
    Original,
    // "NSAV" and the compressed text.
    Recreation,
};

// The file's bytes for a save's text.
std::string pack(std::string_view text, EContainer container);
// The text in a file's bytes, compressed behind any of the magics or as it is.
std::string unpack(std::string_view bytes);
// As unpack, stopping once there are this many characters: a save list needs only the head.
std::string unpackHead(std::string_view bytes, std::string::size_type most);
// Whether a file's bytes are a save in the recreation's format, compressed or not.
bool isRecreationSave(std::string_view bytes);

} // namespace nocturne::savegame
