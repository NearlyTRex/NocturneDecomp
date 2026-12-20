#include "common/sort/watcomqsort.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <numeric>
#include <span>
#include <utility>
#include <vector>

namespace nocturne::common {
namespace {

using SKeyed = std::pair<int, int>;

int byKey(const SKeyed &a, const SKeyed &b) {
    return a.first - b.first;
}

// The keys, each tagged with where it started, sorted as the original's elements of that size;
// the tags in the order left.
std::vector<int> sortedOrder(std::size_t original_element_size, const std::vector<int> &keys,
                             int (*compare)(const SKeyed &, const SKeyed &) = byKey) {
    std::vector<SKeyed> elements;
    elements.reserve(keys.size());
    for (std::size_t i = 0; i < keys.size(); ++i) {
        elements.emplace_back(keys[i], static_cast<int>(i));
    }
    watcomQsort(std::span(elements), original_element_size, compare);
    std::vector<int> order;
    order.reserve(elements.size());
    for (const SKeyed &element : elements) {
        order.push_back(element.second);
    }
    return order;
}

// The expected orders are what nocedit's own _qsort left.
TEST(WatcomQsort, UnderSixteenElementsAreInsertionSorted) {
    EXPECT_EQ(sortedOrder(4, {}), std::vector<int>{});
    EXPECT_EQ(sortedOrder(4, {2, 0, 1, 1, 3}), (std::vector<int>{1, 3, 2, 0, 4}));
    EXPECT_EQ(sortedOrder(4, {1, 0, 0}), (std::vector<int>{1, 2, 0}));
}

TEST(WatcomQsort, FromSixteenTheMiddleIsThePivot) {
    EXPECT_EQ(sortedOrder(4, {1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1}),
              (std::vector<int>{10, 11, 12, 13, 1, 2, 9, 14, 15, 16, 0, 3, 4, 5, 6, 7, 8}));
}

// From thirty the pivot is the median of the first, middle and last; here the last.
TEST(WatcomQsort, FromThirtyThePivotIsAMedianOfThree) {
    EXPECT_EQ(sortedOrder(4, {0,   17, 14, 11, 18, 15, 12, 19, 16, 13, 10, 17, 14, 11, 18,
                              100, 12, 19, 16, 13, 10, 17, 14, 11, 18, 15, 12, 19, 16, 50}),
              (std::vector<int>{0,  20, 10, 3,  23, 13, 16, 6, 26, 19, 9,  22, 12, 2,  5,
                                25, 8,  28, 18, 11, 1,  21, 4, 14, 24, 17, 7,  27, 29, 15}));
}

TEST(WatcomQsort, FromFortyThreeThePivotIsAMedianOfMedians) {
    EXPECT_EQ(sortedOrder(4, {2, 1, 0, 0, 1, 1, 1, 0, 2, 1, 0, 2, 2, 1, 0, 0, 2, 1, 1, 2, 1, 1,
                              1, 0, 2, 1, 2, 0, 0, 0, 0, 1, 0, 1, 2, 1, 1, 1, 1, 0, 0, 2, 1, 2}),
              (std::vector<int>{14, 15, 29, 3,  7,  28, 39, 40, 10, 23, 27, 32, 30, 2,  1,
                                4,  5,  6,  9,  13, 17, 18, 20, 21, 22, 25, 31, 33, 35, 36,
                                37, 38, 42, 43, 34, 8,  0,  26, 24, 19, 16, 12, 41, 11}));
}

// Wider elements have the pivot swapped to the front, which leaves equal ones otherwise.
TEST(WatcomQsort, WiderElementsSwapThePivotToTheFront) {
    EXPECT_EQ(sortedOrder(8, {3, 2, 0, 2, 0, 1, 3, 2, 0, 1, 2, 0, 2, 0, 3, 3, 0, 3, 0, 1, 0, 2,
                              2, 0, 3, 0, 1, 1, 1, 2, 1, 3, 1, 0, 1, 0, 0, 2, 2, 2, 2, 0, 0, 2}),
              (std::vector<int>{4,  25, 33, 13, 36, 35, 16, 18, 20, 42, 23, 2,  8,  41, 11,
                                26, 27, 28, 34, 30, 32, 5,  9,  19, 10, 1,  3,  7,  12, 21,
                                22, 29, 37, 38, 39, 40, 43, 0,  6,  31, 24, 17, 15, 14}));
    EXPECT_EQ(sortedOrder(8, {2, 1, 3, 2, 3, 2, 1, 0, 1, 0, 1, 1, 2, 3, 2, 0, 3, 2, 2, 3, 0, 2,
                              3, 3, 0, 3, 2, 3, 1, 0, 2, 2, 1, 3, 1, 3, 0, 2, 1, 3, 0, 1, 3, 1,
                              3, 2, 2, 3, 2, 3, 0, 3, 1, 1, 3, 2, 3, 0, 0, 0, 1, 0, 2, 0}),
              (std::vector<int>{61, 29, 9,  36, 40, 15, 59, 63, 58, 20, 7,  57, 24, 50, 28, 52,
                                53, 10, 32, 43, 34, 41, 8,  11, 38, 6,  1,  60, 0,  3,  5,  12,
                                14, 17, 18, 21, 26, 30, 31, 37, 45, 46, 48, 55, 62, 54, 13, 47,
                                4,  49, 27, 51, 25, 23, 16, 2,  56, 22, 19, 39, 35, 42, 33, 44}));
}

TEST(WatcomQsort, AllButOneEqualToThePivotIsDoneInOnePass) {
    std::vector<int> keys(16, 5);
    keys[7] = 0;
    EXPECT_EQ(sortedOrder(4, keys),
              (std::vector<int>{7, 1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 0}));
}

// A compare that changes its answer is followed as the original followed it: the element both
// scans stop at, above the pivot and then below it, ends the pass.
TEST(WatcomQsort, AFickleCompareIsTakenAtItsWord) {
    constexpr int kFickle = 99;
    static int asked = 0;
    asked = 0;
    std::vector<int> keys(16);
    std::ranges::iota(keys, 0);
    keys[9] = kFickle;
    EXPECT_EQ(sortedOrder(4, keys,
                          [](const SKeyed &a, const SKeyed &b) {
                              if (a.first == kFickle || b.first == kFickle) {
                                  const int sign = asked++ == 0 ? 1 : -1;
                                  return a.first == kFickle ? sign : -sign;
                              }
                              return a.first - b.first;
                          }),
              (std::vector<int>{9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15}));
}

} // namespace
} // namespace nocturne::common
