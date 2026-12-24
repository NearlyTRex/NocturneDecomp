#include "support/newmsg/newmsg.h"

#include "common/error/error.h"
#include "common/text/textlines.h"
#include "common/text/textscanner.h"
#include "engine/dosio/dosio.h"
#include "engine/package/podhash.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <iterator>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nocturne::support {
namespace {

// MS PGothic, in Shift-JIS: the font when the message file names none.
constexpr std::string_view kDefaultOSFontName =
    "\x82\x6C\x82\x72\x20\x82\x6F\x83\x53\x83\x56\x83\x62\x83\x4E";

// "%[^\"]" between quotes: the quoted text, or nothing when it is empty.
std::optional<std::string_view> scanQuoted(common::CTextScanner &scanner) {
    if (!scanner.expect('"')) {
        return std::nullopt;
    }
    const std::optional<std::string_view> text = scanner.scanUntil('"');
    if (text) {
        scanner.expect('"');
    }
    return text;
}

// One "key", "text" pair; a missing comma or an empty key or text is nothing.
std::optional<SMessage> scanMessage(common::CTextScanner &scanner) {
    const std::optional<std::string_view> key = scanQuoted(scanner);
    if (!key || !scanner.expect(',')) {
        return std::nullopt;
    }
    scanner.skipWhitespace();
    const std::optional<std::string_view> text = scanQuoted(scanner);
    if (!text) {
        return std::nullopt;
    }
    return SMessage{.key = std::string(*key), .text = std::string(*text)};
}

// A message file's settings, each absent when the file leaves it out, and its pairs.
struct SMessageFile {
    std::optional<bool> use_os_fonts;
    std::optional<std::string> os_font_name;
    std::vector<SMessage> messages;
};

// The original copied keys and texts into fixed 128- and 256-byte slots without a length check.
std::vector<SMessage> scanMessages(common::CTextScanner &scanner, std::string_view message_file) {
    std::vector<SMessage> messages;
    while (true) {
        scanner.skipWhitespace();
        if (scanner.atEnd()) {
            return messages;
        }
        std::optional<SMessage> message = scanMessage(scanner);
        if (!message) {
            common::displayErrorAndQuit(std::format("Error reading {}", message_file));
        }
        if (messages.size() >= CNewMsg::kMaxMessages) {
            common::displayErrorAndQuit(std::format("Too many messages in {}", message_file));
        }
        messages.push_back(std::move(*message));
    }
}

// A comment line heads each of the three settings, which are the version (0), whether to draw
// text with an OS font, and that font's quoted name. Then come "key", "text" pairs.
SMessageFile parseMessageFile(std::string_view text, std::string_view message_file) {
    const std::string lines = common::toTextMode(text);
    common::CTextScanner scanner(lines);
    SMessageFile file;
    scanner.skipLine();
    const int version = scanner.scanInteger().value_or(0);
    scanner.skipWhitespace();
    scanner.skipLine();
    if (const std::optional<int> use_os_fonts = scanner.scanInteger()) {
        file.use_os_fonts = *use_os_fonts != 0;
    }
    scanner.skipWhitespace();
    if (version != 0) {
        common::displayErrorAndQuit("Unknown message file version");
    }
    scanner.skipLine();
    if (const std::optional<std::string_view> font_name = scanQuoted(scanner)) {
        file.os_font_name = std::string(*font_name);
    }
    file.messages = scanMessages(scanner, message_file);
    return file;
}

// Whether shipped.txt names the hash: one a line, a line starting # saying which release it is.
bool namesHash(std::string_view shipped, std::string_view hash) {
    return std::ranges::any_of(common::splitTextLines(shipped), [hash](std::string_view line) {
        return !line.starts_with('#') && line == hash;
    });
}

} // namespace

CNewMsg::CNewMsg(const engine::CDosIo &dosio) : dosio_(dosio), os_font_name_(kDefaultOSFontName) {}

// The shipped game has no message file, so every key reads as itself. Merging the compiled-in
// lists for the file's hash (the decomp's NOCTURNE_AUTHENTIC_MESSAGE_LISTS) is mergeMessageLists,
// which the startup calls right after this.
// nocedit 0x00543e40
// bw1 0x00530bf0
// bw2 0x0050f9e0
// bw3 0x005084c0
void CNewMsg::readMessageFile(std::string_view message_file) {
    const std::optional<std::string> text = dosio_.readFile("", message_file);
    if (!text || text->empty()) {
        return;
    }
    message_file_hash_ = engine::hashBytes(*text);
    SMessageFile file = parseMessageFile(*text, message_file);
    use_os_fonts_ = file.use_os_fonts.value_or(use_os_fonts_);
    if (file.os_font_name) {
        os_font_name_ = std::move(*file.os_font_name);
    }
    std::ranges::move(file.messages, std::back_inserter(messages_));
    sortMessages();
}

// They aren't held to kMaxMessages, which bounded the original's message file alone.
void CNewMsg::addTranslations(const engine::TranslationTable &translations) {
    for (const auto &[key, text] : translations) {
        const auto found = std::ranges::find(messages_, key, &SMessage::key);
        if (found != messages_.end()) {
            found->text = text;
        } else {
            messages_.push_back({.key = key, .text = text});
        }
    }
    sortMessages();
}

std::optional<std::string_view> CNewMsg::mergeMessageLists(std::span<const SMessageList> lists) {
    if (!message_file_hash_) {
        return std::nullopt;
    }
    const auto named = std::ranges::find_if(lists, [this](const SMessageList &list) {
        return namesHash(list.shipped, *message_file_hash_);
    });
    if (named == lists.end()) {
        return std::nullopt;
    }
    SMessageFile file = parseMessageFile(
        named->text, std::format("translations/{}/{}/msglist.txt", named->game, named->region));
    for (SMessage &message : file.messages) {
        if (findMessage(message.key) == nullptr) {
            messages_.push_back(std::move(message));
        }
    }
    sortMessages();
    return named->region;
}

const SMessage *CNewMsg::findMessage(std::string_view key) const {
    const auto found = std::ranges::find(messages_, key, &SMessage::key);
    return found == messages_.end() ? nullptr : &*found;
}

const std::string &CNewMsg::getLanguage() const {
    return language_;
}

void CNewMsg::setLanguage(std::string_view language) {
    language_ = language;
}

// The original's exchange sort: each place takes any later key that sorts before it. It isn't
// stable, so which of a key listed twice the search finds is the original's.
void CNewMsg::sortMessages() {
    for (std::size_t i = 0; i + 1 < messages_.size(); ++i) {
        for (std::size_t j = i + 1; j < messages_.size(); ++j) {
            if (messages_[i].key > messages_[j].key) {
                std::swap(messages_[i], messages_[j]);
            }
        }
    }
}

// nocedit 0x005441f0
std::string_view CNewMsg::getLocalizedString(std::string_view key) const {
    return findLocalizedString(key, 0, static_cast<int>(messages_.size()) - 1);
}

bool CNewMsg::getUseOSFonts() const {
    return use_os_fonts_;
}

const std::string &CNewMsg::getOSFontName() const {
    return os_font_name_;
}

// nocedit 0x00544170
std::string_view CNewMsg::findLocalizedString(std::string_view key, int lower_bound,
                                              int upper_bound) const {
    while (lower_bound <= upper_bound) {
        const int middle = (lower_bound + upper_bound) / 2;
        const SMessage &message = messages_[static_cast<std::size_t>(middle)];
        const int order = key.compare(message.key);
        if (order == 0) {
            return message.text;
        }
        if (order < 0) {
            upper_bound = middle - 1;
        } else {
            lower_bound = middle + 1;
        }
    }
    return key;
}

} // namespace nocturne::support
