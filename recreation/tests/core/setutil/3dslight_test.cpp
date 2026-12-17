#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/text/textscanner.h"
#include "core/dfilter/demonfilter.h"
#include "core/dfilter/filtercache.h"
#include "core/dlight/demonlight.h"
#include "core/setutil/3dslight.h"
#include "tests/mocks/core/lightparts.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

// A version 26 spotlight named Spot, 512 by 128, at (1,2,3) turned by (0.1,0.3,0.2), its lens
// 30mm, its aspect 1.5 and intensity a quarter, with two filters on disk and a moving one.
class C3DSLightSceneTest : public engine::CDemonRendererFixture {
protected:
    C3DSLightSceneTest() {
        givenFile("art\\glow.raw", std::string(std::size_t{64} * 64, '\x40'));
        givenFile("art\\dim.raw", std::string(std::size_t{64} * 64, '\x08'));
        const std::string text = lightText("Spot", 0);
        common::CTextScanner scanner(text);
        light_.load(scanner, 26);
    }

    C3DSLight light_;
    CLightParts parts_;
    CFilterCache cache_{dosio_};
};

TEST_F(C3DSLightSceneTest, ALightsMasterLightIsPlacedTurnedNamedAndInitialised) {
    EXPECT_EQ(light_.getFilters().size(), 2U);
    EXPECT_EQ(light_.getFilters()[0], nullptr);
    const std::unique_ptr<CDemonLight> made = light_.create(
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_), cache_);
    EXPECT_EQ(made->getShadowMapWidth(), 512);
    EXPECT_EQ(made->getShadowMapHeight(), 128);
    EXPECT_EQ(made->getShadowDepthBuffer().size(), 512U * 128U);
    EXPECT_EQ(made->getShadowBoundsMode(), 0);
    EXPECT_EQ(made->getPosition().y, 2.0F);
    common::CMatrix3x3f turned;
    turned.buildRotationMatrix(light_.getOrient());
    EXPECT_EQ(made->getRotationMatrix().m[1].z, turned.m[1].z);
    EXPECT_EQ(made->getFocalLength(), 30.0F);
    EXPECT_EQ(made->getCameraName(), "Spot");
    ASSERT_NE(light_.getFilters()[0], nullptr);
    EXPECT_EQ(light_.getFilters()[0]->getName(), "glow.raw");
    EXPECT_EQ(light_.getFilters()[1], cache_.findFilter("dim.raw"));
}

// After the file's two, with its time and mode, taken from the cache.
TEST_F(C3DSLightSceneTest, AnAddedFilterComesAfterTheRest) {
    light_.addFilter("dim.raw", 4.5F, 2, cache_);
    EXPECT_EQ(light_.getFilterCount(), 3);
    ASSERT_EQ(light_.getFilters().size(), 3U);
    EXPECT_EQ(light_.getFilterNames()[2], "dim.raw");
    EXPECT_EQ(light_.getFilterDurations()[2], 4.5F);
    EXPECT_EQ(light_.getFilterIndices()[2], 2);
    ASSERT_NE(light_.getFilters()[2], nullptr);
    EXPECT_EQ(light_.getFilters()[2], cache_.findFilter("dim.raw"));
}

TEST_F(C3DSLightSceneTest, AThirtyThirdFilterIsFatal) {
    for (int i = 2; i < C3DSLight::kMaxFilters; ++i) {
        light_.addFilter("glow.raw", 1.0F, 0, cache_);
    }
    EXPECT_EQ(light_.getFilterCount(), 32);
    EXPECT_THAT([this] { light_.addFilter("glow.raw", 1.0F, 0, cache_); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("C3DSLight::addFilter - too many filters (max is 32)")));
}

// With no filters a light's shadow is circular.
TEST_F(C3DSLightSceneTest, ALightWithNoFiltersHasACircularShadow) {
    C3DSLight plain;
    const std::unique_ptr<CDemonLight> made = plain.create(
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_), cache_);
    EXPECT_EQ(made->getShadowBoundsMode(), 1);
    EXPECT_EQ(made->getShadowMapWidth(), 256);
    EXPECT_EQ(cache_.getFilterCount(), 0U);
}

// The aspect becomes 16.16, the intensity picks the filter, and a moving filter gets a buffer.
TEST_F(C3DSLightSceneTest, ApplyingGivesTheLightItsAspectIntensityAndMovingFilter) {
    CDemonLight light{parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_),
                      256, 256};
    light_.apply(light);
    EXPECT_EQ(light.getCameraName(), "Spot");
    EXPECT_EQ(light.getPosition().x, 1.0F);
    EXPECT_EQ(light.getTransformScaleFactor(), 0x18000);
    EXPECT_EQ(light.getVolumetricIntensity(), 0.25F);
    EXPECT_EQ(light.getPrecomputedLightingTextures().data(),
              parts_.global_filters[1].getData().data());
    EXPECT_TRUE(light.hasFilterBuffer());
    C3DSLight still;
    CDemonLight other{parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_),
                      256, 256};
    still.apply(other);
    EXPECT_FALSE(other.hasFilterBuffer());
}

// Each second the filter frame's time runs, the next frame taking over when it is out, the
// filter drifting by its velocity; a shown light's beam takes the frame's filter. A light on for
// less than its whole cycle is on for the first part of it, and lights off turn it off.
TEST_F(C3DSLightSceneTest, AFrameStepsTheFiltersAndTheFlicker) {
    const std::unique_ptr<CDemonLight> made = light_.create(
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_), cache_);
    light_.apply(*made);
    ASSERT_LT(light_.getOnTime(), 1.0F);
    const auto frame = static_cast<std::size_t>(light_.getCurrentFilterFrame());
    const auto next = (frame + 1) % 2;
    const float duration = light_.getFilterDurations()[frame];
    const common::CVector2i start = light_.getFilterPos();
    light_.process(*made, true, duration / 2.0F, 0x10000, true);
    EXPECT_EQ(light_.getCurrentFilterFrame(), static_cast<int>(frame));
    EXPECT_EQ(made->getFilterName(), light_.getFilters()[frame]->getName());
    EXPECT_EQ(light_.getFilterPos().x, start.x + light_.getFilterVel().x);
    EXPECT_EQ(light_.getFilterPos().y, start.y + light_.getFilterVel().y);
    EXPECT_EQ(made->isLightEnabled(), duration / 2.0F <= light_.getOnTime());
    light_.process(*made, false, duration, 0, true);
    EXPECT_EQ(light_.getCurrentFilterFrame(), static_cast<int>(next));
    EXPECT_EQ(made->getFilterName(), light_.getFilters()[frame]->getName());
    light_.process(*made, true, light_.getFilterDurations()[next], 0, true);
    EXPECT_EQ(light_.getCurrentFilterFrame(), static_cast<int>(frame));
    light_.process(*made, true, 0.0F, 0, false);
    EXPECT_FALSE(made->isLightEnabled());
}

// A filter frame without a duration stays however long the light runs.
TEST_F(C3DSLightSceneTest, AFilterFrameWithoutATimeStays) {
    std::string text = lightText("Still", 0);
    text.replace(text.find("1.5,3,glow.raw"), std::string_view("1.5,3,glow.raw").size(),
                 "0,3,glow.raw");
    text.replace(text.find("2.5,4,dim.raw"), std::string_view("2.5,4,dim.raw").size(),
                 "0,4,dim.raw");
    C3DSLight still;
    common::CTextScanner scanner(text);
    still.load(scanner, 26);
    const std::unique_ptr<CDemonLight> made = still.create(
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_), cache_);
    const int frame = still.getCurrentFilterFrame();
    still.process(*made, true, 100.0F, 0, true);
    EXPECT_EQ(still.getCurrentFilterFrame(), frame);
}

// A light without filters, on all the time, is left as it was but for lights off.
TEST_F(C3DSLightSceneTest, ALightOnAllTheTimeIsOnlyTurnedOffWithTheLights) {
    C3DSLight plain;
    const std::unique_ptr<CDemonLight> made = plain.create(
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_), cache_);
    made->setLightEnabled(false);
    plain.process(*made, true, 5.0F, 0x10000, true);
    EXPECT_FALSE(made->isLightEnabled());
    made->setLightEnabled(true);
    plain.process(*made, true, 5.0F, 0x10000, true);
    EXPECT_TRUE(made->isLightEnabled());
    plain.process(*made, true, 5.0F, 0x10000, false);
    EXPECT_FALSE(made->isLightEnabled());
}

// With the lights on again, a steady light is given back as it was before they went off: lit if
// it was, out if it was. The original left every steady light out for the rest of the set.
TEST_F(C3DSLightSceneTest, LightsOnAgainGiveASteadyLightBackAsItWas) {
    C3DSLight plain;
    const std::unique_ptr<CDemonLight> made = plain.create(
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_), cache_);
    made->setLightEnabled(true);
    plain.process(*made, true, 5.0F, 0x10000, false);
    plain.process(*made, true, 5.0F, 0x10000, false);
    EXPECT_FALSE(made->isLightEnabled());
    plain.process(*made, true, 5.0F, 0x10000, true);
    EXPECT_TRUE(made->isLightEnabled());
    made->setLightEnabled(false);
    plain.process(*made, true, 5.0F, 0x10000, false);
    plain.process(*made, true, 5.0F, 0x10000, true);
    EXPECT_FALSE(made->isLightEnabled());
    // Given back once: after that, the light is left as anything else sets it.
    made->setLightEnabled(true);
    plain.process(*made, true, 5.0F, 0x10000, true);
    EXPECT_TRUE(made->isLightEnabled());
}

// A light on a cycle is set by its cycle as the lights come on again, not given back.
TEST_F(C3DSLightSceneTest, LightsOnAgainLeaveACyclingLightToItsCycle) {
    const std::unique_ptr<CDemonLight> made = light_.create(
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_), cache_);
    ASSERT_LT(light_.getOnTime(), 1.0F);
    made->setLightEnabled(false);
    light_.process(*made, false, 0.0F, 0, false);
    light_.process(*made, false, 0.0F, 0, true);
    EXPECT_TRUE(made->isLightEnabled());
}

TEST(C3DSLight, IsConcrete) {
    static_assert(!std::is_abstract_v<C3DSLight>);
}

TEST(C3DSLight, Constructors) {
    static_assert(std::is_constructible_v<C3DSLight>);
}

TEST(C3DSLight, PublicInterface) {
    static_assert(std::is_same_v<decltype(&C3DSLight::load),
                                 void (C3DSLight::*)(common::CTextScanner &, int)>);
    static_assert(std::is_same_v<decltype(&C3DSLight::create),
                                 std::unique_ptr<CDemonLight> (C3DSLight::*)(
                                     const SDemonLightOwners &, CFilterCache &)>);
    static_assert(std::is_same_v<decltype(&C3DSLight::apply), void (C3DSLight::*)(CDemonLight &)>);
    static_assert(std::is_same_v<decltype(&C3DSLight::doNothing), void (C3DSLight::*)()>);
    static_assert(std::is_same_v<decltype(&C3DSLight::process),
                                 void (C3DSLight::*)(CDemonLight &, bool, float, int, bool)>);
    static_assert(
        std::is_same_v<decltype(&C3DSLight::advanceFilter), void (C3DSLight::*)(CDemonLight *)>);
    static_assert(std::is_same_v<decltype(&C3DSLight::setFilterFrame),
                                 void (C3DSLight::*)(int, CDemonLight *)>);
    static_assert(
        std::is_same_v<decltype(&C3DSLight::addFilter),
                       void (C3DSLight::*)(std::string_view, float, int, CFilterCache &)>);
    static_assert(std::is_same_v<decltype(&C3DSLight::isVisible), int (C3DSLight::*)()>);
}

} // namespace
} // namespace nocturne::core
