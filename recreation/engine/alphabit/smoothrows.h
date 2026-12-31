#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::engine {

// The image pixels a screen column or row reads: the nearest, and the two a smooth mix takes,
// with the second's share.
struct SScaleSpan {
    int nearest = 0;
    int first = 0;
    int second = 0;
    float share = 0.0F;
};

[[nodiscard]] SScaleSpan getScaleSpan(int screen_offset, int screen_length, int image_length);

// An indexed image's palette indices and opacities, a row at a time.
struct SIndexedImage {
    std::span<const std::uint8_t> indices;
    std::span<const std::uint8_t> opacity;
    std::span<const std::uint32_t, 256> palette;
    int width = 0;
};

// An image enlarged a screen row at a time, each pixel mixed from the four around it. An image
// row is mixed across once however many screen rows read it.
class CSmoothRows {
public:
    CSmoothRows(const SIndexedImage &image, std::span<const SScaleSpan> columns);

    // One screen row's colours and opacities, a pixel to each column; false when the image is
    // wholly clear there, which leaves them as they were.
    [[nodiscard]] bool mixRow(const SScaleSpan &row, std::span<std::uint32_t> colors,
                              std::span<std::uint8_t> opacity);

private:
    // Red, green and blue weighted by opacity, so a clear pixel lends none of its colour; then
    // the opacity, 0 to 1. The compiler's own vector type, so the four are worked together.
    using SMix [[gnu::vector_size(16)]] = float;
    struct SMixedRow {
        int row = -1;
        bool clear = true;
        std::vector<SMix> mixes;
    };

    void mixColumns(SMixedRow &mixed, int row);

    SIndexedImage image_;
    std::span<const SScaleSpan> columns_;
    std::vector<SMix> pixels_;
    SMixedRow upper_;
    SMixedRow lower_;
};

} // namespace nocturne::engine
