#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::support {

// Bits taken from bytes lowest first: those of the last byte not taken yet.
struct SBitBuffer {
    std::uint32_t accumulated_bits = 0;
    int bits_available = 0;
};

void resetBitBuffer(SBitBuffer &bit_buffer);
// The next bit_count bits, at most 32, the first taken lowest: the kept ones, then the input's
// bytes, which it steps past. -1 when the input runs out first, the bits it took kept for the
// next call.
int extractBitsFromBuffer(SBitBuffer &bit_buffer, int bit_count, std::span<const std::byte> &input);
// Adds the low bit_count bits of bits, at most 24, after those kept, appending each whole byte.
void writeBitsToBuffer(SBitBuffer &bit_buffer, int bit_count, std::uint32_t bits,
                       std::vector<std::byte> &output);
// Appends the bits kept, the last byte's rest zero.
void flushBitBuffer(SBitBuffer &bit_buffer, std::vector<std::byte> &output);

} // namespace nocturne::support
