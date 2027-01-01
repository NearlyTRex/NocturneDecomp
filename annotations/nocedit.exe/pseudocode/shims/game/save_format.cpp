// =============================================================================
// SAVE FORMAT — implementation
// =============================================================================
//
// See save_format.h.

#include "game/save_format.h"

#include "nocturne.h"
#include "savegame/container.h"
#include "savegame/export.h"
#include "savegame/originalformat.h"
#include "savegame/recreationformat.h"
#include "savegame/save.h"
#include "shim_config.h"
#include "watcom/stream_compat.h"

#if !NOCTURNE_AUTHENTIC_SAVE_FORMAT
#include "core/version.h"
#endif

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>

namespace {

namespace fs = std::filesystem;
namespace savegame = nocturne::savegame;

const char *const kOwnExtension = ".nsav";

fs::path on_disk(const std::string &path, WatcomPathUse use) {
    return fs::path(watcom_resolve_fs_path(path.c_str(), use));
}

// False when the file can't be opened.
bool read_file(const std::string &path, std::string &bytes) {
    std::ifstream file;
    watcom_stream_open(file, path.c_str(), std::ios::in | std::ios::binary);
    if (file.fail())
        return false;
    bytes.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    return true;
}

// Leaves no part of a file that wouldn't write.
bool write_file(const std::string &path, const std::string &bytes) {
    std::ofstream file;
    watcom_stream_open(file, path.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
    if (file.fail())
        return false;
    file.write(bytes.data(), (std::streamsize)bytes.size());
    file.close();
    if (!file.fail())
        return true;
    std::error_code error;
    fs::remove(on_disk(path, WatcomPathUse::Write), error);
    return false;
}

// Where the extension of the path's last part starts: its end without one.
std::string::size_type extension_at(const std::string &path) {
    const std::string::size_type dot = path.rfind('.');
    const std::string::size_type folder = path.find_last_of("\\/");
    if (dot == std::string::npos || (folder != std::string::npos && dot < folder))
        return path.size();
    return dot;
}

// The path with another extension, in capitals where its own starts with one.
std::string with_extension(const std::string &path, const std::string &extension) {
    const std::string::size_type at = extension_at(path);
    const bool capitals = at + 1 < path.size() && path[at + 1] >= 'A' && path[at + 1] <= 'Z';
    std::string renamed = path.substr(0, at) + extension;
    // Past the dot, an extension here is all lower-case letters.
    for (std::string::size_type i = at + 1; capitals && i < renamed.size(); i++)
        renamed[i] = (char)(renamed[i] - 'a' + 'A');
    return renamed;
}

} // namespace

#if !NOCTURNE_AUTHENTIC_SAVE_FORMAT

namespace {

// What saveGame and loadGame keep the shipped text in.
const char *const kTemporaryName = "$$SAVE$$.TMP";
// The shared library's name for this game, and the recreation's package's.
const char *const kGame = "nocturne";

std::string in_save(const std::string &filename) {
    return "save\\" + filename;
}

// When the file was written; false when it isn't there.
bool written_at(const std::string &path, fs::file_time_type &time) {
    std::error_code error;
    time = fs::last_write_time(on_disk(path, WatcomPathUse::Read), error);
    return !error;
}

// A .nsav's shipped text, its blocks after it, put in the temporary file.
// Returns why not, or nothing.
std::string write_shipped_text(const std::string &bytes) {
    const savegame::SReadResult read = savegame::readRecreationText(savegame::unpack(bytes));
    if (!read.save)
        return read.error;
    if (read.save->game != kGame)
        return "it is a save of " + read.save->game;
    const std::string text =
        savegame::writeTextWithBlocks(*read.save, *savegame::findOriginalLayout(kGame));
    return write_file(in_save(kTemporaryName), text) ? std::string()
                                                     : std::string("can't write ") + kTemporaryName;
}

} // namespace

extern "C" int nocturne_save_format_write(char *filename, int filename_size) {
    std::string text;
    if (!read_file(in_save(kTemporaryName), text))
        return 0;
    savegame::SReadResult read = savegame::readOriginalText(text, kGame);
    if (!read.save)
        return 0;
    read.save->game = kGame;
    read.save->packages = {kGame};
    read.save->writer = std::string("nocedit ") + nocturne_version_short();
    const std::string name = with_extension(filename, kOwnExtension);
    if ((int)name.size() >= filename_size)
        return 0;
    if (!write_file(in_save(name), savegame::pack(savegame::writeRecreationText(*read.save),
                                                  savegame::EContainer::Recreation))) {
        return 0;
    }
    std::memcpy(filename, name.c_str(), name.size() + 1);
    return 1;
}

extern "C" _FILE *nocturne_save_format_open(_FILE *file, const char *filename) {
    std::string bytes;
    std::string error = "it isn't there";
    if (file != nullptr) {
        if (!read_file(in_save(filename), bytes) || !savegame::isRecreationSave(bytes))
            return file;
        shape_memdbg_cpp_closeFile_FUN_0050f9b0(file, (char *)"save_format.cpp", __LINE__);
        error = write_shipped_text(bytes);
    }
    if (!error.empty()) {
        shape_edittool_cpp_CEditorTools_showError_FUN_0049e740(
            g_CEditorToolsPtr, (char *)"Can't load saved game %s: %s", filename, error.c_str());
        return nullptr;
    }
    return engine_dosio_cpp_getFile_FUN_00481a50((char *)"save", (char *)kTemporaryName,
                                                 (char *)"rt");
}

extern "C" void nocturne_save_format_known_extension(char *extension) {
    if (nocturne_save_format_is_own(extension) != 0)
        std::memcpy(extension, ".noc", sizeof(".noc"));
}

extern "C" char *nocturne_save_format_newest(char *filename) {
    static std::string own_name;
    own_name = with_extension(filename, kOwnExtension);
    fs::file_time_type own;
    fs::file_time_type shipped;
    if (!written_at(in_save(own_name), own))
        return filename;
    return written_at(in_save(filename), shipped) && own < shipped ? filename : &own_name[0];
}

#else

extern "C" int nocturne_save_format_write(char *, int) {
    return 0;
}
extern "C" _FILE *nocturne_save_format_open(_FILE *file, const char *) {
    return file;
}
extern "C" void nocturne_save_format_known_extension(char *) {}
extern "C" char *nocturne_save_format_newest(char *filename) {
    return filename;
}

#endif // !NOCTURNE_AUTHENTIC_SAVE_FORMAT

extern "C" int nocturne_save_format_is_own(const char *filename) {
    const std::string::size_type at = extension_at(filename);
    return _stricmp((char *)filename + at, (char *)kOwnExtension) == 0 ? 1 : 0;
}

extern "C" int nocturne_save_format_export(const char *path, char *message, int message_size) {
    const size_t size = (size_t)message_size;
    std::string bytes;
    if (!read_file(path, bytes)) {
        std::snprintf(message, size, "Can't open %s", path);
        return 0;
    }
    const savegame::SExport made = savegame::exportToOriginal(bytes);
    if (!made.error.empty()) {
        std::snprintf(message, size, "Can't export %s: %s", path, made.error.c_str());
        return 0;
    }
    const std::string exported = with_extension(path, "." + std::string(made.extension));
    std::error_code error;
    if (fs::exists(on_disk(exported, WatcomPathUse::Read), error)) {
        std::snprintf(message, size, "%s is there already", exported.c_str());
        return 0;
    }
    if (!write_file(exported, made.bytes)) {
        std::snprintf(message, size, "Can't write %s", exported.c_str());
        return 0;
    }
    const fs::file_time_type time = fs::last_write_time(on_disk(path, WatcomPathUse::Read), error);
    fs::last_write_time(on_disk(exported, WatcomPathUse::Write), time, error);
    std::snprintf(message, size, "Exported to %s", exported.c_str());
    return 1;
}

extern "C" int nocturne_save_format_export_option(int argc, char **argv) {
    static const char kOption[] = "--export-save";
    const size_t length = sizeof(kOption) - 1;
    for (int i = 1; i < argc; i++) {
        if (argv[i] == nullptr || std::strncmp(argv[i], kOption, length) != 0)
            continue;
        const char *path;
        if (argv[i][length] == '=')
            path = argv[i] + length + 1;
        else if (argv[i][length] == '\0')
            path = (i + 1 < argc) ? argv[i + 1] : "";
        else
            continue;
        if (*path == '\0') {
            std::fprintf(stderr, "%s needs a save's path\n", kOption);
            return 1;
        }
        char message[1024];
        const int exported = nocturne_save_format_export(path, message, (int)sizeof(message));
        std::fprintf(stderr, "%s\n", message);
        return exported != 0 ? 0 : 1;
    }
    return -1;
}
