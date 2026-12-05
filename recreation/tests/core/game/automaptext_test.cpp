#include "core/game/automaptext.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;

[[nodiscard]] std::vector<std::string> texts(const std::vector<SAutomapHelpRun> &runs) {
    std::vector<std::string> out;
    out.reserve(runs.size());
    for (const SAutomapHelpRun &run : runs) {
        out.push_back(std::format("{}{}", run.is_name ? "=" : "", run.text));
    }
    return out;
}

TEST(AutomapText, NamesShareTheirStartUpToItsLastSpace) {
    const std::vector<std::string> stick{"Left Stick Up", "Left Stick Down", "Left Stick Left"};
    EXPECT_EQ(getSharedPrefixLength(stick), std::string("Left Stick").size());
    const std::vector<std::string> spaced{"Pad  A", "Pad  B"};
    EXPECT_EQ(getSharedPrefixLength(spaced), std::string("Pad").size());
}

TEST(AutomapText, NamesSharingNoWholeWordShareNothing) {
    const std::vector<std::string> keys{"Up", "Down"};
    EXPECT_EQ(getSharedPrefixLength(keys), 0U);
    const std::vector<std::string> part{"Page Up", "Pause"};
    EXPECT_EQ(getSharedPrefixLength(part), 0U);
    const std::vector<std::string> same{"Q", "Q"};
    EXPECT_EQ(getSharedPrefixLength(same), 0U);
    const std::vector<std::string> shorter{"Left Stick", "Left"};
    EXPECT_EQ(getSharedPrefixLength(shorter), 0U);
}

TEST(AutomapText, OneNameSharesNothing) {
    const std::vector<std::string> one{"Left Stick Up"};
    EXPECT_EQ(getSharedPrefixLength(one), 0U);
    EXPECT_EQ(getSharedPrefixLength({}), 0U);
}

TEST(AutomapText, AControlsNamesCollapseToTheStartTheyShare) {
    EXPECT_THAT(
        texts(getHelpRuns({.label = "PAN ", .names = {"Left Stick Up", "Left Stick Down"}})),
        ElementsAre("PAN ", "=Left Stick"));
}

TEST(AutomapText, NamesSharingNothingAreEachGivenWithASpaceBetween) {
    EXPECT_THAT(texts(getHelpRuns({.label = "ZOOM ", .names = {"LB", "RB"}})),
                ElementsAre("ZOOM ", "=LB", " ", "=RB"));
    EXPECT_THAT(texts(getHelpRuns({.label = "CLOSE ", .names = {"M"}})),
                ElementsAre("CLOSE ", "=M"));
}

TEST(AutomapText, BlocksThatFitShareARowCentredInTheRoom) {
    const std::vector<int> widths{10, 20};
    const SFlowedRows flowed = flowRows(widths, 5, 100);
    EXPECT_EQ(flowed.rows, 1);
    EXPECT_THAT(flowed.row, ElementsAre(0, 0));
    // 35 wide, so 32 in.
    EXPECT_THAT(flowed.x, ElementsAre(32, 47));
}

TEST(AutomapText, ABlockThatWouldOverrunStartsTheNextRow) {
    const std::vector<int> widths{40, 40, 10, 100};
    const SFlowedRows flowed = flowRows(widths, 10, 90);
    EXPECT_EQ(flowed.rows, 3);
    EXPECT_THAT(flowed.row, ElementsAre(0, 0, 1, 2));
    // The first row exactly fills the room; the last, wider than it, starts at its left.
    EXPECT_THAT(flowed.x, ElementsAre(0, 50, 40, 0));
}

TEST(AutomapText, NoBlocksIsNoRows) {
    const SFlowedRows flowed = flowRows({}, 10, 90);
    EXPECT_EQ(flowed.rows, 0);
    EXPECT_TRUE(flowed.x.empty());
}

TEST(AutomapText, ABlockThatFitsKeepsTheHudsScale) {
    EXPECT_EQ(getFittingScale(2.0F, 100, [](float scale) { return static_cast<int>(50 * scale); }),
              2.0F);
}

TEST(AutomapText, ABlockThatOverrunsShrinksToTheRoom) {
    EXPECT_FLOAT_EQ(
        getFittingScale(3.0F, 100, [](float scale) { return static_cast<int>(40 * scale); }), 2.5F);
}

// Its width rounds up past the room at the share, so it takes the scale below.
TEST(AutomapText, ABlockRoundingPastTheRoomTakesScaleOne) {
    EXPECT_EQ(getFittingScale(3.0F, 100, [](float scale) { return scale > 1.0F ? 101 : 60; }),
              1.0F);
}

TEST(AutomapText, ABlockOverrunningEvenAtOneKeepsTheHudsScale) {
    EXPECT_EQ(getFittingScale(2.0F, 100, [](float scale) { return static_cast<int>(120 * scale); }),
              2.0F);
    EXPECT_EQ(getFittingScale(1.0F, 100, [](float scale) { return static_cast<int>(120 * scale); }),
              1.0F);
}

TEST(AutomapText, TheHeadingIsThePlaceAndTheShareThenComplete) {
    EXPECT_EQ(getAutomapHeading("Dungeon", 42, "COMPLETE", false), "Dungeon   42%");
    EXPECT_EQ(getAutomapHeading("MAP", 100, "COMPLETE", true), "MAP   100%   COMPLETE");
}

} // namespace
} // namespace nocturne::core
