#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/runawayguard.h"
#include "tests/mocks/shape/picklistfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string>
#include <string_view>

namespace nocturne::shape {
namespace {

using ::testing::Return;

// Frames a dialog may present before the test gives up on it.
constexpr int kFrameLimit = 40;

// The filename dialog over the pick list fixture's typed characters, with the messages untranslated
// and a guard on the frames it presents.
class CFilenameInputTest : public CPickListFixture {
protected:
    CFilenameInputTest() {
        screen_.on_swap = [this] { guard_.countFrame(); };
    }

    // The dialog, in save\ for .noc files, given name; what it answered.
    bool ask(std::string &name, bool keep_current = false, std::string_view directory = "save",
             std::string_view extension = "noc") {
        return editor_tools_.showFilenameInputDialog(messages_, "Save game", directory, extension,
                                                     name, keep_current);
    }

    support::CNewMsg messages_{dosio_};
    CRunawayGuard guard_{kFrameLimit, "the filename dialog was still open"};
};

TEST_F(CFilenameInputTest, ANameTypedIsInCapitalsAndGainsTheExtension) {
    type("save1\r");
    std::string name = "ignored";
    EXPECT_TRUE(ask(name));
    EXPECT_EQ(name, "SAVE1.NOC");
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

TEST_F(CFilenameInputTest, ANameWithADotKeepsItsOwnExtension) {
    type("a.b\r");
    std::string name;
    EXPECT_TRUE(ask(name));
    EXPECT_EQ(name, "A.B");
}

TEST_F(CFilenameInputTest, AnExtensionMayHaveItsDot) {
    type("x\r");
    std::string name;
    EXPECT_TRUE(ask(name, false, "", ".noc"));
    EXPECT_EQ(name, "X.NOC");
}

// Enter on nothing is passed by, as are a space and a path's separators.
TEST_F(CFilenameInputTest, OnlyAFilenamesCharactersAreTaken) {
    type("\r a\\:b\x7f"
         "c\bd\r");
    std::string name;
    EXPECT_TRUE(ask(name));
    EXPECT_EQ(name, "ABD.NOC");
}

// It starts all selected, so a character typed takes its place.
TEST_F(CFilenameInputTest, TheCurrentNameIsOfferedToEdit) {
    type("\r");
    std::string name = "old.noc";
    EXPECT_TRUE(ask(name, true));
    EXPECT_EQ(name, "OLD.NOC");
    type("new\r");
    EXPECT_TRUE(ask(name, true));
    EXPECT_EQ(name, "NEW.NOC");
}

TEST_F(CFilenameInputTest, EscapeEmptiesTheNameAndAnswersNo) {
    type("ab\x1b");
    std::string name = "OLD.NOC";
    EXPECT_FALSE(ask(name, true));
    EXPECT_EQ(name, "");
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

TEST_F(CFilenameInputTest, AClosedWindowCancels) {
    ON_CALL(raw_input_, getInputDisabled()).WillByDefault(Return(true));
    std::string name = "OLD.NOC";
    EXPECT_FALSE(ask(name, true));
    EXPECT_EQ(name, "");
}

TEST_F(CFilenameInputTest, TheKeysMaskIsPutBack) {
    type("a\r");
    std::string name;
    EXPECT_TRUE(ask(name));
    EXPECT_EQ(key_mask_, 0x1ff);
}

} // namespace
} // namespace nocturne::shape
