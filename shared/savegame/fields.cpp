#include "savegame/fields.h"

#include "savegame/numbers.h"
#include "savegame/saveerror.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::savegame {
namespace {

// What each escaped character is written as, after its backslash.
constexpr std::array<std::pair<char, char>, 5> kEscapes{
    {{'"', '"'}, {'\\', '\\'}, {'\n', 'n'}, {'\r', 'r'}, {'\t', 't'}}};

void skipSpaces(std::string_view &text) {
    text.remove_prefix(std::min(text.find_first_not_of(' '), text.size()));
}

} // namespace

std::string quoteText(std::string_view text) {
    std::string quoted = "\"";
    for (const char character : text) {
        const auto *const escape =
            std::find_if(kEscapes.begin(), kEscapes.end(),
                         [character](const auto &each) { return each.first == character; });
        if (escape == kEscapes.end()) {
            quoted += character;
        } else {
            quoted += '\\';
            quoted += escape->second;
        }
    }
    quoted += '"';
    return quoted;
}

const char *formatFlag(bool flag) {
    return flag ? "true" : "false";
}

std::string formatField(std::string_view key, std::initializer_list<std::string> values) {
    std::string line(key);
    const char *before = " = ";
    for (const std::string &value : values) {
        line += before;
        line += value;
        before = ", ";
    }
    return line;
}

CField::CField(std::string_view line) {
    const std::size_t equals = line.find('=');
    key_ = line.substr(0, std::min(line.find_first_of(" ="), line.size()));
    if (equals == std::string_view::npos) {
        fail("has no value");
    }
    std::string_view rest = line.substr(equals + 1);
    while (true) {
        skipSpaces(rest);
        values_.push_back(readValue(rest));
        skipSpaces(rest);
        if (rest.empty()) {
            return;
        }
        if (rest.front() != ',') {
            fail("has no comma between its values");
        }
        rest.remove_prefix(1);
    }
}

CField::SValue CField::readValue(std::string_view &rest) const {
    if (!rest.empty() && rest.front() == '"') {
        return readQuoted(rest);
    }
    const std::size_t length = std::min(rest.find_first_of(" ,"), rest.size());
    if (length == 0) {
        fail("has an empty value");
    }
    SValue value{std::string(rest.substr(0, length)), false};
    rest.remove_prefix(length);
    return value;
}

CField::SValue CField::readQuoted(std::string_view &rest) const {
    SValue value{{}, true};
    for (std::size_t index = 1; index < rest.size(); ++index) {
        if (rest[index] == '"') {
            rest.remove_prefix(index + 1);
            return value;
        }
        if (rest[index] != '\\') {
            value.text += rest[index];
            continue;
        }
        ++index;
        const char written = index < rest.size() ? rest[index] : '\0';
        const auto *const escape =
            std::find_if(kEscapes.begin(), kEscapes.end(),
                         [written](const auto &each) { return each.second == written; });
        if (escape == kEscapes.end()) {
            fail("has an escape that isn't one");
        }
        value.text += escape->first;
    }
    fail("has text with no closing quote");
}

std::int64_t CField::getWhole(std::size_t index) const {
    const std::optional<std::int64_t> value = parseWhole(getValue(index, false).text);
    if (!value) {
        fail("has a value that isn't a whole number");
    }
    return *value;
}

double CField::getReal(std::size_t index) const {
    const std::optional<double> value = parseReal(getValue(index, false).text);
    if (!value) {
        fail("has a value that isn't a number");
    }
    return *value;
}

bool CField::getFlag(std::size_t index) const {
    const std::string &value = getValue(index, false).text;
    if (value != formatFlag(true) && value != formatFlag(false)) {
        fail("has a value that isn't true or false");
    }
    return value == formatFlag(true);
}

const std::string &CField::getText(std::size_t index) const {
    return getValue(index, true).text;
}

const CField::SValue &CField::getValue(std::size_t index, bool quoted) const {
    if (index >= values_.size()) {
        fail("has too few values");
    }
    if (values_[index].quoted != quoted) {
        fail(quoted ? "has a value that should be text" : "has text where a number should be");
    }
    return values_[index];
}

void CField::fail(const char *problem) const {
    throw CSaveError("'" + key_ + "' " + problem);
}

} // namespace nocturne::savegame
