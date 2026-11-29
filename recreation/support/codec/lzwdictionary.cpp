#include "support/codec/lzwdictionary.h"

#include "support/codec/bitbuffer.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::support {

// nocedit 0x0043edd0
CLZWDictionary::CLZWDictionary() = default;

// nocedit 0x0043ee60
// bw1 0x00442ff0
// bw2 0x004342d0
// bw3 0x00440c50
void CLZWDictionary::init(int new_dict_size, int new_num_bits) {
    node_table_.resize(static_cast<std::size_t>(new_dict_size));
    num_bits_ = new_num_bits;
    initTable();
}

// nocedit 0x0043eef0
// bw1 0x00443070
// bw2 0x00434350
// bw3 0x00440cd0
void CLZWDictionary::initTable() {
    entry_count_ = 1 << num_bits_;
    for (int code = 0; code < entry_count_; ++code) {
        node_table_[static_cast<std::size_t>(code)] = {.code = code};
    }
    current_num_bits_ = num_bits_;
}

// nocedit 0x0043ef50
// bw1 0x004430d0
// bw2 0x004343b0
// bw3 0x00440d30
int CLZWDictionary::findCode(int search_code, int start_index) const {
    if (start_index < 0) {
        return search_code;
    }
    int child = node_table_[static_cast<std::size_t>(start_index)].first_child;
    while (child >= 0 && node_table_[static_cast<std::size_t>(child)].code != search_code) {
        child = node_table_[static_cast<std::size_t>(child)].next_sibling;
    }
    return child;
}

// nocedit 0x0043ef90
// bw1 0x00443110
// bw2 0x004343f0
// bw3 0x00440d70
bool CLZWDictionary::addNode(int code, int parent_index) {
    if (static_cast<std::size_t>(entry_count_) >= node_table_.size()) {
        initTable();
        return true;
    }
    if ((entry_count_ & (entry_count_ - 1)) == 0) {
        ++current_num_bits_;
    }
    SNode &parent = node_table_[static_cast<std::size_t>(parent_index)];
    node_table_[static_cast<std::size_t>(entry_count_)] = {
        .code = code, .parent_index = parent_index, .next_sibling = parent.first_child};
    parent.first_child = entry_count_;
    ++entry_count_;
    return false;
}

// nocedit 0x0043f0d0
int CLZWDictionary::readCodeFromBuffer(SBitBuffer &bit_buffer,
                                       std::span<const std::byte> &input) const {
    const int highest = entry_count_ - 1;
    int code = 0;
    int bit = 1 << (current_num_bits_ - 1);
    bool matching = true;
    for (; bit != 0; bit >>= 1) {
        if (matching && (highest & bit) == 0) {
            continue;
        }
        const int sent = extractBitsFromBuffer(bit_buffer, 1, input);
        if (sent < 0) {
            return -1;
        }
        if (sent != 0) {
            code |= bit;
        } else {
            matching = false;
        }
    }
    return code;
}

// nocedit 0x0043f170
// bw1 0x00443290
// bw2 0x00434570
// bw3 0x00440ef0
void CLZWDictionary::writeCodeBits(int code_value, SBitBuffer &bit_buffer,
                                   std::vector<std::byte> &output) const {
    const int highest = entry_count_ - 1;
    bool matching = true;
    for (int bit = 1 << (current_num_bits_ - 1); bit != 0; bit >>= 1) {
        if (matching && (highest & bit) == 0) {
            continue;
        }
        const bool sent = (code_value & bit) != 0;
        writeBitsToBuffer(bit_buffer, 1, sent ? 1 : 0, output);
        matching = matching && sent;
    }
}

// nocedit 0x0043f270
int CLZWDictionary::decodeCodeToBuffer(int code, std::vector<std::uint8_t> &output) const {
    std::size_t length = 0;
    int first = 0;
    for (int link = code; link >= 0;
         link = node_table_[static_cast<std::size_t>(link)].parent_index) {
        first = node_table_[static_cast<std::size_t>(link)].code;
        ++length;
    }
    output.resize(output.size() + length);
    auto end = output.end();
    for (int link = code; link >= 0;
         link = node_table_[static_cast<std::size_t>(link)].parent_index) {
        --end;
        *end = static_cast<std::uint8_t>(node_table_[static_cast<std::size_t>(link)].code);
    }
    return first;
}

} // namespace nocturne::support
