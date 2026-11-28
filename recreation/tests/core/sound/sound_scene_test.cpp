#include "common/math/vector3d.h"
#include "common/math/vector3f.h"
#include "core/dcamera/demoncamera.h"
#include "core/dtrace/demonraytrace.h"
#include "core/set/demonset.h"
#include "core/sound/sound.h"
#include "platform/filesystem.h"
#include "sound/sndmain/sampleinfo.h"
#include "sound/sndmain/sndmain.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/sound/wavfile.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::Return;

// The session's sounds over a set of one camera, shown, with nothing drawn, whose blocks each
// test gives; the sound directory lists a long tone under each name, and the output opens.
class CSoundSceneTest : public CMissionFixture {
protected:
    CSoundSceneTest() {
        ON_CALL(audio_device_, open).WillByDefault(Return(true));
        std::vector<platform::SFileInfo> files;
        for (const std::string_view name :
             {"amb.wav", "rain1.wav", "wind-ctl.wav", "water-2.wav", "gust.wav", "drip.wav",
              "trainext.wav", "railnoiz.wav", "rail1int.wav"}) {
            givenFile(std::format("sound\\{}", name), sound::makeConstantWav(22050, 8192));
            files.push_back({.name = std::string(name)});
        }
        // The noises that pass outside a train last longer than their run along it.
        for (const std::string_view name : {"rail1ext.wav", "bump1.wav"}) {
            givenFile(std::format("sound\\{}", name),
                      sound::makeConstantWav(std::size_t{22050} * 40, 8192));
            files.push_back({.name = std::string(name)});
        }
        ON_CALL(file_system_, findFiles(std::string_view("sound\\*.wav")))
            .WillByDefault(Return(files));
        sound_.findAllSoundFiles();
        // The ground a set aboard a moving vehicle runs over.
        constexpr std::size_t kGroundCells = std::size_t{256} * 256;
        givenFile("data\\junk.raw", std::string(kGroundCells, '\0'));
        givenFile("data\\junk.clr", std::string(kGroundCells * 2, '\0'));
        givenFile("data\\junk.tex", "1\nsand.raw\n");
        givenFile("art\\SAND.RAW", std::string(std::size_t{32} * 32, '\x01'));
        givenSet("pier.geo", "");
    }

    // A set aboard a moving vehicle with its default sounds, and so over the junk ground.
    static constexpr std::string_view kVehicleTail = "\nvehicle\n\n";

    // Frames for a noise to come by, each the longest wait between noises, and one long enough
    // to take a noise 510 units off.
    static constexpr int kGuardFrames = 50;
    static constexpr float kNoiseWait = 5.0F;
    static constexpr float kFarOff = 40.0F;
    // A long run of half-second frames.
    static constexpr int kLongRunFrames = 2000;
    static constexpr float kShortFrame = 0.5F;

    // A depth buffer's value that puts a point as far off as anything drawn, and one that puts
    // it as near as can be.
    static constexpr std::uint32_t kFarDepth = 2;
    static constexpr std::uint32_t kNearDepth = 0x7fffffff;

    // A ceiling at y = 5 over the whole of the set's one cube, met by rays going up.
    static SGeoCube ceilingCube() {
        SGeoCube cube;
        cube.vertex_count = 3;
        cube.vertices = {
            {.x = 0, .y = 5, .z = 0}, {.x = 16, .y = 5, .z = 0}, {.x = 0, .y = 5, .z = 24}};
        cube.triangle_count = 1;
        cube.triangles = {{.indices = {0, 1, 2},
                           .normal = {.x = 0, .y = 1, .z = 0},
                           .plane_distance = -5.0F,
                           .dominant_axis = 1,
                           .ground_type = 0}};
        return cube;
    }

    // Every point of the screen drawn at the depth.
    void drawEverywhere(std::uint32_t depth) {
        const std::span<std::uint32_t *> rows = screen_.getZBufferRows();
        for (int y = 0; y < screen_.getWindowHeight(); ++y) {
            std::fill_n(rows[static_cast<std::size_t>(y)], screen_.getWindowWidth(), depth);
        }
    }

    // The set loaded over its one cube and its camera shown. A set aboard a moving vehicle keeps
    // the camera the last set showed, the same one: showing it would draw the vehicle's ground,
    // which needs a frame these tests don't give.
    void givenSet(const std::string &geometry, std::string_view tail,
                  const std::vector<SGeoCube> &cubes = {SGeoCube{}}) {
        givenFile("models\\one.set", SSetFile{.geometry = geometry,
                                              .cameras = "1\n" + cameraText("a"),
                                              .pvs = "1\n\t0\n",
                                              .tail = std::string(tail)}
                                         .text());
        givenFile("data\\" + geometry,
                  geoFile(CDemonRaytrace::kGeoFileFormatVersion, {.x = 1, .y = 1, .z = 1}, cubes));
        set_.load("one.set");
        if (set_.getVehicle()) {
            return;
        }
        camera().init(kHeight);
        set_.setCameraView(0);
    }

    CDemonCamera &camera() {
        return *set_parts_.camera;
    }

    [[nodiscard]] SSoundScene scene(float water_area = 0.0F) {
        return {.camera = camera(), .set = set_, .water_area = water_area};
    }

    // The camera moved a unit along x, so the listener follows it.
    void moveCamera() {
        common::CVector3f position = camera().getPosition();
        position.x += 1.0F;
        camera().setPosition(position);
    }

    // The names of the sounds playing.
    [[nodiscard]] std::vector<std::string> playing() {
        std::vector<std::string> names;
        for (std::uint32_t handle = sound_main_.getFirstActiveSfx(); handle != 0;
             handle = sound_main_.getNextActiveSfx(handle)) {
            names.push_back(
                sound_main_.getSfxSampleInfo(handle).value_or(sound::CSampleInfo{}).name);
        }
        return names;
    }

    [[nodiscard]] bool isPlaying(std::string_view name) {
        const std::vector<std::string> names = playing();
        return std::ranges::find(names, name) != names.end();
    }
};

TEST_F(CSoundSceneTest, InitPlaysTheAmbientSoundOnTheAmbientChannelAtTheEffectsVolume) {
    sound_main_.setSfxChannelVol(CSound::kEffectsChannel, 0.5F);
    sound_.playAmbientSound("amb");
    EXPECT_TRUE(playing().empty());
    sound_.init(scene());
    EXPECT_THAT(playing(), ::testing::ElementsAre("amb.wav"));
    EXPECT_EQ(sound_main_.getSfxChannelVol(CSound::kAmbientChannel), 0.5F);
    sound_main_.enableSfxChannel(CSound::kAmbientChannel, false);
    EXPECT_TRUE(playing().empty());
}

// Once the audio is up, a new ambient sound plays at once, in place of the old.
TEST_F(CSoundSceneTest, AnAmbientSoundPlaysAtOnceWhileTheAudioIsUp) {
    sound_.playAmbientSound("amb");
    sound_.init(scene());
    sound_.playAmbientSound("rain1");
    EXPECT_THAT(playing(), ::testing::ElementsAre("rain1.wav"));
}

TEST_F(CSoundSceneTest, EffectsSwitchedOffLeaveTheAmbientSoundOff) {
    sound_main_.enableSfxChannel(CSound::kEffectsChannel, false);
    sound_.playAmbientSound("amb");
    sound_.init(scene());
    EXPECT_FALSE(sound_main_.isSfxChannelEnabled(CSound::kAmbientChannel));
    EXPECT_TRUE(playing().empty());
}

// Shut down, the output stops, and an ambient sound waits for init again.
TEST_F(CSoundSceneTest, ShuttingDownStopsTheAudioUntilInit) {
    sound_.playAmbientSound("amb");
    sound_.init(scene());
    sound_.shutdown();
    EXPECT_FALSE(sound_main_.isSoundBusy());
    sound_.playAmbientSound("rain1");
    EXPECT_TRUE(playing().empty());
    sound_.init(scene());
    EXPECT_THAT(playing(), ::testing::ElementsAre("rain1.wav"));
}

// Without an output, init starts nothing and the audio isn't up.
TEST_F(CSoundSceneTest, InitWithoutAnOutputStartsNothing) {
    sound_main_.setSoundMuted(true);
    sound_.playAmbientSound("amb");
    sound_.init(scene());
    sound_main_.setSoundMuted(false);
    ASSERT_TRUE(sound_main_.enableSoundSystem());
    sound_.playAmbientSound("amb");
    EXPECT_TRUE(playing().empty());
}

// Each frame the ambient channel follows the effects channel, and the sounds move on.
TEST_F(CSoundSceneTest, AFrameFollowsTheEffectsChannelAndMovesTheSoundsOn) {
    sound_.playAmbientSound("amb");
    sound_.init(scene());
    sound_main_.setSfxChannelVol(CSound::kEffectsChannel, 0.25F);
    const std::uint32_t handle = sound_main_.getFirstActiveSfx();
    ASSERT_TRUE(sound_main_.setSfxFade(handle, 0.0F, 0.25F, true));
    sound_.process(scene(), 0.25F);
    EXPECT_EQ(sound_main_.getSfxChannelVol(CSound::kAmbientChannel), 0.25F);
    sound_.process(scene(), 0.25F);
    EXPECT_FALSE(sound_main_.isSfxPlaying(handle));
    sound_main_.enableSfxChannel(CSound::kEffectsChannel, false);
    sound_.process(scene(), 0.0F);
    EXPECT_FALSE(sound_main_.isSfxChannelEnabled(CSound::kAmbientChannel));
}

// The listener is put on the camera, and stays put until the camera moves.
TEST_F(CSoundSceneTest, TheListenerFollowsTheCameraOnceItMoves) {
    sound_.init(scene());
    const common::CVector3f &position = camera().getPosition();
    EXPECT_EQ(sound_main_.getListenerPosition(),
              (common::CVector3d{.x = position.x, .y = position.y, .z = position.z}));
    sound_main_.set3DListenerPos(9.0, 9.0, 9.0);
    sound_.process(scene(), 0.0F);
    EXPECT_EQ(sound_main_.getListenerPosition(), (common::CVector3d{.x = 9, .y = 9, .z = 9}));
    moveCamera();
    sound_.process(scene(), 0.0F);
    EXPECT_EQ(sound_main_.getListenerPosition().x, camera().getPosition().x);
}

// Where nothing is drawn the view is open sky, and the wind rises to it at half a second.
TEST_F(CSoundSceneTest, ASetsWindRisesWithAnOpenView) {
    givenSet("pier.geo", "\nwind\n\n");
    sound_.init(scene());
    EXPECT_FALSE(isPlaying("wind-ctl.wav"));
    sound_.process(scene(), 1.0F);
    EXPECT_TRUE(isPlaying("wind-ctl.wav"));
    sound_.process(scene(), 1.0F);
    EXPECT_TRUE(isPlaying("wind-ctl.wav"));
}

TEST_F(CSoundSceneTest, ACastleBlowsTheWindAndABlockGivesItsSound) {
    givenSet("castle.geo", "");
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    EXPECT_TRUE(isPlaying("wind-ctl.wav"));
    sound_.shutdown();
    givenSet("pier.geo", "\nwind\ngust.wav\n");
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    EXPECT_THAT(playing(), ::testing::ElementsAre("gust.wav"));
}

TEST_F(CSoundSceneTest, ASetWithoutWindIsStill) {
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    EXPECT_TRUE(playing().empty());
}

// Once the camera moves in a set with no wind, the wind falls at half a second, stopping once
// silent.
TEST_F(CSoundSceneTest, TheWindDiesDownWhereThereIsNone) {
    givenSet("pier.geo", "\nwind\n\n");
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    givenSet("pier.geo", "");
    moveCamera();
    sound_.process(scene(), 1.0F);
    EXPECT_FALSE(isPlaying("wind-ctl.wav"));
}

// Drawn far off, the view is as open as sky.
TEST_F(CSoundSceneTest, AViewDrawnFarOffBlowsTheWind) {
    givenSet("pier.geo", "\nwind\n\n");
    drawEverywhere(kFarDepth);
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    EXPECT_TRUE(isPlaying("wind-ctl.wav"));
}

// Drawn close by, under a ceiling close over it, the view is closed in.
TEST_F(CSoundSceneTest, AViewDrawnCloseUnderALowCeilingIsStill) {
    givenSet("vault.geo", "\nwind\n\n", {ceilingCube()});
    drawEverywhere(kNearDepth);
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    EXPECT_FALSE(isPlaying("wind-ctl.wav"));
}

// Drawn close by under open sky, the view is still open.
TEST_F(CSoundSceneTest, AViewDrawnCloseUnderOpenSkyBlows) {
    givenSet("pier.geo", "\nwind\n\n");
    drawEverywhere(kNearDepth);
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    EXPECT_TRUE(isPlaying("wind-ctl.wav"));
}

// The water laps once any of it shows, in a dungeon or a set whose block gives it.
TEST_F(CSoundSceneTest, TheWaterLapsWhileItShows) {
    givenSet("ndun.geo", "");
    sound_.init(scene());
    sound_.process(scene(), 1.0F);
    EXPECT_TRUE(playing().empty());
    sound_.process(scene(1296.0F), 1.0F);
    EXPECT_THAT(playing(), ::testing::ElementsAre("water-2.wav"));
    sound_.shutdown();
    givenSet("pier.geo", "\nwater\ndrip.wav,0.3\n");
    sound_.init(scene());
    sound_.process(scene(36.0F), 1.0F);
    EXPECT_THAT(playing(), ::testing::ElementsAre("drip.wav"));
    givenSet("pier.geo", "");
    sound_.process(scene(36.0F), 1.0F);
    EXPECT_TRUE(playing().empty());
}

// The number of the vehicle's sounds playing whose name starts so.
[[nodiscard]] int countStartingWith(const std::vector<std::string> &names, std::string_view start) {
    return static_cast<int>(std::ranges::count_if(
        names, [start](const std::string &name) { return name.starts_with(start); }));
}

// Outside a train, nothing over the listener, its outside and its rumble play.
TEST_F(CSoundSceneTest, OutsideATrainItsOutsideAndRumblePlay) {
    givenSet("train.geo", kVehicleTail);
    sound_.init(scene());
    sound_.process(scene(), 0.0F);
    EXPECT_TRUE(isPlaying("trainext.wav"));
    EXPECT_TRUE(isPlaying("railnoiz.wav"));
    sound_.process(scene(), 0.0F);
    EXPECT_EQ(countStartingWith(playing(), "railnoiz"), 1);
}

// Under a roof within 20 units, inside the cabin, the outside isn't heard; a set without a
// vehicle has none of it.
TEST_F(CSoundSceneTest, InsideTheCabinTheOutsideIsntHeard) {
    givenSet("cabin.geo", kVehicleTail, {ceilingCube()});
    sound_.init(scene());
    sound_.process(scene(), 0.0F);
    EXPECT_FALSE(isPlaying("trainext.wav"));
    EXPECT_TRUE(isPlaying("railnoiz.wav"));
    // The rail noises heard inside are the inside ones.
    for (int frame = 0; frame < kGuardFrames && !isPlaying("rail1int.wav"); ++frame) {
        sound_.process(scene(), kNoiseWait);
    }
    EXPECT_TRUE(isPlaying("rail1int.wav"));
    sound_.shutdown();
    givenSet("pier.geo", "");
    sound_.init(scene());
    sound_.process(scene(), 0.0F);
    EXPECT_TRUE(playing().empty());
}

// The cabin is tested again as the audio starts again: out of it, the outside starts and the
// rumble already playing turns up.
TEST_F(CSoundSceneTest, LeavingTheCabinBringsTheOutsideIn) {
    givenSet("cabin.geo", kVehicleTail, {ceilingCube()});
    sound_.init(scene());
    sound_.process(scene(), 0.0F);
    givenSet("open.geo", kVehicleTail);
    sound_.init(scene());
    sound_.process(scene(), 0.0F);
    EXPECT_TRUE(isPlaying("trainext.wav"));
    EXPECT_EQ(countStartingWith(playing(), "railnoiz"), 1);
    sound_.shutdown();
    EXPECT_TRUE(playing().empty());
}

// Noises pass now and then, and stop once 510 units off.
TEST_F(CSoundSceneTest, NoisesPassAndStopFarOff) {
    givenSet("train.geo", kVehicleTail);
    sound_.init(scene());
    for (int frame = 0; frame < kGuardFrames; ++frame) {
        sound_.process(scene(), kNoiseWait);
        const std::vector<std::string> names = playing();
        if (countStartingWith(names, "rail1ext") + countStartingWith(names, "bump1") > 0) {
            break;
        }
    }
    std::vector<std::uint32_t> noises;
    for (std::uint32_t handle = sound_main_.getFirstActiveSfx(); handle != 0;
         handle = sound_main_.getNextActiveSfx(handle)) {
        const std::string name =
            sound_main_.getSfxSampleInfo(handle).value_or(sound::CSampleInfo{}).name;
        if (name.starts_with("rail1ext") || name.starts_with("bump1")) {
            noises.push_back(handle);
        }
    }
    ASSERT_FALSE(noises.empty());
    sound_.process(scene(), kFarOff);
    for (const std::uint32_t handle : noises) {
        EXPECT_FALSE(sound_main_.isSfxPlaying(handle));
    }
}

// A vehicle has the outside and the rumble its set gives, and a roof too low for the cabin's
// ceiling leaves the listener outside under it.
TEST_F(CSoundSceneTest, AVehicleHasTheSoundsAndTheRoofItsSetGives) {
    givenSet("cabin.geo", "\nvehicle\ndrip.wav,gust.wav\n", {ceilingCube()});
    camera().setPosition({.x = 1, .y = 2, .z = 1});
    sound_.init(scene());
    sound_.process(scene(), 0.0F);
    EXPECT_FALSE(isPlaying("drip.wav"));
    EXPECT_TRUE(isPlaying("gust.wav"));
    sound_.shutdown();
    givenSet("cabin.geo", "\nvehicle\ndrip.wav,gust.wav,1\n", {ceilingCube()});
    sound_.init(scene());
    sound_.process(scene(), 0.0F);
    EXPECT_TRUE(isPlaying("drip.wav"));
    EXPECT_TRUE(isPlaying("gust.wav"));
}

// A train's noises as its set gives them: only bumps, of the set's own sound, one at a time.
TEST_F(CSoundSceneTest, ATrainsNoisesAreTheOnesItsSetGives) {
    givenSet("train.geo",
             "\nvehicle noises\n,,,,1\nvehicle rail\n,0\nvehicle bump\nrail1ext.wav\n");
    camera().setPosition({.x = 1, .y = 2, .z = -480});
    sound_.init(scene());
    int most = 0;
    bool bumped = false;
    for (int frame = 0; frame < kLongRunFrames; ++frame) {
        sound_.process(scene(), kShortFrame);
        const std::vector<std::string> names = playing();
        most = std::max(most, countStartingWith(names, "rail1ext"));
        bumped = bumped || countStartingWith(names, "bump1") > 0;
    }
    EXPECT_EQ(most, 1);
    EXPECT_FALSE(bumped);
}

// With every chance 0, no noise passes.
TEST_F(CSoundSceneTest, WithNoChancesNoNoisePasses) {
    givenSet("train.geo", "\nvehicle noises\n,,,,,0\nvehicle rail\n,0\nvehicle bump\n,0\n");
    sound_.init(scene());
    for (int frame = 0; frame < kGuardFrames; ++frame) {
        sound_.process(scene(), kNoiseWait);
        const std::vector<std::string> names = playing();
        ASSERT_EQ(countStartingWith(names, "rail1") + countStartingWith(names, "bump1"), 0);
    }
}

// With every one of the ten noises still going by, no other starts.
TEST_F(CSoundSceneTest, NoMoreThanTenNoisesPassAtOnce) {
    givenSet("train.geo", kVehicleTail);
    // Far back along the train, so the noises have the whole of it to run.
    camera().setPosition({.x = 1, .y = 2, .z = -480});
    sound_.init(scene());
    int most = 0;
    for (int frame = 0; frame < kLongRunFrames; ++frame) {
        sound_.process(scene(), kShortFrame);
        const std::vector<std::string> names = playing();
        most = std::max(most,
                        countStartingWith(names, "rail1ext") + countStartingWith(names, "bump1"));
    }
    EXPECT_EQ(most, 10);
}

} // namespace
} // namespace nocturne::core
