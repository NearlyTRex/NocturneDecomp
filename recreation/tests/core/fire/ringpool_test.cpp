#include "core/fire/ringpool.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <utility>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::IsEmpty;

TEST(CRingPool, GivesEachOutInTurnThenTheOldestAgain) {
    CRingPool<int, 3> pool;
    EXPECT_THAT(pool.getUsed(), IsEmpty());
    pool.take() = 1;
    pool.take() = 2;
    EXPECT_THAT(pool.getUsed(), ElementsAre(1, 2));
    pool.take() = 3;
    EXPECT_THAT(pool.getUsed(), ElementsAre(1, 2, 3));
    pool.take() = 4;
    EXPECT_THAT(std::as_const(pool).getUsed(), ElementsAre(4, 2, 3));
}

TEST(CRingPool, RestartedItStartsFromTheFirst) {
    CRingPool<int, 3> pool;
    pool.take() = 1;
    pool.take() = 2;
    pool.restart();
    EXPECT_THAT(pool.getUsed(), IsEmpty());
    pool.take() = 5;
    EXPECT_THAT(pool.getUsed(), ElementsAre(5));
}

} // namespace
} // namespace nocturne::core
