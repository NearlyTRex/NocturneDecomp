#include "savegame/textlines.h"

#include "savegame/saveerror.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::savegame {
namespace {

constexpr const char *kTooShort = "the save ends too soon";

} // namespace

CTextLines::CTextLines(std::string_view text) {
    while (!text.empty()) {
        const std::size_t length = std::min(text.find('\n'), text.size());
        std::string_view line = text.substr(0, length);
        if (!line.empty() && line.back() == '\r') {
            line.remove_suffix(1);
        }
        lines_.push_back(line);
        text.remove_prefix(std::min(length + 1, text.size()));
    }
}

bool CTextLines::isAtEnd() const {
    return position_ >= lines_.size();
}

std::string_view CTextLines::peek() const {
    return isAtEnd() ? std::string_view() : lines_[position_];
}

std::string_view CTextLines::take() {
    if (isAtEnd()) {
        fail(kTooShort);
    }
    return lines_[position_++];
}

std::vector<std::string> CTextLines::takeMany(std::size_t count) {
    if (count > lines_.size() - position_) {
        fail(kTooShort);
    }
    const auto first = lines_.begin() + static_cast<std::ptrdiff_t>(position_);
    position_ += count;
    return {first, first + static_cast<std::ptrdiff_t>(count)};
}

void CTextLines::fail(const std::string &problem) const {
    throw CSaveError("line " + std::to_string(position_) + ": " + problem);
}

} // namespace nocturne::savegame
