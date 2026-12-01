#pragma once

#include "support/newmsg/newmsg.h"

#include <span>

namespace nocturne::support {

// translations/<game>/<region>/ at the repository root, compiled in, by game then region.
[[nodiscard]] std::span<const SMessageList> getMessageLists();

} // namespace nocturne::support
