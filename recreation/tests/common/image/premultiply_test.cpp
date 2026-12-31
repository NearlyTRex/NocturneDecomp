#include "common/image/premultiply.h"

#include <gtest/gtest.h>

namespace nocturne::common {
namespace {

TEST(Premultiply, OpaqueKeepsItsColourAndClearHasNone) {
    EXPECT_EQ(premultiply(0xff12ab80U), 0xff12ab80U);
    EXPECT_EQ(premultiply(0x00ffffffU), 0U);
}

TEST(Premultiply, EachChannelIsScaledAndRounded) {
    // 0xff, 0x80 and 1 at 0x80 of 0xff: 128, 64.25 and 0.502.
    EXPECT_EQ(premultiply(0x80ff8001U), 0x80804001U);
}

} // namespace
} // namespace nocturne::common
