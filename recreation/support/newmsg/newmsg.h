#pragma once

#include "common/fwd.h"
#include "engine/fwd.h"
#include "engine/package/gamecontent.h"

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::support {

struct SMessage {
    std::string key;
    std::string text;
};

// Text the release's message file never had: translations/<game>/<region>/msglist.txt, in the
// message file's format and its release's codepage, and the shipped.txt beside it, which names
// the game's message files it is for by XXH3-128, one a line.
struct SMessageList {
    // Its data/games/ id.
    std::string_view game;
    std::string_view region;
    std::string_view text;
    std::string_view shipped;
};

// The localised message table, and the OS font the language wants. Until a table is loaded every
// key is its own text.
class CNewMsg {
public:
    static constexpr std::size_t kMaxMessages = 500;
    // The text every key is in.
    static constexpr std::string_view kDefaultLanguage = "en";

    explicit CNewMsg(const engine::CDosIo &dosio);

    // A missing or empty file leaves the table as it is.
    void readMessageFile(std::string_view message_file);
    // A package's translations, over any text the table has for the same key.
    void addTranslations(const engine::TranslationTable &translations);
    // The keys the table lacks, from the list naming the message file read; none without a
    // message file or a list naming it. The region merged, if one was.
    std::optional<std::string_view> mergeMessageLists(std::span<const SMessageList> lists);
    // The language code whose package translations are added; nocturne.ini keeps it.
    [[nodiscard]] const std::string &getLanguage() const;
    void setLanguage(std::string_view language);
    // The key's text, or the key itself when the table doesn't have it.
    [[nodiscard]] std::string_view getLocalizedString(std::string_view key) const;
    [[nodiscard]] bool getUseOSFonts() const;
    // Windows-1252 or Shift-JIS bytes, as the message file has them.
    [[nodiscard]] const std::string &getOSFontName() const;
    char *decryptMessage(char *encrypted_msg);

private:
    [[nodiscard]] const SMessage *findMessage(std::string_view key) const;
    // Into key order, for the search.
    void sortMessages();
    [[nodiscard]] std::string_view findLocalizedString(std::string_view key, int lower_bound,
                                                       int upper_bound) const;

    const engine::CDosIo &dosio_;
    std::vector<SMessage> messages_;
    bool use_os_fonts_ = false;
    std::string os_font_name_;
    std::string language_{kDefaultLanguage};
    // The message file read last, by XXH3-128.
    std::optional<std::string> message_file_hash_;
};

} // namespace nocturne::support
