#include "savegame/originalformat.h"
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
using nocturne::savegame::findOriginalLayout;
using nocturne::savegame::readOriginalText;
using nocturne::savegame::SAutomap;
using nocturne::savegame::SCamera;
using nocturne::savegame::SCrater;
using nocturne::savegame::SFieldNotes;
using nocturne::savegame::SOriginalLayout;
using nocturne::savegame::SReadResult;
using nocturne::savegame::SSave;
using nocturne::savegame::writeTextWithBlocks;
using nocturne::savegame::test::blairWitch1Text;
using nocturne::savegame::test::blairWitch3Text;
using nocturne::savegame::test::everything;
using nocturne::savegame::test::kBlocks;
using nocturne::savegame::test::nocturneText;
using nocturne::savegame::test::replaced;

SSave read(std::string_view text) {
    SReadResult result = readOriginalText(text, "nocturne");
    EXPECT_TRUE(result.save) << result.error;
    return result.save.value_or(SSave());
}

std::string errorOf(std::string_view text) {
    const SReadResult result = readOriginalText(text, "nocturne");
    EXPECT_EQ(result.save.has_value(), result.error.empty());
    return result.error;
}

std::string write(const SSave &save, std::string_view game) {
    const SOriginalLayout *const layout = findOriginalLayout(game);
    return layout == nullptr ? std::string() : writeTextWithBlocks(save, *layout);
}

// The text from one piece up to another.
std::string cut(const std::string &text, std::string_view from, std::string_view to) {
    const std::size_t start = text.find(from);
    return text.substr(0, start) + text.substr(text.find(to, start));
}

TEST(OriginalFormat, EachGamesLayoutIsFound) {
    EXPECT_EQ(findOriginalLayout("nocturne")->save_version, 9);
    EXPECT_EQ(findOriginalLayout("blairwitch2")->field_notes_version, 1);
    EXPECT_EQ(findOriginalLayout("blairwitch3")->extension, "sav");
    EXPECT_EQ(findOriginalLayout("mod"), nullptr);
}

TEST(OriginalFormat, NocturnesSaveComesBackAsItWas) {
    const SSave save = read(nocturneText());
    EXPECT_EQ(save.game, "nocturne");
    EXPECT_EQ(save.heroes.names, std::vector<std::string>{"Stranger"});
    EXPECT_EQ(save.events.timers.at(0).event, "bell");
    EXPECT_EQ(save.events.actor_variables.at(0).actor, "Gate");
    EXPECT_EQ(save.script.speaker, "Stranger");
    EXPECT_EQ(save.script.focus, std::nullopt);
    EXPECT_EQ(save.script.dialogue_seconds, std::nullopt);
    EXPECT_EQ(required(save.craters).size(), 1U);
    EXPECT_EQ(required(save.stats).earlier_kills, 11);
    EXPECT_EQ(write(save, "nocturne"), nocturneText());
}

TEST(OriginalFormat, NocturnesBlocksComeBackAsTheyWere) {
    const std::string text = nocturneText() + std::string(kBlocks);
    const SSave save = read(text);
    EXPECT_EQ(required(save.automap).runs.size(), 21U);
    EXPECT_EQ(required(save.walks).at(0).door, "");
    EXPECT_EQ(required(save.cameras).at(1).group, -1);
    EXPECT_EQ(write(save, "nocturne"), text);
}

TEST(OriginalFormat, TheBlairWitchSavesComeBackAsTheyWere) {
    EXPECT_EQ(read(blairWitch1Text()).game, "blairwitch1");
    EXPECT_EQ(write(read(blairWitch1Text()), "blairwitch1"), blairWitch1Text());
    EXPECT_EQ(read(blairWitch3Text()).game, "blairwitch3");
    EXPECT_EQ(required(read(blairWitch3Text()).stats).music, "chase");
    EXPECT_EQ(write(read(blairWitch3Text()), "blairwitch3"), blairWitch3Text());
}

TEST(OriginalFormat, Bw2HasNoMapsAndKeepsItsCamerasInABlock) {
    const std::string text = write(everything(), "blairwitch2");
    const SSave save = read(text);
    EXPECT_EQ(save.game, "blairwitch2");
    const SFieldNotes &notes = required(save.field_notes);
    EXPECT_EQ(notes.entries.at(0).name, "Rustin, Parr");
    EXPECT_TRUE(notes.maps.empty());
    EXPECT_EQ(required(save.cameras).at(0).ambient, 0.3);
    EXPECT_EQ(write(save, "blairwitch2"), text);
}

TEST(OriginalFormat, WhatASaveLacksIsWrittenEmpty) {
    SSave save = read(nocturneText());
    save.craters.reset();
    save.lights.reset();
    save.stats.reset();
    save.cameras.reset();
    save.script.crc.reset();
    const SSave back = read(write(save, "blairwitch3"));
    EXPECT_TRUE(required(back.craters).empty());
    EXPECT_TRUE(required(back.lights).empty());
    EXPECT_EQ(required(back.stats).act_kills, 0);
    EXPECT_EQ(required(back.stats).music, "");
    EXPECT_TRUE(required(back.cameras).empty());
    EXPECT_EQ(required(back.field_notes).file, "");
    EXPECT_EQ(back.script.crc, 0);
}

TEST(OriginalFormat, WhatTheGamesCouldntReadBackIsChanged) {
    SSave save = read(nocturneText());
    save.script.message = "\"Who?\"";
    save.events.events = {"", "opened"};
    save.events.timers = {{.seconds = 1, .event = ""}};
    save.events.counters = {{.value = 1, .name = ""}};
    const SSave back = read(write(save, "nocturne"));
    EXPECT_EQ(back.script.message, "'Who?'");
    EXPECT_EQ(back.events.events, std::vector<std::string>{"opened"});
    EXPECT_TRUE(back.events.timers.empty());
    EXPECT_TRUE(back.events.counters.empty());
}

TEST(OriginalFormat, CamerasWithNoLightOrGroupGetNoBlock) {
    SSave save = read(nocturneText());
    save.cameras = {SCamera{.enabled = true, .ambient = 0.5, .group = std::nullopt}};
    EXPECT_EQ(write(save, "nocturne").find("//-- BEGIN"), std::string::npos);
    required(save.cameras).clear();
    EXPECT_EQ(write(save, "nocturne").find("//-- BEGIN"), std::string::npos);
}

TEST(OriginalFormat, AMessageMayRunOverSeveralLines) {
    const SSave save = read(replaced(nocturneText(), "\"Who's there?\"", "\"Who's\nthere?\""));
    EXPECT_EQ(save.script.message, "Who's\nthere?");
}

TEST(OriginalFormat, AnUnquotedNameIsItself) {
    EXPECT_EQ(read(replaced(nocturneText(), "\"Stranger\"\n// focus", "Stranger\n// focus"))
                  .script.speaker,
              "Stranger");
}

// A save of the oldest version, each of its sections at its own oldest.
TEST(OriginalFormat, TheOldestSavesAreRead) {
    std::string text = nocturneText().substr(0, nocturneText().find("Fire state"));
    text = replaced(text, "version\n9\n", "version\n3\n");
    text = replaced(text, "7,4", "2,4");
    text = cut(text, "// actorTypeList", "// actor count");
    text = cut(text, "// inventory actor count", "// actor name list");
    text = replaced(text, "CKey \"Brass key\"\n// actor", "// actor");
    text = cut(text, "--- Gore ---", "// Hero count");
    text = replaced(text, "// Hero count", "skipped\nskipped\n// Hero count");
    text = replaced(text, "CEventList version\n5", "CEventList version\n1");
    text = cut(text, "// timerCount", "// CScript version");
    text = replaced(text, "CScript version\n6", "CScript version\n1");
    text = cut(text, "// gGame->allowDamageFlag", "// letterBoxBlackT");
    text = text.substr(0, text.find("// focusActorLocked"));
    const SSave save = read(text);
    EXPECT_EQ(save.heroes.names, std::vector<std::string>{"Stranger"});
    EXPECT_TRUE(save.events.game_flags.empty());
    EXPECT_EQ(save.script.crc, std::nullopt);
    EXPECT_FALSE(save.craters || save.lights || save.stats || save.cameras);
}

TEST(OriginalFormat, AVersion4SavesOwnGoreIsPassedOver) {
    std::string text = nocturneText().substr(0, nocturneText().find("Fire state"));
    text = replaced(text, "version\n9\n", "version\n4\n") + "--- Gore ---\n0\n0\n";
    EXPECT_EQ(read(text).mission, read(nocturneText()).mission);
    EXPECT_NE(errorOf(text.substr(0, text.size() - 2)).find("ends too soon"), std::string::npos);
}

TEST(OriginalFormat, ASetStateOfVersion2HasLightsAlone) {
    const std::string text =
        replaced(nocturneText(), "// Set state version\n1\n", "// Set state version\n2\n") +
        "// Camera ambient light\n0.3\n1\n";
    EXPECT_EQ(required(read(text).cameras).at(0).ambient, 0.3);
    EXPECT_EQ(required(read(text).cameras).at(0).group, std::nullopt);
}

// The games' own writers leave the two comments there, and this library's doesn't.
TEST(OriginalFormat, ASetWithNoCamerasIsReadEitherWay) {
    std::string text = replaced(blairWitch1Text(), "enabled list\n2\n1\n0\n", "enabled list\n0\n");
    text = replaced(text, "light\n0.3\n1\n", "light\n");
    text = replaced(text, "groups\n2\n-1\n", "groups\n");
    EXPECT_TRUE(required(read(text).cameras).empty());
    const std::string written = write(read(text), "blairwitch1");
    EXPECT_EQ(written.find("// Camera groups"), std::string::npos);
    EXPECT_EQ(required(read(written).field_notes).maps.at(0).name, "Woods, north");
}

TEST(OriginalFormat, TheUnframedAutomapRunsToTheEnd) {
    const SSave save = read(nocturneText() + "Automap\ncastle.geo\n2,1,1,1\n0 2 \n");
    const SAutomap &map = required(save.automap);
    EXPECT_TRUE(map.complete);
    EXPECT_EQ(map.runs, (std::vector<std::int64_t>{0, 2}));
    EXPECT_FALSE(read(nocturneText() + "Automap\n").automap);
}

TEST(OriginalFormat, ADamagedBlockEndsThem) {
    const std::string walks = "//-- BEGIN Walks 0\n//-- END Walks\n";
    EXPECT_TRUE(read(nocturneText() + "//-- BEGIN Other 1\nx\n//-- END Other\n" + walks).walks);
    EXPECT_FALSE(read(nocturneText() + "//-- BEGIN Other 1\nx\n//-- END Else\n" + walks).walks);
    EXPECT_FALSE(read(nocturneText() + "//-- BEGIN Walks 9\nx\n").walks);
}

TEST(OriginalFormat, ABlocksBadLinesArePassedOver) {
    const SSave save = read(nocturneText() + "//-- BEGIN Walks 2\n\"a\",1\n\"a\",\"b\",\"c\",1\n"
                                             "//-- END Walks\n//-- BEGIN Cameras 3\nx,1\n1,x\n"
                                             "1,1\n//-- END Cameras\n");
    EXPECT_TRUE(required(save.walks).empty());
    EXPECT_EQ(required(save.cameras).at(0).ambient, std::nullopt);
    EXPECT_EQ(required(save.cameras).at(1).ambient, std::nullopt);
}

TEST(OriginalFormat, ACamerasBlockNeedsCameras) {
    const std::string text = nocturneText();
    const std::string old =
        replaced(text.substr(0, text.find("// Set state version")), "version\n9\n", "version\n8\n");
    EXPECT_FALSE(read(old + "//-- BEGIN Cameras 1\n1,1\n//-- END Cameras\n").cameras);
}

TEST(OriginalFormat, ACratersPlaceIsKept) {
    SSave save = read(nocturneText());
    SCrater crater = required(save.craters).at(0);
    crater.place = 19;
    save.craters = {crater};
    EXPECT_EQ(required(read(write(save, "nocturne")).craters).at(0).place, 19);
}

// The damage below is done with replaced, so a piece it can't find must not pass as damage.
TEST(OriginalFormat, APieceThatIsntThereIsNotReplaced) {
    EXPECT_EQ(replaced("a save", "nothing", "something"), "");
    EXPECT_EQ(replaced("a save", "a", "one"), "one save");
}

struct SDamage {
    std::string_view piece;
    std::string_view with;
    std::string_view error;
};

class OriginalFormatDamage : public testing::TestWithParam<SDamage> {};

TEST_P(OriginalFormatDamage, SaysWhatIsWrong) {
    const std::string text = replaced(blairWitch3Text(), GetParam().piece, GetParam().with);
    ASSERT_FALSE(text.empty());
    const std::string error = errorOf(text);
    EXPECT_NE(error.find(GetParam().error), std::string::npos) << error;
}

INSTANTIATE_TEST_SUITE_P(
    Each, OriginalFormatDamage,
    testing::Values(
        SDamage{"version\n12\n", "version\n2\n", "too old"},
        SDamage{"version\n12\n", "version\nx\n", "a whole number should be here"},
        SDamage{"// setList", "setList", "'// setList' should be here"},
        SDamage{"// setList\n1", "// setList\n-1", "a count is below 0"},
        SDamage{"{ CDoor", "CDoor", "an actor should start here"},
        SDamage{"// Hero count", "Hero count", "'// Hero count"},
        SDamage{"1, 0\nStranger", "1\nStranger", "too few values"},
        SDamage{"1, 0\nStranger", "-1, 0\nStranger", "a count is below 0"},
        SDamage{"// eventCount, list\n1", "// eventCount, list\n-1", "a count is below 0"},
        SDamage{"2.500000, bell", "bell", "a value and a name should be here"},
        SDamage{"2.500000, bell", "x, bell", "a number should be here"},
        SDamage{"\"@guest\", \"Gate\"", "@guest", "an actor variable should be here"},
        SDamage{"// cmdTimer", "// other", "the save ends too soon"},
        SDamage{"// dialogWavTime", "// other", "'// dialogWavTime' should be here"},
        SDamage{"\"Rustin, Parr\", 3", "Rustin", "a field notes entry should be here"},
        SDamage{"Woods, north, 2, 2", "Woods", "a map's name and size should be here"},
        SDamage{"Woods, north, 2, 2", "Woods, 2", "a map's name and size should be here"},
        SDamage{"Woods, north, 2, 2", ",2", "a map's name and size should be here"}));

} // namespace
