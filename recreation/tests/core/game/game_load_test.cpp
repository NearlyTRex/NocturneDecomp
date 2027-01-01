#include "common/text/textscanner.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/dlight/demonlight.h"
#include "core/dtrace/demonraytrace.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/game/savefile.h"
#include "core/gore/gore.h"
#include "core/hero/heroplaceholder.h"
#include "core/level/levelloader.h"
#include "core/mission/demonmission.h"
#include "core/npc/npc.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/deformablemodelmanager.h"
#include "engine/font/bitfont.h"
#include "engine/ini/ini.h"
#include "engine/keys/inputcodetype.h"
#include "engine/package/gamecontent.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "shape/edittool/fileselection.h"
#include "shape/edittool/strlist.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/mockloadingscreen.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/twodfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <ctime>
#include <format>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::ElementsAre;
using ::testing::Return;

constexpr engine::EInputCodeType kReturn = engine::EInputCodeType::DIK_RETURN;
constexpr engine::EInputCodeType kQuickLoad = engine::EInputCodeType::DIK_F9;
constexpr engine::EInputCodeType kDown = engine::EInputCodeType::DIK_DOWN;
constexpr engine::EInputCodeType kEscape = engine::EInputCodeType::DIK_ESCAPE;
// The mission Test, in the set lit.set, before its hero is made.
constexpr std::string_view kMission =
    "; mission\n7,4\n; name\nTest\n; sets\n1\nlit.set\n; types\n0\n; actors\n0\n; carried\n0\n";
// What saveGame writes for the fixture's one hero.
constexpr std::string_view kHeroes = "// Hero count, local hero index, hero list\n1, 0\nHero\n";
// What a save's stats are, and the stats a test starts from.
constexpr std::string_view kSavedStats = "Game stats\n12.5,40.25,3,7\n";
constexpr std::string_view kOtherStats = "Game stats\n1,2,4,8\n";

// The mission Test, its hero Hero in lit.set, whose one camera sees its one spotlight, played a
// session at a time on a 640x480 screen: a session's window closes after as many frames from its
// load as the test gives. Saves are written to and read from save\, and boxes answered at once.
class CGameLoadTest : public CMissionFixture {
protected:
    // A frame's ticks: a quarter second.
    static constexpr int kFrameTicks = 0x4000 * 18;
    // A session closed after its first frame, and the startup picture it ends on.
    static constexpr int kOneFramePlayed = 2;

    CGameLoadTest() : CMissionFixture(640, 480) {
        actor_.registerActorClass(kTestHeroType);
        ON_CALL(game_screen_, getWindowWidth()).WillByDefault(Return(640));
        ON_CALL(game_screen_, getWindowHeight()).WillByDefault(Return(480));
        ON_CALL(game_screen_, getBitsPerPixel()).WillByDefault(Return(32));
        ON_CALL(game_screen_, setScreenResolution(_, _, _)).WillByDefault(Return(true));
        ON_CALL(game_screen_, swapBuffers()).WillByDefault([this] {
            ++frames_;
            time_ += kFrameTicks;
            if (on_frame_) {
                on_frame_();
            }
        });
        ON_CALL(game_parts_.getRawInput(), getInputDisabled()).WillByDefault([this] {
            return frames_ >= closes_after_;
        });
        ON_CALL(loading_screen_, show(_, _, _)).WillByDefault([this](int, bool, int) {
            frames_ = 0;
            load_fonts_.push_back(editor_tools_.getEditorFont());
        });
        ON_CALL(raw_input_, getNextKeypress(_)).WillByDefault(Return('x'));
        ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
            .WillByDefault([this](std::string_view path, platform::EFileMode) {
                return std::make_unique<engine::CRecordingFile>(written_[std::string(path)]);
            });
        givenSessionAssets();
        givenAFrontEnd();
        // The lamp burns steadily, on for the whole of its cycle, so a frame leaves it as it is.
        std::string lamp = lightText("Lamp", 0);
        lamp.replace(lamp.find("0.5,2\n"), std::string_view("0.5,2\n").size(), "2,2\n");
        givenFile(
            "models\\lit.set",
            SSetFile{.lights = "1\n" + lamp, .cameras = "1\n" + cameraText("a"), .pvs = "1\n\t0\n"}
                .text());
        givenFile("data\\pier.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                            {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
        givenFile("art\\glow.raw", std::string(std::size_t{64} * 64, '\x40'));
        givenFile("art\\dim.raw", std::string(std::size_t{64} * 64, '\x08'));
        common::CTextScanner scanner(kMission);
        mission_.readMissionFile(scanner, true);
        auto placeholder = std::make_unique<CHeroPlaceholder>();
        placeholder->setIndex(0);
        placeholder->setLocation({.position = {}, .area_id = 0});
        mission_.addActorToList(std::move(placeholder));
        auto hero = std::make_unique<CTestHero>(actor_);
        hero->setActorName("Hero");
        common::CTextScanner motion("\"walk\",0\n");
        hero->getModel().load(motion);
        EXPECT_TRUE(mission_.createHeros(std::move(hero)));
        set_.load("lit.set");
        script_.initRuntime();
        givenStats(kSavedStats);
    }

    void givenStats(std::string_view stats) {
        common::CTextScanner scanner(stats);
        game_.loadGameStats(scanner);
    }

    [[nodiscard]] std::string stats() const {
        CSaveText save;
        game_.saveGameStats(save);
        return save.getText();
    }

    // The game saved as save\name by saveGame, then put where a load reads it.
    void saveAs(std::string_view name) {
        written_.clear();
        game_.saveGame(session_, name);
        ASSERT_EQ(written_.size(), 1U);
        givenFile(std::format("save\\{}", name), written_.begin()->second);
    }

    // The game as a save of that version holds it, uncompressed, which a load reads too: the
    // parts saveGame writes that the version has, with the heroes and the lights given.
    [[nodiscard]] std::string saveText(int version, std::string_view heroes = kHeroes,
                                       std::string_view lights = "Light state\n1\n0\n") {
        CSaveText save;
        save.write(std::format("// .NOC file version\n{}\n", version));
        mission_.writeFile(save);
        save.write(heroes);
        events_.saveState(save);
        script_.saveState(save);
        if (version == 4) {
            save.write("--- Gore ---\n1\n1,2,3\n0,1\n2,0.5,1,2,3\n0\n");
        }
        if (version >= 7) {
            CFireEffect::save(save);
        }
        if (version >= 6) {
            save.write(lights);
        }
        if (version >= 8) {
            game_.saveGameStats(save);
        }
        if (version >= 9) {
            set_.saveStateInfo(save);
        }
        return save.getText();
    }

    void givenSave(std::string_view name, const std::string &text) {
        givenFile(std::format("save\\{}", name), text);
    }

    // As givenSave, and listed in save\ as written at the time, for the load list.
    void givenListedSave(const std::string &name, const std::string &text, std::time_t time) {
        givenSave(name, text);
        listed_.push_back({.name = name, .size = text.size(), .modified = time});
        ON_CALL(file_system_, findFiles(std::string_view("save\\*.noc")))
            .WillByDefault(Return(listed_));
    }

    std::vector<platform::SFileInfo> listed_;

    // The game's stats as the first frame of the session after a load has them.
    [[nodiscard]] std::string statsOnFirstFrame(std::string_view name) {
        std::string played;
        on_frame_ = [&] {
            if (frames_ == 1) {
                played = stats();
            }
        };
        game_.loadGame(owners_, name);
        on_frame_ = nullptr;
        return played;
    }

    // Whether the set's spotlight is on, as the first frame of the session after a load shows it.
    [[nodiscard]] std::optional<bool> lampOnFirstFrame(std::string_view name) {
        std::optional<bool> lamp;
        on_frame_ = [&] {
            if (frames_ == 1 && !set_.getMasterLights().empty()) {
                lamp = set_.getMasterLights().front()->isLightEnabled();
            }
        };
        game_.loadGame(owners_, name);
        on_frame_ = nullptr;
        return lamp;
    }

    ::testing::NiceMock<engine::MockScreenDevice> &game_screen_ = game_parts_.getScreen();
    int frames_ = 0;
    int closes_after_ = 1;
    std::function<void()> on_frame_;
    std::map<std::string, std::string> written_;
    // The editor's font as each load's loading screen showed.
    std::vector<engine::CBitFont *> load_fonts_;
    ::testing::NiceMock<MockLoadingScreen> loading_screen_;
    engine::CIni ini_{file_system_};
    SChapterSelectOwners owners_{.messages = messages_,
                                 .editor_tools = editor_tools_,
                                 .pick_list = pick_list_owners_,
                                 .file_selection = file_selection_,
                                 .ini = ini_,
                                 .loading_screen = loading_screen_,
                                 .mission = mission_,
                                 .session = session_};
};

// The save's mission, with its hero the local one, is played, its own file the save now; the
// script isn't checked while it loads.
TEST_F(CGameLoadTest, ASavedGameIsLoadedAndPlayed) {
    saveAs("slot.noc");
    mission_.removeAllActors();
    givenStats(kOtherStats);
    bool loading = false;
    std::string hero;
    on_frame_ = [&] {
        loading = game_.is_loading;
        if (mission_.getLocalHero() != nullptr) {
            hero = mission_.getLocalHero()->getActorName();
        }
    };
    EXPECT_CALL(loading_screen_, show(9, false, CLevelLoader::kRandomImage));
    game_.loadGame(owners_, "slot.noc");
    EXPECT_EQ(frames_, kOneFramePlayed);
    EXPECT_TRUE(loading);
    EXPECT_EQ(hero, "Hero");
    EXPECT_FALSE(game_.is_loading);
    EXPECT_EQ(game_.getCurrentSaveFile(), "slot.noc");
    EXPECT_EQ(mission_.getHeroCount(), 0);
}

// The session a save starts has that save already, so isn't autosaved as it starts.
TEST_F(CGameLoadTest, ASessionASaveStartedIsntAutosaved) {
    saveAs("slot.noc");
    mission_.removeAllActors();
    written_.clear();
    game_.autosave = 1;
    game_.loadGame(owners_, "slot.noc");
    EXPECT_EQ(frames_, kOneFramePlayed);
    EXPECT_TRUE(written_.empty());
    EXPECT_EQ(game_.getCurrentSaveFile(), "slot.noc");
}

// The save's stats are the game's as it plays.
TEST_F(CGameLoadTest, TheSavesStatsAreLoaded) {
    givenSave("slot.noc", saveText(9));
    givenStats(kOtherStats);
    const std::string played = statsOnFirstFrame("slot.noc");
    EXPECT_EQ(played, "Game stats\n12.500000,40.250000,3,7\n");
}

// A save before version 8 leaves the stats as they were. Only version 4 holds its own gore, a
// pool; what there was before the load goes whatever the version.
TEST_F(CGameLoadTest, AnOlderSaveLoadsTheVersionsParts) {
    std::map<int, std::string> saves;
    for (const int version : {3, 4, 5, 6, 7}) {
        saves[version] = saveText(version);
    }
    for (const auto &[version, text] : saves) {
        givenSave("old.noc", text);
        givenStats(kOtherStats);
        session_.fire.createDefaultSmoke({});
        session_.gore.createGroundBloodSplat({}, EBloodType::kRed);
        EXPECT_EQ(statsOnFirstFrame("old.noc"), "Game stats\n1.000000,2.000000,4,8\n") << version;
        EXPECT_TRUE(session_.gore.getSplats().empty()) << version;
        EXPECT_EQ(session_.gore.getPools().size(), version == 4 ? 1U : 0U) << version;
        EXPECT_EQ(frames_, kOneFramePlayed) << version;
        EXPECT_TRUE(session_.fire.getSmoke().empty()) << version;
    }
}

// The lights a save holds are set as its session starts; a save before version 6 leaves them as
// the set has them.
TEST_F(CGameLoadTest, TheSavesLightsAreSetAsItsSessionStarts) {
    givenSave("dark.noc", saveText(9, kHeroes, "Light state\n1\n0\n"));
    givenSave("lit.noc", saveText(9, kHeroes, "Light state\n1\n1\n"));
    givenSave("old.noc", saveText(5));
    EXPECT_EQ(lampOnFirstFrame("dark.noc"), false);
    const std::optional<bool> after_dark = lampOnFirstFrame("old.noc");
    EXPECT_EQ(lampOnFirstFrame("lit.noc"), true);
    const std::optional<bool> after_lit = lampOnFirstFrame("old.noc");
    ASSERT_TRUE(after_dark.has_value());
    EXPECT_EQ(after_dark, after_lit);
}

// The game whose saves these are, and whether the save is exported as its own before it is loaded.
class CGameLoadFormatTest : public CGameLoadTest,
                            public ::testing::WithParamInterface<std::tuple<const char *, bool>> {};

// From every save of the recreation's own, and from the export of a game whose set state has room
// for them; any other export leaves the cameras as the set has them.
TEST_P(CGameLoadFormatTest, TheCamerasLightAndGroupsComeBack) {
    const auto &[game, is_exported] = GetParam();
    set_.getCameras()[0].setAmbientValue(0.5F);
    set_.getCameras()[0].setCameraGroup(3);
    game_parts_.getContent().save_format = engine::SSaveFormat{.game = game};
    saveAs("slot.noc");
    if (is_exported) {
        const auto exported = exportSave("slot.nsav", written_.begin()->second);
        ASSERT_TRUE(exported.has_value()) << exported.error();
        givenFile("save\\slot.noc", exported->bytes);
    }
    set_.getCameras()[0].setAmbientValue(0.0F);
    set_.getCameras()[0].setCameraGroup(0);
    std::optional<std::pair<float, int>> camera;
    on_frame_ = [&] {
        if (frames_ == 1 && !set_.getCameras().empty()) {
            camera = {set_.getCameras()[0].getAmbientValue(),
                      set_.getCameras()[0].getCameraGroup()};
        }
    };
    game_.loadGame(owners_, "slot.noc");
    on_frame_ = nullptr;
    ASSERT_TRUE(camera.has_value());
    const bool has_room =
        std::string_view(game) == "blairwitch1" || std::string_view(game) == "blairwitch3";
    EXPECT_EQ(camera == std::pair(0.5F, 3), !is_exported || has_room);
}

INSTANTIATE_TEST_SUITE_P(EachGame, CGameLoadFormatTest,
                         ::testing::Combine(::testing::Values("nocturne", "blairwitch1",
                                                              "blairwitch2", "blairwitch3"),
                                            ::testing::Bool()));

// A priest saved in its walk's motion, as the original kept it, stands (the decomp's
// LOAD_WALK) unless the save says where a script had sent it, which it goes on to.
TEST_F(CGameLoadTest, AWalkerGoesOnWhereItWasSentOrStands) {
    givenFile("data\\TEST.SKL",
              "// v\n3\n// counts\n6,1\n// bones\n\"root\",-1\n\"one\",0\n\"two\",1\n\"three\",2\n"
              "\"four\",3\n\"five\",0\n// angles\n1,0,0,0\n1,0,0,0\n1,0,0,0\n1,0,0,0\n1,0,0,0\n"
              "1,0,0,0\n// roots\n0,0,0\n// canceled\n0,0,0\n// motion list version\n2\n"
              "// states\n2\nSTAND\nWALK\n// motions\n2\n"
              "// m\n\"stand\",30,0,0,1\n// exit\n1,0,0\n// cmd\n1,0,0\n// back\n0,0\n"
              "// transitions\n0\n// signals\n0\n// markers\n0\n"
              "// m\n\"walk\",30,1,0,1\n// exit\n1,1,0\n// cmd\n1,0,0\n// back\n0,0\n"
              "// transitions\n0\n// signals\n0\n// markers\n0\n"
              "// origins\n0,0,0\n0,0,0\n0,0,0\n0,0,0\n0,0,0\n0,0,0\n");
    givenFile("models\\priest.dfm", SDfmFile{}.text());
    for (const char *texture : {"SKIN.RAW", "FACE.RAW", "SKIN2.RAW", "FACE2.RAW"}) {
        givenFile(std::format("art\\{}", texture), std::string(std::size_t{32} * 32, '\x01'));
    }
    CDeformableModelManager models{dosio_, demon_renderer_};
    ON_CALL(models_, getDeformableModel)
        .WillByDefault([&models](std::string_view name) -> CDeformableModel & {
            return models.getDeformableModel(name);
        });
    auto priest = std::make_unique<CNPC>(actor_);
    priest->setActorName("Priest");
    priest->getModel().preCache();
    priest->getModel().jumpToMotionByName("walk", 0.0F);
    priest->setLocation({.position = {.z = 10.0F}, .area_id = 0});
    mission_.addActorToList(std::move(priest));
    const std::string plain = saveText(9);
    givenSave("plain.noc", plain);
    givenSave("sent.noc", plain + "//-- BEGIN Walks 1\n\"Priest\",\"Hero\",\"(none)\",1,1,15,9,0\n"
                                  "//-- END Walks\n");
    constexpr int kStand = 0;
    for (const auto &[name, stands, target] :
         {std::tuple{"plain.noc", true, ""}, std::tuple{"sent.noc", false, "Hero"}}) {
        std::optional<bool> told_to_stand;
        std::string played_target;
        on_frame_ = [&] {
            auto *walker = castToClass<CNPC>(mission_.findActorByName("Priest"));
            if (frames_ == 1 && walker != nullptr) {
                told_to_stand = walker->getModel().getStateIndex() == kStand;
                if (const CDemonActor *sent_to = walker->getWalkTarget(); sent_to != nullptr) {
                    played_target = sent_to->getActorName();
                }
            }
        };
        game_.loadGame(owners_, name);
        on_frame_ = nullptr;
        EXPECT_EQ(told_to_stand, stands) << name;
        EXPECT_EQ(played_target, target) << name;
    }
    mission_.removeAllActors();
}

// The block after the last section is read once the mission has started on the save's set, framed
// or unframed as the decomp wrote it; a save without one leaves nothing seen but what the first
// frame shows the hero, its own cube. The complete flag shows a block was read, as the cube holds
// no wall for a look to complete the map.
TEST_F(CGameLoadTest, WhatTheAutomapHadSeenIsLoaded) {
    set_parts_.content.automap = engine::SAutomap{};
    set_parts_.content.automap_look = engine::SAutomapLook{};
    set_parts_.automap.reset("pier.geo");
    // Written before any is played, as a save after play is of the mission as it then stands.
    const std::string plain = saveText(9);
    givenSave("framed.noc",
              plain + "//-- BEGIN Automap 3\npier.geo\n1,1,1,1\n0 1\n//-- END Automap\n");
    givenSave("plain.noc", plain);
    givenSave("unframed.noc", plain + "Automap\npier.geo\n1,1,1,1\n0 1 \n");
    const auto mapAfterFirstFrame = [this](std::string_view name) {
        std::vector<std::string> map;
        on_frame_ = [&] {
            if (frames_ == 1) {
                map = common::required(set_parts_.automap.save(), "map").lines;
            }
        };
        game_.loadGame(owners_, name);
        on_frame_ = nullptr;
        return map;
    };
    EXPECT_THAT(mapAfterFirstFrame("framed.noc"), ElementsAre("pier.geo", "1,1,1,1", "0 1"));
    EXPECT_THAT(mapAfterFirstFrame("plain.noc"), ElementsAre("pier.geo", "1,1,1,0", "0 1"));
    EXPECT_THAT(mapAfterFirstFrame("unframed.noc"), ElementsAre("pier.geo", "1,1,1,1", "0 1"));
}

// A save of the set's cameras that no longer match warns, then plays on.
TEST_F(CGameLoadTest, ASetWhoseCamerasChangedWarns) {
    std::string text = saveText(9);
    text.replace(text.find("// Camera count, enabled list\n1\n"),
                 std::string_view("// Camera count, enabled list\n1\n").size(),
                 "// Camera count, enabled list\n2\n1\n");
    givenSave("slot.noc", text);
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.loadGame(owners_, "slot.noc");
    EXPECT_EQ(frames_, kOneFramePlayed);
}

// Each box waits for a key, and nothing is played; loading is over, and the editor's font is
// back. The last game's flags are gone all the same.
TEST_F(CGameLoadTest, ASaveThatCantBeReadSaysSo) {
    engine::CBitFont *const font = game_parts_.getFonts().getSmallEditorFont();
    editor_tools_.setEditorFont(font);
    givenSave("inventory.noc", "CInventory 1\n");
    givenSave("two.noc", "// .NOC file version\n2\n");
    givenSave("damaged.nsav", "nsav 1\nnonsense\n");
    for (const char *name : {"missing.noc", "inventory.noc", "two.noc", "damaged.nsav"}) {
        events_.addOrRemoveGameFlag("won", true);
        EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
        game_.loadGame(owners_, name);
        ::testing::Mock::VerifyAndClearExpectations(&raw_input_);
        EXPECT_EQ(frames_, 0) << name;
        EXPECT_FALSE(game_.is_loading) << name;
        EXPECT_EQ(editor_tools_.getEditorFont(), font) << name;
        EXPECT_FALSE(events_.evaluateCondition("won")) << name;
    }
    EXPECT_EQ(mission_.getHeroCount(), 1);
}

// A hero the mission doesn't have, a line with none, or a fifth, ends the load.
TEST_F(CGameLoadTest, AHeroTheSaveNamesThatIsntThereEndsTheLoad) {
    for (const char *heroes : {"// Heroes\n1, 0\nNobody\n", "// Heroes\n1, 0\n\n",
                               "// Heroes\n5, 0\nHero\nHero\nHero\nHero\nHero\n"}) {
        givenSave("slot.noc", saveText(9, heroes));
        EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
        game_.loadGame(owners_, "slot.noc");
        ::testing::Mock::VerifyAndClearExpectations(&raw_input_);
        EXPECT_EQ(frames_, 0) << heroes;
    }
}

// Four heroes, all there, start the mission, the first the local one.
TEST_F(CGameLoadTest, ASaveMayNameFourHeroes) {
    givenSave("slot.noc", saveText(9, "// Heroes\n4, 2\nHero\nHero\nHero\nHero\n"));
    int heroes = 0;
    on_frame_ = [&] { heroes = mission_.getHeroCount(); };
    game_.loadGame(owners_, "slot.noc");
    EXPECT_EQ(heroes, 4);
}

// A save with no heroes says the mission can't run.
TEST_F(CGameLoadTest, AMissionThatWontStartIsntPlayed) {
    givenSave("slot.noc", saveText(9, "// Heroes\n0, 0\n"));
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.loadGame(owners_, "slot.noc");
    EXPECT_EQ(frames_, 0);
    EXPECT_FALSE(game_.is_loading);
}

// The same file again keeps the textures loaded; another frees them.
TEST_F(CGameLoadTest, LoadingTheCurrentSaveAgainKeepsItsTextures) {
    givenSave("slot.noc", saveText(9));
    givenSave("other.noc", saveText(9));
    givenFile("art\\T.RAW", std::string(std::size_t{32} * 32, '\x01'));
    textures_.initTextureCache();
    platform::SMRGLTextureBasic texture{.texture_name = "T.RAW"};
    game_.loadGame(owners_, "slot.noc");
    textures_.ensureTextureLoaded(texture);
    EXPECT_CALL(file_system_, getFileInfo(_)).Times(::testing::AnyNumber());
    EXPECT_CALL(file_system_, getFileInfo(::testing::EndsWith("T.RAW"))).Times(0);
    game_.loadGame(owners_, "SLOT.NOC");
    textures_.ensureTextureLoaded(texture);
    ::testing::Mock::VerifyAndClearExpectations(&file_system_);
    EXPECT_CALL(file_system_, getFileInfo(_)).Times(::testing::AnyNumber());
    EXPECT_CALL(file_system_, getFileInfo(::testing::EndsWith("T.RAW")))
        .Times(::testing::AtLeast(1));
    game_.loadGame(owners_, "other.noc");
    textures_.ensureTextureLoaded(texture);
    EXPECT_EQ(game_.getCurrentSaveFile(), "other.noc");
}

// With no name, the save picked from the load list is played.
TEST_F(CGameLoadTest, ASaveAskedForIsPickedFromTheList) {
    givenListedSave("SLOT01.noc", saveText(9), 1);
    pressInTurn({kReturn});
    game_.loadGame(owners_, std::nullopt);
    EXPECT_EQ(frames_, kOneFramePlayed);
    EXPECT_EQ(game_.getCurrentSaveFile(), "SLOT01.noc");
    EXPECT_TRUE(keys_in_turn_.empty());
}

// One too old to load says so, and the list is shown again.
TEST_F(CGameLoadTest, ASaveTooOldToLoadAsksAgain) {
    givenListedSave("OLD.noc", "CInventory 1\n", 2);
    givenListedSave("GOOD.noc", saveText(9), 1);
    pressInTurn({kReturn, kDown, kReturn});
    game_.loadGame(owners_, std::nullopt);
    EXPECT_EQ(frames_, kOneFramePlayed);
    EXPECT_EQ(game_.getCurrentSaveFile(), "GOOD.noc");
    EXPECT_TRUE(keys_in_turn_.empty());
}

// One that fails otherwise, here for a hero not there, ends the load; so does backing out.
TEST_F(CGameLoadTest, ASaveThatFailsOtherwiseOrBackingOutEndsTheLoad) {
    givenListedSave("SLOT01.noc", saveText(9, "// Heroes\n1, 0\nNobody\n"), 1);
    pressInTurn({kReturn});
    game_.loadGame(owners_, std::nullopt);
    EXPECT_EQ(frames_, 0);
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
    pressInTurn({kEscape});
    game_.loadGame(owners_, std::nullopt);
    EXPECT_EQ(frames_, 0);
    EXPECT_FALSE(game_.is_loading);
}

// With Ctrl held the file dialog lists save\'s .noc files instead, in capitals.
TEST_F(CGameLoadTest, ControlAsksWithTheFileDialog) {
    givenListedSave("SLOT01.noc", saveText(9), 1);
    givenSave("SLOT01.NOC", saveText(9));
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    pressInTurn({kReturn});
    game_.loadGame(owners_, std::nullopt);
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, false);
    EXPECT_EQ(frames_, kOneFramePlayed);
    EXPECT_EQ(game_.getCurrentSaveFile(), "SLOT01.NOC");
}

// Backing out of the file dialog loads nothing; the save in play is offered when it is a .noc.
TEST_F(CGameLoadTest, ControlsFileDialogBackedOutOfLoadsNothing) {
    givenListedSave("SLOT01.noc", saveText(9), 1);
    game_.loadGame(owners_, "SLOT01.noc");
    frames_ = 0;
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    pressInTurn({kEscape});
    game_.loadGame(owners_, std::nullopt);
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, false);
    EXPECT_EQ(frames_, 0);
    EXPECT_TRUE(keys_in_turn_.empty());
}

// F9, confirmed, ends the session for the quick save, which is loaded in the menu's font and
// played in its place; the editor's font is as it was after.
TEST_F(CGameLoadTest, AQuickLoadPlaysTheQuickSaveInTheSessionsPlace) {
    engine::CBitFont *const font = game_parts_.getFonts().getSmallEditorFont();
    editor_tools_.setEditorFont(font);
    givenSave("quicksavedgame.noc", saveText(9));
    givenSave("slot.noc", saveText(9));
    closes_after_ = 3;
    game_parts_.hold(kQuickLoad, true);
    pressInTurn({kReturn});
    on_frame_ = [this] { game_parts_.hold(kQuickLoad, false); };
    game_.loadGame(owners_, "slot.noc");
    EXPECT_EQ(game_.getCurrentSaveFile(), "quicksavedgame.noc");
    // The quick save's session plays its three frames, then ends on the startup picture.
    EXPECT_EQ(frames_, 4);
    engine::CBitFont *const menu_font = game_parts_.getFonts().getMenuFont();
    EXPECT_EQ(load_fonts_, (std::vector<engine::CBitFont *>{menu_font, menu_font}));
    EXPECT_EQ(editor_tools_.getEditorFont(), font);
    EXPECT_FALSE(game_.is_loading);
}

// Of the game's own quick save and an original game's, the one written last, and the game's own of
// two written at once.
TEST_F(CGameLoadTest, AQuickLoadTakesTheNewestQuickSave) {
    const std::string text = saveText(9);
    for (const auto &[own_time, expected] :
         {std::pair{3, "quicksavedgame.nsav"}, std::pair{2, "quicksavedgame.nsav"},
          std::pair{1, "quicksavedgame.noc"}}) {
        givenSave("slot.noc", text);
        for (const auto &[name, time] :
             {std::pair{"quicksavedgame.nsav", own_time}, std::pair{"quicksavedgame.noc", 2}}) {
            givenSave(name, text);
            ON_CALL(file_system_,
                    getFileInfo(std::string_view(std::format("/game/save\\{}", name))))
                .WillByDefault(Return(
                    platform::SFileInfo{.name = name, .size = text.size(), .modified = time}));
        }
        closes_after_ = 3;
        game_parts_.hold(kQuickLoad, true);
        pressInTurn({kReturn});
        on_frame_ = [this] { game_parts_.hold(kQuickLoad, false); };
        game_.loadGame(owners_, "slot.noc");
        EXPECT_EQ(game_.getCurrentSaveFile(), expected);
    }
}

// A quick save that can't be loaded ends the play there.
TEST_F(CGameLoadTest, AQuickSaveThatWontLoadEndsThePlay) {
    givenSave("quicksavedgame.noc", "CInventory 1\n");
    givenSave("slot.noc", saveText(9));
    closes_after_ = 3;
    game_parts_.hold(kQuickLoad, true);
    pressInTurn({kReturn});
    on_frame_ = [this] { game_parts_.hold(kQuickLoad, false); };
    game_.loadGame(owners_, "slot.noc");
    EXPECT_EQ(frames_, 0);
    EXPECT_FALSE(game_.is_loading);
    EXPECT_EQ(mission_.getHeroCount(), 0);
}

} // namespace
} // namespace nocturne::core
