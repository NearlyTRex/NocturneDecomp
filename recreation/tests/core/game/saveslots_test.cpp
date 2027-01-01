#include "core/game/savefile.h"
#include "core/game/saveslots.h"
#include "engine/keys/inputcodetype.h"
#include "engine/package/gamecontent.h"
#include "platform/filesystem.h"
#include "savegame/testing/testsaves.h"
#include "support/codec/lzwcompress.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/missionfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <ctime>
#include <format>
#include <initializer_list>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using engine::EInputCodeType;
using ::testing::_;
using ::testing::ElementsAre;
using ::testing::Field;
using ::testing::IsEmpty;
using ::testing::SizeIs;
using ::testing::StartsWith;

constexpr EInputCodeType kReturn = EInputCodeType::DIK_RETURN;
constexpr EInputCodeType kDown = EInputCodeType::DIK_DOWN;
constexpr EInputCodeType kEscape = EInputCodeType::DIK_ESCAPE;
constexpr int kDictionarySize = 0x8000;
constexpr int kValueBits = 8;

// The head of a save of the mission, as saveGame's text starts.
std::string saveText(std::string_view mission) {
    return std::format("// .NOC file version\n9\n// mission version, actor version\n7,4\n"
                       "// Root name of mission\n{}\n// setList\n1\nSET1\n",
                       mission);
}

// The text compressed behind the magic.
std::string compressed(std::string_view magic, std::string_view text) {
    support::CLZWCompress compress(kDictionarySize, kValueBits);
    compress.init();
    std::vector<std::byte> stream;
    compress.processBuffer(std::as_bytes(std::span(text)), stream);
    compress.finalize(stream);
    std::string file(magic);
    for (const std::byte byte : stream) {
        file += static_cast<char>(byte);
    }
    return file;
}

// The saves in save\, the player's clock reading 29 November 2026 at 9:05 in the evening.
class CSaveSlotsTest : public CMissionFixture {
protected:
    CSaveSlotsTest() {
        local_tm_.tm_min = 5;
        local_tm_.tm_hour = 21;
        local_tm_.tm_mday = 29;
        local_tm_.tm_mon = 10;
        local_tm_.tm_year = 126;
        ON_CALL(file_system_, findFiles(std::string_view("save\\*.noc")))
            .WillByDefault([this](std::string_view) { return listed_; });
        ON_CALL(file_system_, findFiles(std::string_view("save\\*.nsav")))
            .WillByDefault([this](std::string_view) { return own_; });
    }

    // One of the recreation's own saves, of the mission castle, written at the time.
    void givenOwnSave(const std::string &name, std::time_t time) {
        const std::string bytes = common::required(
            packSave(savegame::test::nocturneText(),
                     {.game = "nocturne", .packages = {}, .writer = "recreation 1"}),
            "a save packed");
        givenFile("save\\" + name, bytes);
        own_.push_back({.name = name, .size = bytes.size(), .modified = time});
    }

    // A file in save\, listed as written at the time.
    void givenSaveFile(const std::string &name, const std::string &contents, std::time_t time = 0) {
        givenFile("save\\" + name, contents);
        listSave(name, contents.size(), time);
    }

    // Listed, but it can't be opened.
    void listSave(const std::string &name, std::size_t size, std::time_t time) {
        listed_.push_back({.name = name, .size = size, .modified = time});
    }

    // A compressed save of the mission, written at the time.
    void givenSave(const std::string &name, std::string_view mission, std::time_t time = 0) {
        givenSaveFile(name, compressed(std::string_view("EFD\0", 4), saveText(mission)), time);
    }

    [[nodiscard]] std::vector<std::string> names() const {
        std::vector<std::string> listed;
        for (const CSaveSlots::SSlot &slot : save_slots_.getSlots()) {
            listed.push_back(slot.filename);
        }
        return listed;
    }

    [[nodiscard]] std::optional<std::string> pick(std::initializer_list<EInputCodeType> keys) {
        pressInTurn(keys);
        return save_slots_.pickSaveSlot(pick_list_owners_);
    }

    std::vector<platform::SFileInfo> listed_;
    std::vector<platform::SFileInfo> own_;
};

TEST_F(CSaveSlotsTest, TheAutosaveIsFirstAndThenTheNewest) {
    givenSave("SLOT01.noc", "castle1", 100);
    givenSave("SLOT02.noc", "castle1", 200);
    givenSave("AUTO.noc", "castle1", 50);
    givenSave("MINE.noc", "castle1", 300);
    save_slots_.refresh();
    EXPECT_THAT(names(), ElementsAre("AUTO.noc", "MINE.noc", "SLOT02.noc", "SLOT01.noc"));
    EXPECT_THAT(save_slots_.getSlots(), ElementsAre(Field(&CSaveSlots::SSlot::number, 0),
                                                    Field(&CSaveSlots::SSlot::number, -1),
                                                    Field(&CSaveSlots::SSlot::number, 2),
                                                    Field(&CSaveSlots::SSlot::number, 1)));
}

TEST_F(CSaveSlotsTest, OnlySlotZeroOneToNinetyNineIsASlot) {
    for (const char *name : {"SLOT!1.noc", "SLOTA1.noc", "SLOT1!.noc", "SLOT1A.noc", "SLOT00.noc",
                             "SLOT1.noc", "SAVE01.noc"}) {
        givenSave(name, "castle1");
    }
    givenSave("slot99.noc", "castle1", 1);
    save_slots_.refresh();
    ASSERT_THAT(save_slots_.getSlots(), SizeIs(8));
    EXPECT_EQ(save_slots_.getSlots().front().number, 99);
    for (std::size_t index = 1; index < save_slots_.getSlots().size(); ++index) {
        EXPECT_EQ(save_slots_.getSlots()[index].number, -1);
    }
}

TEST_F(CSaveSlotsTest, AtMost128AreListed) {
    for (int index = 0; index < 130; ++index) {
        givenSaveFile(std::format("S{:03}.noc", index), "");
    }
    save_slots_.refresh();
    EXPECT_THAT(save_slots_.getSlots(), SizeIs(CSaveSlots::kMaxSlots));
}

// Compressed with either magic, or plain text.
TEST_F(CSaveSlotsTest, EachSavesMissionIsReadFromItsHead) {
    givenSave("A.noc", "castle1", 3);
    givenSaveFile("B.noc", compressed(std::string_view("LZW\0", 4), saveText("gtown")), 2);
    givenSaveFile("C.noc", saveText("forest"), 1);
    save_slots_.refresh();
    EXPECT_THAT(save_slots_.getSlots(), ElementsAre(Field(&CSaveSlots::SSlot::mission, "castle1"),
                                                    Field(&CSaveSlots::SSlot::mission, "gtown"),
                                                    Field(&CSaveSlots::SSlot::mission, "forest")));
}

// Too short, unopenable, without the comment, the comment last, an empty line after it, and a
// carriage return ending the name, which is left off.
TEST_F(CSaveSlotsTest, ASaveWithoutAMissionHasNone) {
    givenSaveFile("A.noc", "EF", 6);
    listSave("B.noc", 10, 5);
    givenSaveFile("C.noc", "// nothing\n", 4);
    givenSaveFile("D.noc", "// Root name of mission", 3);
    givenSaveFile("E.noc", "// Root name of mission\n\n", 2);
    givenSaveFile("F.noc", "// Root name of mission\r\nhq-act1\r\n", 1);
    save_slots_.refresh();
    EXPECT_THAT(save_slots_.getSlots(), ElementsAre(Field(&CSaveSlots::SSlot::mission, ""),
                                                    Field(&CSaveSlots::SSlot::mission, ""),
                                                    Field(&CSaveSlots::SSlot::mission, ""),
                                                    Field(&CSaveSlots::SSlot::mission, ""),
                                                    Field(&CSaveSlots::SSlot::mission, ""),
                                                    Field(&CSaveSlots::SSlot::mission, "hq-act1")));
}

// A save read once isn't opened again until its time or size changes.
TEST_F(CSaveSlotsTest, AMissionIsKeptWhileItsSaveIsUnchanged) {
    givenSave("A.noc", "castle1", 1);
    save_slots_.refresh();
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Read)).Times(0);
    save_slots_.refresh();
    ::testing::Mock::VerifyAndClearExpectations(&file_system_);
    listed_.clear();
    givenSave("A.noc", "gtown", 2);
    save_slots_.refresh();
    EXPECT_EQ(save_slots_.getSlots().front().mission, "gtown");
    listed_.clear();
    givenSave("A.noc", "forest-longer", 2);
    save_slots_.refresh();
    EXPECT_EQ(save_slots_.getSlots().front().mission, "forest-longer");
}

// Its slot, the place the stories give its mission, and when it was written.
TEST_F(CSaveSlotsTest, ARowIsTheSlotThePlaceAndTheTime) {
    givenSave("SLOT03.noc", "CASTLE1", 3);
    givenSave("AUTO.noc", "editor", 1);
    givenSaveFile("MINE.noc", "", 2);
    save_slots_.refresh();
    const std::vector<CSaveSlots::SSlot> &slots = save_slots_.getSlots();
    EXPECT_EQ(save_slots_.formatRow(slots[0]), "Autosave\teditor\t11/29/26 09:05 PM");
    EXPECT_EQ(save_slots_.formatRow(slots[1]), "Slot 3\tCastle Gaustadt\t11/29/26 09:05 PM");
    EXPECT_EQ(save_slots_.formatRow(slots[2]), "MINE.noc\t\t11/29/26 09:05 PM");
}

// A chapter's name without a quoted place, or with one quote, is the place whole.
TEST_F(CSaveSlotsTest, AChapterWithoutQuotesIsItsWholeName) {
    engine::SGameStory story;
    story.chapters = {{.name = "Plain", .mission = "plain.msn", .needs_full_install = false},
                      {.name = "It's", .mission = "quote.msn", .needs_full_install = false}};
    game_parts_.getContent().stories.push_back(story);
    givenSave("A.noc", "plain", 2);
    givenSave("B.noc", "quote", 1);
    save_slots_.refresh();
    EXPECT_THAT(save_slots_.formatRow(save_slots_.getSlots()[0]), StartsWith("A.noc\tPlain\t"));
    EXPECT_THAT(save_slots_.formatRow(save_slots_.getSlots()[1]), StartsWith("B.noc\tIt's\t"));
}

TEST_F(CSaveSlotsTest, ANewSaveTakesTheLowestFreeSlot) {
    givenSave("SLOT01.noc", "castle1");
    givenSave("SLOT03.noc", "castle1");
    EXPECT_EQ(pick({kReturn}), "SLOT02.NSAV");
}

// Once it is confirmed; an original game's file is left, its name given to the game's own.
TEST_F(CSaveSlotsTest, ASaveListedIsOverwritten) {
    givenSave("SLOT01.noc", "castle1", 1);
    givenOwnSave("slot02.nsav", 2);
    EXPECT_EQ(pick({kDown, kReturn, kReturn}), "slot02.nsav");
    EXPECT_EQ(pick({kDown, kDown, kReturn, kReturn}), "SLOT01.NSAV");
    EXPECT_EQ(pick({kDown, kReturn, kDown, kReturn}), std::nullopt);
}

// Of two with one name, in any case, the one written last, and the game's own of two written at
// once.
TEST_F(CSaveSlotsTest, TheNewestOfOneNameIsListed) {
    givenOwnSave("SLOT01.NSAV", 10);
    givenSave("slot01.noc", "gtown", 9);
    givenOwnSave("SLOT02.NSAV", 8);
    givenSave("SLOT02.noc", "gtown", 8);
    givenOwnSave("SLOT03.NSAV", 6);
    givenSave("SLOT03.noc", "gtown", 7);
    save_slots_.refresh();
    EXPECT_THAT(names(), ElementsAre("SLOT01.NSAV", "SLOT02.NSAV", "SLOT03.noc"));
    EXPECT_EQ(save_slots_.getSlots().front().mission, "castle");
    EXPECT_EQ(save_slots_.findNewestSave(), "SLOT01.NSAV");
}

TEST_F(CSaveSlotsTest, EscapeSavesNothing) {
    EXPECT_EQ(pick({kEscape}), std::nullopt);
}

// Neither is refused a selection, but neither takes Return.
TEST_F(CSaveSlotsTest, TheAutosaveAndANewSaveWithEverySlotTakenCantBePicked) {
    givenSave("AUTO.noc", "castle1");
    for (int number = 1; number <= 99; ++number) {
        givenSaveFile(std::format("SLOT{:02}.noc", number), "");
    }
    EXPECT_EQ(pick({kReturn, kDown, kReturn, kEscape}), std::nullopt);
}

// The load list opens on the save in play, in any case, or the first row without it.
TEST_F(CSaveSlotsTest, TheLoadListOpensOnTheSaveInPlay) {
    givenSave("A.noc", "castle1", 3);
    givenSave("B.noc", "castle1", 2);
    givenSave("C.noc", "castle1", 1);
    pressInTurn({kReturn});
    EXPECT_EQ(save_slots_.pickLoadSlot(pick_list_owners_, editor_tools_, "b.NOC"), "B.noc");
    pressInTurn({kDown, kReturn});
    EXPECT_EQ(save_slots_.pickLoadSlot(pick_list_owners_, editor_tools_, "B.noc"), "C.noc");
    pressInTurn({kReturn});
    EXPECT_EQ(save_slots_.pickLoadSlot(pick_list_owners_, editor_tools_, "other.msn"), "A.noc");
    pressInTurn({kEscape});
    EXPECT_EQ(save_slots_.pickLoadSlot(pick_list_owners_, editor_tools_, "B.noc"), std::nullopt);
}

// With no save an error box says so, and nothing is listed.
TEST_F(CSaveSlotsTest, TheLoadListWithoutASaveSaysSo) {
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(::testing::Return('x'));
    EXPECT_EQ(save_slots_.pickLoadSlot(pick_list_owners_, editor_tools_, ""), std::nullopt);
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

// The newest of any name, the first listed of those written at once; none without a save.
TEST_F(CSaveSlotsTest, TheNewestSaveIsTheOneWrittenLast) {
    EXPECT_EQ(save_slots_.findNewestSave(), std::nullopt);
    listSave("SLOT01.noc", 1, 100);
    listSave("MINE.noc", 1, 300);
    listSave("AUTO.noc", 1, 300);
    listSave("SLOT02.noc", 1, 200);
    EXPECT_EQ(save_slots_.findNewestSave(), "MINE.noc");
}

TEST_F(CSaveSlotsTest, NoSavesListsNothing) {
    save_slots_.refresh();
    EXPECT_THAT(save_slots_.getSlots(), IsEmpty());
}

} // namespace
} // namespace nocturne::core
