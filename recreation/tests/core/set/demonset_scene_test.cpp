#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/text/textscanner.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/color3i.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dcamera/fog.h"
#include "core/dfilter/filtercache.h"
#include "core/dglobe/demonglobe.h"
#include "core/dlight/demonlight.h"
#include "core/dlight/lightglow.h"
#include "core/dlight/lightmappixel.h"
#include "core/dtrace/demonraytrace.h"
#include "core/fire/fireeffect.h"
#include "core/game/game.h"
#include "core/rect.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "core/water/water.h"
#include "core/weather/weather.h"
#include "core/weather/weathertype.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/setparts.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <format>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

const common::CMatrix3x3f kUnturned{.m = {common::CVector3f{.x = 1.0F},
                                          common::CVector3f{.y = 1.0F},
                                          common::CVector3f{.z = 1.0F}}};

class CDemonSetSceneTest : public engine::CDemonRendererFixture {
protected:
    CSetParts set_parts_{dosio_};
    CDemonSet set_{set_parts_.owners(demon_renderer_, three_d_, matrix_, special_, two_d_, screen_,
                                     raw_input_)};
};

[[nodiscard]] std::uint64_t hashOf(std::span<const int> table) {
    std::uint64_t hash = 1469598103934665603ULL;
    for (const int value : table) {
        hash = (hash ^ static_cast<std::uint32_t>(value)) * 1099511628211ULL;
    }
    return hash;
}

TEST_F(CDemonSetSceneTest, TheIntensityTableIsEmptyUntilAGammaIsSet) {
    EXPECT_TRUE(set_.getIntensityToValueLookupTable().empty());
}

// The table nocedit's own code builds at a gamma of a half: its hash and every 4096th entry.
TEST_F(CDemonSetSceneTest, AGammaOfAHalfBuildsTheOriginalsIntensityTable) {
    set_.setGamma(0x8000);
    const std::span<const int> table = set_.getIntensityToValueLookupTable();
    ASSERT_EQ(table.size(), 0x10000U);
    EXPECT_EQ(hashOf(table), 2279908216968309971ULL);
    EXPECT_EQ(table[0], 0x100);
    EXPECT_EQ(table[4096], 16384);
    EXPECT_EQ(table[std::size_t{2} * 4096], 23170);
    EXPECT_EQ(table[std::size_t{15} * 4096], 63454);
}

// At a gamma of one each intensity is itself, but never under 0x100; the camera's palette is
// rebuilt for the same gamma.
TEST_F(CDemonSetSceneTest, AGammaOfOneLeavesEachIntensityAboveTheFloor) {
    set_.setGamma(0x8000);
    set_.setGamma(0x10000);
    const std::span<const int> table = set_.getIntensityToValueLookupTable();
    EXPECT_EQ(hashOf(table), 9679581518374382979ULL);
    EXPECT_EQ(table[0xff], 0x100);
    EXPECT_EQ(table[0x101], 0x101);
    EXPECT_EQ(table[0xffff], 0xffff);
    EXPECT_EQ(set_parts_.tables.lightmap_palette[100] & 0xffU, 100U);
}

// A raining set with a spotlight between two lights of other types, a camera in the one virtual
// director box, and the spotlight's filters on disk.
class CDemonSetInitSceneTest : public CSetFileFixture {
protected:
    CDemonSetInitSceneTest() {
        givenFile("art\\glow.raw", std::string(std::size_t{64} * 64, '\x40'));
        givenFile("art\\dim.raw", std::string(std::size_t{64} * 64, '\x08'));
        ON_CALL(screen_, getWindowHeight()).WillByDefault(::testing::Return(480));
        for (std::size_t row = 0; row < kRows; ++row) {
            rows_.at(row) = pixels_.data() + (row * kColumns);
            depth_rows_.at(row) = depths_.data() + (row * kColumns);
        }
        ON_CALL(screen_, getScreenRows()).WillByDefault(::testing::Return(std::span(rows_)));
        ON_CALL(screen_, getZBufferRows()).WillByDefault(::testing::Return(std::span(depth_rows_)));
        ON_CALL(screen_, getColorMasks()).WillByDefault(::testing::ReturnRef(masks_));
    }

    engine::SColorMasks masks_;
    // A 640 by 480 screen of 32-bit pixels and depths.
    static constexpr std::size_t kColumns = 640;
    static constexpr std::size_t kRows = 480;
    std::vector<std::uint32_t> pixels_ = std::vector<std::uint32_t>(kColumns * kRows);
    std::vector<std::uint32_t> depths_ = std::vector<std::uint32_t>(kColumns * kRows);
    std::array<void *, kRows> rows_{};
    std::array<std::uint32_t *, kRows> depth_rows_{};

    void loadScene(const std::string &vdir_boxes) {
        load({.weather = "1",
              .lights = "3\n" + lightText("Omni", 1) + lightText("Spot", 0) + lightText("Sun", 2),
              .cameras = "1\n" + cameraText("Door"),
              .vdir_boxes = vdir_boxes});
        set_.initScene();
    }
};

// Each master light's shadow map is drawn from the set, which here has no geometry, so its reach
// is nothing, and the screen's rows are put back.
TEST_F(CDemonSetInitSceneTest, EachSpotlightGetsAMasterLightPlacedAsItIs) {
    loadScene("0\n");
    const auto masters = set_.getMasterLights();
    ASSERT_EQ(masters.size(), 1U);
    EXPECT_EQ(masters[0]->getCameraName(), "Spot");
    EXPECT_EQ(masters[0]->getShadowMapWidth(), 512);
    EXPECT_EQ(masters[0]->getTransformScaleFactor(), 0x18000);
    EXPECT_TRUE(masters[0]->hasFilterBuffer());
    EXPECT_NE(set_parts_.filter_cache.findFilter("glow.raw"), nullptr);
    EXPECT_EQ(masters[0]->getMaxDistance(), 0.0F);
    EXPECT_FALSE(masters[0]->isSceneOpen());
    EXPECT_EQ(rows_[0], pixels_.data());
    EXPECT_EQ(demon_renderer_.isShadowPass(), 0);
}

// A set of three spotlights and an omni light after the first: the first and last spotlights seen
// from its one camera in a rectangle of its display, the middle one not, and the last named the
// moon.
class CDemonSetSpotlightTest : public CDemonSetInitSceneTest {
protected:
    CDemonSetSpotlightTest() {
        const auto seen = [](const std::string &name) {
            std::string text = lightText(name, 0);
            text.replace(text.find("visible\n0\n"), std::string_view("visible\n0\n").size(),
                         "visible\n1\n0,2,300,4,200\n");
            return text;
        };
        givenFile("data\\pier.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                            {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
        load({.lights = "4\n" + seen("Lamp") + lightText("Omni", 1) + lightText("Hidden", 0) +
                        seen("moonlight"),
              .cameras = "1\n" + cameraText("Door"),
              .pvs = "1\n\t0\n"});
        set_.initScene();
    }

    [[nodiscard]] CDemonLight &master(std::size_t index) const {
        return *set_.getMasterLights()[index];
    }
};

// Showing the camera gathers the spotlights it sees with their rectangles and precomputes each
// one's light over the backdrop.
TEST_F(CDemonSetSpotlightTest, ShowingACameraGathersTheSpotlightsItSees) {
    set_.setCameraView(0);
    const std::span<const SShownSpotlight> shown = set_.getShownSpotlights();
    ASSERT_EQ(shown.size(), 2U);
    EXPECT_EQ(shown[0].light, &master(0));
    EXPECT_EQ(shown[0].bounds, (CRect{.x_min = 2, .x_max = 300, .y_min = 4, .y_max = 200}));
    EXPECT_EQ(shown[1].light, &master(2));
    EXPECT_FALSE(master(0).getLightMap().empty());
    EXPECT_TRUE(master(1).getLightMap().empty());
    EXPECT_EQ(master(0).getLeftExtents()[3], CDemonLight::kNoLeftExtent);
}

// Saved, whether each master light is on, after their count.
TEST_F(CDemonSetSpotlightTest, SavedTheMasterLightsAreWhetherEachIsOn) {
    master(0).setLightEnabled(true);
    master(1).setLightEnabled(false);
    master(2).setLightEnabled(true);
    CSaveText save;
    set_.saveMasterLightStates(save);
    EXPECT_EQ(save.getText(), "Light state\n3\n1\n0\n1\n");
}

// Loaded once the set is; a count that isn't the set's changes nothing.
TEST_F(CDemonSetSpotlightTest, TheMasterLightsLoadAsTheyWereSaved) {
    common::CTextScanner scanner("Light state\n3\n0\n1\n0\nafter\n");
    const std::vector<bool> states = CDemonSet::readMasterLightStates(scanner);
    EXPECT_EQ(scanner.readLine(), "after");
    set_.loadMasterLightStates(states);
    EXPECT_FALSE(master(0).isLightEnabled());
    EXPECT_TRUE(master(1).isLightEnabled());
    EXPECT_FALSE(master(2).isLightEnabled());
    set_.loadMasterLightStates(std::vector<bool>{true});
    EXPECT_FALSE(master(0).isLightEnabled());
}

// Clearing the lights takes the master lights and the spotlights shown with them, the lights'
// restore memory and the scene camera's buffers.
TEST_F(CDemonSetSpotlightTest, ClearingTheLightsFreesThemAndTheCamerasBuffers) {
    set_.setCameraView(0);
    ASSERT_FALSE(set_.getShownSpotlights().empty());
    ASSERT_FALSE(set_parts_.camera->getFramebuffer().empty());
    set_.clearLights();
    EXPECT_TRUE(set_.getMasterLights().empty());
    EXPECT_TRUE(set_.getShownSpotlights().empty());
    EXPECT_EQ(set_parts_.tables.restore_memory_used, 0U);
    EXPECT_TRUE(set_parts_.camera->getFramebuffer().empty());
    EXPECT_TRUE(set_parts_.camera->getZBuffer().empty());
}

// Each frame a light's events switch it on and off, the off winning, and the moon is on only
// while the director's focus was outside every box at the last switch.
TEST_F(CDemonSetSpotlightTest, TheEventsSwitchTheLightsAndTheMoonFollowsTheBoxes) {
    ON_CALL(set_parts_.events, evaluateCondition(::testing::_))
        .WillByDefault(::testing::Return(false));
    ON_CALL(set_parts_.events, evaluateCondition(::testing::StrEq("Hiddenoff")))
        .WillByDefault(::testing::Return(true));
    ON_CALL(set_parts_.events, evaluateCondition(::testing::StrEq("Lampon")))
        .WillByDefault(::testing::Return(true));
    master(0).setLightEnabled(false);
    set_.process();
    EXPECT_TRUE(master(0).isLightEnabled());
    EXPECT_FALSE(master(1).isLightEnabled());
    EXPECT_FALSE(master(2).isLightEnabled());
    set_.toggleLights();
    EXPECT_FALSE(set_.getLightsOn());
    set_.process();
    EXPECT_TRUE(master(0).isLightEnabled());
    set_.toggleLights();
    EXPECT_TRUE(set_.getLightsOn());
}

// A scene's coronas take the light of each shown spotlight that is on.
// The lamp's map is made to light one pixel at the middle of its shadow map, which nothing is in
// front of.
TEST_F(CDemonSetSpotlightTest, TheSceneAddsTheLightOfEachShownSpotlightThatIsOn) {
    set_.setCameraView(0);
    CDemonLight &lamp = master(0);
    const std::span<const std::uint8_t> beam = lamp.getPrecomputedLightingTextures();
    const auto texel = static_cast<std::uint32_t>(std::ranges::max_element(beam) - beam.begin());
    const std::size_t middle = (static_cast<std::size_t>(lamp.getShadowMapHeight() / 2) *
                                static_cast<std::size_t>(lamp.getShadowMapWidth())) +
                               static_cast<std::size_t>(lamp.getShadowMapWidth() / 2);
    ASSERT_EQ(lamp.getShadowDepthBuffer()[middle], 0xffffU);
    std::vector<SLightMapPixel> map(std::size_t{320} * 240);
    map[(5 * 320) + 7] = {
        .depth = 1, .shadow_entry = static_cast<std::uint32_t>(middle), .texel = texel};
    lamp.setLightMap(map);
    lamp.getLeftExtents()[5] = 7;
    lamp.getRightExtents()[5] = 7;
    master(2).setLightEnabled(false);
    set_.renderScene();
    const std::uint8_t start = set_parts_.tables.corona_light[(4 * 320) + 7];
    EXPECT_EQ(set_parts_.tables.corona_light[(5 * 320) + 7],
              static_cast<std::uint8_t>(start + beam[texel]));
    lamp.setLightEnabled(false);
    set_.renderScene();
    EXPECT_EQ(set_parts_.tables.corona_light[(5 * 320) + 7], start);
}

// The same set with two actors: the first draws something wherever it is drawn, the second
// nothing, and each notes the light whose scene each of its draws is in.
class CDemonSetSpotlightActorTest : public CDemonSetSpotlightTest {
protected:
    CDemonSetSpotlightActorTest() {
        for (CTestActor *actor : {&drawing_, &empty_}) {
            actor->setRenderable(true);
            actor->onRenderBackground([this](int /*layer_flag*/) { noteBackground(); });
        }
        drawing_.onRenderOpaque([this] {
            noteOpaque(drawing_lights_);
            return 1;
        });
        empty_.onRenderOpaque([this] {
            noteOpaque(empty_lights_);
            return 0;
        });
        set_.setActors({&drawing_, &empty_});
        set_.buildActorTypeLists();
    }

    // The background drawn into a light's master depths, with only depths drawn.
    void noteBackground() {
        const CDemonCamera *scene = set_parts_.tables.scene_camera;
        if (scene != &*set_parts_.camera && rows_[0] != pixels_.data()) {
            EXPECT_EQ(demon_renderer_.isShadowPass(), 1);
            background_lights_.push_back(scene);
        }
    }

    void noteOpaque(std::vector<const CDemonLight *> &lights) const {
        if (set_parts_.tables.shadow_light != nullptr) {
            EXPECT_EQ(set_parts_.tables.scene_camera, set_parts_.tables.shadow_light);
            EXPECT_EQ(demon_renderer_.isShadowPass(), 1);
        }
        lights.push_back(set_parts_.tables.shadow_light);
    }

    [[nodiscard]] std::size_t mapSize() const {
        return master(0).getShadowDepthBuffer().size();
    }

    CTestActor drawing_{kTestLeafType};
    CTestActor empty_{kTestLeafType};
    std::vector<const CDemonCamera *> background_lights_;
    std::vector<const CDemonLight *> drawing_lights_;
    std::vector<const CDemonLight *> empty_lights_;
};

// Each shown spotlight keeps its map as master depths from the shared budget, which the actors'
// backgrounds are drawn into; once the frame is lit the actors are drawn into each map that is
// on, here only the lamp's, as showing the camera turned the moon off.
TEST_F(CDemonSetSpotlightActorTest, ShowingACameraKeepsEachSpotlightsMasterDepths) {
    set_.setCameraView(0);
    EXPECT_EQ(master(0).getMasterZBuffer().size(), mapSize());
    EXPECT_TRUE(master(1).getMasterZBuffer().empty());
    EXPECT_EQ(master(2).getMasterZBuffer().size(), master(2).getShadowDepthBuffer().size());
    EXPECT_EQ(set_parts_.tables.restore_memory_used,
              mapSize() + master(2).getShadowDepthBuffer().size() + 16);
    EXPECT_EQ(background_lights_,
              (std::vector<const CDemonCamera *>{&master(0), &master(0), &master(2), &master(2)}));
    EXPECT_FALSE(master(2).isLightEnabled());
    EXPECT_EQ(drawing_lights_, std::vector<const CDemonLight *>{&master(0)});
    EXPECT_EQ(set_parts_.tables.shadow_light, nullptr);
    EXPECT_EQ(demon_renderer_.getRasterizerDepthBias(), 0x8000);
}

// One that drew in a spotlight stays lit by one until the camera changes; one that drew nothing
// loses the spotlight's pass but keeps having been lit.
TEST_F(CDemonSetSpotlightActorTest, EachActorKeepsItsSpotlightBitWhileItDrewThere) {
    set_.setCameraView(0);
    master(2).setLightEnabled(true);
    SDrawnTransform lit = empty_.getDrawnTransform();
    lit.dirty_flags = SDrawnTransform::kSpotlightPass | SDrawnTransform::kLitBySpotlight;
    empty_.setDrawnTransform(lit);
    set_.renderStaticLights();
    EXPECT_EQ(drawing_.getDrawnTransform().dirty_flags &
                  (SDrawnTransform::kSpotlightPass | SDrawnTransform::kLitBySpotlight),
              SDrawnTransform::kSpotlightPass | SDrawnTransform::kLitBySpotlight);
    EXPECT_EQ(empty_.getDrawnTransform().dirty_flags, SDrawnTransform::kLitBySpotlight);
    EXPECT_EQ(empty_lights_.back(), &master(2));
}

// Without the spotlight's passes due, an actor where it was drawn is left out of the light's
// list; with only having been lit by one, it is drawn again.
TEST_F(CDemonSetSpotlightActorTest, AnActorOnceLitIsDrawnIntoTheSpotlightsAgain) {
    set_.setCameraView(0);
    master(2).setLightEnabled(true);
    for (CTestActor *actor : {&drawing_, &empty_}) {
        SDrawnTransform drawn = actor->getDrawnTransform();
        drawn.dirty_flags = 0;
        actor->setDrawnTransform(drawn);
    }
    SDrawnTransform lit = drawing_.getDrawnTransform();
    lit.dirty_flags = SDrawnTransform::kLitBySpotlight;
    drawing_.setDrawnTransform(lit);
    drawing_lights_.clear();
    empty_lights_.clear();
    set_.renderStaticLights();
    EXPECT_EQ(drawing_lights_, (std::vector<const CDemonLight *>{&master(0), &master(2)}));
    EXPECT_TRUE(empty_lights_.empty());
}

// With shadows off nothing is drawn into the maps, and a spotlight that is off is passed over.
TEST_F(CDemonSetSpotlightActorTest, OnlyShadowsOnDrawTheSpotlightsThatAreOn) {
    set_.setCameraView(0);
    master(2).setLightEnabled(true);
    drawing_lights_.clear();
    CGame &game = set_parts_.classes.getGame();
    game.shadow_flag = 0;
    set_.renderStaticLights();
    EXPECT_TRUE(drawing_lights_.empty());
    game.shadow_flag = 1;
    master(0).setLightEnabled(false);
    set_.renderStaticLights();
    EXPECT_EQ(drawing_lights_, std::vector<const CDemonLight *>{&master(2)});
}

// What the actors drew into a spotlight's map is put back after the scene, and before the next
// camera is shown, so its master depths are taken from the map as the set left it.
TEST_F(CDemonSetSpotlightActorTest, TheMapsGetTheirMasterDepthsBack) {
    set_.setCameraView(0);
    CDemonLight &lamp = master(0);
    const auto width = static_cast<std::size_t>(lamp.getShadowMapWidth());
    const std::uint16_t master_depth = lamp.getMasterZBuffer()[(3 * width) + 4];
    drawing_.onRenderOpaque([this, &lamp] {
        if (set_parts_.tables.shadow_light == &lamp) {
            static_cast<std::uint16_t *>(rows_[3])[4] = 0x0123;
            lamp.pushRect({.x_min = 4, .x_max = 4, .y_min = 3, .y_max = 3});
        }
        return 1;
    });
    set_.renderStaticLights();
    ASSERT_EQ(lamp.getShadowDepthBuffer()[(3 * width) + 4], 0x0123U);
    set_.renderScene();
    EXPECT_EQ(lamp.getShadowDepthBuffer()[(3 * width) + 4], master_depth);
    set_.renderStaticLights();
    set_.setCameraView(0);
    EXPECT_EQ(lamp.getMasterZBuffer()[(3 * width) + 4], master_depth);
    EXPECT_EQ(set_parts_.tables.restore_memory_used,
              mapSize() + master(2).getShadowDepthBuffer().size() + 16);
}

// The same set with the flashlight to add as a dynamic light, and a light more.
class CDemonSetDynamicLightTest : public CDemonSetSpotlightActorTest {
protected:
    CDemonSetDynamicLightTest() {
        flashlight().init();
        extra_.init();
        drawing_.onRenderOpaque([this] {
            drawn_in_.push_back(set_parts_.tables.scene_camera);
            return 1;
        });
    }

    [[nodiscard]] CDemonLight &flashlight() const {
        return *set_parts_.flashlight;
    }

    CDemonLight extra_{
        set_parts_.light_parts.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_),
        CSetParts::kFlashlightSize, CSetParts::kFlashlightSize};
    std::vector<const CDemonCamera *> drawn_in_;
};

// A light that is on is added once, one that is off not at all; a fifth is fatal.
TEST_F(CDemonSetDynamicLightTest, ALightThatIsOnIsAddedOnce) {
    EXPECT_EQ(&set_.getFlashlight(), &flashlight());
    set_.addDynamicLight(flashlight());
    set_.addDynamicLight(flashlight());
    master(1).setLightEnabled(false);
    set_.addDynamicLight(master(1));
    EXPECT_THAT(set_.getDynamicLights(), ::testing::ElementsAre(&flashlight()));
    master(1).setLightEnabled(true);
    for (std::size_t index = 0; index < 3; ++index) {
        set_.addDynamicLight(master(index));
    }
    EXPECT_EQ(set_.getDynamicLights().size(), CDemonSet::kMaxDynamicLights);
    EXPECT_THAT([this] { set_.addDynamicLight(extra_); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("Too many dynamic lights!")));
}

// The list starts over as the actors process, with time or without, and with the scene's lights.
TEST_F(CDemonSetDynamicLightTest, TheDynamicLightsStartOverEachFrame) {
    set_.addDynamicLight(flashlight());
    set_.processActors();
    EXPECT_TRUE(set_.getDynamicLights().empty());
    set_.addDynamicLight(flashlight());
    set_.clearLights();
    EXPECT_TRUE(set_.getDynamicLights().empty());
}

// Showing a camera forgets what was drawn into a dynamic light's map, as the map is cleared each
// time it is drawn.
TEST_F(CDemonSetDynamicLightTest, ShowingACameraForgetsWhatADynamicLightsMapWasDrawnOver) {
    set_.addDynamicLight(flashlight());
    flashlight().pushRect({.x_min = 1, .x_max = 2, .y_min = 1, .y_max = 2});
    set_.setCameraView(0);
    EXPECT_TRUE(flashlight().getDirtyRects().empty());
}

// While shadows are on, each dynamic light that is on has the actors drawn into its map before
// the spotlights do, keeping its reach; one not antialiased has its map cleared but nothing drawn
// into it, and one that is off is passed over.
TEST_F(CDemonSetDynamicLightTest, EachDynamicLightHasTheActorsDrawnIntoItsMap) {
    set_.setCameraView(0);
    set_.addDynamicLight(flashlight());
    flashlight().setMaxDistance(40.0F);
    drawn_in_.clear();
    set_.renderStaticLights();
    EXPECT_EQ(drawn_in_, (std::vector<const CDemonCamera *>{&flashlight(), &master(0)}));
    EXPECT_EQ(flashlight().getMaxDistance(), 40.0F);
    EXPECT_FALSE(flashlight().isSceneOpen());
    flashlight().setAntialiasingEnabled(false);
    drawn_in_.clear();
    set_.renderStaticLights();
    EXPECT_EQ(drawn_in_, std::vector<const CDemonCamera *>{&master(0)});
    flashlight().setLightEnabled(false);
    flashlight().setAntialiasingEnabled(true);
    drawn_in_.clear();
    set_.renderStaticLights();
    EXPECT_EQ(drawn_in_, std::vector<const CDemonCamera *>{&master(0)});
}

// A shell is looked for in each light's map once the actors are in it: its place goes to the
// first vertex.
TEST_F(CDemonSetDynamicLightTest, TheFireIsDrawnIntoEachLightsMapAfterTheActors) {
    set_.setCameraView(0);
    set_.addDynamicLight(flashlight());
    constexpr int kUntouched = 0x12345678;
    int &first = vertex_buffer_[0].projected_vertex.transformed_z;
    drawing_.onRenderOpaque([&first] {
        first = kUntouched;
        return 1;
    });
    set_.renderStaticLights();
    EXPECT_EQ(first, kUntouched);
    set_parts_.fire->createShell({.x = 100.0F, .y = 100.0F, .z = 100.0F}, {}, {},
                                 set_parts_.classes.getKeyFramedModel());
    flashlight().setLightEnabled(false);
    set_.renderStaticLights();
    EXPECT_NE(first, kUntouched);
    flashlight().setLightEnabled(true);
    master(0).setLightEnabled(false);
    set_.renderStaticLights();
    EXPECT_NE(first, kUntouched);
}

// With a dynamic light added, an actor due only in its pass is listed.
TEST_F(CDemonSetDynamicLightTest, AnActorDueInTheDynamicLightsPassIsListedWhileOneIsAdded) {
    for (CTestActor *actor : {&drawing_, &empty_}) {
        SDrawnTransform drawn = actor->getDrawnTransform();
        drawn.dirty_flags = 0;
        actor->setDrawnTransform(drawn);
    }
    SDrawnTransform due = drawing_.getDrawnTransform();
    due.dirty_flags = SDrawnTransform::kDynamicLightPass;
    drawing_.setDrawnTransform(due);
    set_.buildDisplayList(0);
    EXPECT_TRUE(set_.getSortedRenderActors().empty());
    set_.addDynamicLight(flashlight());
    set_.buildDisplayList(0);
    EXPECT_THAT(set_.getSortedRenderActors(), ::testing::ElementsAre(&drawing_));
}

// A dynamic light that is on lights what it reaches along with the spotlights: every one when
// every light is due, or those whose view takes in the box. Here the lamp, shown as a spotlight,
// is added too, so lights the point twice.
TEST_F(CDemonSetDynamicLightTest, ADynamicLightLightsWhatItReaches) {
    set_.setCameraView(0);
    master(2).setLightEnabled(false);
    // A point the lamp lights, searched for around it in steps of 10 world units.
    const std::optional<common::CVector3i> normal;
    common::CVector3i point;
    int once = 0;
    constexpr int kStep = 10 * 256;
    set_.setLightingParameters(std::nullopt);
    for (int x = -10; x <= 10 && once == 0; ++x) {
        for (int y = -10; y <= 10 && once == 0; ++y) {
            for (int z = -10; z <= 10 && once == 0; ++z) {
                point = {.x = x * kStep, .y = y * kStep, .z = z * kStep};
                once = set_.calculateSpatialLighting(point, normal);
            }
        }
    }
    ASSERT_GT(once, 0);
    set_.addDynamicLight(master(0));
    set_.setLightingParameters(std::nullopt);
    const int lit = set_.calculateSpatialLighting(point, normal);
    EXPECT_EQ(lit, 2 * once);
    const auto referenceAt = [](float z) {
        return CDemonSet::SLightingReference{.position = {.x = 1.0F, .y = 2.0F, .z = z},
                                             .orientation = {},
                                             .box = {.min = {.x = -1.0F, .y = -1.0F, .z = -1.0F},
                                                     .max = {.x = 1.0F, .y = 1.0F, .z = 1.0F}},
                                             .rotation_matrix = kUnturned};
    };
    for (const float z : {-1000.0F, -100.0F, -10.0F, 10.0F, 100.0F, 1000.0F}) {
        const CDemonSet::SLightingReference reference = referenceAt(z);
        const bool sees = master(0).isBoundingBoxVisible(reference.position, reference.orientation,
                                                         reference.box);
        set_.setLightingParameters(reference);
        EXPECT_EQ(set_.calculateSpatialLighting(point, normal), sees ? lit : 0) << z;
    }
    master(0).setLightEnabled(false);
    set_.setLightingParameters(std::nullopt);
    EXPECT_EQ(set_.calculateSpatialLighting(point, normal), 0);
    for (const float z : {-10.0F, 10.0F}) {
        set_.setLightingParameters(referenceAt(z));
        EXPECT_EQ(set_.calculateSpatialLighting(point, normal), 0) << z;
    }
}

// A scene's coronas take each dynamic light's beam, of one that is on and antialiased: having
// drawn it, a still fog is copied over the display again at the next scene.
TEST_F(CDemonSetDynamicLightTest, TheSceneDrawsTheCoronaOfEachDynamicLightOnAndAntialiased) {
    set_.setCameraView(0);
    SCameraTables &tables = set_parts_.tables;
    tables.fog_plane_count = 1;
    std::ranges::fill(std::span(tables.fog_planes).first(SCameraTables::kFogPlaneSize), 7);
    set_.addDynamicLight(master(0));
    const auto copiedAfter = [this, &tables] {
        set_.renderScene();
        std::ranges::fill(tables.fog_mix, 0);
        set_.renderScene();
        return tables.fog_mix[0] == 7;
    };
    master(0).setAntialiasingEnabled(false);
    EXPECT_FALSE(copiedAfter());
    master(0).setAntialiasingEnabled(true);
    EXPECT_TRUE(copiedAfter());
    master(0).setLightEnabled(false);
    EXPECT_FALSE(copiedAfter());
}

// The same set with globes of radius 2 and half a light, and the master lights off.
class CDemonSetGlobeTest : public CDemonSetDynamicLightTest {
protected:
    static constexpr int kHalfLight = 0x8000;

    CDemonSetGlobeTest() {
        for (CDemonGlobe &globe : globes_) {
            globe.setIntensityMultiplier(kHalfLight);
            globe.precomputeAttenuation(2.0F);
        }
        for (std::size_t index = 0; index < 3; ++index) {
            master(index).setLightEnabled(false);
        }
    }

    // A box of 1 about the place, unturned.
    [[nodiscard]] static CDemonSet::SLightingReference boxAt(const common::CVector3f &position) {
        return {.position = position,
                .orientation = {},
                .box = {.min = {.x = -1.0F, .y = -1.0F, .z = -1.0F},
                        .max = {.x = 1.0F, .y = 1.0F, .z = 1.0F}},
                .rotation_matrix = kUnturned};
    }

    std::array<CDemonGlobe, CDemonSet::kMaxCoronaGlobes + 1> globes_;
};

// A globe whose 24.8 radius passes 255 is added, up to a hundred; one of 255 is not.
TEST_F(CDemonSetGlobeTest, AGlobeOfEnoughRadiusIsAddedUpToAHundred) {
    CDemonGlobe small;
    small.precomputeAttenuation(255.0F / 256.0F);
    set_.addCoronaGlobe(small);
    EXPECT_TRUE(set_.getCoronaGlobes().empty());
    for (CDemonGlobe &globe : globes_) {
        set_.addCoronaGlobe(globe);
    }
    ASSERT_EQ(set_.getCoronaGlobes().size(), CDemonSet::kMaxCoronaGlobes);
    EXPECT_EQ(set_.getCoronaGlobes().back(), &globes_[CDemonSet::kMaxCoronaGlobes - 1]);
}

// Any globe is queued, up to a hundred.
TEST_F(CDemonSetGlobeTest, AGlobeIsQueuedUpToAHundred) {
    CDemonGlobe small;
    set_.addQueuedCoronaGlobe(small);
    for (CDemonGlobe &globe : globes_) {
        set_.addQueuedCoronaGlobe(globe);
    }
    ASSERT_EQ(set_.getQueuedCoronaGlobes().size(), CDemonSet::kMaxCoronaGlobes);
    EXPECT_EQ(set_.getQueuedCoronaGlobes().front(), &small);
}

// The globes added start over as the actors process; another camera forgets those added and
// queued, the same one keeps them, and the scene's lights going forget every globe.
TEST_F(CDemonSetGlobeTest, TheGlobesStartOverWithTheActorsAndAnotherCamera) {
    set_.addCoronaGlobe(globes_[0]);
    set_.processActors();
    EXPECT_TRUE(set_.getCoronaGlobes().empty());
    set_.addCoronaGlobe(globes_[0]);
    set_.addQueuedCoronaGlobe(globes_[1]);
    set_.setCameraView(0);
    EXPECT_TRUE(set_.getCoronaGlobes().empty());
    EXPECT_TRUE(set_.getQueuedCoronaGlobes().empty());
    set_.addCoronaGlobe(globes_[0]);
    set_.addQueuedCoronaGlobe(globes_[1]);
    set_.setCameraView(0);
    EXPECT_THAT(set_.getCoronaGlobes(), ::testing::ElementsAre(globes_.data()));
    EXPECT_THAT(set_.getQueuedCoronaGlobes(), ::testing::ElementsAre(&globes_[1]));
    set_.renderScene();
    ASSERT_THAT(set_.getVisibleCoronaGlobes(), ::testing::ElementsAre(&globes_[1]));
    set_.clearLights();
    EXPECT_TRUE(set_.getCoronaGlobes().empty());
    EXPECT_TRUE(set_.getVisibleCoronaGlobes().empty());
}

// The coronas take up the queued globes, which then light the frames after; with shadows off,
// once the camera's first scene has drawn them, the queue waits.
TEST_F(CDemonSetGlobeTest, TheCoronasTakeUpTheQueuedGlobes) {
    set_.setCameraView(0);
    CGame &game = set_parts_.classes.getGame();
    game.shadow_flag = 0;
    set_.addCoronaGlobe(globes_[2]);
    set_.addQueuedCoronaGlobe(globes_[0]);
    set_.renderScene();
    EXPECT_THAT(set_.getVisibleCoronaGlobes(), ::testing::ElementsAre(globes_.data()));
    EXPECT_TRUE(set_.getQueuedCoronaGlobes().empty());
    set_.addQueuedCoronaGlobe(globes_[1]);
    set_.renderScene();
    EXPECT_THAT(set_.getVisibleCoronaGlobes(), ::testing::ElementsAre(globes_.data()));
    EXPECT_THAT(set_.getQueuedCoronaGlobes(), ::testing::ElementsAre(&globes_[1]));
    game.shadow_flag = 1;
    set_.renderScene();
    EXPECT_THAT(set_.getVisibleCoronaGlobes(), ::testing::ElementsAre(&globes_[1]));
}

// A globe added lights what it reaches: every point when every light is due, or a box its ball
// takes in. The queued globes the coronas took up light only a box.
TEST_F(CDemonSetGlobeTest, AGlobeLightsWhatItReaches) {
    set_.setCameraView(0);
    const common::CVector3f at{.x = 30.0F, .y = 5.0F, .z = -20.0F};
    const common::CVector3i point{.x = 30 * 256, .y = 5 * 256, .z = -20 * 256};
    globes_[0].setPosition(at);
    globes_[1].setPosition(at);
    set_.addCoronaGlobe(globes_[0]);
    set_.setLightingParameters(std::nullopt);
    EXPECT_EQ(set_.calculateSpatialLighting(point, std::nullopt), kHalfLight);
    set_.setLightingParameters(boxAt(at));
    EXPECT_EQ(set_.calculateSpatialLighting(point, std::nullopt), kHalfLight);
    set_.setLightingParameters(boxAt({.x = 40.0F, .y = 5.0F, .z = -20.0F}));
    EXPECT_EQ(set_.calculateSpatialLighting(point, std::nullopt), 0);
    set_.addQueuedCoronaGlobe(globes_[1]);
    set_.renderScene();
    set_.setLightingParameters(std::nullopt);
    EXPECT_EQ(set_.calculateSpatialLighting(point, std::nullopt), kHalfLight);
    set_.setLightingParameters(boxAt(at));
    EXPECT_EQ(set_.calculateSpatialLighting(point, std::nullopt), 2 * kHalfLight);
}

// Shown before its master lights are made, a set shows no spotlight and leaves them alone.
TEST_F(CDemonSetInitSceneTest, ASetWithoutMasterLightsShowsNoSpotlight) {
    std::string text = lightText("Lamp", 0);
    text.replace(text.find("visible\n0\n"), std::string_view("visible\n0\n").size(),
                 "visible\n1\n0,2,300,4,200\n");
    givenFile("data\\pier.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                        {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
    load({.lights = "1\n" + text, .cameras = "1\n" + cameraText("Door"), .pvs = "1\n\t0\n"});
    set_parts_.camera->init(480);
    set_.setCameraView(0);
    EXPECT_TRUE(set_.getShownSpotlights().empty());
}

// The camera's tables are built, the set's fog is the active fog, the ambient level the coronas'
// blend, and the weather the set's.
TEST_F(CDemonSetInitSceneTest, TheSceneTakesTheSetsFogAmbientAndWeather) {
    EXPECT_CALL(set_parts_.loading_screen, update).Times(::testing::AnyNumber());
    EXPECT_CALL(set_parts_.loading_screen, update(::testing::StrEq("Initializing scene"), false));
    loadScene("0\n");
    EXPECT_EQ(set_parts_.camera->getFramebufferHeight(), 480);
    EXPECT_EQ(set_parts_.tables.lightmap_palette[9] & 0xffU, 9U);
    EXPECT_EQ(set_.getActiveFog().color_index.r, set_.getSceneFog().color_index.r);
    EXPECT_EQ(set_.getActiveFog().density_multiplier, 8.0F);
    EXPECT_EQ(set_parts_.tables.fog_color_index.b, 3);
    EXPECT_EQ(set_parts_.camera->getCoronaBlendFactor(),
              static_cast<int>(static_cast<double>(set_.getMinAmbientValue()) * 65535.0));
    EXPECT_EQ(set_parts_.weather.getWeatherType(), EWeatherType::WEATHER_TYPE_RAIN);
    EXPECT_EQ(set_parts_.flashlight->getPrecomputedLightingTextures().data(),
              set_parts_.light_parts.global_filters[7].getData().data());
}

// A second scene drops the first's master lights and loaded filters.
TEST_F(CDemonSetInitSceneTest, ASecondSceneStartsItsLightsAndFiltersAfresh) {
    loadScene("0\n");
    set_.getMasterLights()[0]->setLightEnabled(false);
    set_parts_.filter_cache.getFilter("glow.raw", 0)->init(0.0F, 0);
    set_.initScene();
    ASSERT_EQ(set_.getMasterLights().size(), 1U);
    EXPECT_TRUE(set_.getMasterLights()[0]->isLightEnabled());
    EXPECT_EQ(set_parts_.filter_cache.getFilterCount(), 2U);
    EXPECT_EQ(set_parts_.filter_cache.findFilter("glow.raw")->getData()[0], 0x10);
}

TEST_F(CDemonSetInitSceneTest, ACameraInABoxIsInItsGroupAndOneOutsideInNone) {
    loadScene("2\n1,2,3\n4,5,6\n0,0,0\n50,50,50\n1,1,1\n0,0,0\n");
    EXPECT_EQ(set_.getCameras()[0].getVdirZone(), 0);
    loadScene("1\n50,50,50\n1,1,1\n0,0,0\n");
    EXPECT_EQ(set_.getCameras()[0].getVdirZone(), -1);
}

// The camera at (1,2,3) is level with each box on x, and with the second on y too.
TEST_F(CDemonSetInitSceneTest, ACameraMustBeInsideOnEveryAxis) {
    loadScene("2\n1,50,3\n1,1,1\n0,0,0\n1,2,50\n1,1,1\n0,0,0\n");
    EXPECT_EQ(set_.getCameras()[0].getVdirZone(), -1);
}

TEST_F(CDemonSetInitSceneTest, MoreThanNinetySixSpotlightsIsFatal) {
    std::string lights = "97\n";
    for (int i = 0; i < 97; ++i) {
        lights += lightText("Spot", 0);
    }
    load({.lights = lights});
    EXPECT_THAT([this] { set_.initScene(); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CDemonSet::initScene - Too many spotlights!")));
}

// The art of the headlight, the flare sprites and the water, each 32 by 32, but for any named
// missing.
class CDemonSetAssetsTest : public CDemonSetSceneTest {
protected:
    CDemonSetAssetsTest() {
        ON_CALL(screen_, getHardwarePalette16())
            .WillByDefault(::testing::Return(std::span<std::uint16_t, 256>(palette16_)));
        ON_CALL(screen_, getHardwarePalette32())
            .WillByDefault(::testing::Return(std::span<std::uint32_t, 256>(palette32_)));
    }

    void givenArt(std::string_view missing = "") {
        std::vector<std::string> names = {"HEADLITE.RAW", "SUN06.RAW", "SUN07.RAW", "SUN09.RAW",
                                          "SUNCRAM.RAW",  "SUN11.RAW", "SUN12.RAW", "SUN13.RAW"};
        for (int frame = 0; frame < 16; ++frame) {
            names.push_back(std::format("WATER{}.RAW", frame));
        }
        for (const std::string &name : names) {
            if (name != missing) {
                givenFile("art\\" + name, std::string(std::size_t{32} * 32, '\x10'));
            }
        }
    }

    std::array<std::uint16_t, 256> palette16_{};
    std::array<std::uint32_t, 256> palette32_{};
};

// Each texture is found in the cache; the cramped sprite is loaded once for its three places.
TEST_F(CDemonSetAssetsTest, TheGlowAndWaterTexturesAreLoaded) {
    givenArt();
    set_.loadAssets();
    const SLightGlowTextures &glow = set_parts_.light_parts.glow;
    EXPECT_EQ(glow.headlight.cache_index, 0);
    EXPECT_EQ(glow.sprites[0].cache_index, 1);
    EXPECT_EQ(glow.sprites[3].cache_index, 4);
    EXPECT_EQ(glow.sprites[7].cache_index, 4);
    EXPECT_EQ(glow.sprites[8].cache_index, 4);
    const std::span<const platform::SMRGLTextureBasic> water = set_parts_.water.getTextures();
    EXPECT_EQ(water[0].texture_name, "WATER0.RAW");
    EXPECT_EQ(water[0].cache_index, 8);
    EXPECT_EQ(water[15].texture_name, "WATER15.RAW");
    EXPECT_EQ(water[15].cache_index, 23);
}

TEST_F(CDemonSetAssetsTest, AMissingWaterFrameIsFatal) {
    givenArt("WATER15.RAW");
    EXPECT_THAT([this] { set_.loadAssets(); },
                ThrowsMessage<common::CFatalError>(::testing::StartsWith(
                    "CTextureCache::load - Bad texture length : WATER15.RAW")));
}

// A point lit is lit by the shown spotlights that are on, gathered once for what is lit: with no
// reference every one, and for one those that see its box.
TEST_F(CDemonSetSpotlightTest, APointIsLitByTheShownSpotlightsThatAreOn) {
    set_.setCameraView(0);
    const common::CVector3i point{.x = 0x100, .y = 0x200, .z = 0x1000};
    const common::CVector3i normal{.z = -0x10000};
    const auto levelOf = [&point, &normal](CDemonLight &light) {
        return CDemonCamera::calculateAttenuatedDirectionalLight(point, light, normal);
    };
    set_.setLightingParameters(std::nullopt);
    EXPECT_EQ(set_.calculateSpatialLighting(point, normal),
              levelOf(master(0)) + levelOf(master(2)));
    master(2).setLightEnabled(false);
    EXPECT_EQ(set_.calculateSpatialLighting(point, normal),
              levelOf(master(0)) + levelOf(master(2)));
    set_.setLightingParameters(std::nullopt);
    EXPECT_EQ(set_.calculateSpatialLighting(point, normal), levelOf(master(0)));
    master(2).setLightEnabled(true);
    const CDemonSet::SLightingReference reference{
        .position = {.x = 1.0F, .y = 2.0F, .z = 10.0F},
        .orientation = {},
        .box = {.min = {.x = -1.0F, .y = -1.0F, .z = -1.0F},
                .max = {.x = 1.0F, .y = 1.0F, .z = 1.0F}},
        .rotation_matrix = kUnturned};
    set_.setLightingParameters(reference);
    int seen = 0;
    for (const std::size_t index : {std::size_t{0}, std::size_t{2}}) {
        if (master(index).isBoundingBoxVisible(reference.position, reference.orientation,
                                               reference.box)) {
            seen += levelOf(master(index));
        }
    }
    EXPECT_EQ(set_.calculateSpatialLighting(point, normal), seen);
}

// For a box, a spotlight that is off, or that doesn't see the box, adds nothing.
TEST_F(CDemonSetSpotlightTest, ForABoxASpotlightOffOrNotSeeingItAddsNothing) {
    set_.setCameraView(0);
    const common::CVector3i point{.x = 0x100, .y = 0x200, .z = 0x1000};
    const common::CVector3i normal{.z = -0x10000};
    const auto referenceAt = [](float z) {
        return CDemonSet::SLightingReference{.position = {.x = 1.0F, .y = 2.0F, .z = z},
                                             .orientation = {},
                                             .box = {.min = {.x = -1.0F, .y = -1.0F, .z = -1.0F},
                                                     .max = {.x = 1.0F, .y = 1.0F, .z = 1.0F}},
                                             .rotation_matrix = kUnturned};
    };
    // A box each light sees, and one ahead or behind them that neither does.
    std::optional<CDemonSet::SLightingReference> seen_by_both;
    std::optional<CDemonSet::SLightingReference> seen_by_neither;
    for (const float z : {-1000.0F, -100.0F, -10.0F, 10.0F, 100.0F, 1000.0F}) {
        const CDemonSet::SLightingReference reference = referenceAt(z);
        const auto sees = [&reference](CDemonLight &light) {
            return light.isBoundingBoxVisible(reference.position, reference.orientation,
                                              reference.box);
        };
        if (sees(master(0)) && sees(master(2))) {
            seen_by_both = reference;
        } else if (!sees(master(0)) && !sees(master(2))) {
            seen_by_neither = reference;
        }
    }
    ASSERT_TRUE(seen_by_both.has_value());
    ASSERT_TRUE(seen_by_neither.has_value());
    set_.setLightingParameters(seen_by_neither);
    EXPECT_EQ(set_.calculateSpatialLighting(point, normal), 0);
    master(0).setLightEnabled(false);
    master(2).setLightEnabled(false);
    set_.setLightingParameters(seen_by_both);
    EXPECT_EQ(set_.calculateSpatialLighting(point, normal), 0);
}

// A shown camera seeing two omni lights of three: one with a reach of 4 at the origin, in the
// colour given, and one with no reach at (10, 0, 0), half red, a quarter green and full blue.
class CDemonSetOmniLightTest : public CDemonSetInitSceneTest {
protected:
    CDemonSetOmniLightTest() {
        givenFile("data\\pier.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                            {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
    }

    static std::string omni(const std::string &name, std::string_view place,
                            std::string_view colour) {
        std::string text = lightText(name, 1);
        text.replace(text.find("1,2,3"), std::string_view("1,2,3").size(), place);
        text.replace(text.find("0.5,0.6,0.7,10,4"), std::string_view("0.5,0.6,0.7,10,4").size(),
                     colour);
        text.replace(text.find("visible\n0\n"), std::string_view("visible\n0\n").size(),
                     "visible\n1\n0,2,300,4,200\n");
        return text;
    }

    void show(std::string_view reaching_colour) {
        load({.lights = "3\n" + omni("Near", "0,0,0", std::format("{},10,4", reaching_colour)) +
                        omni("Sun", "10,0,0", "128,64,300,10,0") + lightText("Unseen", 1),
              .cameras = "1\n" + cameraText("Door"),
              .pvs = "1\n\t0\n"});
        set_parts_.camera->init(480);
        set_.setCameraView(0);
    }

    // A point at the place, its box the point alone.
    void litAt(float x) {
        set_.setLightingParameters(
            CDemonSet::SLightingReference{.position = {.x = x, .y = 0.0F, .z = 0.0F},
                                          .orientation = {},
                                          .box = {},
                                          .rotation_matrix = kUnturned});
        static_cast<void>(set_.calculateSpatialLighting({}, std::nullopt));
    }

    [[nodiscard]] platform::SRenderVertex omniLitAt(float x) {
        set_.computeVertexOmniLighting({.x = x, .y = 0.0F, .z = 0.0F}, {.x = 1.0F}, 3);
        return vertex_buffer_[3];
    }
};

// Each omni light the camera sees adds its colour, less with the distance out to its reach, to
// 255 a channel; one with no reach adds nothing.
TEST_F(CDemonSetOmniLightTest, AVertexIsLitByTheOmniLightsTheCameraSees) {
    show("100,150,400");
    const platform::SRenderVertex near = omniLitAt(0.0F);
    EXPECT_EQ(near.r, 75 << 8);
    EXPECT_EQ(near.g, 112 << 8);
    EXPECT_EQ(near.b, 255 << 8);
    EXPECT_EQ(omniLitAt(1.0F).b, 200 << 8);
    EXPECT_EQ(omniLitAt(5.0F).r, 0);
}

// The omni lights whose reach takes in the box tint it: one with no reach by its colour, and
// with none such two thirds, and each with a reach adding its colour less with the distance to
// the box's far corner, by four thirds at the light; every channel at most 0xffff.
TEST_F(CDemonSetOmniLightTest, TheOmniLightsReachingTheBoxTintIt) {
    show("3,0,300");
    litAt(10.0F);
    ASSERT_EQ(set_.getLitOmniLights().size(), 1U);
    EXPECT_EQ(set_.getLitOmniLights()[0]->getName(), "Sun");
    EXPECT_EQ(set_.getOmniTint(), (CColor3i{.r = 0x8000, .g = 0x4000, .b = 0xffff}));
    litAt(2.0F);
    ASSERT_EQ(set_.getLitOmniLights().size(), 1U);
    EXPECT_EQ(set_.getLitOmniLights()[0]->getName(), "Near");
    EXPECT_EQ(set_.getOmniTint(), (CColor3i{.r = 0xaaaa + 511, .g = 0xaaaa, .b = 0xffff}));
    litAt(5.0F);
    EXPECT_TRUE(set_.getLitOmniLights().empty());
    set_.setLightingParameters(std::nullopt);
    static_cast<void>(set_.calculateSpatialLighting({}, std::nullopt));
    EXPECT_EQ(set_.getLitOmniLights().size(), 2U);
    EXPECT_EQ(set_.getOmniTint(), (CColor3i{.r = 0xaaaa + 511, .g = 0xaaaa, .b = 0xffff}));
}

// The omni lights reaching what is lit tint the spotlights' level channel by channel: under the
// sun's half red, quarter green and full blue, blue comes out brightest and green dimmest.
TEST_F(CDemonSetOmniLightTest, TheOmniTintColoursTheSpotlightsLevel) {
    std::string lamp = lightText("Lamp", 0);
    lamp.replace(lamp.find("visible\n0\n"), std::string_view("visible\n0\n").size(),
                 "visible\n1\n0,2,300,4,200\n");
    load({.lights = "2\n" + lamp + omni("Sun", "10,0,0", "128,64,300,10,0"),
          .cameras = "1\n" + cameraText("Door"),
          .pvs = "1\n\t0\n"});
    set_.initScene();
    set_parts_.camera->init(480);
    set_.setCameraView(0);
    set_.setGamma(0x10000);
    // No coronas' glow, which would add to every channel alike.
    set_parts_.camera->setEffectIntensity(0.0F);
    // A box taking in the sun and every point searched: with no box the tint isn't worked out.
    constexpr float kReach = 200.0F;
    set_.setLightingParameters(
        CDemonSet::SLightingReference{.position = {},
                                      .orientation = {},
                                      .box = {.min = {.x = -kReach, .y = -kReach, .z = -kReach},
                                              .max = {.x = kReach, .y = kReach, .z = kReach}},
                                      .rotation_matrix = kUnturned});
    // The point the lamp lights nearest half of full, searched for around it in steps of 10
    // world units, so that no channel is lit past full or tinted down to nothing.
    constexpr int kHalf = 0x8000;
    std::optional<common::CVector3i> lit;
    int nearest = 0;
    constexpr int kStep = 10 * 256;
    for (int x = -10; x <= 10; ++x) {
        for (int y = -10; y <= 10; ++y) {
            for (int z = -10; z <= 10; ++z) {
                const common::CVector3i point{.x = x * kStep, .y = y * kStep, .z = z * kStep};
                const int level = set_.calculateSpatialLighting(point, std::nullopt);
                if (level > 0 && (!lit || std::abs(level - kHalf) < std::abs(nearest - kHalf))) {
                    lit = point;
                    nearest = level;
                }
            }
        }
    }
    ASSERT_TRUE(lit.has_value());
    ASSERT_EQ(set_.getLitOmniLights().size(), 1U);
    ASSERT_EQ(set_.getOmniTint(), (CColor3i{.r = 0x8000, .g = 0x4000, .b = 0xffff}));
    // The lamp is dim here; scaling every channel sixteen times keeps them apart through the
    // gamma table's steps.
    constexpr int kSixteenTimes = 16 << 16;
    set_.setFlatColor(kSixteenTimes, kSixteenTimes, kSixteenTimes);
    set_.computeLighting(*lit, std::nullopt, 0, 1);
    EXPECT_GT(vertex_buffer_[0].b, vertex_buffer_[0].r);
    EXPECT_GT(vertex_buffer_[0].r, vertex_buffer_[0].g);
}

// An omni light past the box's far side, or level with it but above or beside it, reaches none
// of it.
TEST_F(CDemonSetOmniLightTest, AnOmniLightPastTheBoxOnAnyAxisLightsNothing) {
    show("3,0,300");
    litAt(-5.0F);
    EXPECT_TRUE(set_.getLitOmniLights().empty());
    set_.setLightingParameters(
        CDemonSet::SLightingReference{.position = {.x = 0.0F, .y = 10.0F, .z = 0.0F},
                                      .orientation = {},
                                      .box = {},
                                      .rotation_matrix = kUnturned});
    static_cast<void>(set_.calculateSpatialLighting({}, std::nullopt));
    EXPECT_TRUE(set_.getLitOmniLights().empty());
    set_.setLightingParameters(
        CDemonSet::SLightingReference{.position = {.x = 10.0F, .y = 0.0F, .z = 10.0F},
                                      .orientation = {},
                                      .box = {},
                                      .rotation_matrix = kUnturned});
    static_cast<void>(set_.calculateSpatialLighting({}, std::nullopt));
    EXPECT_TRUE(set_.getLitOmniLights().empty());
}

// An omni light reaching the box, but not its far corner, adds none of its colour.
TEST_F(CDemonSetOmniLightTest, AnOmniLightShortOfTheFarCornerAddsNothing) {
    show("3,0,300");
    set_.setLightingParameters(CDemonSet::SLightingReference{
        .position = {.x = 3.0F, .y = 0.0F, .z = 0.0F},
        .orientation = {},
        .box = {.min = {.x = 0.0F, .y = 0.0F, .z = 0.0F}, .max = {.x = 2.0F, .y = 0.0F, .z = 0.0F}},
        .rotation_matrix = kUnturned});
    static_cast<void>(set_.calculateSpatialLighting({}, std::nullopt));
    ASSERT_EQ(set_.getLitOmniLights().size(), 1U);
    EXPECT_EQ(set_.getOmniTint(), (CColor3i{.r = 0xaaaa, .g = 0xaaaa, .b = 0xaaaa}));
}

TEST_F(CDemonSetOmniLightTest, MoreThan199OmniLightsSeenIsFatal) {
    std::string lights = "200\n";
    for (int i = 0; i < 200; ++i) {
        lights += omni("Omni", "0,0,0", "1,1,1,10,4");
    }
    load({.lights = lights, .cameras = "1\n" + cameraText("Door"), .pvs = "1\n\t0\n"});
    set_parts_.camera->init(480);
    EXPECT_THAT([this] { set_.setCameraView(0); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CDemonSet::setCameraView - Too many omni lights")));
}

} // namespace
} // namespace nocturne::core
