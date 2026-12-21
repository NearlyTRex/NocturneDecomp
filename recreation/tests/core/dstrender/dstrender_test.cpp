#include "core/dstrender/dstrender.h"
#include "engine/screendevice.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CoreDstrenderFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&renderDepth16BitConditional),
                                 void (*)(engine::SSoftwareEdge *, engine::SSoftwareEdge *, int)>);
    static_assert(std::is_same_v<decltype(&renderZBufferFill16xUnrolled),
                                 void (*)(engine::SSoftwareEdge *, engine::SSoftwareEdge *, int)>);
    static_assert(std::is_same_v<decltype(&renderPerspectiveCorrectTextured16xCached),
                                 void (*)(engine::SSoftwareEdge *, engine::SSoftwareEdge *, int)>);
    static_assert(std::is_same_v<decltype(&renderTexturedDecalMMXScanline),
                                 void (*)(engine::SSoftwareEdge *, engine::SSoftwareEdge *, int)>);
    static_assert(std::is_same_v<decltype(&memcpyMMX), void (*)(void *, void *, int)>);
}

// A pixel alone is lit and fogged as a row's first pixel is, without the row's dither: a row's
// first pixel on an even row, whose dither is none.
TEST(CoreDstrenderFunctions, APixelAloneIsBlendedAsARowsFirstWithoutTheDither) {
    std::array<std::uint32_t, 256> palette{};
    for (std::size_t level = 0; level < palette.size(); ++level) {
        palette.at(level) = static_cast<std::uint32_t>(level * 0x01010101U);
    }
    const SLightmapLook look{.palette = palette, .fog_color = 0x405060};
    const std::array<std::uint32_t, 2> backdrop{0x80c0ff, 0};
    for (const std::uint8_t light : {std::uint8_t{0}, std::uint8_t{90}, std::uint8_t{255}}) {
        for (const std::uint8_t fog : {std::uint8_t{0}, std::uint8_t{70}, std::uint8_t{250}}) {
            const std::array<std::uint8_t, 2> lights{light, 0};
            const std::array<std::uint8_t, 2> fogs{fog, 0};
            std::array<std::uint32_t, 2> row{};
            blendLightRow32Even(row, backdrop, lights, fogs, look);
            EXPECT_EQ(blendLightPixel32(backdrop[0], light, fog, look), row[0]);
            const engine::SColorMasks masks{.red_mask32 = 0xf80000,
                                            .green_mask32 = 0xfc00,
                                            .blue_mask32 = 0xf8,
                                            .blue_bit_shift = 3,
                                            .total_dither_shift = 8,
                                            .green_blue_dither_shift = 5};
            std::array<std::uint16_t, 2> row16{};
            blendLightRow16Even(row16, backdrop, lights, fogs, look, masks);
            EXPECT_EQ(blendLightPixel16(backdrop[0], light, fog, look, masks), row16[0]);
        }
    }
}

} // namespace
} // namespace nocturne::core
