#include "core/game/saveexport.h"
#include "core/game/savefile.h"
#include "savegame/testing/testsaves.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/platform/memoryfilesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;
using ::testing::StartsWith;

// A disk holding one of the recreation's saves, and the command line's export of it.
class CSaveExportTest : public ::testing::Test {
protected:
    CSaveExportTest() {
        files_.givenFile(
            kSave, common::required(
                       packSave(savegame::test::nocturneText(),
                                {.game = "nocturne", .packages = {}, .writer = "recreation 1"}),
                       "a save packed"));
    }

    std::optional<SExportRun> run(std::initializer_list<std::string_view> args) {
        return runExportOption(std::vector(args), files_.host_);
    }

    void expectFailure(std::initializer_list<std::string_view> args, std::string_view message) {
        const std::optional<SExportRun> ran = run(args);
        ASSERT_TRUE(ran.has_value());
        EXPECT_FALSE(ran->succeeded);
        EXPECT_EQ(ran->message, message);
    }

    static constexpr const char *kSave = "save/SLOT01.NSAV";
    platform::CMemoryFileSystem files_;
};

TEST_F(CSaveExportTest, WithoutTheOptionNothingIsExported) {
    EXPECT_FALSE(run({}).has_value());
    EXPECT_FALSE(run({"--data-dir", "games", "--export-saves=x"}).has_value());
}

// The export is dated as the save, so the save stays the one listed.
TEST_F(CSaveExportTest, TheSaveIsWrittenBesideItselfAsItsGamesFile) {
    EXPECT_CALL(files_.host_, setModifiedTime(std::string_view("save/SLOT01.NOC"), _))
        .WillOnce(Return(true));
    const std::optional<SExportRun> ran = run({"--data-dir=games", "--export-save", kSave});
    ASSERT_TRUE(ran.has_value());
    EXPECT_TRUE(ran->succeeded);
    EXPECT_EQ(ran->message, "exported save/SLOT01.NSAV to save/SLOT01.NOC");
    EXPECT_THAT(files_.contents("save/SLOT01.NOC").value_or(""),
                StartsWith(std::string("EFD\0", 4)));
}

TEST_F(CSaveExportTest, ThePathMayFollowAnEqualsSign) {
    const std::optional<SExportRun> ran = run({"--export-save=save/SLOT01.NSAV"});
    ASSERT_TRUE(ran.has_value());
    EXPECT_TRUE(ran->succeeded);
}

TEST_F(CSaveExportTest, WhatCantBeExportedSaysWhy) {
    expectFailure({"--export-save"}, "--export-save needs a save's path");
    expectFailure({"--export-save="}, "--export-save needs a save's path");
    expectFailure({"--export-save", "gone.nsav"}, "can't export gone.nsav: it can't be opened");
    files_.givenFile("old.noc", savegame::test::nocturneText());
    expectFailure({"--export-save", "old.noc"},
                  "can't export old.noc: it is an original game's save already");
}

TEST_F(CSaveExportTest, AFileAlreadyThereIsLeft) {
    files_.givenFile("save/SLOT01.NOC", "mine");
    expectFailure({"--export-save", kSave},
                  "can't export save/SLOT01.NSAV: save/SLOT01.NOC is there already");
    EXPECT_EQ(files_.contents("save/SLOT01.NOC"), "mine");
}

TEST_F(CSaveExportTest, AFileThatWontWriteSaysSo) {
    ON_CALL(files_.host_, writeFile).WillByDefault(Return(false));
    expectFailure({"--export-save", kSave}, "can't write save/SLOT01.NOC");
}

// Gone once it was read, its time can't be given to the export, which stands.
TEST_F(CSaveExportTest, AnExportWithoutItsSavesTimeStands) {
    ON_CALL(files_.host_, getFileInfo).WillByDefault(Return(std::nullopt));
    EXPECT_CALL(files_.host_, setModifiedTime(_, _)).Times(0);
    const std::optional<SExportRun> ran = run({"--export-save", kSave});
    ASSERT_TRUE(ran.has_value());
    EXPECT_TRUE(ran->succeeded);
}

} // namespace
} // namespace nocturne::core
