#include "savegame/numbers.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::savegame {
namespace {

std::string trim(std::string_view text) {
    constexpr std::string_view kSpaces = " \t";
    const std::size_t first = text.find_first_not_of(kSpaces);
    if (first == std::string_view::npos) {
        return {};
    }
    return std::string(text.substr(first, text.find_last_not_of(kSpaces) - first + 1));
}

} // namespace

std::optional<std::int64_t> parseWhole(std::string_view text) {
    constexpr int kDecimal = 10;
    const std::string digits = trim(text);
    char *end = nullptr;
    const std::int64_t value = std::strtoll(digits.c_str(), &end, kDecimal);
    if (digits.empty() || *end != '\0') {
        return std::nullopt;
    }
    return value;
}

std::optional<double> parseReal(std::string_view text) {
    const std::string digits = trim(text);
    char *end = nullptr;
    const double value = std::strtod(digits.c_str(), &end);
    if (digits.empty() || *end != '\0') {
        return std::nullopt;
    }
    return value;
}

// Not std::to_chars, which macOS before 13.3 has for whole numbers only.
std::string formatReal(double value) {
    std::array<char, 32> text{};
    for (int digits = 1; digits <= std::numeric_limits<double>::max_digits10; ++digits) {
        static_cast<void>(std::snprintf(text.data(), text.size(), "%.*g", digits, value));
        if (std::strtod(text.data(), nullptr) == value) {
            break;
        }
    }
    return text.data();
}

std::string formatFixed(double value) {
    // The largest double has 309 digits before its point.
    std::array<char, 330> text{};
    static_cast<void>(std::snprintf(text.data(), text.size(), "%f", value));
    return text.data();
}

} // namespace nocturne::savegame
