#pragma once

#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfilter/filtercache.h"
#include "core/dlight/demonlight.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dskybox/dskybox.h"
#include "core/dtrace/demonraytrace.h"
#include "core/fire/fireeffect.h"
#include "core/game/automap.h"
#include "core/gore/gore.h"
#include "core/ground/ground.h"
#include "core/set/demonset.h"
#include "core/terrain/terrain.h"
#include "core/water/water.h"
#include "core/weather/weather.h"
#include "engine/console/console.h"
#include "engine/package/gamecontent.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/core/lightparts.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockloadingscreen.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/platform/mockfilesystem.h"

#include <gmock/gmock.h>

#include <memory>

namespace nocturne::core {

// What a CDemonSet loads with besides a fixture's renderer, 2D, screen and input: its own
// messages, raytrace, terrain, water and enviro model over the fixture's disk, a mock loading
// screen, and the scene camera, flashlight, filter cache, light filters and weather it plays with.
class CSetParts {
public:
    static constexpr int kGroundSize = 0x100;
    static constexpr int kFlashlightSize = 0x100;

    explicit CSetParts(const engine::CDosIo &dosio)
        : messages(dosio), raytrace(dosio), ground(dosio, kGroundSize, kGroundSize),
          enviro_model(dosio), filter_cache(dosio), classes(dosio), dosio_(dosio) {}

    // The camera and flashlight are made with the first owners, over the special and screen they
    // name.
    [[nodiscard]] SDemonSetOwners owners(engine::CDemonRenderer &renderer,
                                         const engine::C3d &three_d, const engine::CMatrix &matrix,
                                         engine::CSpecial &special, engine::C2d &two_d,
                                         engine::IScreenDevice &screen,
                                         engine::IRawInput &raw_input) {
        const SDemonLightOwners light_owners =
            light_parts.owners(screen, special, renderer, dosio_, matrix, two_d);
        if (!camera) {
            camera = std::make_unique<CDemonCamera>(light_owners.camera);
            flashlight =
                std::make_unique<CDemonLight>(light_owners, kFlashlightSize, kFlashlightSize);
            sky_dome = std::make_unique<CSkyDome>(renderer, special, raytrace);
            fire = std::make_unique<CFireEffect>(
                SFireEffectOwners{.renderer = renderer,
                                  .keyframed_models = classes.getKeyFramedModels(),
                                  .actor = classes.get(),
                                  .camera = *camera});
            gore =
                std::make_unique<CGore>(SGoreOwners{.renderer = renderer, .actor = classes.get()});
        }
        return {.renderer = renderer,
                .three_d = three_d,
                .matrix = matrix,
                .special = special,
                .dosio = dosio_,
                .messages = messages,
                .loading_screen = loading_screen,
                .raytrace = raytrace,
                .terrain = terrain,
                .water = water,
                .enviro_model = enviro_model,
                .two_d = two_d,
                .screen = screen,
                .raw_input = raw_input,
                .camera = *camera,
                .flashlight = *flashlight,
                .filter_cache = filter_cache,
                .light_owners = light_owners,
                .weather = weather,
                .fire = *fire,
                .gore = *gore,
                .game = classes.getGame(),
                .sky_dome = *sky_dome,
                .events = events,
                .console = console,
                .automap = automap,
                .set_reverb_preset = [this](int index) { reverb_preset = index; }};
    }

    // The last a camera shown asked for.
    int reverb_preset = -1;

    ::testing::NiceMock<MockLoadingScreen> loading_screen;
    support::CNewMsg messages;
    CDemonRaytrace raytrace;
    // What the automap is made with: none, so no automap, unless a test gives one.
    engine::SGameContent content;
    CAutomap automap{raytrace, content};
    CGround ground;
    CTerrain terrain{ground};
    CWater water;
    CKeyFramedModel enviro_model;
    CLightParts light_parts;
    SCameraTables &tables = light_parts.tables;
    std::unique_ptr<CDemonCamera> camera;
    std::unique_ptr<CDemonLight> flashlight;
    std::unique_ptr<CSkyDome> sky_dome;
    CFilterCache filter_cache;
    CTestClasses classes;
    // Made with the camera, nothing going on.
    std::unique_ptr<CFireEffect> fire;
    std::unique_ptr<CGore> gore;
    CWeather weather{classes.get()};
    ::testing::NiceMock<MockEventConditions> events;
    ::testing::NiceMock<platform::MockFileSystem> console_files;
    engine::CConsole console{console_files, 80, 50, 0, 0};

private:
    const engine::CDosIo &dosio_;
};

} // namespace nocturne::core
