#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/scriptedwalk.h"
#include "core/charactr/walkstate.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfont/dfont.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dtrace/demonraytrace.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/game/savefile.h"
#include "core/hero/heroplaceholder.h"
#include "core/location.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "engine/font/bitfont.h"
#include "engine/keys/inputcodetype.h"
#include "engine/package/gamecontent.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "savegame/container.h"
#include "savegame/recreationformat.h"
#include "savegame/save.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/overlayscreen.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/mockfont.h"
#include "tests/mocks/engine/twodfixture.h"
#include "tests/mocks/platform/memoryfile.h"
#include "tests/mocks/runawayguard.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Return;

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

    // The engine's text the save at path holds.
    [[nodiscard]] std::string readSave(const std::string &path) {
        const std::string &file = written_[path];
        EXPECT_TRUE(savegame::isRecreationSave(file));
        return unpackSave(file, "nocturne").value_or("");
    }

    // What each part writes, in the save's order, under heroes the line given. A save of a set with
    // no cameras, as this one's, leaves out the comments over their light and groups.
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
        const std::string &text = save.getText();
        return text.substr(0, text.find("// Camera ambient light\n"));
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

// The game whose saves the packages say they are, the packages, and this build.
TEST_F(CGameSaveTest, TheSaveSaysWhatWroteIt) {
    game_parts_.getContent().save_format = engine::SSaveFormat{.game = "blairwitch2"};
    game_parts_.getContent().packages = {"blairwitch2", "mod"};
    game_.saveGame(session_, "slot.nsav");
    ASSERT_EQ(written_.size(), 1U);
    const savegame::SReadResult read =
        savegame::readRecreationText(savegame::unpack(written_.begin()->second));
    ASSERT_TRUE(read.save.has_value()) << read.error;
    EXPECT_EQ(read.save->game, "blairwitch2");
    EXPECT_EQ(read.save->packages, game_parts_.getContent().packages);
    EXPECT_EQ(read.save->writer, "recreation 1.2.3 (test)");
}

// Nothing is written over the save there already when the text isn't one the format takes, here
// for a hero whose name runs on to a line of its own.
TEST_F(CGameSaveTest, AGameThatMakesNoSaveWritesNothing) {
    hero_->setActorName("He\nro");
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    EXPECT_FALSE(game_.saveGame(session_, "slot.nsav"));
}

// After the last section, framed (the decomp's AUTOMAP).
TEST_F(CGameSaveTest, WhatTheAutomapHasSeenFollowsTheLastSection) {
    set_parts_.content.automap = engine::SAutomap{};
    set_parts_.content.automap_look = engine::SAutomapLook{};
    givenFile("data\\set.geo", geoFile(4, {.x = 1, .y = 1, .z = 1}, {{}}));
    ASSERT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile("set.geo"));
    set_parts_.automap.reset("set.geo");
    game_.saveGame(session_, "slot.noc");
    ASSERT_EQ(written_.size(), 1U);
    EXPECT_EQ(readSave(written_.begin()->first),
              expected("// Hero count, local hero index, hero list\n1, 0\nHero\n") +
                  "//-- BEGIN Automap 3\nset.geo\n1,1,1,0\n1\n//-- END Automap\n");
}

TEST_F(CGameSaveTest, WhereAScriptSentAWalkerFollowsTheLastSection) {
    hero_->resumeWalk({.target = hero_,
                       .door = nullptr,
                       .state = EWalkState::kWalking,
                       .min_distance = 1.5F,
                       .max_distance = 5.0F,
                       .timeout = 2.0F,
                       .is_turn = false});
    game_.saveGame(session_, "slot.noc");
    ASSERT_EQ(written_.size(), 1U);
    EXPECT_EQ(readSave(written_.begin()->first),
              expected("// Hero count, local hero index, hero list\n1, 0\nHero\n") +
                  "//-- BEGIN Walks 1\n\"Hero\",\"Hero\",\"(none)\",1,1.5,5,2,0\n"
                  "//-- END Walks\n");
}

TEST_F(CGameSaveTest, TheCamerasLightAndGroupsAreSaved) {
    showACamera();
    set_.getCameras()[0].setAmbientValue(0.5F);
    set_.getCameras()[0].setCameraGroup(3);
    game_.saveGame(session_, "slot.noc");
    ASSERT_EQ(written_.size(), 1U);
    EXPECT_THAT(readSave(written_.begin()->first),
                HasSubstr("// Camera ambient light\n0.5\n// Camera groups\n3\n"));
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
    EXPECT_THAT(written_.begin()->first, HasSubstr("SLOT.nsav"));
    EXPECT_EQ(game_.getCurrentSaveFile(), "SLOT.nsav");
}

// The current save file is offered when it is a save, an original game's given this one's
// extension.
TEST_F(CGameSaveTest, TheCurrentSaveIsOffered) {
    game_.saveGame(session_, "first.noc");
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    type("\r");
    game_.saveGame(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "FIRST.nsav");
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
    EXPECT_THAT(written_.begin()->first, HasSubstr("SLOT01.NSAV"));
    EXPECT_EQ(game_.getCurrentSaveFile(), "SLOT01.NSAV");
}

TEST_F(CGameSaveTest, BackingOutOfTheListSavesNothing) {
    pressInTurn({engine::EInputCodeType::DIK_ESCAPE});
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    game_.saveGame(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

// The autosave's frames, half a second each so each due autosave writes on the frame it falls due,
// the option on as it starts, the camera 480 lines high so the message takes the theme font.
class CAutosaveTest : public CGameSaveTest {
protected:
    CAutosaveTest() {
        game_.autosave = 1;
        game_.slamDT(kAutosaveDelay);
        session_.camera.init(kCameraHeight);
    }

    // 1 when AUTO.NSAV has been written since the last look, else 0.
    [[nodiscard]] int autosaves() {
        int count = 0;
        for (const auto &[path, text] : written_) {
            if (path.ends_with("AUTO.NSAV")) {
                ++count;
            }
        }
        written_.clear();
        return count;
    }

    static constexpr int kCameraHeight = 480;
    static constexpr float kAutosaveDelay = 0.5F;
    static constexpr float kQuarterSecond = 0.25F;
};

// A session no save started is autosaved on its first frame, and once only; the autosave is the
// save in play, and says so.
TEST_F(CAutosaveTest, ASessionIsAutosavedAsItStarts) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    ::testing::NiceMock<engine::MockFont> theme_text;
    game_parts_.getFonts().getThemeFont()->setWinFont(theme_text);
    EXPECT_CALL(theme_text, drawText(std::string_view("Autosaved"), _, _, _, _));
    game_.startAutosaves();
    game_.pollAutosave(session_);
    game_.renderOverlay(session_);
    EXPECT_EQ(autosaves(), 1);
    EXPECT_EQ(game_.getCurrentSaveFile(), "AUTO.NSAV");
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 0);
}

// Each cutscene is autosaved as its letterbox drops, not while it is up; a session that starts
// under one waits for it to drop.
TEST_F(CAutosaveTest, ACutsceneIsAutosavedAsItsLetterboxDrops) {
    game_.letterbox_mode = ELetterbox::On;
    game_.startAutosaves();
    game_.pollAutosave(session_);
    game_.letterbox_mode = ELetterbox::Bottom;
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 0);
    game_.letterbox_mode = ELetterbox::Off;
    game_.pollAutosave(session_);
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 1);
    game_.letterbox_mode = ELetterbox::On;
    game_.pollAutosave(session_);
    game_.letterbox_mode = ELetterbox::Off;
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 1);
}

// A due autosave waits half a second of frames; a cutscene before then starts the wait again from
// its end.
TEST_F(CAutosaveTest, AnAutosaveWaitsHalfASecond) {
    game_.slamDT(kQuarterSecond);
    game_.startAutosaves();
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 0);
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 1);
    game_.letterbox_mode = ELetterbox::On;
    game_.pollAutosave(session_);
    game_.letterbox_mode = ELetterbox::Off;
    game_.pollAutosave(session_);
    game_.letterbox_mode = ELetterbox::On;
    game_.pollAutosave(session_);
    game_.letterbox_mode = ELetterbox::Off;
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 0);
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 1);
}

// With the option off, or the hero dead, nothing is autosaved, and the chance passes.
TEST_F(CAutosaveTest, OffOrWithTheHeroDeadNothingIsAutosaved) {
    game_.autosave = 0;
    game_.startAutosaves();
    game_.pollAutosave(session_);
    game_.autosave = 1;
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 0);
    hero_->death_state = EDeathState::DEATH_STATE_DEAD;
    game_.startAutosaves();
    game_.pollAutosave(session_);
    hero_->death_state = EDeathState::DEATH_STATE_ALIVE;
    game_.pollAutosave(session_);
    EXPECT_EQ(autosaves(), 0);
}

// A write that fails shows its error box and no "Autosaved".
TEST_F(CAutosaveTest, AnAutosaveThatWontWriteSaysNothingOfIt) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    ::testing::NiceMock<engine::MockFont> theme_text;
    game_parts_.getFonts().getThemeFont()->setWinFont(theme_text);
    EXPECT_CALL(theme_text, drawText(std::string_view("Autosaved"), _, _, _, _)).Times(0);
    ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
        .WillByDefault(
            [] -> std::unique_ptr<platform::IFile> { return std::make_unique<CFullFile>(); });
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.startAutosaves();
    game_.pollAutosave(session_);
    game_.renderOverlay(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

} // namespace
} // namespace nocturne::core
