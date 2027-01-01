#pragma once

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::savegame {

// A line of a section in the recreation's format: "<key> = <value>, <value>, ...".

// Text as a value: in quotes, its own quotes, backslashes and line ends escaped.
std::string quoteText(std::string_view text);
const char *formatFlag(bool flag);
// The line for values already formatted.
std::string formatField(std::string_view key, std::initializer_list<std::string> values);

// A line read. Each getter throws CSaveError when the value isn't there or isn't of its kind.
class CField {
public:
    explicit CField(std::string_view line);

    [[nodiscard]] const std::string &getKey() const {
        return key_;
    }
    [[nodiscard]] std::size_t getCount() const {
        return values_.size();
    }
    [[nodiscard]] std::int64_t getWhole(std::size_t index) const;
    [[nodiscard]] double getReal(std::size_t index) const;
    [[nodiscard]] bool getFlag(std::size_t index) const;
    [[nodiscard]] const std::string &getText(std::size_t index) const;

private:
    struct SValue {
        std::string text;
        bool quoted = false;
    };

    // The value at the start of the rest of the line, which it is taken off.
    [[nodiscard]] SValue readValue(std::string_view &rest) const;
    [[nodiscard]] SValue readQuoted(std::string_view &rest) const;
    [[nodiscard]] const SValue &getValue(std::size_t index, bool quoted) const;
    [[noreturn]] void fail(const char *problem) const;

    std::string key_;
    std::vector<SValue> values_;
};

} // namespace nocturne::savegame
