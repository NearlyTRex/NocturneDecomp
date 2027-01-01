#pragma once

#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/dfont/dfont.h"
#include "core/dlight/lightglow.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dtrace/demonraytrace.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/game.h"
#include "core/game/saveslots.h"
#include "core/gore/gore.h"
#include "core/inv/inventoryassets.h"
#include "core/level/levelloader.h"
#include "core/mission/demonmission.h"
#include "core/netgame/netgame.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodelmanager.h"
#include "core/sound/sound.h"
#include "core/water/water.h"
#include "core/xform/xform.h"
#include "engine/console/console.h"
#include "engine/drender/demonrenderer.h"
#include "engine/pod/pod.h"
#include "engine/prim/prim.h"
#include "engine/texture/texture.h"
#include "engine/zraster/zraster.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "shape/edittool/fileselection.h"
#include "shape/edittool/strlist.h"
#include "sound/sndmain/sndmain.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/core/overlayscreen.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/setparts.h"
#include "tests/mocks/engine/shippedgamecontent.h"
#include "tests/mocks/platform/mockaudiodevice.h"
#include "tests/mocks/platform/mockdisplay.h"
#include "tests/mocks/platform/mockenvironment.h"
#include "tests/mocks/platform/mockheap.h"
#include "tests/mocks/platform/mockosfontfactory.h"
#include "tests/mocks/shape/picklistfixture.h"

#include <gmock/gmock.h>

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <format>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// A mission over the pick list fixture, with the actor classes ported so far, a loading screen
// that hasn't been shown, files on disk under world, the script and events it starts, and no
// network game.
class CMissionFixture : public shape::CPickListFixture {
protected:
    // The game's screen is as tall as the one the set draws on, so the scene camera's frame fits
    // it.
    CMissionFixture() : CMissionFixture(kWidth, kHeight) {}

    CMissionFixture(int screen_width, int screen_height)
        : CPickListFixture(screen_width, screen_height) {
        ON_CALL(game_parts_.getScreen(), getWindowHeight())
            .WillByDefault(::testing::Return(screen_height));
        // The sessions played here are about other things; the autosave's tests turn it on.
        game_.autosave = 0;
        // Only a sleep moves the clock, by a second, so a held loading screen lets go.
        ON_CALL(clock_, getCounterFrequency()).WillByDefault(::testing::Return(1U));
        ON_CALL(clock_, getCounter()).WillByDefault([this] { return clock_seconds_; });
        ON_CALL(clock_, sleep(::testing::_)).WillByDefault([this](std::chrono::duration<double>) {
            ++clock_seconds_;
        });
    }

    std::uint64_t clock_seconds_ = 0;

    CGameParts game_parts_{game_clock_, dosio_};
    CGame &game_ = game_parts_.getGame();
    common::CWatcomRandom crt_random_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    // The actors' sounds by name, which none of the mission's tests play.
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    CActor actor_{game_,         crt_random_, models_,  keyframed_models_,
                  events_,       set_,        mission_, sound_main_,
                  actor_sounds_, fire_,       gore_,    console_};
    engine::CTexture textures_{{.dosio = dosio_,
                                .two_d = two_d_,
                                .screen = screen_,
                                .special = special_,
                                .current_texture = current_texture_}};
    std::vector<platform::SRenderVertex> vertex_buffer_ = std::vector<platform::SRenderVertex>(8);
    engine::CPrim prim_{special_, two_d_, three_d_, current_texture_};
    engine::CZRaster zraster_{special_, two_d_, three_d_, current_texture_};
    engine::CDemonRenderer demon_renderer_{
        matrix_, light_,   two_d_,           three_d_,  vertex_buffer_, special_,
        prim_,   zraster_, current_texture_, textures_, screen_,        &transformAndClipGeometry};
    CSetParts set_parts_{dosio_};
    CDemonSet set_{set_parts_.owners(demon_renderer_, three_d_, matrix_, special_, two_d_, screen_,
                                     raw_input_)};
    // Outlives the mission's actors, whose going it is told of.
    CFireEffect fire_{{.renderer = demon_renderer_,
                       .keyframed_models = keyframed_models_,
                       .actor = actor_,
                       .camera = *set_parts_.camera}};
    CGore gore_{{.renderer = demon_renderer_, .actor = actor_}};
    ::testing::NiceMock<platform::MockOsFontFactory> os_fonts_;
    support::CNewMsg messages_{dosio_};
    CDFont fonts_{dosio_,    screen_,       two_d_,
                  three_d_,  colors_,       os_fonts_,
                  messages_, editor_tools_, engine::getShippedGameContent()};
    CLevelLoader level_loader_{{.dosio = dosio_,
                                .screen = screen_,
                                .special = special_,
                                .two_d = two_d_,
                                .matrix = matrix_,
                                .renderer = demon_renderer_,
                                .set = set_,
                                .fonts = fonts_,
                                .crt_random = crt_random_,
                                .console = console_,
                                .content = engine::getShippedGameContent(),
                                .display = display_,
                                .clock = clock_,
                                .raw_input = raw_input_}};
    shape::SPickListOwners pick_list_owners_{.controls = controls_,
                                             .keys = keys_,
                                             .menu_input = menu_input_,
                                             .three_d = three_d_,
                                             .screen = screen_};
    CDemonMission mission_{{.dosio = dosio_,
                            .messages = messages_,
                            .game = game_,
                            .actor = actor_,
                            .crt_random = crt_random_,
                            .loading_screen = set_parts_.loading_screen,
                            .set = set_,
                            .textures = textures_,
                            .editor_tools = editor_tools_,
                            .pick_list = pick_list_owners_,
                            .script = script_,
                            .events = events_,
                            .gore = gore_}};
    engine::CConsole console_{file_system_, 80, 50, 0, 0};
    CEventList events_{
        {.mission = mission_, .actor = actor_, .set = set_, .dosio = dosio_, .console = console_}};
    ::testing::NiceMock<platform::MockAudioDevice> audio_device_;
    sound::CSndMain sound_main_{dosio_, file_system_, audio_device_, console_,
                                [] { return std::tm{}; }};
    engine::CPod pod_{file_system_, dosio_};
    CSound sound_{{.sound_main = sound_main_,
                   .pod = pod_,
                   .file_system = file_system_,
                   .content = game_parts_.getContent(),
                   .crt_random = crt_random_,
                   .console = console_,
                   .room_size_at = [this](const common::CVector3f &position) {
                       return set_.getReverbPresetAtPosition(position);
                   }}};
    CScript script_{{.dosio = dosio_,
                     .editor_tools = editor_tools_,
                     .mission = mission_,
                     .actor = actor_,
                     .events = events_,
                     .set = set_,
                     .sound = sound_,
                     .game = game_,
                     .camera = *set_parts_.camera}};
    CInventoryAssets inventory_assets_{
        {.dosio = dosio_, .screen = screen_, .special = special_, .game = game_}};
    ::testing::NiceMock<platform::MockEnvironment> environment_;
    ::testing::NiceMock<platform::MockHeap> heap_;
    ::testing::NiceMock<platform::MockDisplay> display_;
    CNetGame net_game_{{.file_system = file_system_,
                        .environment = environment_,
                        .clock = game_clock_,
                        .two_d = two_d_,
                        .crt_random = crt_random_,
                        .actor = actor_,
                        .mission = mission_}};
    // What the camera debug counts; the actors' models come from models_.
    CDeformableModelManager deformable_models_{dosio_, demon_renderer_};
    // What the pause menu's Options does, nothing unless a test says.
    std::function<void()> show_options_ = [] {};
    // Every file's time, as the player's clock shows it.
    std::tm local_tm_{};
    shape::CStrList::LocalTime local_time_ = [this](std::time_t) { return local_tm_; };
    CSaveSlots save_slots_{{.file_system = file_system_,
                            .dosio = dosio_,
                            .local_time = local_time_,
                            .messages = messages_,
                            .content = game_parts_.getContent()}};
    // The file dialog's, over the fixture's disk.
    shape::SFileSelectionOwners file_selection_{.pick_list = pick_list_owners_,
                                                .pod = nullptr,
                                                .file_system = file_system_,
                                                .local_time = local_time_,
                                                .messages = messages_};
    SGameSessionOwners session_{.console = console_,
                                .camera = *set_parts_.camera,
                                .flashlight = *set_parts_.flashlight,
                                .set = set_,
                                .script = script_,
                                .events = events_,
                                .save_slots = save_slots_,
                                .file_selection = file_selection_,
                                .editor_tools = editor_tools_,
                                .build_version = "1.2.3 (test)",
                                .fire = fire_,
                                .gore = gore_,
                                .inventory_assets = inventory_assets_,
                                .net_game = net_game_,
                                .level_loader = level_loader_,
                                .keys = keys_,
                                .mission = mission_,
                                .environment = environment_,
                                .sound = sound_,
                                .display = display_,
                                .renderer = demon_renderer_,
                                .textures = textures_,
                                .deformable_models = deformable_models_,
                                .heap = heap_,
                                .messages = messages_,
                                .pick_list = pick_list_owners_,
                                .crt_random = crt_random_,
                                .actor = actor_,
                                .water = set_parts_.water,
                                .terrain = set_parts_.terrain,
                                .weather = set_parts_.weather,
                                .automap = set_parts_.automap,
                                .show_options = [this] { show_options_(); }};

    // The game's fonts loaded, and its screen drawing on one as large as any mode a test sets, up
    // to 1024x768, so a session can end over the startup picture in the menu's font.
    void givenAFrontEnd() {
        drawGameDrawingOnto(game_parts_.getScreen(), front_end_screen_);
        loadBlockFonts(game_parts_, [this](const std::string &name, const std::string &contents) {
            givenFile(name, contents);
        });
    }

    // Every texture and picture the session loads, and the startup picture it ends over, on disk,
    // 32 by 32, and every model it finds the one model.
    void givenSessionAssets() {
        ON_CALL(keyframed_models_, loadModel(::testing::_))
            .WillByDefault(::testing::ReturnRef(effect_model_));
        const auto give = [this](std::string_view name) {
            givenFile(std::format("art\\{}", name), std::string(std::size_t{32} * 32, '\x10'));
        };
        const SLightGlowTextures &glow = set_parts_.light_parts.glow;
        give(glow.headlight.texture_name);
        for (const platform::SMRGLTextureBasic &sprite : glow.sprites) {
            give(sprite.texture_name);
        }
        for (const std::span<const platform::SMRGLTextureBasic> textures :
             {set_parts_.water.getTextures(), fire_.getLightningBoltTextures(),
              gore_.getSplatTextures(), gore_.getSplatFrameTextures(),
              gore_.getPoolFrameTextures()}) {
            for (const platform::SMRGLTextureBasic &texture : textures) {
                give(texture.texture_name);
            }
        }
        for (const platform::SMRGLTextureBasic *texture :
             {&fire_.getBlackHoleTexture(), &fire_.getSparkTexture(), &fire_.getBlueSparkTexture(),
              &gore_.getBloodParticleTexture(), &gore_.getFootstepTexture()}) {
            give(texture->texture_name);
        }
        for (int frame = 190; frame < 210; ++frame) {
            give(std::format("fr46{}.raw", frame));
        }
        for (const char *picture :
             {"invback", "invback2", "weapback", "weapback2", "battery", "hbar1", "hbar2",
              "tommyclip24x24", "bullet24x24", "lithium24x24", "mercurybullet24x24",
              "shotshell24x24", "silverbullet24x24", "holybullet24x24", "fangs"}) {
            givenFile(std::format("art\\{}.raw", picture), "");
            givenFile(std::format("art\\{}.act", picture), "");
        }
    }

    // A set of one camera, loaded, with the scene camera framing the screen and the camera shown,
    // as a mission shows its first before it plays.
    void showACamera() {
        givenFile("models\\one.set",
                  SSetFile{.cameras = "1\n" + cameraText("a"), .pvs = "1\n\t0\n"}.text());
        givenFile("data\\pier.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                            {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
        set_.load("one.set");
        set_parts_.camera->init(kHeight);
        set_.setCameraView(0);
    }

    // Nocturne's automap over a grid of one empty cube.
    void givenTheAutomap() {
        set_parts_.content.automap = engine::SAutomap{};
        set_parts_.content.automap_look = engine::SAutomapLook{};
        givenFile("data\\map.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                           {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
        ASSERT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile("map.geo"));
        set_parts_.automap.reset("map.geo");
    }

    // Its screen opened by a press of the map.
    void openTheAutomap() {
        givenTheAutomap();
        int zoom_percent = 0;
        set_parts_.automap.process({.map = true}, false, {}, 0.0F, zoom_percent);
        ASSERT_TRUE(set_parts_.automap.isOpen());
    }

    CKeyFramedModel effect_model_{dosio_};
    engine::CMemoryScreen front_end_screen_{1024, 768, 32};
};

} // namespace nocturne::core
