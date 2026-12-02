#pragma once

#include <string>

namespace nocturne::core {

// A play time in seconds as the act's stats show it: hours:minutes:seconds.hundredths, each part
// chopped to a whole and given two digits at least.
[[nodiscard]] std::string formatActTime(float seconds);

} // namespace nocturne::core
