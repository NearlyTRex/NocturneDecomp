#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/hero/heroplaceholder.h"
#include "core/location.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "engine/keys/inputcodetype.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "support/codec/lzwdecompress.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/twodfixture.h"
#include "tests/mocks/platform/memoryfile.h"
#include "tests/mocks/runawayguard.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Return;

// What a compressed save starts with.
constexpr std::string_view kMagic{"EFD\0", 4};
constexpr int kDictionarySize = 0x8000;
constexpr int kValueBits = 8;
// Frames a save's dialogs may present before the test gives up on them.
constexpr int kFrameLimit = 40;

// A mission with one hero, Hero, of one motion, its script started, whose saves are kept by path.
class CGameSaveTest : public CMissionFixture {
protected:
    CGameSaveTest() {
        ON_CALL(keyframed_models_, loadModel(_)).WillByDefault(::testing::ReturnRef(model_));
        auto placeholder = std::make_unique<CHeroPlaceholder>();
        placeholder->setIndex(0);
        placeholder->setLocation({.position = {}, .area_id = 0});
        mission_.addActorToList(std::move(placeholder));
        auto hero = std::make_unique<CTestHero>(actor_);
        hero->setActorName("Hero");
        common::CTextScanner motion("\"walk\",0\n");
        hero->getModel().load(motion);
        hero_ = hero.get();
        EXPECT_TRUE(mission_.createHeros(std::move(hero)));
        script_.initRuntime();
        screen_.on_swap = [this] { guard_.countFrame(); };
        ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
            .WillByDefault([this](std::string_view path, platform::EFileMode) {
                return std::make_unique<engine::CRecordingFile>(written_[std::string(path)]);
            });
    }

    // The text the save at path holds, decompressed past its magic.
    [[nodiscard]] std::string readSave(const std::string &path) {
        const std::string &file = written_[path];
        EXPECT_EQ(file.substr(0, kMagic.size()), kMagic);
        const std::span<const std::byte> stream =
            std::as_bytes(std::span(file)).subspan(kMagic.size());
        support::CLZWDecompress decompress(kDictionarySize, kValueBits);
        decompress.init();
        std::vector<std::uint8_t> text;
        decompress.processBuffer(stream, text);
        return {text.begin(), text.end()};
    }

    // What each part writes, in the save's order, under heroes the line given.
    [[nodiscard]] std::string expected(std::string_view heroes) {
        CSaveText save;
        save.write("// .NOC file version\n9\n");
        mission_.writeFile(save);
        save.write(heroes);
        events_.saveState(save);
        script_.saveState(save);
        CFireEffect::save(save);
        set_.saveMasterLightStates(save);
        game_.saveGameStats(save);
        set_.saveStateInfo(save);
        return save.getText();
    }

    CKeyFramedModel model_{dosio_};
    CRunawayGuard guard_{kFrameLimit, "a save's dialog was still open"};
    std::map<std::string, std::string> written_;
    CTestHero *hero_ = nullptr;
};

// The version, the mission, the heroes, the events, the script, the fire, the lights, the stats
// and the set, compressed into save\.
TEST_F(CGameSaveTest, TheGameIsWrittenCompressedIntoSave) {
    game_.saveGame(session_, "slot.noc");
    ASSERT_EQ(written_.size(), 1U);
    const std::string path = written_.begin()->first;
    EXPECT_THAT(path, HasSubstr("save"));
    EXPECT_THAT(path, HasSubstr("slot.noc"));
    EXPECT_EQ(readSave(path), expected("// Hero count, local hero index, hero list\n1, 0\nHero\n"));
    EXPECT_EQ(game_.getCurrentSaveFile(), "slot.noc");
}

// A hero taken off the mission is written as none.
TEST_F(CGameSaveTest, AHeroNoLongerThereIsWrittenAsNone) {
    mission_.removeActor(*hero_);
    game_.saveGame(session_, "slot.noc");
    ASSERT_EQ(written_.size(), 1U);
    EXPECT_THAT(readSave(written_.begin()->first),
                HasSubstr("hero list\n1, 0\n(none)\n// CEventList"));
}

// Refused with an error box.
TEST_F(CGameSaveTest, ThereIsNoSaveDuringACinematic) {
    game_.letterbox_mode = ELetterbox::On;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    game_.saveGame(session_, "slot.noc");
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

// A file that takes nothing written to it, as a full disk's does.
class CFullFile : public platform::CMemoryFile {
public:
    bool write(std::span<const std::byte> /*data*/) override {
        return false;
    }
};

// An error box says so, and the current save file is left as it was.
TEST_F(CGameSaveTest, ASaveThatWontOpenSaysSo) {
    ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
        .WillByDefault([] -> std::unique_ptr<platform::IFile> { return nullptr; });
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.saveGame(session_, "slot.noc");
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

TEST_F(CGameSaveTest, ASaveThatWontWriteSaysSo) {
    ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
        .WillByDefault(
            [] -> std::unique_ptr<platform::IFile> { return std::make_unique<CFullFile>(); });
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.saveGame(session_, "slot.noc");
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

// With Ctrl held, the name typed, which is given the extension in place of its own.
TEST_F(CGameSaveTest, WithCtrlTheNameIsTyped) {
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    type("slot.sav\r");
    game_.saveGame(session_);
    ASSERT_EQ(written_.size(), 1U);
    EXPECT_THAT(written_.begin()->first, HasSubstr("SLOT.noc"));
    EXPECT_EQ(game_.getCurrentSaveFile(), "SLOT.noc");
}

// The current save file is offered when it is a save.
TEST_F(CGameSaveTest, TheCurrentSaveIsOffered) {
    game_.saveGame(session_, "first.noc");
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    type("\r");
    game_.saveGame(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "FIRST.noc");
}

TEST_F(CGameSaveTest, EscapeSavesNothing) {
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    type("slot\x1b");
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    game_.saveGame(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

// Refused before a name is asked for.
TEST_F(CGameSaveTest, NoNameIsAskedForDuringACinematic) {
    game_.letterbox_mode = ELetterbox::On;
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.saveGame(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

// Without Ctrl, a slot from the save list.
TEST_F(CGameSaveTest, ASaveIsPickedFromTheList) {
    pressInTurn({engine::EInputCodeType::DIK_RETURN});
    game_.saveGame(session_);
    ASSERT_EQ(written_.size(), 1U);
    EXPECT_THAT(written_.begin()->first, HasSubstr("SLOT01.NOC"));
    EXPECT_EQ(game_.getCurrentSaveFile(), "SLOT01.NOC");
}

TEST_F(CGameSaveTest, BackingOutOfTheListSavesNothing) {
    pressInTurn({engine::EInputCodeType::DIK_ESCAPE});
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    game_.saveGame(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

} // namespace
} // namespace nocturne::core
