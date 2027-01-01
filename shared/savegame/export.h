#pragma once

#include <string>
#include <string_view>

namespace nocturne::savegame {

// A save as its original game's own file, or why there is none.
struct SExport {
    std::string bytes;
    // The game's, without its dot.
    std::string_view extension;
    // Empty for an export made.
    std::string error;
};

// A file in the recreation's format, in that of the game it says it is of.
SExport exportToOriginal(std::string_view bytes);

} // namespace nocturne::savegame
