#pragma once

#include "platform/fwd.h"

#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {

// What a command line that only exports a save did.
struct SExportRun {
    bool succeeded = false;
    std::string message;
};
// --export-save <path> (or =<path>) run: the save written beside itself as its original game's
// file, over nothing, and dated as the save is, so that the save lists go on showing the save.
// None without the option.
[[nodiscard]] std::optional<SExportRun> runExportOption(std::span<const std::string_view> args,
                                                        platform::IFileSystem &files);

} // namespace nocturne::core
