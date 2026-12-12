#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/savetext.h"
#include "core/dlight/demonlight.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/hero/heroplaceholder.h"
#include "core/location.h"
#include "core/mission/demonmission.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/moonfiles.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <format>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::InSequence;
using ::testing::Return;
using ::testing::StartsWith;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

using CTestStartHero = CTestHero;

// The mission Test, whose sets are first.set and second.set, the second with the camera cam, and
// whose door and place for the first hero are in that second set. Prompts are answered at once.
class CDemonMissionStartTest : public CMissionFixture {
protected:
    CDemonMissionStartTest() {
        common::CTextScanner scanner("; mission\n7,4\n; name\nTest\n; sets\n2\nfirst.set\n"
                                     "second.set\n; types\n0\n; actors\n0\n; carried\n0\n");
        mission_.readMissionFile(scanner, true);
        givenFile("models\\first.set", SSetFile{}.text());
        // The camera's saved PVS is the geometry's one cube, so showing it draws no more.
        givenFile("models\\second.set",
                  SSetFile{.cameras = "1\n" + cameraText("cam"), .pvs = "1\n\t0\n"}.text());
        givenFile("data\\pier.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                            {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
        ON_CALL(raw_input_, getNextKeypress(_)).WillByDefault(Return('x'));
        auto door = std::make_unique<CTestActor>(kTestBaseType);
        door->setActorName("Door");
        door->setLocation({.position = {}, .area_id = 1});
        door_ = door.get();
        mission_.addActorToList(std::move(door));
    }

    // The hero, at the place for the first hero in the second set.
    void addHero() {
        auto placeholder = std::make_unique<CHeroPlaceholder>();
        placeholder->setIndex(0);
        placeholder->setLocation({.position = {}, .area_id = 1});
        mission_.addActorToList(std::move(placeholder));
        auto hero = std::make_unique<CTestStartHero>(actor_);
        hero_ = hero.get();
        ASSERT_TRUE(mission_.createHeros(std::move(hero)));
    }

    CTestActor *door_ = nullptr;
    CTestStartHero *hero_ = nullptr;
};

// The actors are set up, then the hero's set loads and the script's initSection runs.
TEST_F(CDemonMissionStartTest, StartingSetsUpTheActorsLoadsTheHerosSetAndRunsTheScript) {
    addHero();
    givenFile("world\\Test.scr", ":initSection\nsetCameraGroup(cam, 3)\n:initSectionEnd\n");
    EXPECT_CALL(set_parts_.loading_screen, update(_, false)).Times(::testing::AnyNumber());
    {
        const InSequence order;
        EXPECT_CALL(set_parts_.loading_screen, update(StrEq("Setting up actors"), false))
            .Times(::testing::AtLeast(1));
        EXPECT_CALL(set_parts_.loading_screen, update(StrEq("Loading script"), false));
    }
    EXPECT_TRUE(mission_.startMission());
    EXPECT_EQ(door_->getSetupCount(), 1);
    EXPECT_EQ(hero_->setups, 1);
    EXPECT_EQ(mission_.getCurrentSetIndex(), 1);
    ASSERT_EQ(set_.getCameras().size(), 1U);
    EXPECT_EQ(set_.getCameras()[0].getCameraGroup(), 3);
}

// The last mission's actor variables are forgotten.
TEST_F(CDemonMissionStartTest, StartingForgetsTheEventsActorVariables) {
    addHero();
    events_.setActorVariable("@door", door_);
    EXPECT_TRUE(mission_.startMission());
    EXPECT_EQ(events_.getActorByVarName("@door"), nullptr);
}

TEST_F(CDemonMissionStartTest, AMissionWithNoHeroesCantStart) {
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    EXPECT_FALSE(mission_.startMission());
    EXPECT_EQ(door_->getSetupCount(), 0);
}

// createHeros found no place for the hero it was asked for.
TEST_F(CDemonMissionStartTest, AMissionWhoseHeroWasntMadeCantStart) {
    EXPECT_FALSE(mission_.createHeros(nullptr));
    EXPECT_FALSE(mission_.startMission());
    EXPECT_EQ(door_->getSetupCount(), 0);
}

// A script that isn't text doesn't load, and nothing in it runs.
TEST_F(CDemonMissionStartTest, AScriptThatWontLoadStopsTheStart) {
    addHero();
    givenFile("world\\Test.scr", std::string("\0\x01\x02", 3));
    EXPECT_FALSE(mission_.startMission());
    EXPECT_EQ(mission_.getCurrentSetIndex(), 1);
}

// A saved game's script was checked when it was first started.
TEST_F(CDemonMissionStartTest, WhileAGameLoadsTheScriptIsntCheckedAgain) {
    addHero();
    givenFile("world\\Test.scr", "noSuchCommand\n");
    game_.is_loading = true;
    EXPECT_TRUE(mission_.startMission());
    game_.is_loading = false;
    EXPECT_THAT([this] { static_cast<void>(mission_.startMission()); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Test.scr failed syntax check on line 1: Unknown command on line 1: "
                          "noSuchCommand")));
}

// An actor in the second set read as a version 6 CDemonActor: created by the chance given once the
// event given holds.
class CDemonMissionRunTest : public CDemonMissionStartTest {
protected:
    CDemonMissionRunTest() {
        ON_CALL(game_parts_.getScreen(), getWindowHeight()).WillByDefault(Return(480));
        ON_CALL(game_parts_.getScreen(), getBitsPerPixel()).WillByDefault(Return(32));
    }

    CTestActor &addCreatedLater(std::string_view name, std::string_view chance,
                                std::string_view event) {
        auto actor = std::make_unique<CTestActor>(kTestBaseType);
        actor->onArchive(
            [&placed = *actor](CActorArchive &archive) { placed.CDemonActor::archive(archive); });
        actor_.setSavedVersion(CDemonActor::kType, 6);
        const std::string text =
            std::format("{{ CTestBase \"{0}\"\n1,0,0,0\n0,0,0\n90\n0\n{1}\n\"{2}\"\n"
                        "}} CTestBase \"{0}\"\n",
                        name, chance, event);
        common::CTextScanner scanner(text);
        actor->load(scanner,
                    {.actor_classes = actor_, .actors = mission_, .crt_random = crt_random_});
        CTestActor &added = *actor;
        mission_.addActorToList(std::move(actor));
        return added;
    }

    // The session's frames until the window closes after that many, each a quarter second; during
    // is called as the first is presented, while the mission is still there.
    void givenASession(int frames, std::function<void()> during) {
        givenSessionAssets();
        ON_CALL(game_parts_.getScreen(), getBitsPerPixel()).WillByDefault(Return(32));
        givenAFrontEnd();
        during_ = std::move(during);
        closes_after_ = frames;
        ON_CALL(game_parts_.getScreen(), swapBuffers()).WillByDefault([this] {
            if (frames_++ == 0 && during_) {
                during_();
            }
            time_ += kFrameTicks;
        });
        ON_CALL(game_parts_.getRawInput(), getInputDisabled()).WillByDefault([this] {
            return frames_ >= closes_after_;
        });
    }

    // Runs the mission, which, with no script started to give the cameras a focus, shows the first
    // camera, and ends the session as the window closes after the first frame.
    void run(std::function<void()> during) {
        check_ = std::move(during);
        givenASession(1, [this] {
            EXPECT_EQ(set_.getSelectedCameraIndex(), 0);
            check_();
        });
        mission_.run(game_, session_);
    }

    // A script that ends the mission once a frame with time runs it.
    void givenAnEndingScript() {
        givenFile("world\\end.scr", "end\n");
        ASSERT_TRUE(script_.loadScript("end.scr", true));
        script_.initRuntime();
    }

    // A quarter second.
    static constexpr int kFrameTicks = 0x4000 * 18;
    // Past this many frames a session that should have ended itself is stopped.
    static constexpr int kGuardFrames = 20;
    std::function<void()> during_;
    // What run checks on the first frame.
    std::function<void()> check_;
    int frames_ = 0;
    int closes_after_ = 0;
};

// The hero's set is the one played, holding the actors created by now, and the session begins. The
// door's creation is the default: always, with no event.
TEST_F(CDemonMissionRunTest, RunningPlaysTheHerosSetWithTheActorsCreated) {
    addHero();
    const CTestActor &always = addCreatedLater("Always", "1", "none");
    const CTestActor &never = addCreatedLater("Never", "0", "");
    const CTestActor &later = addCreatedLater("Later", "1", "noSuchFlag");
    const CTestActor &now = addCreatedLater("Now", "1", "true");
    auto elsewhere = std::make_unique<CTestActor>(kTestBaseType);
    elsewhere->setLocation({.position = {}, .area_id = 0});
    const CTestActor &other_set = *elsewhere;
    mission_.addActorToList(std::move(elsewhere));
    mission_.setMissionName("Next");
    run([&] {
        EXPECT_EQ(mission_.getCurrentSetIndex(), 1);
        EXPECT_EQ(mission_.getPendingMissionName(), "");
        EXPECT_EQ(always.getLifecycleState(), EActorLifecycleState::kCreated);
        EXPECT_EQ(never.getLifecycleState(), EActorLifecycleState::kDestroyed);
        EXPECT_EQ(later.getLifecycleState(), EActorLifecycleState::kNotCreated);
        EXPECT_EQ(now.getLifecycleState(), EActorLifecycleState::kCreated);
        EXPECT_EQ(other_set.getLifecycleState(), EActorLifecycleState::kNotCreated);
        const std::span<CDemonActor *const> in_set = set_.getActors();
        EXPECT_NE(std::ranges::find(in_set, &always), in_set.end());
        EXPECT_NE(std::ranges::find(in_set, &now), in_set.end());
        EXPECT_EQ(std::ranges::find(in_set, &other_set), in_set.end());
        EXPECT_EQ(std::ranges::find(in_set, &never), in_set.end());
        EXPECT_EQ(std::ranges::find(in_set, &later), in_set.end());
        EXPECT_NE(std::ranges::find(in_set, door_), in_set.end());
        EXPECT_EQ(set_parts_.flashlight->getCameraName(), "Flashlight");
    });
}

// An actor created already stays in the set; one destroyed stays out.
TEST_F(CDemonMissionRunTest, AnActorsCreationIsDecidedOnce) {
    addHero();
    door_->setLifecycleState(EActorLifecycleState::kCreated);
    CTestActor &gone = addCreatedLater("Gone", "1", "none");
    gone.setLifecycleState(EActorLifecycleState::kDestroyed);
    run([&] {
        EXPECT_NE(std::ranges::find(set_.getActors(), door_), set_.getActors().end());
        EXPECT_EQ(gone.getLifecycleState(), EActorLifecycleState::kDestroyed);
    });
}

// Once the session is over, the mission and its hero are gone.
TEST_F(CDemonMissionRunTest, AfterTheSessionTheMissionIsCleared) {
    addHero();
    run([] {});
    EXPECT_TRUE(mission_.getActors().empty());
    EXPECT_EQ(mission_.getHeroCount(), 0);
    EXPECT_EQ(mission_.getLocalHero(), nullptr);
    EXPECT_EQ(mission_.getMissionName(), "");
}

// A script that ends the session with no mission to go on to is the mission's end.
TEST_F(CDemonMissionRunTest, AnEndedSessionWithNoMissionToGoOnToEndsIt) {
    addHero();
    givenAnEndingScript();
    givenASession(kGuardFrames, [] {});
    mission_.run(game_, session_);
    EXPECT_LT(frames_, kGuardFrames);
    EXPECT_EQ(mission_.getLocalHero(), nullptr);
}

// A script that finishes the act ends the missions on the game's stats, a key waited for under
// them, the act's time added to the game's.
TEST_F(CDemonMissionRunTest, AFinishedActEndsTheMissionsOnTheGamesStats) {
    addHero();
    givenFile("world\\finish.scr", "finishedAct()\n");
    ASSERT_TRUE(script_.loadScript("finish.scr", true));
    script_.initRuntime();
    givenFile("art\\stats.raw", std::string(std::size_t{640} * 480, '\x01'));
    givenFile("art\\stats.act", std::string(768, '\x10'));
    givenASession(kGuardFrames, [] {});
    EXPECT_CALL(game_parts_.getRawInput(), getNextKeypress(_)).WillOnce(Return('x'));
    mission_.run(game_, session_);
    EXPECT_LT(frames_, kGuardFrames);
    EXPECT_EQ(game_.act_end, EActEnd::Finished);
    CSaveText save;
    game_.saveGameStats(save);
    EXPECT_THAT(save.getText(), StartsWith("Game stats\n0.000000,0.250000,"));
}

// A session that ends asking for Next.msn, whose own script ends it at once with no mission to go
// on to. The hero each session plays, and how far the hero has been set up, are noted.
class CDemonMissionChainTest : public CDemonMissionRunTest {
protected:
    CDemonMissionChainTest() {
        addHero();
        givenAnEndingScript();
        givenFile("world\\Next.msn",
                  "; mission\n7,4\n; name\nNext\n; sets\n2\nfirst.set\nsecond.set\n; types\n0\n"
                  "; actors\n1\n; carried\n0\n; list\nCHeroPlaceholder \"Start\"\n; bodies\n"
                  "{ CHeroPlaceholder \"Start\"\n1,0,0,0\n0,0,0\n0\n0\n} CHeroPlaceholder "
                  "\"Start\"\n");
        givenFile("world\\Next.scr", "end\n");
        givenMoonModel([this](const std::string &name,
                              const std::string &contents) { givenFile(name, contents); },
                       "moon.kfm", 1);
        givenFile("art\\MOONGLOW.RAW", std::string(std::size_t{32} * 32, '\x01'));
        givenPicture("stats");
        givenPicture("load2");
        givenASession(kGuardFrames, [this] { mission_.setMissionName("Next.msn"); });
        on_frame_ = [this] {
            if (mission_.getMissionName() == "Next") {
                next_hero_ = mission_.getLocalHero();
                next_setups_ = hero_->setups;
            }
        };
        ON_CALL(game_parts_.getScreen(), swapBuffers()).WillByDefault([this] {
            if (frames_++ == 0) {
                during_();
            }
            on_frame_();
            time_ += kFrameTicks;
        });
        common::CTextScanner stats("Game stats\n0,5,0,0\n");
        game_.loadGameStats(stats);
    }

    void givenPicture(std::string_view name) {
        givenFile(std::format("art\\{}.raw", name), std::string(std::size_t{640} * 480, '\x01'));
        givenFile(std::format("art\\{}.act", name), std::string(768, '\x10'));
    }

    // The game's time once the missions are over.
    [[nodiscard]] float gameTime() const {
        CSaveText save;
        game_.saveGameStats(save);
        common::CTextScanner scanner(save.getText());
        scanner.skipLine();
        float play_time = 0.0F;
        float game_time = 0.0F;
        common::scanFormat(scanner, "%f,%f", play_time, game_time);
        return game_time;
    }

    std::function<void()> on_frame_;
    const CHero *next_hero_ = nullptr;
    int next_setups_ = 0;
};

// The hero goes on to the next mission and is set up again for it; away from headquarters the
// act's time is counted and a key waited for once the mission has started.
TEST_F(CDemonMissionChainTest, AnEndedSessionGoesOnToTheMissionItAskedForWithItsHero) {
    const CHero *hero = hero_;
    EXPECT_CALL(game_parts_.getRawInput(), getNextKeypress(_)).WillOnce(Return('x'));
    mission_.run(game_, session_);
    EXPECT_EQ(next_hero_, hero);
    EXPECT_EQ(next_setups_, 2);
    EXPECT_GT(gameTime(), 5.0F);
    EXPECT_EQ(mission_.getLocalHero(), nullptr);
    EXPECT_TRUE(mission_.getActors().empty());
}

// After a set the packages make a place missions start from, as headquarters is, its name in
// any case, nothing is counted or waited for.
TEST_F(CDemonMissionChainTest, AfterASetMissionsStartFromTheNextMissionGoesStraightOn) {
    game_parts_.getContent().sets.push_back({.id = "SECOND", .act_stats = std::nullopt});
    EXPECT_CALL(game_parts_.getRawInput(), getNextKeypress(_)).Times(0);
    mission_.run(game_, session_);
    EXPECT_NE(next_hero_, nullptr);
    EXPECT_EQ(gameTime(), 5.0F);
}

// Packages without sets, as BW2's, show no stats and leave the act's time uncounted; the wait
// the packages ask for still comes.
TEST_F(CDemonMissionChainTest, WithoutSetsTheActIsntCounted) {
    game_parts_.getContent().sets.clear();
    EXPECT_CALL(game_parts_.getRawInput(), getNextKeypress(_)).WillOnce(Return('x'));
    mission_.run(game_, session_);
    EXPECT_NE(next_hero_, nullptr);
    EXPECT_EQ(gameTime(), 5.0F);
}

// A set naming a layout no package has is as one without stats.
TEST_F(CDemonMissionChainTest, ASetNamingAMissingLayoutShowsNoStats) {
    game_parts_.getContent().sets = {{.id = "default", .act_stats = "missing"}};
    EXPECT_CALL(game_parts_.getRawInput(), getNextKeypress(_)).WillOnce(Return('x'));
    mission_.run(game_, session_);
    EXPECT_NE(next_hero_, nullptr);
    EXPECT_EQ(gameTime(), 5.0F);
}

// A next mission whose script won't load ends the run there, its error answered and no key
// waited for to go on.
TEST_F(CDemonMissionChainTest, ANextMissionThatCantStartEndsTheRun) {
    givenFile("world\\Next.scr", std::string("\0\x01\x02", 3));
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    EXPECT_CALL(game_parts_.getRawInput(), getNextKeypress(_)).Times(0);
    mission_.run(game_, session_);
    EXPECT_EQ(next_hero_, nullptr);
}

TEST_F(CDemonMissionRunTest, RunningWithoutAHeroIsFatal) {
    EXPECT_THAT([this] { mission_.run(game_, session_); },
                ThrowsMessage<common::CFatalError>(StrEq("CDemonMission::run - hero list empty")));
    EXPECT_FALSE(mission_.createHeros(nullptr));
    EXPECT_THAT([this] { mission_.run(game_, session_); },
                ThrowsMessage<common::CFatalError>(StrEq("CDemonMission::run - no gLocalHero")));
}

TEST_F(CDemonMissionRunTest, MoreThanTwoThousandActorsCreatedInTheSetIsFatal) {
    addHero();
    mission_.loadSet(1);
    for (int i = 0; i < 2000; ++i) {
        auto actor = std::make_unique<CTestActor>(kTestBaseType);
        actor->setLocation({.position = {}, .area_id = 1});
        actor->setLifecycleState(EActorLifecycleState::kCreated);
        mission_.addActorToList(std::move(actor));
    }
    door_->setLifecycleState(EActorLifecycleState::kCreated);
    EXPECT_THAT([this] { mission_.run(game_, session_); },
                ThrowsMessage<common::CFatalError>(StrEq(
                    "CDemonMission::buildActiveSetActorList - Too many actors in current set!")));
}

TEST_F(CDemonMissionStartTest, TheScriptIsTheMissionsNameAsAScr) {
    givenFile("world\\Test.scr", "wait(1)\n");
    EXPECT_TRUE(mission_.loadScript(false));
    givenFile("world\\Test.scr", std::string("\0", 1));
    EXPECT_FALSE(mission_.loadScript(true));
}

} // namespace
} // namespace nocturne::core
