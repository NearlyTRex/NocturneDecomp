#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::savegame {

// A save's text a line at a time, without the CR LF or LF that ends each. It views the text it was
// made from. Taking past the end throws CSaveError.
class CTextLines {
public:
    explicit CTextLines(std::string_view text);

    [[nodiscard]] bool isAtEnd() const;
    // The next line, or nothing at the end.
    [[nodiscard]] std::string_view peek() const;
    std::string_view take();
    // This many lines.
    std::vector<std::string> takeMany(std::size_t count);
    // Throws CSaveError with the problem and the line taken last.
    [[noreturn]] void fail(const std::string &problem) const;

private:
    std::vector<std::string_view> lines_;
    std::size_t position_ = 0;
};

} // namespace nocturne::savegame
