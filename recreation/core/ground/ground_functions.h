#pragma once

#include "core/fwd.h"

#include <cstdint>
#include <string_view>

namespace nocturne::core {

// The ground's two letters in a footstep sound's name.
[[nodiscard]] std::string_view getGroundTypeCode(EGroundType type);
std::uint32_t getGroundTypeColor(EGroundType type);

} // namespace nocturne::core
