#include "engine/alphabit/smoothrows.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <utility>

namespace nocturne::engine {
namespace {

constexpr float kHalfPixel = 0.5F;
constexpr float kMaxLevel = 255.0F;
constexpr float kHalfLevel = 0.5F;
constexpr int kTopLevel = 0xff;
constexpr std::uint32_t kColorMask = 0xffffff;
constexpr std::size_t kOpacity = 3;

// A mix's four channels as whole levels, and as a pixel's bytes.
using Levels [[gnu::vector_size(16)]] = std::int32_t;
using Bytes [[gnu::vector_size(4)]] = std::uint8_t;

} // namespace

// A pixel's centre is where it is measured from; past the image's outer centres the edge holds.
SScaleSpan getScaleSpan(int screen_offset, int screen_length, int image_length) {
    const float position = ((static_cast<float>(screen_offset) + kHalfPixel) *
                            static_cast<float>(image_length) / static_cast<float>(screen_length)) -
                           kHalfPixel;
    const int first = std::clamp(static_cast<int>(std::floor(position)), 0, image_length - 1);
    return {.nearest =
                std::clamp(screen_offset * image_length / screen_length, 0, image_length - 1),
            .first = first,
            .second = std::min(first + 1, image_length - 1),
            .share = std::clamp(position - static_cast<float>(first), 0.0F, 1.0F)};
}

CSmoothRows::CSmoothRows(const SIndexedImage &image, std::span<const SScaleSpan> columns)
    : image_(image), columns_(columns), pixels_(static_cast<std::size_t>(image.width)),
      upper_{.mixes = std::vector<SMix>(columns.size())},
      lower_{.mixes = std::vector<SMix>(columns.size())} {}

bool CSmoothRows::mixRow(const SScaleSpan &row, std::span<std::uint32_t> colors,
                         std::span<std::uint8_t> opacity) {
    // A step down the image makes the lower row the upper one.
    if (lower_.row == row.first) {
        std::swap(upper_, lower_);
    }
    mixColumns(upper_, row.first);
    mixColumns(lower_, row.second);
    if (upper_.clear && lower_.clear) {
        return false;
    }
    for (std::size_t i = 0; i < columns_.size(); ++i) {
        const SMix mix = (upper_.mixes[i] * (1.0F - row.share)) + (lower_.mixes[i] * row.share);
        colors[i] = 0;
        opacity[i] = 0;
        if (mix[kOpacity] <= 0.0F) {
            continue;
        }
        const float unweighted = 1.0F / mix[kOpacity];
        // To the nearest whole level; none is negative.
        const Levels levels = __builtin_elementwise_min(
            __builtin_convertvector(
                (mix * SMix{unweighted, unweighted, unweighted, kMaxLevel}) + kHalfLevel, Levels),
            Levels{kTopLevel, kTopLevel, kTopLevel, kTopLevel});
        colors[i] =
            std::bit_cast<std::uint32_t>(__builtin_convertvector(levels, Bytes)) & kColorMask;
        opacity[i] = static_cast<std::uint8_t>(levels[kOpacity]);
    }
    return true;
}

void CSmoothRows::mixColumns(SMixedRow &mixed, int row) {
    if (mixed.row == row) {
        return;
    }
    mixed.row = row;
    const std::size_t start = static_cast<std::size_t>(row) * pixels_.size();
    const std::span<const std::uint8_t> opacity = image_.opacity.subspan(start, pixels_.size());
    const std::span<const std::uint8_t> indices = image_.indices.subspan(start, pixels_.size());
    mixed.clear = std::ranges::all_of(opacity, [](std::uint8_t level) { return level == 0; });
    if (mixed.clear) {
        std::ranges::fill(mixed.mixes, SMix{});
        return;
    }
    for (std::size_t x = 0; x < pixels_.size(); ++x) {
        const auto color = std::bit_cast<Bytes>(image_.palette[indices[x]]);
        const float share = static_cast<float>(opacity[x]) / kMaxLevel;
        pixels_[x] = __builtin_convertvector(color, SMix) * share;
        pixels_[x][kOpacity] = share;
    }
    for (std::size_t i = 0; i < columns_.size(); ++i) {
        const SScaleSpan &column = columns_[i];
        mixed.mixes[i] = (pixels_[static_cast<std::size_t>(column.first)] * (1.0F - column.share)) +
                         (pixels_[static_cast<std::size_t>(column.second)] * column.share);
    }
}

} // namespace nocturne::engine
