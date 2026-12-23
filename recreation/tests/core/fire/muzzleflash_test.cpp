#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/fire/muzzleflash.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/mockfireeffects.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CMuzzleFlash, IsConcrete) {
    static_assert(!std::is_abstract_v<CMuzzleFlash>);
}

TEST(CMuzzleFlash, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CMuzzleFlash::init),
                                 void (CMuzzleFlash::*)(const common::CVector3f &,
                                                        const common::CMatrix3x3f &, IActorSet &)>);
    static_assert(
        std::is_same_v<decltype(&CMuzzleFlash::process), void (CMuzzleFlash::*)(IFireEffects &)>);
    static_assert(std::is_same_v<decltype(&CMuzzleFlash::render), void (CMuzzleFlash::*)()>);
}

class CMuzzleFlashTest : public ::testing::Test {
protected:
    CMuzzleFlashTest() {
        turn_.buildRotationMatrix({.x = 0.25F, .y = 0.5F, .z = 0.0F});
    }

    static constexpr common::CVector3f kMuzzle{.x = 1.0F, .y = 2.0F, .z = 3.0F};

    CFakeActorSet set_;
    common::CMatrix3x3f turn_;
    ::testing::StrictMock<MockFireEffects> effects_;
    CMuzzleFlash flash_;
};

TEST_F(CMuzzleFlashTest, ItLightsTheSetFromTheMuzzle) {
    flash_.init(kMuzzle, turn_, set_);
    ASSERT_EQ(set_.getCoronaGlobes().size(), 1U);
    const CDemonGlobe &light = *set_.getCoronaGlobes().front();
    EXPECT_TRUE(common::isSameVector(light.getPosition(), kMuzzle));
    EXPECT_EQ(light.getCoronaMode(), EGlobeCorona::kWithHalos);
    EXPECT_TRUE(common::isSameVector(flash_.getPosition(), kMuzzle));
    EXPECT_NEAR(flash_.getRotation().x, 0.25F, 1e-5F);
    EXPECT_NEAR(flash_.getRotation().y, 0.5F, 1e-5F);
}

TEST_F(CMuzzleFlashTest, ItLastsTwoFramesTheLastStartingWithAPuffOfSmoke) {
    EXPECT_FALSE(flash_.isLit());
    flash_.process(effects_);
    flash_.init(kMuzzle, turn_, set_);
    EXPECT_TRUE(flash_.isLit());
    EXPECT_FALSE(flash_.isInLastFrame());
    EXPECT_CALL(effects_, createDefaultSmoke(::testing::Truly(
                              [](const common::CVector3f &at) { return at.equals(kMuzzle); })));
    flash_.process(effects_);
    EXPECT_TRUE(flash_.isInLastFrame());
    flash_.process(effects_);
    EXPECT_FALSE(flash_.isLit());
    flash_.process(effects_);
}

TEST_F(CMuzzleFlashTest, PutOutItLeavesNoSmoke) {
    flash_.init(kMuzzle, turn_, set_);
    flash_.putOut();
    EXPECT_FALSE(flash_.isLit());
    flash_.process(effects_);
}

} // namespace
} // namespace nocturne::core
