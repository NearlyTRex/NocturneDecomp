#include "savegame/recreationformat.h"
#include "savegame/save.h"
#include "savegame/testing/testsaves.h"
#include "tests/mocks/common/required.h"

#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace {

using nocturne::common::required;
using nocturne::savegame::readRecreationText;
using nocturne::savegame::SCamera;
using nocturne::savegame::SReadResult;
using nocturne::savegame::SSave;
using nocturne::savegame::SStats;
using nocturne::savegame::writeRecreationText;
using nocturne::savegame::test::everything;
using nocturne::savegame::test::replaced;

// The least a save can be.
constexpr std::string_view kLeast = R"(nsav 1
section save 1 1
game = "nocturne"
section mission 1 2
// mission version, actor version
7,4
section heroes 1 0
section events 1 0
section script 1 0
end
)";

std::string errorOf(std::string_view text) {
    const SReadResult result = readRecreationText(text);
    EXPECT_EQ(result.save.has_value(), result.error.empty());
    return result.error;
}

TEST(RecreationFormat, EverySectionComesBack) {
    const std::string text = writeRecreationText(everything());
    const SReadResult result = readRecreationText(text);
    ASSERT_TRUE(result.save) << result.error;
    EXPECT_EQ(writeRecreationText(*result.save), text);
    EXPECT_EQ(result.save->game, "blairwitch3");
    EXPECT_EQ(result.save->packages, (std::vector<std::string>{"blairwitch3", "mod"}));
    EXPECT_EQ(result.save->mission, everything().mission);
}

// The lines the format's page documents.
TEST(RecreationFormat, TheTextIsAsDocumented) {
    const std::string text = writeRecreationText(everything());
    EXPECT_EQ(text.substr(0, 7), "nsav 1\n");
    for (const std::string_view piece : {
             "section save 1 4\ngame = \"blairwitch3\"\npackage = \"blairwitch3\"\n"
             "package = \"mod\"\nwriter = \"test 1\"\n",
             "section heroes 1 2\nlocal = 0\nhero = \"Stranger\"\n",
             "timer = 2.5, \"bell\"\ncounter = -3, \"wolves\"\n"
             "actor_variable = \"@guest\", \"Gate\"\ngame_flag = \"has_key\"\n",
             "command_seconds = 1.5\nspeaker = \"Stranger\"\nfocus_locked = true\n"
             "return_line = 4\nreturn_line = 9\ncrc = 4294967295\n",
             "section craters 1 1\ncrater = 0, true, 0.5, 0.25, 0, 0.5, -1, 1, 0.5, -1,",
             "section lights 1 2\nmaster = true\nmaster = false\n",
             "end_seconds = 9\nmusic = \"chase\"\n",
             "section cameras 1 2\ncamera = true, 0.3, 2\ncamera = false, 1, -1\n",
             "entry = \"Rustin, Parr\", 3\nmap = \"Woods, north\", 2, 2\nmap_row = \"00FF\"\n"
             "map_row = \"FF00\"\nmap_annotation = \"camp\"\n",
             "walk = \"Stranger\", \"Gate\", \"\", 1, 2, -1, 30.5, true\n",
             "geometry = \"castle.geo\"\ngrid = 5, 5, 1\ncomplete = false\n"
             "runs = 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1\nruns = 6\nend\n",
         }) {
        EXPECT_NE(text.find(piece), std::string::npos) << piece;
    }
}

TEST(RecreationFormat, WhatASaveLeavesOutIsNotThere) {
    const SReadResult result = readRecreationText(kLeast);
    ASSERT_TRUE(result.save) << result.error;
    const SSave &save = *result.save;
    EXPECT_FALSE(save.craters || save.lights || save.stats || save.cameras || save.field_notes);
    EXPECT_FALSE(save.walks || save.automap || save.script.speaker || save.script.focus);
    EXPECT_FALSE(save.script.command_seconds || save.script.dialogue_seconds || save.script.crc);
    EXPECT_EQ(readRecreationText(writeRecreationText(save)).error, "");
}

TEST(RecreationFormat, StatsWithoutBw3sValuesHaveNeither) {
    SSave save = everything();
    required(save.stats).end_seconds.reset();
    required(save.stats).music.reset();
    const SReadResult result = readRecreationText(writeRecreationText(save));
    ASSERT_TRUE(result.save) << result.error;
    const SStats &stats = required(result.save->stats);
    EXPECT_EQ(stats.act_kills, 3);
    EXPECT_FALSE(stats.end_seconds || stats.music);
}

TEST(RecreationFormat, AScriptsOptionalValuesAreWrittenWhenThere) {
    SSave save = everything();
    save.script.focus = "Gate";
    save.script.dialogue_seconds = 2;
    const SReadResult result = readRecreationText(writeRecreationText(save));
    ASSERT_TRUE(result.save) << result.error;
    EXPECT_EQ(result.save->script.focus, "Gate");
    EXPECT_EQ(result.save->script.dialogue_seconds, 2);
}

TEST(RecreationFormat, ACameraCanLackItsLightOrGroup) {
    SSave save = everything();
    save.cameras = {SCamera{.enabled = true, .ambient = std::nullopt, .group = std::nullopt},
                    SCamera{.enabled = false, .ambient = 0.5, .group = std::nullopt}};
    const SReadResult result = readRecreationText(writeRecreationText(save));
    ASSERT_TRUE(result.save) << result.error;
    const std::vector<SCamera> &cameras = required(result.save->cameras);
    EXPECT_EQ(cameras.at(0).ambient, std::nullopt);
    EXPECT_EQ(cameras.at(1).ambient, 0.5);
    EXPECT_EQ(cameras.at(1).group, std::nullopt);
}

TEST(RecreationFormat, WhatALaterWriterAddsIsPassedOver) {
    const std::string text =
        replaced(std::string(kLeast), "section heroes 1 0\n",
                 "section weather 3 1\nrain\nsection heroes 1 2\nlocal = 1, 2\ncolour = 3\n");
    const SReadResult result = readRecreationText(text);
    ASSERT_TRUE(result.save) << result.error;
    EXPECT_EQ(result.save->heroes.local, 1);
}

TEST(RecreationFormat, ANewerSaveSaysSo) {
    const std::string least(kLeast);
    EXPECT_EQ(errorOf(replaced(least, "nsav 1", "nsav 2")),
              "line 1: the save is from a newer version of the game");
    EXPECT_EQ(errorOf(replaced(least, "heroes 1", "heroes 2")),
              "line 7: the save is from a newer version of the game");
}

TEST(RecreationFormat, ADamagedSaveSaysWhereItIs) {
    const std::string least(kLeast);
    EXPECT_EQ(errorOf("// .NOC file version\n9\n"),
              "line 1: this isn't a save in the recreation's format");
    EXPECT_EQ(errorOf("nsav one\n"), "line 1: the format's version can't be read");
    EXPECT_EQ(errorOf(replaced(least, "end\n", "")), "line 9: the save ends too soon");
    EXPECT_EQ(errorOf(replaced(least, "script 1 0", "script 1 9")),
              "line 9: the save ends too soon");
    EXPECT_EQ(errorOf(replaced(least, "section heroes", "heroes")),
              "line 7: a section should start here");
    for (const std::string_view head : {"heroes", "heroes x 0", "heroes 1 x", "heroes 1 -1"}) {
        EXPECT_EQ(errorOf(replaced(least, "heroes 1 0", head)),
                  "line 7: a section's start can't be read");
    }
    EXPECT_EQ(errorOf(replaced(least, "section events 1 0\n", "")),
              "the section 'events' is missing");
    EXPECT_EQ(errorOf(replaced(least, "section events 1 0\n", "section heroes 1 0\n")),
              "line 8: the section 'heroes' is there twice");
    EXPECT_EQ(errorOf(replaced(least, "\"nocturne\"", "nocturne")),
              "'game' has a value that should be text");
    EXPECT_EQ(errorOf(replaced(least, "end\n", "section field_notes 1 1\nmap_row = \"00\"\nend\n")),
              "the field notes have a map's row or annotation before any map");
}

} // namespace
