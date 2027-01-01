#include "core/game/saveexport.h"

#include "core/game/savefile.h"
#include "platform/filesystem.h"

#include <cstddef>
#include <expected>
#include <format>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

constexpr std::string_view kExportOption = "--export-save";

// The option's path; empty when it names none, and none without the option.
std::optional<std::string_view> findExportPath(std::span<const std::string_view> args) {
    for (std::size_t index = 0; index < args.size(); ++index) {
        std::string_view arg = args[index];
        if (!arg.starts_with(kExportOption)) {
            continue;
        }
        arg.remove_prefix(kExportOption.size());
        if (arg.empty()) {
            return index + 1 < args.size() ? args[index + 1] : std::string_view();
        }
        if (arg.starts_with('=')) {
            return arg.substr(1);
        }
    }
    return std::nullopt;
}

SExportRun fail(std::string message) {
    return {.succeeded = false, .message = std::move(message)};
}

// The save at path as its original game's file, not written yet; or why it can't be.
std::expected<SExportedSave, std::string> readExport(platform::IFileSystem &files,
                                                     std::string_view path) {
    const std::optional<std::string> bytes = files.readFile(path);
    if (!bytes) {
        return std::unexpected("it can't be opened");
    }
    return exportSave(path, *bytes);
}

} // namespace

std::optional<SExportRun> runExportOption(std::span<const std::string_view> args,
                                          platform::IFileSystem &files) {
    const std::optional<std::string_view> path = findExportPath(args);
    if (!path) {
        return std::nullopt;
    }
    if (path->empty()) {
        return fail(std::format("{} needs a save's path", kExportOption));
    }
    const std::expected<SExportedSave, std::string> exported = readExport(files, *path);
    if (!exported) {
        return fail(std::format("can't export {}: {}", *path, exported.error()));
    }
    if (files.getFileInfo(exported->path)) {
        return fail(std::format("can't export {}: {} is there already", *path, exported->path));
    }
    if (!files.writeFile(exported->path, exported->bytes)) {
        return fail(std::format("can't write {}", exported->path));
    }
    if (const std::optional<platform::SFileInfo> save = files.getFileInfo(*path)) {
        static_cast<void>(files.setModifiedTime(exported->path, save->modified));
    }
    return SExportRun{.succeeded = true,
                      .message = std::format("exported {} to {}", *path, exported->path)};
}

} // namespace nocturne::core
