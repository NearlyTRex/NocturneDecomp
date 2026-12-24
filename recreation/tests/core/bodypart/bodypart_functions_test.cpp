#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypart_functions.h"
#include "core/gore/bloodtype.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <optional>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CoreBodypartFunctions, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&createBodyPart),
                       CBodyPart &(*)(CActor &, const CDemonActor &,
                                      const std::optional<common::CVector3f> &, EBloodType)>);
}

TEST(CoreBodypartFunctions, APartIsAddedToTheMissionWhereItsSourceIs) {
    CTestClasses classes;
    CTestActor source(kTestBaseType);
    source.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}, .area_id = 4});
    source.setOrientation({.y = 0.5F});
    source.setScale({.x = 1, .y = 2, .z = 3});
    const common::CVector3f velocity{.x = 7.0F, .y = 8.0F, .z = 9.0F};
    const CBodyPart &part = createBodyPart(classes.get(), source, velocity, EBloodType::kIchor);
    ASSERT_EQ(classes.getMission().getAddedActors().size(), 1U);
    EXPECT_EQ(classes.getMission().getAddedActors().front().get(), &part);
    EXPECT_TRUE(part.getLocation().position.equals(source.getLocation().position));
    EXPECT_EQ(part.getLocation().area_id, 4);
    EXPECT_EQ(part.getOrientation().y, 0.5F);
    EXPECT_EQ(part.getScale(), source.getScale());
    EXPECT_TRUE(part.getInitialVelocity().equals(velocity));
    EXPECT_EQ(part.getBloodType(), EBloodType::kIchor);
}

// Ten units a second, at least 45 degrees up, one way and another.
TEST(CoreBodypartFunctions, WithoutAVelocityItIsThrownUpAtRandom) {
    constexpr int kParts = 50;
    CTestClasses classes;
    const CTestActor source(kTestBaseType);
    int eastward = 0;
    for (int i = 0; i < kParts; ++i) {
        const common::CVector3f thrown =
            createBodyPart(classes.get(), source, std::nullopt, EBloodType::kRed)
                .getInitialVelocity();
        EXPECT_NEAR(thrown.length(), 10.0F, 0.001F);
        EXPECT_GE(thrown.y, 7.07F);
        eastward += thrown.x > 0.0F ? 1 : 0;
    }
    EXPECT_GT(eastward, 0);
    EXPECT_LT(eastward, kParts);
}

} // namespace
} // namespace nocturne::core
