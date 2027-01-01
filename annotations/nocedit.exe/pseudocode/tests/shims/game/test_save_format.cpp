// =============================================================================
// SAVE FORMAT — saves in the recreation's format, and out of it again
// =============================================================================
//
// Real files under save\ in a directory of the test's own, opened through the
// Watcom runtime.

#include "game/save_format.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "savegame/container.h"
#include "savegame/originalformat.h"
#include "savegame/recreationformat.h"
#include "savegame/save.h"
#include "savegame/testing/testsaves.h"

#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>

CEditorTools *g_CEditorToolsPtr = nullptr;

namespace {

namespace fs = std::filesystem;
namespace savegame = nocturne::savegame;

const char *const kTemporary = "save/$$SAVE$$.TMP";

std::vector<std::string> s_errors;

// An empty save\ under a directory of the test's own.
void in_a_game_directory() {
    std::error_code ec;
    const fs::path dir = fs::temp_directory_path(ec) / "nocturne_save_format_test";
    // Windows won't remove the directory the test before this one is still in.
    fs::current_path(dir.parent_path(), ec);
    fs::remove_all(dir, ec);
    fs::create_directories(dir / "save", ec);
    fs::current_path(dir, ec);
    s_errors.clear();
}

void put(const std::string &path, const std::string &bytes) {
    std::ofstream(path, std::ios::binary) << bytes;
}

std::string got(const std::string &path) {
    std::ifstream file(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

// The save the texts of testsaves.h are of, as a file of `game`'s in the
// recreation's format.
std::string own_file(const std::string &game) {
    savegame::SSave save = savegame::test::everything();
    save.game = game;
    return savegame::pack(savegame::writeRecreationText(save), savegame::EContainer::Recreation);
}

// The time `seconds` after the other file's.
void date(const std::string &path, const std::string &other, int seconds) {
    fs::last_write_time(path, fs::last_write_time(other) + std::chrono::seconds(seconds));
}

int run_option(std::vector<std::string> args) {
    std::vector<char *> argv;
    for (std::string &arg : args)
        argv.push_back(&arg[0]);
    argv.push_back(nullptr);
    // A null among them, as a launcher may leave, is passed over.
    return nocturne_save_format_export_option((int)argv.size(), argv.data());
}

} // namespace

_FILE *__cdecl engine_dosio_cpp_getFile_FUN_00481a50(char *directory, char *filename, char *mode) {
    return _fopen((char *)(std::string(directory) + "\\" + filename).c_str(), mode);
}

int __cdecl shape_memdbg_cpp_closeFile_FUN_0050f9b0(_FILE *file, char *, int) {
    return _fclose(file);
}

void __cdecl shape_edittool_cpp_CEditorTools_showError_FUN_0049e740(CEditorTools *, char *format,
                                                                    ...) {
    char text[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    s_errors.push_back(text);
}

// The shipped text becomes a .nsav under the save's name, which then is the
// save's; the .noc there is left as it was.
NOCTURNE_TEST(a_save_is_written_beside_the_shipped_one) {
    in_a_game_directory();
    put(kTemporary, savegame::test::nocturneText() + std::string(savegame::test::kBlocks));
    put("save/SLOT01.NOC", "old");
    char name[32] = "SLOT01.NOC";
    CHECK_EQ(nocturne_save_format_write(name, sizeof(name)), 1);
    CHECK_EQ(std::string(name), std::string("SLOT01.NSAV"));
    CHECK_EQ(got("save/SLOT01.NOC"), std::string("old"));
    const savegame::SReadResult read =
        savegame::readRecreationText(savegame::unpack(got("save/SLOT01.NSAV")));
    CHECK_EQ(read.error, std::string());
    CHECK(read.save.has_value());
    if (read.save) {
        CHECK_EQ(read.save->game, std::string("nocturne"));
        CHECK(read.save->packages == std::vector<std::string>({"nocturne"}));
        CHECK_EQ(read.save->writer.rfind("nocedit ", 0), (size_t)0);
    }

    // A name typed without an extension, or in lower case, keeps its case.
    char plain[32] = "mine";
    CHECK_EQ(nocturne_save_format_write(plain, sizeof(plain)), 1);
    CHECK_EQ(std::string(plain), std::string("mine.nsav"));
}

// When it can't be written the name stays, for the shipped format to take.
NOCTURNE_TEST(a_save_that_wont_convert_is_left_to_the_shipped_format) {
    in_a_game_directory();
    char name[11] = "SLOT01.NOC";
    CHECK_EQ(nocturne_save_format_write(name, 32), 0); // no temporary file
    put(kTemporary, "not a save");
    CHECK_EQ(nocturne_save_format_write(name, 32), 0);
    put(kTemporary, savegame::test::nocturneText());
    CHECK_EQ(nocturne_save_format_write(name, sizeof(name)), 0); // no room for the name
    fs::create_directories("save/SLOT01.NSAV/full");
    CHECK_EQ(nocturne_save_format_write(name, 32), 0); // no such file to open
    CHECK_EQ(std::string(name), std::string("SLOT01.NOC"));

    // A disk that fills leaves no part of the save behind.
    std::error_code ec;
    if (fs::exists("/dev/full", ec)) {
        fs::create_symlink("/dev/full", "save/FULL.NSAV", ec);
        char full[32] = "FULL.NOC";
        CHECK_EQ(nocturne_save_format_write(full, sizeof(full)), 0);
        CHECK(!fs::is_symlink("save/FULL.NSAV"));
    }
}

// What is loaded from a .nsav is the text that was saved.
NOCTURNE_TEST(a_save_opens_as_the_shipped_text) {
    in_a_game_directory();
    const std::string text = savegame::test::nocturneText() + std::string(savegame::test::kBlocks);
    put(kTemporary, text);
    char name[32] = "SLOT01.NOC";
    nocturne_save_format_write(name, sizeof(name));
    fs::remove(kTemporary);
    _FILE *file =
        nocturne_save_format_open(_fopen((char *)"save\\SLOT01.NSAV", (char *)"rt"), name);
    CHECK(file != nullptr);
    if (file != nullptr) {
        char line[64] = "";
        _fgets(line, sizeof(line), file);
        CHECK_EQ(std::string(line), std::string("// .NOC file version\n"));
        _fclose(file);
    }
    CHECK_EQ(got(kTemporary), text);
    CHECK(s_errors.empty());
}

// A shipped save, compressed or not, is the caller's to read.
NOCTURNE_TEST(a_shipped_save_is_left_open) {
    in_a_game_directory();
    put("save/OLD.NOC", savegame::test::nocturneText());
    _FILE *file = _fopen((char *)"save\\OLD.NOC", (char *)"rt");
    CHECK(nocturne_save_format_open(file, "OLD.NOC") == file);
    CHECK(nocturne_save_format_open(file, "GONE.NOC") == file);
    _fclose(file);
    CHECK(s_errors.empty());
}

// One that can't be loaded says why and hands nothing back.
NOCTURNE_TEST(a_save_that_cant_be_loaded_says_why) {
    in_a_game_directory();
    CHECK(nocturne_save_format_open(nullptr, "GONE.NSAV") == nullptr);
    put("save/BAD.NSAV", "nsav 1\nnonsense");
    CHECK(nocturne_save_format_open(_fopen((char *)"save\\BAD.NSAV", (char *)"rt"), "BAD.NSAV") ==
          nullptr);
    put("save/BW.NSAV", own_file("blairwitch1"));
    CHECK(nocturne_save_format_open(_fopen((char *)"save\\BW.NSAV", (char *)"rt"), "BW.NSAV") ==
          nullptr);
    put("save/GOOD.NSAV", own_file("nocturne"));
    fs::create_directories(std::string(kTemporary) + "/full");
    CHECK(nocturne_save_format_open(_fopen((char *)"save\\GOOD.NSAV", (char *)"rt"), "GOOD.NSAV") ==
          nullptr);
    CHECK_EQ(s_errors.size(), (size_t)4);
    if (s_errors.size() == 4) {
        CHECK_EQ(s_errors[0], std::string("Can't load saved game GONE.NSAV: it isn't there"));
        CHECK_EQ(s_errors[1].rfind("Can't load saved game BAD.NSAV: ", 0), (size_t)0);
        CHECK_EQ(s_errors[2],
                 std::string("Can't load saved game BW.NSAV: it is a save of blairwitch1"));
        CHECK_EQ(s_errors[3],
                 std::string("Can't load saved game GOOD.NSAV: can't write $$SAVE$$.TMP"));
    }
}

NOCTURNE_TEST(its_own_extension_is_known) {
    char own[8] = ".NSAV";
    nocturne_save_format_known_extension(own);
    CHECK_EQ(std::string(own), std::string(".noc"));
    char other[8] = ".txt";
    nocturne_save_format_known_extension(other);
    CHECK_EQ(std::string(other), std::string(".txt"));
    CHECK_EQ(nocturne_save_format_is_own("SLOT01.nsav"), 1);
    CHECK_EQ(nocturne_save_format_is_own("SLOT01.NOC"), 0);
    CHECK_EQ(nocturne_save_format_is_own("nsav"), 0);
    CHECK_EQ(nocturne_save_format_is_own("old.nsav\\SLOT01"), 0);
}

// Of a quick save in each format, the one written last, or the .nsav.
NOCTURNE_TEST(the_newest_of_the_two_formats_is_found) {
    in_a_game_directory();
    char quick[] = "quick.noc";
    CHECK(nocturne_save_format_newest(quick) == quick);
    put("save/quick.nsav", "new");
    CHECK_EQ(std::string(nocturne_save_format_newest(quick)), std::string("quick.nsav"));
    put("save/quick.noc", "old");
    date("save/quick.noc", "save/quick.nsav", 0);
    CHECK_EQ(std::string(nocturne_save_format_newest(quick)), std::string("quick.nsav"));
    date("save/quick.noc", "save/quick.nsav", 10);
    CHECK(nocturne_save_format_newest(quick) == quick);
    // An extension that has no case gives small letters.
    char numbered[] = "quick.1";
    CHECK_EQ(std::string(nocturne_save_format_newest(numbered)), std::string("quick.nsav"));
}

// An export is the original game's file, dated as the save is, and is never
// written over one that is there.
NOCTURNE_TEST(a_save_is_exported_beside_itself) {
    in_a_game_directory();
    put("save/SLOT01.NSAV", own_file("nocturne"));
    char message[128];
    CHECK_EQ(nocturne_save_format_export("save\\SLOT01.NSAV", message, sizeof(message)), 1);
    CHECK_EQ(std::string(message), std::string("Exported to save\\SLOT01.NOC"));
    const std::string exported = got("save/SLOT01.NOC");
    CHECK_EQ(exported.substr(0, 4), std::string("EFD\0", 4));
    CHECK_EQ(savegame::unpack(exported).rfind("// .NOC file version\r\n9\r\n", 0), (size_t)0);
    CHECK_EQ(savegame::unpack(exported).find("//-- BEGIN"), std::string::npos);
    CHECK(fs::last_write_time("save/SLOT01.NOC") == fs::last_write_time("save/SLOT01.NSAV"));

    put("save/SLOT01.NOC", "mine");
    CHECK_EQ(nocturne_save_format_export("save\\SLOT01.NSAV", message, sizeof(message)), 0);
    CHECK_EQ(std::string(message), std::string("save\\SLOT01.NOC is there already"));
    CHECK_EQ(got("save/SLOT01.NOC"), std::string("mine"));
}

NOCTURNE_TEST(what_cant_be_exported_says_why) {
    in_a_game_directory();
    char message[128];
    CHECK_EQ(nocturne_save_format_export("save\\GONE.NSAV", message, sizeof(message)), 0);
    CHECK_EQ(std::string(message), std::string("Can't open save\\GONE.NSAV"));
    put("save/OLD.NOC", savegame::test::nocturneText());
    CHECK_EQ(nocturne_save_format_export("save\\OLD.NOC", message, sizeof(message)), 0);
    CHECK_EQ(std::string(message),
             std::string("Can't export save\\OLD.NOC: it is an original game's save already"));
    put("save/SLOT01.NSAV", own_file("nocturne"));
    // A link into a folder that isn't there: no file, and none can be made.
    std::error_code ec;
    fs::create_symlink("gone/SLOT01.NOC", "save/SLOT01.NOC", ec);
    if (!ec) {
        CHECK_EQ(nocturne_save_format_export("save\\SLOT01.NSAV", message, sizeof(message)), 0);
        CHECK_EQ(std::string(message), std::string("Can't write save\\SLOT01.NOC"));
    }
}

// The option's answer is the process's: 0 for an export made, 1 for one not.
NOCTURNE_TEST(the_command_line_exports) {
    in_a_game_directory();
    CHECK_EQ(run_option({"nocturne"}), -1);
    CHECK_EQ(run_option({"nocturne", "--export-saves", "--data-dir=x"}), -1);
    CHECK_EQ(run_option({"nocturne", "--export-save="}), 1);
    CHECK_EQ(run_option({"nocturne", "--export-save=save/SLOT01.nsav"}), 1);
    put("save/SLOT01.nsav", own_file("nocturne"));
    CHECK_EQ(run_option({"nocturne", "--export-save=save/SLOT01.nsav"}), 0);
    CHECK(fs::exists("save/SLOT01.noc"));
    put("save/SLOT02.nsav", own_file("nocturne"));
    CHECK_EQ(run_option({"nocturne", "--export-save", "save/SLOT02.nsav"}), 0);
    std::string program = "nocturne";
    std::string option = "--export-save";
    char *argv[] = {&program[0], &option[0]};
    CHECK_EQ(nocturne_save_format_export_option(2, argv), 1);
}

NOCTURNE_TEST_MAIN()
