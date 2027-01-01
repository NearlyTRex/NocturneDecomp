#pragma once

#include <stdexcept>

namespace nocturne::savegame {

// What the library's readers throw between themselves; the public functions return its text.
class CSaveError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

} // namespace nocturne::savegame
