#include "support/codec/lzwcompress.h"

#include "support/codec/bitbuffer.h"

#include <cstddef>
#include <span>
#include <vector>

namespace nocturne::support {

// dropped: CCodec::ctor, which only set the base's vtable; the class has no CCodec base, and the
//   language would run a base's constructor by itself
// nocedit 0x0043f2d0
// bw1 0x00443490
// bw2 0x00434770
// bw3 0x004410f0
CLZWCompress::CLZWCompress(int buffer_size, int num_bits)
    : buffer_size_(buffer_size), num_bits_(num_bits), char_mask_((1 << num_bits) - 1) {}

// nocedit 0x0043f320
// bw1 0x004434e0
// bw2 0x004347c0
// bw3 0x00441140
void CLZWCompress::init() {
    dictionary_.init(buffer_size_, num_bits_);
    resetBitBuffer(bit_state_);
    current_code_ = -1;
    prev_code_ = -1;
}

// A value that ends the string matched writes it, and the dictionary gains the one written before
// with the value that ended that; a full one starts again, and gains nothing at the next write.
// nocedit 0x0043f360
// bw1 0x00443530
// bw2 0x00434810
// bw3 0x00441190
void CLZWCompress::processBuffer(std::span<const std::byte> input, std::vector<std::byte> &output) {
    for (const std::byte value : input) {
        const int search_code = char_mask_ & std::to_integer<int>(value);
        const int found = dictionary_.findCode(search_code, current_code_);
        if (found >= 0) {
            current_code_ = found;
            continue;
        }
        dictionary_.writeCodeBits(current_code_, bit_state_, output);
        if (prev_code_ >= 0 && dictionary_.addNode(prev_char_code_, prev_code_)) {
            prev_code_ = -1;
        } else {
            prev_code_ = current_code_;
        }
        current_code_ = search_code;
        prev_char_code_ = search_code;
    }
}

// nocedit 0x0043f440
// bw1 0x00443630
// bw2 0x00434910
// bw3 0x00441290
void CLZWCompress::finalize(std::vector<std::byte> &output) {
    if (current_code_ >= 0) {
        dictionary_.writeCodeBits(current_code_, bit_state_, output);
        current_code_ = -1;
    }
    flushBitBuffer(bit_state_, output);
}

} // namespace nocturne::support
