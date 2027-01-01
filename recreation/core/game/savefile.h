#pragma once

#include <array>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// Where the saves are, and what the game's own end in.
inline constexpr std::string_view kSaveDirectory = "save";
inline constexpr std::string_view kSaveExtension = ".nsav";
// Every extension a save is listed by: the game's own first, then the original games'.
inline constexpr std::array<std::string_view, 3> kSaveExtensions{kSaveExtension, ".noc", ".sav"};

// Whether the name ends in one of those, in any case.
[[nodiscard]] bool isSaveFilename(std::string_view filename);

// What a save says of the game that wrote it.
struct SSaveOrigin {
    // One of the four original games' ids.
    std::string game;
    std::vector<std::string> packages;
    std::string writer;
};

// The engine's own text of a save, which is an original save's with a whole set state, as the file
// the recreation writes (the decomp's NOCTURNE_AUTHENTIC_SAVE_FORMAT). None for a text that isn't
// a save's.
[[nodiscard]] std::optional<std::string> packSave(std::string_view text, const SSaveOrigin &origin);
// The engine's own text of a save file, the recreation's or any original game's, or why there is
// none. The game is whose an original one is taken for where it doesn't say.
[[nodiscard]] std::expected<std::string, std::string> unpackSave(std::string_view bytes,
                                                                 std::string_view game);

// A save as its original game's own file.
struct SExportedSave {
    // The save's, with the game's extension in place of its own.
    std::string path;
    std::string bytes;
};
// One of the recreation's saves, which the file at path holds, as its original game reads it; or
// why it can't be.
[[nodiscard]] std::expected<SExportedSave, std::string> exportSave(std::string_view path,
                                                                   std::string_view bytes);

} // namespace nocturne::core
