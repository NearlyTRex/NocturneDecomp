#include "nocturne.h"

#include "core/debug_log.h"

#include <xxhash.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace {

// The shipped tables' sizes; readMessageFile quits past the entry count.
constexpr int kMaxMessages = static_cast<int>(sizeof(g_MessageKeyStorage) / sizeof(g_MessageKeyStorage[0]));
constexpr std::size_t kKeySize = sizeof(g_MessageKeyStorage[0]);
constexpr std::size_t kTextSize = sizeof(g_MessageTextStorage[0]);
// readMessageFile points a key and a text slot at each stored message, so every
// table holds as many (the exporter's GLOBAL_TYPE_OVERRIDES sizes all four).
static_assert(sizeof(g_MessageTextStorage) / sizeof(g_MessageTextStorage[0]) == kMaxMessages &&
                  sizeof(g_MessageKeys) / sizeof(g_MessageKeys[0]) == kMaxMessages &&
                  sizeof(g_MessageTexts) / sizeof(g_MessageTexts[0]) == kMaxMessages,
              "the message tables hold different numbers of messages");
// msglist.txt opens with three label lines, each over its value.
constexpr int kHeaderLines = 6;
// A shipped.txt line saying which release the hash after it is.
constexpr char kComment = '#';

struct Entry {
    std::string_view key;
    std::string_view text;
};

// A line of `"key","text"`, the shipped reader's "\"%[^\"]\", \"%[^\"]\"".
bool parse_entry(std::string_view line, Entry *entry) {
    if (line.empty() || line.front() != '"')
        return false;
    const std::size_t key_end = line.find('"', 1);
    if (key_end == std::string_view::npos || line.find(',', key_end) != key_end + 1)
        return false;
    const std::size_t text_start = line.find('"', key_end + 2);
    if (text_start == std::string_view::npos)
        return false;
    const std::size_t text_end = line.find('"', text_start + 1);
    if (text_end == std::string_view::npos)
        return false;
    entry->key = line.substr(1, key_end - 1);
    entry->text = line.substr(text_start + 1, text_end - text_start - 1);
    return true;
}

// The text's lines, without their ends.
std::vector<std::string_view> lines_of(const unsigned char *text, std::size_t size) {
    std::string_view rest(reinterpret_cast<const char *>(text), size);
    std::vector<std::string_view> lines;
    while (!rest.empty()) {
        const std::size_t end = rest.find('\n');
        std::string_view line = rest.substr(0, end);
        rest = end == std::string_view::npos ? std::string_view() : rest.substr(end + 1);
        if (!line.empty() && line.back() == '\r')
            line.remove_suffix(1);
        lines.push_back(line);
    }
    return lines;
}

std::vector<Entry> parse(const NocturneMessageList &list) {
    const std::vector<std::string_view> lines = lines_of(list.text, list.size);
    std::vector<Entry> entries;
    for (std::size_t index = kHeaderLines; index < lines.size(); ++index) {
        Entry entry;
        if (parse_entry(lines[index], &entry))
            entries.push_back(entry);
    }
    return entries;
}

// The message file's bytes as its POD holds them, or nothing when it is absent.
std::string read_shipped(const char *message_file) {
    static char directory[] = "";
    char *name = const_cast<char *>(message_file);
    const int size = engine_dosio_cpp_getFileSize_FUN_00481880(directory, name);
    if (size < 1)
        return {};
    _FILE *file = engine_dosio_cpp_getFile_FUN_00481a50(directory, name, const_cast<char *>("rb"));
    if (file == nullptr)
        return {};
    std::string bytes(static_cast<std::size_t>(size), '\0');
    bytes.resize(_fread(&bytes[0], 1, bytes.size(), file));
    shape_memdbg_cpp_closeFile_FUN_0050f9b0(file, const_cast<char *>(__FILE__), __LINE__);
    return bytes;
}

// XXH3-128 as recreation/data/releases/ writes it: the canonical form in hex.
std::string hash_of(const std::string &bytes) {
    XXH128_canonical_t canonical;
    XXH128_canonicalFromHash(&canonical, XXH3_128bits(bytes.data(), bytes.size()));
    std::string hex;
    char digit[3];
    for (unsigned char byte : canonical.digest) {
        std::snprintf(digit, sizeof(digit), "%02x", byte);
        hex += digit;
    }
    return hex;
}

bool names(const NocturneMessageList &list, std::string_view hash) {
    for (std::string_view line : lines_of(list.shipped, list.shipped_size)) {
        if (!line.empty() && line.front() != kComment && line == hash)
            return true;
    }
    return false;
}

int find_key(std::string_view key) {
    for (int index = 0; index < g_LocalizedStringCount; ++index) {
        if (key == g_MessageKeyStorage[index])
            return index;
    }
    return -1;
}

void append(const std::vector<Entry> &entries) {
    for (const Entry &entry : entries) {
        if (g_LocalizedStringCount >= kMaxMessages)
            return;
        if (entry.key.empty() || entry.key.size() >= kKeySize ||
            entry.text.size() >= kTextSize || find_key(entry.key) >= 0)
            continue;
        char *key = g_MessageKeyStorage[g_LocalizedStringCount];
        char *text = g_MessageTextStorage[g_LocalizedStringCount];
        std::memcpy(key, entry.key.data(), entry.key.size());
        key[entry.key.size()] = '\0';
        std::memcpy(text, entry.text.data(), entry.text.size());
        text[entry.text.size()] = '\0';
        ++g_LocalizedStringCount;
    }
}

} // namespace

extern "C" const char *nocturne_merge_message_lists(const char *message_file) {
    const std::string shipped = read_shipped(message_file);
    if (shipped.empty())
        return nullptr;
    const std::string hash = hash_of(shipped);
    std::size_t count = 0;
    const NocturneMessageList *lists = nocturne_message_lists(&count);
    for (std::size_t index = 0; index < count; ++index) {
        if (!names(lists[index], hash))
            continue;
        append(parse(lists[index]));
        DLOG("text", "merged translations/nocturne/%s/msglist.txt for %s %s: %d messages now",
             lists[index].region, message_file, hash.c_str(), g_LocalizedStringCount);
        return lists[index].region;
    }
    DLOG("text", "no translations/nocturne/*/msglist.txt names %s %s", message_file,
         hash.c_str());
    return nullptr;
}
