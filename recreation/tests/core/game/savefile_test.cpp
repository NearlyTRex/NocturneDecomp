#include "core/game/savefile.h"
#include "savegame/container.h"
#include "savegame/originalformat.h"
#include "savegame/recreationformat.h"
#include "savegame/save.h"
#include "savegame/testing/testsaves.h"
#include "tests/mocks/common/required.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <expected>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using savegame::EContainer;
using savegame::test::blairWitch1Text;
using savegame::test::blairWitch3Text;
using savegame::test::nocturneText;
using ::testing::ElementsAre;
using ::testing::HasSubstr;
using ::testing::Not;
using ::testing::StartsWith;

constexpr std::string_view kSetState = "// Set state version\n";

// A Nocturne save's text packed as the recreation's file, as written with the game given.
std::string packed(const std::string &game = "nocturne") {
    return common::required(
        packSave(nocturneText(),
                 {.game = game, .packages = {"nocturne", "mod"}, .writer = "recreation 1"}),
        "a save packed");
}

TEST(SaveFile, ASaveFileIsOneOfThreeExtensionsInAnyCase) {
    EXPECT_TRUE(isSaveFilename("SLOT01.NSAV"));
    EXPECT_TRUE(isSaveFilename("slot01.noc"));
    EXPECT_TRUE(isSaveFilename("slot01.Sav"));
    EXPECT_FALSE(isSaveFilename("castle1.msn"));
    EXPECT_FALSE(isSaveFilename(""));
}

TEST(SaveFile, ASaveSaysWhatWroteIt) {
    const std::string file = packed("blairwitch1");
    ASSERT_TRUE(savegame::isRecreationSave(file));
    const savegame::SReadResult read = savegame::readRecreationText(savegame::unpack(file));
    ASSERT_TRUE(read.save.has_value()) << read.error;
    EXPECT_EQ(read.save->game, "blairwitch1");
    EXPECT_THAT(read.save->packages, ElementsAre("nocturne", "mod"));
    EXPECT_EQ(read.save->writer, "recreation 1");
}

TEST(SaveFile, WhatIsNotASavesTextIsNotPacked) {
    EXPECT_EQ(packSave("nothing", {.game = "nocturne", .packages = {}, .writer = {}}),
              std::nullopt);
}

// What the engine reads is what it wrote, but for the set state's lists.
TEST(SaveFile, ASaveIsUnpackedAsTheEnginesText) {
    const std::expected<std::string, std::string> text = unpackSave(packed(), "nocturne");
    ASSERT_TRUE(text.has_value()) << text.error();
    EXPECT_THAT(*text, StartsWith("// .NOC file version\n9\n"));
    EXPECT_THAT(*text, HasSubstr(std::string(kSetState) + "3\n"));
    EXPECT_THAT(*text, Not(HasSubstr("FIELD NOTES")));
}

// Compressed behind either magic, or as it is, it goes to the engine untouched.
TEST(SaveFile, AnOriginalSaveIsItsOwnText) {
    const std::string text = nocturneText();
    std::string older = savegame::pack(text, EContainer::Original);
    older.replace(0, 3, "LZW");
    for (const std::string &file :
         {savegame::pack(text, EContainer::Original), older, text, std::string("LZ")}) {
        EXPECT_EQ(unpackSave(file, "nocturne").value_or("none"), file == "LZ" ? "LZ" : text);
    }
}

// The engine reads none of the Blair Witch games' own sections, which would hide what follows.
TEST(SaveFile, ABlairWitchSaveLosesTheSectionsTheEngineDoesntRead) {
    for (const std::string &text : {blairWitch1Text(), blairWitch3Text()}) {
        const std::expected<std::string, std::string> unpacked =
            unpackSave(savegame::pack(text, EContainer::Original), "blairwitch1");
        ASSERT_TRUE(unpacked.has_value()) << unpacked.error();
        EXPECT_THAT(*unpacked, StartsWith("// .NOC file version\n9\n"));
        EXPECT_THAT(*unpacked, Not(HasSubstr("FIELD NOTES")));
    }
}

TEST(SaveFile, ADamagedSaveSaysWhy) {
    const std::expected<std::string, std::string> text = unpackSave("nsav 1\nnonsense", "nocturne");
    ASSERT_FALSE(text.has_value());
    EXPECT_FALSE(text.error().empty());
}

TEST(SaveFile, AnExportIsTheGamesOwnFile) {
    const std::expected<SExportedSave, std::string> nocturne =
        exportSave("save\\SLOT01.nsav", packed());
    ASSERT_TRUE(nocturne.has_value()) << nocturne.error();
    EXPECT_EQ(nocturne->path, "save\\SLOT01.NOC");
    EXPECT_THAT(nocturne->bytes, StartsWith(std::string("EFD\0", 4)));
    EXPECT_THAT(savegame::unpack(nocturne->bytes), HasSubstr("// Set state version\r\n1\r\n"));
    const std::expected<SExportedSave, std::string> bw3 =
        exportSave("a.b/mine", packed("blairwitch3"));
    ASSERT_TRUE(bw3.has_value()) << bw3.error();
    EXPECT_EQ(bw3->path, "a.b/mine.SAV");
    EXPECT_THAT(savegame::unpack(bw3->bytes), StartsWith("// .SAV file version\r\n12\r\n"));
}

TEST(SaveFile, WhatCantBeExportedSaysWhy) {
    EXPECT_EQ(exportSave("a.noc", nocturneText()).error(), "it is an original game's save already");
    EXPECT_FALSE(exportSave("a.nsav", "nsav 1\nnonsense").error().empty());
    EXPECT_EQ(exportSave("a.nsav", packed("mine")).error(), "no original game is called mine");
}

} // namespace
} // namespace nocturne::core
