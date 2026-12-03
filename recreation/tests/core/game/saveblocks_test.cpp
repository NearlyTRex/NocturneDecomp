#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/game/saveblocks.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <format>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::IsEmpty;

constexpr std::array<std::string_view, 1> kUnframed{"Automap"};

std::vector<SSaveBlock> read(std::string_view text) {
    common::CTextScanner scanner(text);
    return readSaveBlocks(scanner, kUnframed);
}

SSaveBlock block(std::string_view label, std::vector<std::string> lines) {
    return {.label = std::string(label), .lines = std::move(lines)};
}

TEST(SaveBlocks, ABlockIsFramedByItsLabelAndItsLineCount) {
    CSaveText save;
    writeSaveBlock(save, block("Automap", {"set.geo", "4,1,1,0"}));
    writeSaveBlock(save, block("Empty", {}));
    EXPECT_EQ(save.getText(), "//-- BEGIN Automap 2\nset.geo\n4,1,1,0\n//-- END Automap\n"
                              "//-- BEGIN Empty 0\n//-- END Empty\n");
}

TEST(SaveBlocks, TheBlocksAreReadInOrderToTheEnd) {
    EXPECT_THAT(read("\n//-- BEGIN Automap 2\nset.geo\n\n//-- END Automap\n"
                     "//-- BEGIN Empty 0\n//-- END Empty\n\n"),
                ElementsAre(block("Automap", {"set.geo", ""}), block("Empty", {})));
}

TEST(SaveBlocks, NothingAfterTheLastSectionIsNoBlocks) {
    EXPECT_THAT(read(""), IsEmpty());
    EXPECT_THAT(read("\n\n"), IsEmpty());
}

// A label the game doesn't know is read past by its count, whatever its lines look like.
TEST(SaveBlocks, ABlocksLinesAreTakenByItsCount) {
    EXPECT_THAT(read("//-- BEGIN Notes_2 2\n//-- END Notes_2\n//-- BEGIN Other 0\n"
                     "//-- END Notes_2\n//-- BEGIN Last 0\n//-- END Last\n"),
                ElementsAre(block("Notes_2", {"//-- END Notes_2", "//-- BEGIN Other 0"}),
                            block("Last", {})));
}

TEST(SaveBlocks, ADamagedBlockAndThoseAfterItArePassedOver) {
    for (const std::string_view damaged : {
             "//-- BEGIN Map 2\nline\n",                 // its lines run into the next block's
             "//-- BEGIN Map 1\nline\n",                 // the next block's begin line for its end
             "//-- BEGIN Map 1\nline\n//-- END Notes\n", // an end line naming another label
             "//-- BEGIN Map\n//-- END Map\n",           // no line count
             "//-- BEGIN Map x\n//-- END Map\n",         // a line count that isn't one
             "//-- BEGIN Map -1\n//-- END Map\n",        // nor is this
             "//-- BEGIN  0\n//-- END \n",               // no label
             "//-- BEGIN Map-2 0\n//-- END Map-2\n",     // a label of other characters
             "Game stats\n",                             // not a block
         }) {
        EXPECT_THAT(read(std::format("//-- BEGIN First 0\n//-- END First\n{}"
                                     "//-- BEGIN After 0\n//-- END After\n",
                                     damaged)),
                    ElementsAre(block("First", {})))
            << damaged;
    }
}

// A save cut off within its last block keeps those before it.
TEST(SaveBlocks, ABlockCutOffByTheEndIsPassedOver) {
    for (const std::string_view cut : {"//-- BEGIN Map 2\nline\n", "//-- BEGIN Map 1\nline\n"}) {
        EXPECT_THAT(read(std::format("//-- BEGIN First 0\n//-- END First\n{}", cut)),
                    ElementsAre(block("First", {})))
            << cut;
    }
}

// The decomp wrote its automap after the last section as a bare label and the lines to the end.
TEST(SaveBlocks, AnUnframedLabelTakesEveryLineAfterIt) {
    EXPECT_THAT(read("Automap\nset.geo\n4,1,1,0\n0 2 2 \n\n"),
                ElementsAre(block("Automap", {"set.geo", "4,1,1,0", "0 2 2 ", ""})));
    EXPECT_THAT(read("//-- BEGIN First 0\n//-- END First\nAutomap\n"),
                ElementsAre(block("First", {}), block("Automap", {})));
}

} // namespace
} // namespace nocturne::core
