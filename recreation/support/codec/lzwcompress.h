#pragma once

#include "support/codec/bitbuffer.h"
#include "support/codec/lzwdictionary.h"

#include <cstddef>
#include <span>
#include <vector>

namespace nocturne::support {

// Turns values into the LZW stream CLZWDecompress reads, a buffer at a time. As with the
// decompressor, only buffers are encoded, without the codec base.
class CLZWCompress {
public:
    // The dictionary's size, and how many bits each value takes.
    CLZWCompress(int buffer_size, int num_bits);

    // Ready for a new stream.
    void init();
    // Appends the codes of the values, all but the string still being matched.
    void processBuffer(std::span<const std::byte> input, std::vector<std::byte> &output);
    // Appends the string still being matched, and the last part byte.
    void finalize(std::vector<std::byte> &output);

private:
    CLZWDictionary dictionary_;
    SBitBuffer bit_state_;
    int buffer_size_ = 0;
    int num_bits_ = 0;
    // The bits of a value kept.
    int char_mask_ = 0;
    // The string being matched, and the one written before it with the value that ended it, which
    // the dictionary gains at the next write.
    int current_code_ = -1;
    int prev_code_ = -1;
    int prev_char_code_ = 0;
};

} // namespace nocturne::support
