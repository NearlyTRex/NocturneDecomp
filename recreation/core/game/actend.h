#pragma once

#include <cstdint>

namespace nocturne::core {

// How the script ended the act, if it did: finishedAct's stats or rollCredits' credits.
enum class EActEnd : std::uint8_t {
    None,
    Finished,
    Credits,
};

} // namespace nocturne::core
