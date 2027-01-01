#include "core/dstrender/dstrender.h"

#include "engine/special/pixel16.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>

namespace nocturne::core {
namespace {

// The fog's weight at a level, all fog at kFullFog: the original's table g_LightmapData, a level
// to an entry, 255 and up all fog.
constexpr int kFullFog = 0x3fc0;
constexpr unsigned kTopFogLevel = 255;
constexpr int kFogWeightStep = 0x40;
// The fog's colour is weighed at 10 bits, and each channel's sum kept to 12 before rounding.
constexpr unsigned kFogColorShift = 6;
constexpr unsigned kRoundingShift = 4;
constexpr std::uint32_t kChannel = 0xff;
constexpr unsigned kChannelBits = 8;
constexpr unsigned kPixelBits = 32;
// Each pair's two dither offsets, by the screen row's evenness, in 16ths of a level.
struct SDither {
    int first = 0;
    int second = 0;
};
constexpr SDither kEvenRows{.first = 0, .second = 8};
constexpr SDither kOddRows{.first = 4, .second = 12};
constexpr SDither kEvenRows16{.first = 0, .second = 0x40};
constexpr SDither kOddRows16{.first = 0x20, .second = 0x60};

[[nodiscard]] int getFogWeight(unsigned level) {
    return static_cast<int>(std::min(level, kTopFogLevel)) * kFogWeightStep;
}

// The high half of the signed product, as MMX's PMULHW takes it.
[[nodiscard]] int multiplyHigh(int first, int second) {
    return (int{static_cast<std::int16_t>(first)} * int{static_cast<std::int16_t>(second)}) >> 16;
}

[[nodiscard]] std::uint32_t getChannel(std::uint32_t pixel, unsigned shift) {
    return (pixel >> shift) & kChannel;
}

// The backdrop pixel times the light's colour, toward the fog's colour by the weight. The
// product's low 16 bits are taken as signed, as MMX's PMULLW leaves them.
[[nodiscard]] std::uint32_t blendPixel(std::uint32_t backdrop, std::uint32_t light_color,
                                       int weight, std::uint32_t fog_color, int dither) {
    std::uint32_t pixel = 0;
    for (unsigned shift = 0; shift < kPixelBits; shift += kChannelBits) {
        const auto lit =
            static_cast<int>(getChannel(backdrop, shift) * getChannel(light_color, shift));
        const auto fog = static_cast<int>(getChannel(fog_color, shift) << kFogColorShift);
        const auto sum = static_cast<std::uint16_t>(multiplyHigh(lit, weight ^ kFullFog) +
                                                    multiplyHigh(fog, weight) + dither);
        pixel |= std::min<std::uint32_t>(sum >> kRoundingShift, kChannel) << shift;
    }
    return pixel;
}

// Each channel's mean, rounded down: the bits both have, and half of those only one has.
[[nodiscard]] std::uint32_t averageColors(std::uint32_t first, std::uint32_t second) {
    constexpr std::uint32_t kAllButLowBits = 0xfefefefe;
    return (first & second) + (((first ^ second) & kAllButLowBits) >> 1U);
}

// The rows are blended a run at a time, each run's channels in flat loops of a fixed length the
// compiler makes vector code of, as the original's MMX was.
constexpr std::size_t kRunPixels = 16;
constexpr std::size_t kPixelChannels = 4;
constexpr std::size_t kRunChannels = kRunPixels * kPixelChannels;
using SRunPixels = std::array<std::uint32_t, kRunPixels>;
using SRunBytes = std::array<std::uint8_t, kRunChannels>;
using SRunWords = std::array<std::int16_t, kRunChannels>;

// What each pixel of a run is lit by, and its fog's weight.
struct SRunLight {
    SRunPixels colors{};
    std::array<std::int16_t, kRunPixels> weights{};
};

// The fog's colour and the dither, the same for every run of a row.
struct SRunLook {
    SRunWords fog{};
    SRunWords dither{};
};

[[nodiscard]] SRunLook getRunLook(std::uint32_t fog_color, SDither dither) {
    SRunLook look;
    for (std::size_t at = 0; at < kRunChannels; ++at) {
        const auto shift = static_cast<unsigned>(at % kPixelChannels) * kChannelBits;
        const bool first = (at / kPixelChannels) % 2 == 0;
        look.fog[at] = static_cast<std::int16_t>(getChannel(fog_color, shift) << kFogColorShift);
        look.dither[at] = static_cast<std::int16_t>(first ? dither.first : dither.second);
    }
    return look;
}

// blendPixel for each pixel of the run.
[[nodiscard]] SRunPixels blendRun(const SRunPixels &backdrop, const SRunLight &light,
                                  const SRunLook &look) {
    const auto pixels = std::bit_cast<SRunBytes>(backdrop);
    const auto colors = std::bit_cast<SRunBytes>(light.colors);
    SRunWords weights;
    for (std::size_t at = 0; at < kRunChannels; ++at) {
        weights[at] = light.weights[at / kPixelChannels];
    }
    SRunBytes blended;
    for (std::size_t at = 0; at < kRunChannels; ++at) {
        const auto sum = static_cast<std::uint16_t>(
            multiplyHigh(pixels[at] * colors[at], weights[at] ^ kFullFog) +
            multiplyHigh(look.fog[at], weights[at]) + look.dither[at]);
        blended[at] =
            static_cast<std::uint8_t>(std::min<std::uint32_t>(sum >> kRoundingShift, kChannel));
    }
    return std::bit_cast<SRunPixels>(blended);
}

// Each pixel with its own light and fog.
class CPerPixelLight {
public:
    CPerPixelLight(std::span<const std::uint8_t> light, std::span<const std::uint8_t> fog,
                   std::span<const std::uint32_t, 256> palette)
        : light_(light), fog_(fog), palette_(palette) {}

    [[nodiscard]] SRunLight getRun(std::size_t pixel, std::size_t count) const {
        SRunLight run;
        for (std::size_t at = 0; at < count; ++at) {
            const unsigned level = light_[pixel + at];
            run.colors[at] = palette_[level];
            run.weights[at] =
                static_cast<std::int16_t>(getFogWeight(fog_[pixel + at] + (level >> 1U)));
        }
        return run;
    }

private:
    std::span<const std::uint8_t> light_;
    std::span<const std::uint8_t> fog_;
    std::span<const std::uint32_t, 256> palette_;
};

// Each pair, the display's pixel, from its light and the next's, the light the mean of the row's
// and the row's below when there is one below; the fog takes half the next's.
class CSharedLight {
public:
    CSharedLight(std::span<const std::uint8_t> light, std::span<const std::uint8_t> light_below,
                 std::span<const std::uint8_t> fog, std::span<const std::uint32_t, 256> palette)
        : light_(light), light_below_(light_below), fog_(fog), palette_(palette) {}

    [[nodiscard]] SRunLight getRun(std::size_t pixel, std::size_t count) const {
        SRunLight run;
        std::size_t pair = pixel / 2;
        std::uint32_t color = palette_[getLevel(pair)];
        for (std::size_t at = 0; at < count; at += 2) {
            const unsigned next = getLevel(pair + 1);
            const std::uint32_t next_color = palette_[next];
            const auto weight = static_cast<std::int16_t>(getFogWeight(fog_[pair] + (next >> 1U)));
            run.colors[at] = color;
            run.colors[at + 1] = averageColors(color, next_color);
            run.weights[at] = weight;
            run.weights[at + 1] = weight;
            color = next_color;
            ++pair;
        }
        return run;
    }

private:
    [[nodiscard]] unsigned getLevel(std::size_t at) const {
        return light_below_.empty() ? light_[at] : (light_[at] + light_below_[at]) >> 1U;
    }

    std::span<const std::uint8_t> light_;
    std::span<const std::uint8_t> light_below_;
    std::span<const std::uint8_t> fog_;
    std::span<const std::uint32_t, 256> palette_;
};

// Each run of the row blended, then its pixels stored as `pack` makes them.
template <typename TPixel, typename TLight, typename TPack>
void blendRow(std::span<TPixel> output, std::span<const std::uint32_t> backdrop,
              const TLight &light, const SRunLook &look, TPack pack) {
    for (std::size_t pixel = 0; pixel < output.size(); pixel += kRunPixels) {
        const std::size_t count = std::min(kRunPixels, output.size() - pixel);
        SRunPixels run{};
        std::ranges::copy(backdrop.subspan(pixel, count), run.begin());
        run = blendRun(run, light.getRun(pixel, count), look);
        std::ranges::transform(std::span(run).first(count), output.subspan(pixel).begin(), pack);
    }
}

template <typename TLight>
void blendRow32(std::span<std::uint32_t> output, std::span<const std::uint32_t> backdrop,
                const TLight &light, std::uint32_t fog_color, SDither dither) {
    blendRow(output, backdrop, light, getRunLook(fog_color, dither), std::identity{});
}

template <typename TLight>
void blendRow16(std::span<std::uint16_t> output, std::span<const std::uint32_t> backdrop,
                const TLight &light, std::uint32_t fog_color, SDither dither,
                const engine::SColorMasks &masks) {
    blendRow(output, backdrop, light, getRunLook(fog_color, dither),
             [&masks](std::uint32_t pixel) { return engine::packPixel16(pixel, masks); });
}

// The display rows the blur reads, 320 wide.
constexpr std::size_t kBlurStride = 320;
// Each neighbour's weight: the centre's 4, an edge's 2, a corner's 1, 16 in all.
constexpr std::array<std::array<unsigned, 3>, 3> kBlurWeights{{{1, 2, 1}, {2, 4, 2}, {1, 2, 1}}};
constexpr unsigned kBlurShift = 4;
// The weights are halved and each byte raised 7 bits for MMX's signed multiply, the sum of the
// two high halves then lowered 6.
constexpr int kFullAlpha = 0xffff;
constexpr int kAlphaByteShift = 7;
constexpr int kAlphaSumShift = 6;
constexpr int kTopLevel = 0xff;

} // namespace

// nocedit 0x004926e1
void blendLightRow32Even(std::span<std::uint32_t> output, std::span<const std::uint32_t> backdrop,
                         std::span<const std::uint8_t> light, std::span<const std::uint8_t> fog,
                         const SLightmapLook &look) {
    blendRow32(output, backdrop, CPerPixelLight(light, fog, look.palette), look.fog_color,
               kEvenRows);
}

// nocedit 0x00492bd5
void blendLightRow32Odd(std::span<std::uint32_t> output, std::span<const std::uint32_t> backdrop,
                        std::span<const std::uint8_t> light, std::span<const std::uint8_t> fog,
                        const SLightmapLook &look) {
    blendRow32(output, backdrop, CPerPixelLight(light, fog, look.palette), look.fog_color,
               kOddRows);
}

// nocedit 0x004917bc
void blendHalfLightRow32Even(std::span<std::uint32_t> output,
                             std::span<const std::uint32_t> backdrop,
                             std::span<const std::uint8_t> light, std::span<const std::uint8_t> fog,
                             const SLightmapLook &look) {
    blendRow32(output, backdrop, CSharedLight(light, {}, fog, look.palette), look.fog_color,
               kEvenRows);
}

// nocedit 0x00491c9a
void blendHalfLightRow32Odd(std::span<std::uint32_t> output,
                            std::span<const std::uint32_t> backdrop,
                            std::span<const std::uint8_t> light,
                            std::span<const std::uint8_t> light_below,
                            std::span<const std::uint8_t> fog, const SLightmapLook &look) {
    blendRow32(output, backdrop, CSharedLight(light, light_below, fog, look.palette),
               look.fog_color, kOddRows);
}

// nocedit 0x00493860
void blendLightRow16Even(std::span<std::uint16_t> output, std::span<const std::uint32_t> backdrop,
                         std::span<const std::uint8_t> light, std::span<const std::uint8_t> fog,
                         const SLightmapLook &look, const engine::SColorMasks &masks) {
    blendRow16(output, backdrop, CPerPixelLight(light, fog, look.palette), look.fog_color,
               kEvenRows, masks);
}

// nocedit 0x00493dc4
void blendLightRow16Odd(std::span<std::uint16_t> output, std::span<const std::uint32_t> backdrop,
                        std::span<const std::uint8_t> light, std::span<const std::uint8_t> fog,
                        const SLightmapLook &look, const engine::SColorMasks &masks) {
    blendRow16(output, backdrop, CPerPixelLight(light, fog, look.palette), look.fog_color, kOddRows,
               masks);
}

// nocedit 0x00492f03
void blendHalfLightRow16Even(std::span<std::uint16_t> output,
                             std::span<const std::uint32_t> backdrop,
                             std::span<const std::uint8_t> light, std::span<const std::uint8_t> fog,
                             const SLightmapLook &look, const engine::SColorMasks &masks) {
    blendRow16(output, backdrop, CSharedLight(light, {}, fog, look.palette), look.fog_color,
               kEvenRows16, masks);
}

// nocedit 0x00493450
void blendHalfLightRow16Odd(std::span<std::uint16_t> output,
                            std::span<const std::uint32_t> backdrop,
                            std::span<const std::uint8_t> light,
                            std::span<const std::uint8_t> light_below,
                            std::span<const std::uint8_t> fog, const SLightmapLook &look,
                            const engine::SColorMasks &masks) {
    blendRow16(output, backdrop, CSharedLight(light, light_below, fog, look.palette),
               look.fog_color, kOddRows16, masks);
}

// nocedit 0x00491f90
std::uint32_t blendLightPixel32(std::uint32_t backdrop, std::uint8_t light, std::uint8_t fog,
                                const SLightmapLook &look) {
    return blendPixel(backdrop, look.palette[light], getFogWeight(fog + (light >> 1U)),
                      look.fog_color, 0);
}

// nocedit 0x004937b6
std::uint16_t blendLightPixel16(std::uint32_t backdrop, std::uint8_t light, std::uint8_t fog,
                                const SLightmapLook &look, const engine::SColorMasks &masks) {
    return engine::packPixel16(blendLightPixel32(backdrop, light, fog, look), masks);
}

// The original also blurred the row's first and last pixels, reading one before the buffer and
// one after it; the caller clears both.
// nocedit 0x00492042
void blurLightRow(std::span<std::uint8_t> output, std::span<const std::uint8_t> rows,
                  std::size_t row, std::size_t count) {
    for (std::size_t x = 1; x + 1 < count; ++x) {
        unsigned sum = 0;
        for (std::size_t dy = 0; dy < kBlurWeights.size(); ++dy) {
            for (std::size_t dx = 0; dx < kBlurWeights[dy].size(); ++dx) {
                sum += kBlurWeights[dy][dx] * rows[((row + dy - 1) * kBlurStride) + x + dx - 1];
            }
        }
        output[x] = static_cast<std::uint8_t>(sum >> kBlurShift);
    }
}

// nocedit 0x00492e8a
void mixBytes(std::span<std::uint8_t> output, std::span<const std::uint8_t> first,
              std::span<const std::uint8_t> second, int alpha) {
    const int second_weight = alpha >> 1;
    const int first_weight = (kFullAlpha - alpha) >> 1;
    for (std::size_t at = 0; at < output.size(); ++at) {
        const int sum = multiplyHigh(first[at] << kAlphaByteShift, first_weight) +
                        multiplyHigh(second[at] << kAlphaByteShift, second_weight);
        output[at] = static_cast<std::uint8_t>(std::min(sum >> kAlphaSumShift, kTopLevel));
    }
}

} // namespace nocturne::core
