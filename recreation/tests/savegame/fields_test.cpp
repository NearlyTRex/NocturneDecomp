#include "savegame/fields.h"
#include "savegame/numbers.h"
#include "savegame/saveerror.h"
#include "savegame/textlines.h"

#include <gtest/gtest.h>

#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace {

using nocturne::savegame::CField;
using nocturne::savegame::CSaveError;
using nocturne::savegame::CTextLines;
using nocturne::savegame::formatField;
using nocturne::savegame::formatFixed;
using nocturne::savegame::formatFlag;
using nocturne::savegame::formatReal;
using nocturne::savegame::parseReal;
using nocturne::savegame::parseWhole;
using nocturne::savegame::quoteText;

// The error reading a line, or using what was read, gives.
template <typename TUse>
std::string errorOf(std::string_view line, const TUse &use) {
    try {
        use(CField(line));
    } catch (const CSaveError &error) {
        return error.what();
    }
    return "none";
}

std::string errorOf(std::string_view line) {
    return errorOf(line, [](const CField &) {});
}

TEST(Numbers, WholeNumbersAreReadWhole) {
    EXPECT_EQ(parseWhole("-12"), -12);
    EXPECT_EQ(parseWhole("\t4294967295 "), 4294967295);
    EXPECT_EQ(parseWhole(""), std::nullopt);
    EXPECT_EQ(parseWhole("  "), std::nullopt);
    EXPECT_EQ(parseWhole("1.5"), std::nullopt);
}

TEST(Numbers, RealNumbersKeepTheirValueInTheFewestDigits) {
    EXPECT_EQ(parseReal(" 0.25"), 0.25);
    EXPECT_EQ(parseReal(""), std::nullopt);
    EXPECT_EQ(parseReal("1x"), std::nullopt);
    EXPECT_EQ(formatReal(0.1), "0.1");
    EXPECT_EQ(formatReal(-3), "-3");
    EXPECT_EQ(formatReal(12345.678711), "12345.678711");
    EXPECT_EQ(parseReal(formatReal(1.0 / 3.0)), 1.0 / 3.0);
    EXPECT_EQ(formatReal(std::numeric_limits<double>::quiet_NaN()), "nan");
    EXPECT_EQ(formatFixed(2.5), "2.500000");
}

TEST(Field, ValuesOfEveryKindComeBack) {
    const std::string line =
        formatField("walk", {quoteText("a \"b\"\\\n\r\t, c"), "-4", "1.5", formatFlag(true)});
    EXPECT_EQ(line, R"(walk = "a \"b\"\\\n\r\t, c", -4, 1.5, true)");
    const CField field(line);
    EXPECT_EQ(field.getKey(), "walk");
    EXPECT_EQ(field.getCount(), 4U);
    EXPECT_EQ(field.getText(0), "a \"b\"\\\n\r\t, c");
    EXPECT_EQ(field.getWhole(1), -4);
    EXPECT_EQ(field.getReal(2), 1.5);
    EXPECT_TRUE(field.getFlag(3));
}

TEST(Field, SpacesAreFree) {
    const CField field("grid=1 ,  2,false ");
    EXPECT_EQ(field.getKey(), "grid");
    EXPECT_EQ(field.getWhole(1), 2);
    EXPECT_FALSE(field.getFlag(2));
}

TEST(Field, ALineThatIsntAFieldSaysWhy) {
    EXPECT_EQ(errorOf("local"), "'local' has no value");
    EXPECT_EQ(errorOf("local = "), "'local' has an empty value");
    EXPECT_EQ(errorOf("local = 1, , 2"), "'local' has an empty value");
    EXPECT_EQ(errorOf("local = 1 2"), "'local' has no comma between its values");
    EXPECT_EQ(errorOf("hero = \"Str"), "'hero' has text with no closing quote");
    EXPECT_EQ(errorOf(R"(hero = "a\b")"), "'hero' has an escape that isn't one");
    EXPECT_EQ(errorOf("hero = \"a\\"), "'hero' has an escape that isn't one");
}

TEST(Field, AValueOfAnotherKindSaysSo) {
    EXPECT_EQ(errorOf("a = x", [](const CField &field) { static_cast<void>(field.getWhole(0)); }),
              "'a' has a value that isn't a whole number");
    EXPECT_EQ(errorOf("a = x", [](const CField &field) { static_cast<void>(field.getReal(0)); }),
              "'a' has a value that isn't a number");
    EXPECT_EQ(errorOf("a = 1", [](const CField &field) { static_cast<void>(field.getFlag(0)); }),
              "'a' has a value that isn't true or false");
    EXPECT_EQ(errorOf("a = 1", [](const CField &field) { static_cast<void>(field.getText(0)); }),
              "'a' has a value that should be text");
    EXPECT_EQ(
        errorOf("a = \"1\"", [](const CField &field) { static_cast<void>(field.getWhole(0)); }),
        "'a' has text where a number should be");
    EXPECT_EQ(errorOf("a = 1", [](const CField &field) { static_cast<void>(field.getWhole(1)); }),
              "'a' has too few values");
}

TEST(TextLines, EitherLineEndIsTakenOff) {
    CTextLines lines("one\r\n\ntwo");
    EXPECT_EQ(lines.peek(), "one");
    EXPECT_EQ(lines.take(), "one");
    EXPECT_EQ(lines.takeMany(2), (std::vector<std::string>{"", "two"}));
    EXPECT_TRUE(lines.isAtEnd());
    EXPECT_EQ(lines.peek(), "");
}

TEST(TextLines, TakingPastTheEndThrows) {
    CTextLines lines("one\n");
    EXPECT_THROW(lines.takeMany(2), CSaveError);
    lines.take();
    EXPECT_THROW(lines.take(), CSaveError);
}

} // namespace
