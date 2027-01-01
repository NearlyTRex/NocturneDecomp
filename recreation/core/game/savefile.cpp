#include "core/game/savefile.h"

#include "common/text/ascii.h"
#include "common/text/path.h"
#include "savegame/container.h"
#include "savegame/export.h"
#include "savegame/originalformat.h"
#include "savegame/recreationformat.h"
#include "savegame/save.h"

#include <algorithm>
#include <expected>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

// The engine's own text: Nocturne's sections, with all of each camera's state.
std::string writeEngineText(const savegame::SSave &save) {
    return savegame::writeTextWithBlocks(save, {.game = save.game,
                                                .save_version = 9,
                                                .set_state_version = 3,
                                                .field_notes_version = 0,
                                                .extension = "noc"});
}

// Whether an original save has sections only the Blair Witch games wrote, which the engine doesn't
// read. One with BW3's longer stats has the field notes too.
bool hasBlairWitchSections(const savegame::SSave &save) {
    return save.field_notes.has_value();
}

} // namespace

bool isSaveFilename(std::string_view filename) {
    return std::ranges::any_of(kSaveExtensions, [filename](std::string_view extension) {
        return common::equalsIgnoringAsciiCase(common::pathExtension(filename), extension);
    });
}

std::optional<std::string> packSave(std::string_view text, const SSaveOrigin &origin) {
    savegame::SReadResult read = savegame::readOriginalText(text, origin.game);
    if (!read.save) {
        return std::nullopt;
    }
    read.save->game = origin.game;
    read.save->packages = origin.packages;
    read.save->writer = origin.writer;
    return savegame::pack(savegame::writeRecreationText(*read.save),
                          savegame::EContainer::Recreation);
}

// An original save the engine reads as it is goes to it untouched. The field notes and BW3's longer
// stats go no further than here (deferred at CGame::loadGame).
std::expected<std::string, std::string> unpackSave(std::string_view bytes, std::string_view game) {
    std::string text = savegame::unpack(bytes);
    if (!savegame::isRecreationSave(bytes)) {
        const savegame::SReadResult original = savegame::readOriginalText(text, game);
        return original.save && hasBlairWitchSections(*original.save)
                   ? writeEngineText(*original.save)
                   : std::move(text);
    }
    const savegame::SReadResult read = savegame::readRecreationText(text);
    if (!read.save) {
        return std::unexpected(read.error);
    }
    return writeEngineText(*read.save);
}

std::expected<SExportedSave, std::string> exportSave(std::string_view path,
                                                     std::string_view bytes) {
    savegame::SExport exported = savegame::exportToOriginal(bytes);
    if (!exported.error.empty()) {
        return std::unexpected(std::move(exported.error));
    }
    path.remove_suffix(common::pathExtension(path).size());
    return SExportedSave{.path =
                             std::format("{}.{}", path, common::toUpperAscii(exported.extension)),
                         .bytes = std::move(exported.bytes)};
}

} // namespace nocturne::core
