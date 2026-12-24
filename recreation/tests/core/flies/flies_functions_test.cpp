#include "core/flies/flies.h"
#include "core/flies/flies_functions.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CoreFliesFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&findFliesByFollowActor),
                                 CFlies *(*)(const IActorSet &, const CDemonActor &)>);
}

TEST(CoreFliesFunctions, TheFliesFoundAreThoseFollowingTheActor) {
    CTestClasses classes;
    CTestActor followed(kTestLeafType);
    CTestActor other(kTestLeafType);
    CFlies about_nothing(classes.get());
    CFlies about_it(classes.get());
    about_it.gatherAbout(followed, 1, 60.0F);
    classes.getSet().setActors({&other, &about_nothing, &about_it});
    EXPECT_EQ(findFliesByFollowActor(classes.getSet(), followed), &about_it);
    EXPECT_EQ(findFliesByFollowActor(classes.getSet(), other), nullptr);
}

} // namespace
} // namespace nocturne::core
