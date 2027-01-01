#include "core/dstrender/dstrender.h"
#include "engine/screendevice.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <random>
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

// One channel as the original's MMX worked it: the backdrop times the light in a signed 16-bit
// word, weighed against the fog by the products' high halves.
std::uint32_t blendChannel(unsigned backdrop, unsigned light_color, unsigned fog_color,
                           unsigned level, int dither) {
    const int weight = static_cast<int>(std::min(level, 255U) * 64);
    const int lit = static_cast<std::int16_t>(backdrop * light_color);
    const int sum = ((lit * (0x3fc0 - weight)) >> 16) +
                    ((static_cast<int>(fog_color * 64) * weight) >> 16) + dither;
    return std::min(static_cast<std::uint32_t>(static_cast<std::uint16_t>(sum)) / 16, 255U);
}

std::uint32_t blendWhole(std::uint32_t backdrop, std::uint32_t light_color, std::uint32_t fog_color,
                         unsigned level, int dither) {
    std::uint32_t pixel = 0;
    for (unsigned shift = 0; shift < 32; shift += 8) {
        pixel |= blendChannel((backdrop >> shift) & 255U, (light_color >> shift) & 255U,
                              (fog_color >> shift) & 255U, level, dither)
                 << shift;
    }
    return pixel;
}

// A row of noise, its length no whole number of the runs it is blended in, on any light, fog and
// colours.
TEST(CoreDstrenderFunctions, ARowsPixelsAreEachBlendedByTheirOwnLightAndFog) {
    constexpr std::size_t kPixels = 42;
    std::minstd_rand noise(1);
    std::array<std::uint32_t, 256> palette{};
    std::array<std::uint32_t, kPixels> backdrop{};
    std::array<std::uint8_t, kPixels> light{};
    std::array<std::uint8_t, kPixels> below{};
    std::array<std::uint8_t, kPixels> fog{};
    const auto random = [&noise] { return static_cast<std::uint32_t>(noise() * 3U); };
    const auto random_byte = [&noise] { return static_cast<std::uint8_t>(noise() >> 8U); };
    std::ranges::generate(palette, random);
    std::ranges::generate(backdrop, random);
    std::ranges::generate(light, random_byte);
    std::ranges::generate(below, random_byte);
    std::ranges::generate(fog, random_byte);
    const SLightmapLook look{.palette = palette, .fog_color = 0x4080c0};
    std::array<std::uint32_t, kPixels> even{};
    std::array<std::uint32_t, kPixels> odd{};
    std::array<std::uint32_t, kPixels> half_even{};
    std::array<std::uint32_t, kPixels> half_odd{};
    blendLightRow32Even(even, backdrop, light, fog, look);
    blendLightRow32Odd(odd, backdrop, light, fog, look);
    blendHalfLightRow32Even(half_even, backdrop, light, fog, look);
    blendHalfLightRow32Odd(half_odd, backdrop, light, below, fog, look);
    const auto mean = [](std::uint32_t first, std::uint32_t second) {
        std::uint32_t color = 0;
        for (unsigned shift = 0; shift < 32; shift += 8) {
            color |= ((((first >> shift) & 255U) + ((second >> shift) & 255U)) / 2) << shift;
        }
        return color;
    };
    for (std::size_t x = 0; x < kPixels; ++x) {
        const int dither = x % 2 == 0 ? 0 : 8;
        const auto blend = [&](std::uint32_t color, unsigned level, int offset) {
            return blendWhole(backdrop.at(x), color, look.fog_color, level, dither + offset);
        };
        const unsigned own = light.at(x);
        const unsigned own_level = fog.at(x) + (own / 2);
        EXPECT_EQ(even.at(x), blend(palette.at(own), own_level, 0)) << x;
        EXPECT_EQ(odd.at(x), blend(palette.at(own), own_level, 4)) << x;
        const std::size_t pair = x / 2;
        const auto shared = [&](unsigned here, unsigned next, int offset) {
            const std::uint32_t color =
                x % 2 == 0 ? palette.at(here) : mean(palette.at(here), palette.at(next));
            return blend(color, fog.at(pair) + (next / 2), offset);
        };
        EXPECT_EQ(half_even.at(x), shared(light.at(pair), light.at(pair + 1), 0)) << x;
        EXPECT_EQ(half_odd.at(x), shared((light.at(pair) + below.at(pair)) / 2U,
                                         (light.at(pair + 1) + below.at(pair + 1)) / 2U, 4))
            << x;
    }
}

} // namespace
} // namespace nocturne::core
