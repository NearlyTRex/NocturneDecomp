#include "engine/package/packagedata.h"
#include "support/newmsg/newmsg.h"
#include "support/newmsg/newmsg_functions.h"
#include "tests/mocks/engine/podfixture.h"
#include "tests/mocks/engine/shippedgamecontent.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <format>
#include <string>
#include <string_view>

namespace nocturne::support {
namespace {

class CMessageListsTest : public engine::CPodFixture {};

// XXH3-128 in canonical hex, as recreation/data/releases/ writes it.
bool isHash(std::string_view line) {
    constexpr std::size_t kHexDigits = 32;
    return line.size() == kHexDigits && std::ranges::all_of(line, [](char digit) {
               return (digit >= '0' && digit <= '9') || (digit >= 'a' && digit <= 'f');
           });
}

// Every list in translations/<game>/ is a message file the game reads, and names at least one
// shipped message file by its hash.
TEST_F(CMessageListsTest, EachListIsAMessageFileForANamedRelease) {
    ASSERT_FALSE(getMessageLists().empty());
    for (const SMessageList &list : getMessageLists()) {
        SCOPED_TRACE(std::format("{}/{}", list.game, list.region));
        EXPECT_FALSE(list.region.empty());
        std::size_t hashes = 0;
        std::size_t start = 0;
        while (start < list.shipped.size()) {
            const std::size_t end = list.shipped.find('\n', start);
            const std::string_view line = list.shipped.substr(start, end - start);
            if (!line.empty() && !line.starts_with('#')) {
                EXPECT_TRUE(isHash(line)) << line;
                ++hashes;
            }
            start = end == std::string_view::npos ? list.shipped.size() : end + 1;
        }
        EXPECT_GT(hashes, 0U);
        givenFile("msglist.txt", std::string(list.text));
        CNewMsg messages{dosio_};
        EXPECT_NO_THROW(messages.readMessageFile("msglist.txt"));
    }
}

// Each game's lists are its own, under its data/games/ id.
TEST_F(CMessageListsTest, EachListIsAGamesOwn) {
    for (const SMessageList &list : getMessageLists()) {
        SCOPED_TRACE(std::format("{}/{}", list.game, list.region));
        EXPECT_TRUE(std::ranges::contains(engine::getShippedReleases(), list.game,
                                          &engine::SRelease::game));
    }
    EXPECT_TRUE(std::ranges::contains(getMessageLists(), "nocturne", &SMessageList::game));
}

} // namespace
} // namespace nocturne::support
