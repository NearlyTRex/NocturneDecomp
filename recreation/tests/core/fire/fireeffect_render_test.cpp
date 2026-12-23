#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/fire/fireeffect.h"
#include "core/fire/spark.h"
#include "core/game/game.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <format>
#include <iterator>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::IsEmpty;

constexpr common::CVector3f kWall{.z = -1.0F};
constexpr common::CVector3f kBesideIt{.x = 0.3F, .z = 2.0F};

// An actor that takes bullet holes.
class CPlank : public CTestActor {
public:
    using CTestActor::CTestActor;

    int allowBulletHoles() override {
        return 1;
    }
};

// The fire effects with their textures on disk.
class CFireEffectRenderTest : public CFireRenderFixture {
protected:
    CFireEffectRenderTest() {
        for (const char *name : {"BHOLE.RAW", "SPARK.RAW", "BLUSPARK.RAW", "SPFB0050.RAW"}) {
            givenTexture(name);
        }
        for (int frame = 190; frame < 210; ++frame) {
            givenTexture(std::format("fr46{}.raw", frame));
        }
        for (int bolt = 1; bolt <= 6; ++bolt) {
            givenTexture(std::format("BOLT{}.RAW", bolt));
        }
        fire_.loadAssets();
        camera_.init(kPixels);
        classes_.getContent().bullet_holes =
            engine::SBulletHoles{.opacity = 0x8000, .tinted_by_backdrop = false};
    }

    void shoot(const common::CVector3f &at, CDemonActor *actor = nullptr) {
        fire_.createBulletImpact(at, kWall, 0, actor);
        // The chips it throws are given the time to go.
        classes_.getGame().slamDT(1.0F);
        fire_.process();
        fire_.process();
        classes_.getGame().slamDT(0.0F);
    }

    [[nodiscard]] std::vector<std::string> getDrawnTextures() const {
        std::vector<std::string> names;
        std::ranges::transform(drawn_, std::back_inserter(names), &SDrawnPolygon::texture);
        return names;
    }

    CFireEffect fire_{{.renderer = demon_renderer_,
                       .keyframed_models = classes_.getKeyFramedModels(),
                       .actor = classes_.get(),
                       .camera = camera_}};
};

TEST_F(CFireEffectRenderTest, WithNothingGoingOnNothingIsDrawn) {
    fire_.render(render_owners_);
    fire_.renderDecals(render_owners_, true);
    EXPECT_THAT(drawn_, IsEmpty());
}

// The shell, the actors' holes, the smoke, the flash's three and the spark with its tail.
TEST_F(CFireEffectRenderTest, EachKindIsDrawnInItsTurn) {
    CPlank plank{kTestBaseType};
    shoot(kInView, &plank);
    shoot(kBesideIt);
    fire_.createSpark(kInView, common::CVector3f{},
                      {.intensity_target = 0, .intensity_scale = 0x10000, .fade_rate = 0x10000}, 1);
    common::CMatrix3x3f unturned;
    unturned.buildRotationMatrix({});
    fire_.createMuzzleFlash(kInView, unturned);
    fire_.createDefaultSmoke(kInView);
    fire_.createShell(kInView, {}, {}, classes_.getKeyFramedModel());
    fire_.render(render_owners_);
    EXPECT_THAT(getDrawnTextures(), ElementsAre("SKIN.RAW", "BHOLE.RAW", "SPFB0050.RAW", "SKIN.RAW",
                                                "SKIN.RAW", "SKIN.RAW", "BLUSPARK.RAW",
                                                "BLUSPARK.RAW", "BLUSPARK.RAW", "BLUSPARK.RAW"));
}

TEST_F(CFireEffectRenderTest, TheEndedAreNotDrawn) {
    fire_.createDefaultSmoke(kInView);
    fire_.createSpark(
        kInView, common::CVector3f{},
        {.intensity_target = 0x80000, .intensity_scale = 0x10000, .fade_rate = 0x10000}, 0);
    classes_.getGame().slamDT(1.0F);
    for (int frame = 0; frame < 3; ++frame) {
        fire_.process();
    }
    ASSERT_FALSE(fire_.getSmoke().front().isActive());
    ASSERT_FALSE(fire_.getSparks().front().isAlive());
    fire_.render(render_owners_);
    EXPECT_THAT(drawn_, IsEmpty());
}

TEST_F(CFireEffectRenderTest, OnlyShellsCastShadows) {
    pixels_.fill(0xffffffffU);
    fire_.createDefaultSmoke(kInView);
    fire_.createShell(kInView, {}, {}, classes_.getKeyFramedModel());
    demon_renderer_.setShadowPass(1);
    vertex_buffer_[1].projected_vertex.transformed_x = 0;
    fire_.render(render_owners_);
    EXPECT_EQ(vertex_buffer_[1].projected_vertex.transformed_x, 256);
    EXPECT_THAT(camera_.fogged_at, IsEmpty());
}

TEST_F(CFireEffectRenderTest, AHoleGoesIntoTheBackdropOnceAndIntoEachNewOne) {
    shoot(kInView);
    fire_.renderDecals(render_owners_, false);
    EXPECT_THAT(getDrawnTextures(), ElementsAre("BHOLE.RAW"));
    fire_.renderDecals(render_owners_, false);
    EXPECT_EQ(drawn_.size(), 1U);
    fire_.renderDecals(render_owners_, true);
    EXPECT_EQ(drawn_.size(), 2U);
    shoot(kBesideIt);
    fire_.renderDecals(render_owners_, true);
    EXPECT_EQ(drawn_.size(), 4U);
    fire_.renderDecals(render_owners_, false);
    EXPECT_EQ(drawn_.size(), 4U);
}

// Nor is one whose actor is gone.
TEST_F(CFireEffectRenderTest, AnActorsHoleIsNotInTheBackdrop) {
    CPlank plank{kTestBaseType};
    shoot(kInView, &plank);
    fire_.renderDecals(render_owners_, true);
    fire_.forgetActor(plank);
    fire_.renderDecals(render_owners_, true);
    fire_.render(render_owners_);
    EXPECT_THAT(drawn_, IsEmpty());
}

// Without the game's word they are solid and the colour of the backdrop, here black.
TEST_F(CFireEffectRenderTest, TheHolesLookAsTheGameHasThem) {
    shoot(kInView);
    fire_.renderDecals(render_owners_, true);
    classes_.getContent().bullet_holes.reset();
    fire_.renderDecals(render_owners_, true);
    ASSERT_EQ(drawn_.size(), 2U);
    EXPECT_EQ(drawn_[0].alpha, 0x80);
    EXPECT_EQ(drawn_[0].corners.front().r, kFull);
    EXPECT_EQ(drawn_[1].alpha, 0xff);
    EXPECT_EQ(drawn_[1].corners.front().r, 0);
}

} // namespace
} // namespace nocturne::core
