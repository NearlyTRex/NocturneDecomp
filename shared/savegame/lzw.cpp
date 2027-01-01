#include "savegame/lzw.h"

#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace nocturne::savegame {
namespace {

constexpr std::uint32_t kDictionarySize = 0x8000;
constexpr std::uint32_t kSingleValues = 256;
constexpr std::uint32_t kValueBits = 8;

// The dictionary's size and code width, which both sides step through alike.
class CCodeSpace {
public:
    [[nodiscard]] std::uint32_t getHighest() const {
        return size_ - 1;
    }
    [[nodiscard]] std::uint32_t getTopBit() const {
        return 1U << (width_ - 1);
    }
    // The code the next entry takes, or none when full, which starts the dictionary again.
    std::optional<std::uint32_t> add() {
        if (size_ >= kDictionarySize) {
            *this = CCodeSpace();
            return std::nullopt;
        }
        if ((size_ & (size_ - 1)) == 0) {
            ++width_;
        }
        return size_++;
    }

private:
    std::uint32_t size_ = kSingleValues;
    std::uint32_t width_ = kValueBits;
};

// Bits packed into bytes from the lowest up.
class CBitWriter {
public:
    void write(bool bit) {
        if (used_ == 0) {
            bytes_.push_back('\0');
        }
        const unsigned byte = static_cast<unsigned char>(bytes_.back());
        bytes_.back() = static_cast<char>(byte | ((bit ? 1U : 0U) << used_));
        used_ = (used_ + 1) % CHAR_BIT;
    }
    [[nodiscard]] std::string take() {
        return std::move(bytes_);
    }

private:
    std::string bytes_;
    unsigned used_ = 0;
};

class CBitReader {
public:
    explicit CBitReader(std::string_view bytes) : bytes_(bytes) {}

    // None once the bytes are used up.
    std::optional<bool> read() {
        const std::size_t byte = position_ / CHAR_BIT;
        if (byte >= bytes_.size()) {
            return std::nullopt;
        }
        const std::size_t bit = position_++ % CHAR_BIT;
        return ((static_cast<unsigned char>(bytes_[byte]) >> bit) & 1U) != 0;
    }

private:
    std::string_view bytes_;
    std::size_t position_ = 0;
};

// Highest bit first, leaving out the leading bits the highest code has clear.
void writeCode(CBitWriter &bits, const CCodeSpace &space, std::uint32_t code) {
    bool matching = true;
    for (std::uint32_t bit = space.getTopBit(); bit != 0; bit >>= 1U) {
        if (matching && (space.getHighest() & bit) == 0) {
            continue;
        }
        const bool sent = (code & bit) != 0;
        bits.write(sent);
        matching = matching && sent;
    }
}

std::optional<std::uint32_t> readCode(CBitReader &bits, const CCodeSpace &space) {
    std::uint32_t code = 0;
    bool matching = true;
    for (std::uint32_t bit = space.getTopBit(); bit != 0; bit >>= 1U) {
        if (matching && (space.getHighest() & bit) == 0) {
            continue;
        }
        const std::optional<bool> sent = bits.read();
        if (!sent) {
            return std::nullopt;
        }
        if (*sent) {
            code |= bit;
        } else {
            matching = false;
        }
    }
    return code;
}

} // namespace

// Writing a code adds the entry before it: the code written last and the value that ended it.
std::string compress(std::string_view text) {
    CBitWriter bits;
    CCodeSpace space;
    // The entries past the single values, by the code they extend and the value they add.
    std::unordered_map<std::uint32_t, std::uint32_t> entries;
    const auto key = [](std::uint32_t code, std::uint32_t value) {
        return (code * kSingleValues) + value;
    };
    std::optional<std::uint32_t> previous;
    std::optional<std::uint32_t> current;
    std::uint32_t current_first = 0;
    for (const char character : text) {
        const std::uint32_t value = static_cast<unsigned char>(character);
        if (!current) {
            current = value;
            current_first = value;
            continue;
        }
        if (const auto found = entries.find(key(*current, value)); found != entries.end()) {
            current = found->second;
            continue;
        }
        writeCode(bits, space, *current);
        std::optional<std::uint32_t> written = current;
        if (previous) {
            if (const std::optional<std::uint32_t> added = space.add()) {
                entries[key(*previous, current_first)] = *added;
            } else {
                entries.clear();
                written.reset();
            }
        }
        previous = written;
        current = value;
        current_first = value;
    }
    if (current) {
        writeCode(bits, space, *current);
    }
    return bits.take();
}

// An entry is a piece of the text already out: the code before it and the value after that.
std::string decompress(std::string_view stream, std::string::size_type most) {
    struct SPiece {
        std::size_t start = 0;
        std::size_t length = 0;
    };
    CBitReader bits(stream);
    CCodeSpace space;
    std::vector<SPiece> entries;
    std::optional<SPiece> previous;
    std::string text;
    while (text.size() < most) {
        const std::optional<std::uint32_t> code = readCode(bits, space);
        if (!code) {
            break;
        }
        SPiece piece{text.size(), 1};
        if (*code < kSingleValues) {
            text.push_back(static_cast<char>(*code));
        } else {
            const SPiece entry = entries[*code - kSingleValues];
            piece.length = entry.length;
            for (std::size_t index = 0; index < entry.length; ++index) {
                text.push_back(text[entry.start + index]);
            }
        }
        if (previous && !space.add()) {
            entries.clear();
            previous.reset();
            continue;
        }
        if (previous) {
            entries.push_back({previous->start, previous->length + 1});
        }
        previous = piece;
    }
    text.resize(std::min(text.size(), most));
    return text;
}

} // namespace nocturne::savegame
