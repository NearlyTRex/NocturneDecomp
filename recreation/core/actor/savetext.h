#pragma once

#include <string>
#include <string_view>

namespace nocturne::core {

// The text a save is written into, its lines indented a tab a level as actors and their fields
// nest, which the original kept in actor.cpp's prefix.
class CSaveText {
public:
    // A level in or out; never out past none.
    void indent(int levels);
    // The tabs a line starts with at this level.
    [[nodiscard]] std::string_view getPrefix() const;
    void write(std::string_view text);
    [[nodiscard]] const std::string &getText() const;

private:
    std::string text_;
    std::string prefix_;
};

} // namespace nocturne::core
