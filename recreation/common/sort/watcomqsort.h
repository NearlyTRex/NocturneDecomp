#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <utility>

namespace nocturne::common {

// The Watcom CRT's qsort, so elements the compare finds equal end in the order the original left
// them. compare(a, b) is below, at or above 0 as a sorts before, with or after b. How the pivot
// is held follows the size of the original's elements: one of 4 bytes is compared as a copy taken
// where it was chosen, a larger one is first swapped to the front.
// Under 16 elements it insertion-sorts every third element from the first, then all of them.
// Otherwise the pivot is the middle element, from 30 the median of the first, middle and last,
// from 43 each of those a median of three an eighth apart. Elements equal to it gather at both
// ends and are swapped into the middle; the larger side waits while the smaller is sorted.
template <typename T, typename Compare>
class CWatcomQsort {
public:
    CWatcomQsort(std::span<T> elements, std::size_t original_element_size, Compare compare)
        : elements_(elements), pivot_swapped_(original_element_size > kCopiedPivotSize),
          compare_(std::move(compare)) {}

    void sort() {
        Index base = 0;
        auto count = static_cast<Index>(elements_.size());
        while (true) {
            if (count >= kInsertionLimit) {
                if (partitionAndSplit(base, count)) {
                    continue;
                }
            } else if (count > 1) {
                insertionSort(base, count);
            }
            if (pending_count_ == 0) {
                return;
            }
            --pending_count_;
            base = pending_.at(pending_count_).first;
            count = pending_.at(pending_count_).second;
        }
    }

private:
    using Index = std::ptrdiff_t;

    // Where the scans left off: the equal elements gathered at the front end before equal_low,
    // the lesser up to below, the greater from past above, the equal at the back after equal_high.
    struct SPartition {
        Index equal_low = 0;
        Index below = 0;
        Index above = 0;
        Index equal_high = 0;
    };

    static constexpr Index kInsertionLimit = 16;
    static constexpr Index kMedianLimit = 30;
    static constexpr Index kNinetherLimit = 43;
    static constexpr std::size_t kCopiedPivotSize = 4;
    static constexpr std::size_t kMaxPending = 32;

    T &at(Index index) {
        return elements_[static_cast<std::size_t>(index)];
    }

    int compareAt(Index a, Index b) {
        return compare_(at(a), at(b));
    }

    void swapAt(Index a, Index b) {
        if (a != b) {
            std::swap(at(a), at(b));
        }
    }

    Index median(Index a, Index b, Index c) {
        if (compareAt(a, b) < 1) {
            if (compareAt(a, c) >= 0) {
                return a;
            }
            return compareAt(b, c) > 0 ? c : b;
        }
        if (compareAt(a, c) < 1) {
            return a;
        }
        return compareAt(b, c) < 1 ? c : b;
    }

    Index choosePivot(Index base, Index count) {
        Index pivot_at = base + (count / 2);
        if (count < kMedianLimit) {
            return pivot_at;
        }
        Index low = base;
        Index high = base + count - 1;
        if (count >= kNinetherLimit) {
            const Index eighth = count / 8;
            low = median(low, low + eighth, low + (2 * eighth));
            pivot_at = median(pivot_at - eighth, pivot_at, pivot_at + eighth);
            high = median(high - (2 * eighth), high - eighth, high);
        }
        return median(low, pivot_at, high);
    }

    // From the front, past what is no greater than the pivot, gathering the equal at the front.
    void scanUp(SPartition &scan, Index &unseen, const T &pivot) {
        for (; unseen != 0; --unseen) {
            const int order = compare_(at(scan.below), pivot);
            if (order > 0) {
                return;
            }
            if (order == 0) {
                swapAt(scan.equal_low, scan.below);
                ++scan.equal_low;
            }
            ++scan.below;
        }
    }

    // From the back, past what is no less than the pivot, gathering the equal at the back.
    void scanDown(SPartition &scan, Index &unseen, const T &pivot) {
        for (; unseen != 0; --unseen) {
            const int order = compare_(at(scan.above), pivot);
            if (order < 0) {
                return;
            }
            if (order == 0) {
                swapAt(scan.above, scan.equal_high);
                --scan.equal_high;
            }
            --scan.above;
        }
    }

    SPartition partition(Index base, Index count, const T &pivot) {
        SPartition scan{.equal_low = base,
                        .below = base,
                        .above = base + count - 1,
                        .equal_high = base + count - 1};
        Index unseen = count;
        while (true) {
            scanUp(scan, unseen, pivot);
            scanDown(scan, unseen, pivot);
            if (unseen == 0) {
                return scan;
            }
            swapAt(scan.below, scan.above);
            ++scan.below;
            if (--unseen == 0) {
                return scan;
            }
            --scan.above;
            --unseen;
        }
    }

    void swapRuns(Index a, Index b, Index count) {
        for (Index i = 0; i < count; ++i) {
            swapAt(a + i, b + i);
        }
    }

    // One pass of the quicksort; true when it leaves a side to sort, which base and count become.
    bool partitionAndSplit(Index &base, Index &count) {
        Index pivot_at = choosePivot(base, count);
        if (pivot_swapped_) {
            swapAt(base, pivot_at);
            pivot_at = base;
        }
        // A copy, as the original's of 4-byte elements, which the scans may move.
        const SPartition scan = partition(base, count, pivot_.emplace(at(pivot_at)));
        const Index end = base + count;
        Index run = std::min(scan.equal_low - base, scan.below - scan.equal_low);
        swapRuns(base, scan.below - run, run);
        run = std::min(scan.equal_high - scan.above, end - 1 - scan.equal_high);
        swapRuns(scan.below, end - run, run);
        const Index lower = scan.below - scan.equal_low;
        const Index upper = scan.equal_high - scan.above;
        if (upper < lower) {
            if (lower <= 1) {
                return false;
            }
            pending_.at(pending_count_++) = {base, lower};
            base = end - upper;
            count = upper;
            return true;
        }
        pending_.at(pending_count_++) = {end - upper, upper};
        count = lower;
        return true;
    }

    void insertionSort(Index base, Index count) {
        const Index end = base + count;
        for (const Index gap : {Index{3}, Index{1}}) {
            for (Index next = base + gap; next < end; next += gap) {
                for (Index index = next; index > base && compareAt(index - gap, index) >= 1;
                     index -= gap) {
                    swapAt(index, index - gap);
                }
            }
        }
    }

    std::span<T> elements_;
    bool pivot_swapped_;
    Compare compare_;
    std::optional<T> pivot_;
    std::array<std::pair<Index, Index>, kMaxPending> pending_{};
    std::size_t pending_count_ = 0;
};

template <typename T, typename Compare>
void watcomQsort(std::span<T> elements, std::size_t original_element_size, Compare compare) {
    CWatcomQsort<T, Compare>(elements, original_element_size, std::move(compare)).sort();
}

} // namespace nocturne::common
