// =============================================================================
// MESSAGE LISTS — which translation joins the shipped msglist.txt, and how
// =============================================================================
//
// The shipped file is the test's, read through stand-ins for the engine's file
// calls; its entries are in the tables as readMessageFile leaves them, and the
// compiled-in lists are the test's own.

#include "nocturne.h"
#include "nocturne_test.h"

#include <algorithm>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

// Sized as the exporter sizes them (its GLOBAL_TYPE_OVERRIDES).
decltype(g_MessageKeyStorage) g_MessageKeyStorage;
decltype(g_MessageTextStorage) g_MessageTextStorage;
int g_LocalizedStringCount;

namespace {

constexpr int kSlots = static_cast<int>(sizeof(g_MessageKeyStorage) / sizeof(g_MessageKeyStorage[0]));

const char kHeader[] = "Version\n0\nDouble byte support\n0\nDouble byte font\n\"\"\n";
// A shipped msglist.txt, and its XXH3-128 from xxhash.xxh3_128().hexdigest().
const char kShipped[] = "Version\r\n0\r\nDouble byte support\r\n0\r\nDouble byte font\r\n\"\"\r\n"
                        "\"Options\",\"Opcje\"\r\n";
const char kShippedHash[] = "30a708d865124c88eda50c7f149ed018";

std::string s_file = kShipped;
bool s_opens = true;
std::size_t s_read_at = 0;
int s_closes = 0;
_FILE s_handle;

std::vector<std::string> s_texts;
std::vector<std::string> s_hashes;
std::vector<NocturneMessageList> s_lists;

struct List {
    const char *region;
    std::string hashes; // shipped.txt
    std::string body;   // msglist.txt after its header
};

void shipped(const std::vector<std::pair<std::string, std::string>> &entries) {
    std::memset(g_MessageKeyStorage, 0, sizeof(g_MessageKeyStorage));
    std::memset(g_MessageTextStorage, 0, sizeof(g_MessageTextStorage));
    g_LocalizedStringCount = 0;
    for (const auto &entry : entries) {
        std::strcpy(g_MessageKeyStorage[g_LocalizedStringCount], entry.first.c_str());
        std::strcpy(g_MessageTextStorage[g_LocalizedStringCount], entry.second.c_str());
        ++g_LocalizedStringCount;
    }
    s_file = kShipped;
    s_opens = true;
    s_closes = 0;
}

void lists(const std::vector<List> &regions, bool with_header = true) {
    s_texts.clear();
    s_hashes.clear();
    s_lists.clear();
    for (const List &list : regions) {
        s_texts.push_back((with_header ? kHeader : "") + list.body);
        s_hashes.push_back(list.hashes);
    }
    for (std::size_t index = 0; index < regions.size(); ++index) {
        s_lists.push_back({regions[index].region,
                           reinterpret_cast<const unsigned char *>(s_texts[index].data()),
                           s_texts[index].size(),
                           reinterpret_cast<const unsigned char *>(s_hashes[index].data()),
                           s_hashes[index].size()});
    }
}

// A shipped.txt naming the test's shipped file, among a comment and a blank line.
std::string names_shipped() {
    return std::string("# Nocturne (test)\n\n") + kShippedHash + "\n";
}

std::string text_of(const char *key) {
    for (int index = 0; index < g_LocalizedStringCount; ++index) {
        if (std::strcmp(g_MessageKeyStorage[index], key) == 0)
            return g_MessageTextStorage[index];
    }
    return "(none)";
}

} // namespace

extern "C" const NocturneMessageList *nocturne_message_lists(size_t *count) {
    *count = s_lists.size();
    return s_lists.empty() ? nullptr : s_lists.data();
}

int __cdecl engine_dosio_cpp_getFileSize_FUN_00481880(char *, char *filename) {
    return std::strcmp(filename, "msglist.txt") == 0 ? (int)s_file.size() : 0;
}

_FILE *__cdecl engine_dosio_cpp_getFile_FUN_00481a50(char *, char *, char *mode) {
    CHECK_EQ(std::string(mode), std::string("rb"));
    s_read_at = 0;
    return s_opens ? &s_handle : nullptr;
}

size_t _fread(void *ptr, size_t size, size_t count, _FILE *) {
    const size_t wanted = size * count;
    const size_t given = std::min(wanted, s_file.size() - s_read_at);
    std::memcpy(ptr, s_file.data() + s_read_at, given);
    s_read_at += given;
    return given / size;
}

int __cdecl shape_memdbg_cpp_closeFile_FUN_0050f9b0(_FILE *, char *, int) {
    ++s_closes;
    return 0;
}

// The English release has no msglist.txt; one that can't be opened is the same.
NOCTURNE_TEST(nothing_merges_without_a_shipped_file) {
    shipped({});
    lists({{"pl", names_shipped(), "\"Map\",\"Mapa\"\n"}});
    CHECK(nocturne_merge_message_lists("english.txt") == nullptr);
    s_opens = false;
    CHECK(nocturne_merge_message_lists("msglist.txt") == nullptr);
    CHECK_EQ(g_LocalizedStringCount, 0);
    CHECK_EQ(s_closes, 0);
}

// A list is for the shipped files it names by hash, and no other.
NOCTURNE_TEST(nothing_merges_when_no_list_names_the_shipped_file) {
    shipped({{"Options", "Opcje"}});
    lists({});
    CHECK(nocturne_merge_message_lists("msglist.txt") == nullptr);
    // A comment that happens to be the hash names nothing.
    lists({{"de", std::string("00000000000000000000000000000000\n#") + kShippedHash + "\n",
            "\"Map\",\"Karte\"\n"}});
    CHECK(nocturne_merge_message_lists("msglist.txt") == nullptr);
    CHECK_EQ(g_LocalizedStringCount, 1);
    CHECK_EQ(s_closes, 2);
}

// The list naming the shipped file's hash is merged, beside any other it names; a
// key the shipped file has keeps the shipped text, a key listed twice is taken
// once, and an empty key not at all.
NOCTURNE_TEST(the_list_naming_the_shipped_file_fills_its_gaps) {
    shipped({{"Options", "Opcje"}, {"Quit", "Wyjdz"}});
    lists({{"cs", "11111111111111111111111111111111\n", "\"Map\",\"Mapa CS\"\n"},
           {"pl", "22222222222222222222222222222222\n" + names_shipped(),
            "\"Quit\",\"Koniec\"\n\"Map\",\"Mapa\"\n\"Map\",\"Mapa 2\"\n\"\",\"empty\"\n"}});
    CHECK_EQ(std::string(nocturne_merge_message_lists("msglist.txt")), std::string("pl"));
    CHECK_EQ(text_of("Quit"), std::string("Wyjdz"));
    CHECK_EQ(text_of("Map"), std::string("Mapa"));
    CHECK_EQ(g_LocalizedStringCount, 3);
    CHECK_EQ(s_closes, 1);
}

// The header is skipped even where it looks like an entry; Windows line ends,
// the shipped reader's space after the comma, and a last line without its end
// are all read; anything else not shaped like an entry is passed over.
NOCTURNE_TEST(entries_are_read_as_the_shipped_reader_reads_them) {
    shipped({});
    lists({{"pl", names_shipped(),
            "\"A\",\"header\"\n0\n\"B\",\"header\"\n0\n\"C\",\"header\"\n\"\"\n"
            "\"Spaced\", \"Z odstepem\"\r\n"
            "\n"
            "no quote\n"
            "\"unclosed key\n"
            "\"No comma\" \"x\"\n"
            "\"No text\",\n"
            "\"Unclosed text\",\"x\n"
            "\"Last\",\"Ostatni\""}},
          false);
    CHECK_EQ(std::string(nocturne_merge_message_lists("msglist.txt")), std::string("pl"));
    CHECK_EQ(text_of("Spaced"), std::string("Z odstepem"));
    CHECK_EQ(text_of("Last"), std::string("Ostatni"));
    CHECK_EQ(text_of("A"), std::string("(none)"));
    CHECK_EQ(g_LocalizedStringCount, 2);
}

// An entry too long for the shipped tables is left out rather than cut short.
NOCTURNE_TEST(an_entry_too_long_for_the_tables_is_left_out) {
    shipped({});
    const std::string long_key(128, 'k');
    const std::string long_text(256, 't');
    lists({{"pl", names_shipped(),
            "\"" + long_key + "\",\"x\"\n\"Key\",\"" + long_text + "\"\n\"" + std::string(127, 'k') +
                "\",\"" + std::string(255, 't') + "\"\n"}});
    nocturne_merge_message_lists("msglist.txt");
    CHECK_EQ(g_LocalizedStringCount, 1);
    CHECK_EQ(text_of(std::string(127, 'k').c_str()), std::string(255, 't'));
}

// A list past the tables' size stops there.
NOCTURNE_TEST(the_merge_stops_when_the_tables_are_full) {
    std::vector<std::pair<std::string, std::string>> full;
    for (int index = 0; index < kSlots - 1; ++index)
        full.push_back({"Key " + std::to_string(index), "Text"});
    shipped(full);
    lists({{"pl", names_shipped(), "\"One\",\"1\"\n\"Two\",\"2\"\n"}});
    nocturne_merge_message_lists("msglist.txt");
    CHECK_EQ(g_LocalizedStringCount, kSlots);
    CHECK_EQ(text_of("One"), std::string("1"));
    CHECK_EQ(text_of("Two"), std::string("(none)"));
}

NOCTURNE_TEST_MAIN()
