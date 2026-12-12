#include "core/game/automapnames.h"
#include "core/game/automaptext.h"
#include "core/game/controlbindings.h"
#include "core/game/gameaction.h"
#include "core/game/keychord.h"
#include "core/game/keynames.h"
#include "engine/keys/inputcodetype.h"
#include "engine/package/gamecontent.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/engine/gamepadinputparts.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using engine::EInputCodeType;
using ::testing::ElementsAre;

class CAutomapNamesTest : public engine::CPodFixture {
protected:
    CAutomapNamesTest() {
        content_.labels = {{"automap_title", "MAP"},      {"automap_complete", "COMPLETE"},
                           {"automap_pan", "PAN "},       {"automap_zoom", "ZOOM "},
                           {"automap_floors", "FLOORS "}, {"automap_centre", "CENTRE "},
                           {"automap_legend", "LEGEND "}, {"automap_close", "CLOSE "}};
        content_.stories = {{.id = "volume1",
                             .name = {},
                             .title = {},
                             .year = 0,
                             .loading = {},
                             .unlock = {},
                             .required_stories = {},
                             .chapters = {{.name = "Chapter 4 - 'Castle Gaustadt'",
                                           .mission = "castle1.msn",
                                           .needs_full_install = false}}}};
    }

    [[nodiscard]] SAutomapText text(std::string_view mission = "castle1") const {
        return getAutomapText({.content = content_,
                               .messages = messages_,
                               .gamepad = pad_.input,
                               .bindings = bindings_,
                               .font = nullptr,
                               .mission = mission,
                               .legend = legend_});
    }

    [[nodiscard]] std::string named(std::vector<SKeyChord> chords) const {
        return getBindingNames({.gamepad = pad_.input, .messages = messages_}, chords);
    }

    void bind(EGameAction action, const std::vector<EInputCodeType> &codes) {
        std::vector<SKeyChord> chords;
        chords.reserve(codes.size());
        for (const EInputCodeType code : codes) {
            chords.push_back({.code = code});
        }
        bindings_.setBindings(action, std::move(chords));
    }

    engine::SGameContent content_;
    support::CNewMsg messages_{dosio_};
    engine::SGamepadInputParts pad_;
    CControlBindings bindings_;
    std::vector<engine::SAutomapLegendItem> legend_;
};

TEST_F(CAutomapNamesTest, TheHeadingIsTheChaptersPlaceOrTheMapsTitle) {
    EXPECT_EQ(text("CASTLE1").place, "Castle Gaustadt");
    EXPECT_EQ(text("editor").place, "MAP");
    EXPECT_EQ(text().complete, "COMPLETE");
}

TEST_F(CAutomapNamesTest, TheKeysLabelsAreTranslated) {
    legend_ = {{.label = "YOU", .swatch = engine::EAutomapSwatch::kPlayer, .class_name = {}},
               {.label = "ENEMY", .swatch = engine::EAutomapSwatch::kMarker, .class_name = "C"}};
    messages_.addTranslations({{"YOU", "DU"}});
    EXPECT_THAT(text().legend, ElementsAre("DU", "ENEMY"));
}

TEST_F(CAutomapNamesTest, EachControlIsNamedByItsBindings) {
    bind(EGameAction::NextWeapon, {EInputCodeType::DIK_E});
    bind(EGameAction::Fire, {EInputCodeType::PAD_A, EInputCodeType::DIK_W});
    const SAutomapText names = text();
    std::vector<std::string> labels;
    labels.reserve(names.help.size());
    for (const SAutomapHelpControl &control : names.help) {
        labels.push_back(control.label);
    }
    EXPECT_THAT(labels, ElementsAre("PAN ", "ZOOM ", "FLOORS ", "CENTRE ", "LEGEND ", "CLOSE "));
    EXPECT_THAT(names.help.at(1).names,
                ElementsAre(named({{.code = EInputCodeType::DIK_E}}), named({})));
    EXPECT_THAT(names.help.at(2).names, ElementsAre(named({{.code = EInputCodeType::PAD_A},
                                                           {.code = EInputCodeType::DIK_W}}),
                                                    named({})));
}

// A pad's turn on either is left out of the pan's names, as it turns with the other stick.
TEST_F(CAutomapNamesTest, PanNamesTheTurnsKeysWhenBothHaveOne) {
    bind(EGameAction::Walk, {EInputCodeType::DIK_UP});
    bind(EGameAction::Left, {EInputCodeType::PAD_DPAD_LEFT, EInputCodeType::DIK_LEFT});
    bind(EGameAction::Right, {EInputCodeType::DIK_RIGHT});
    bind(EGameAction::StrafeLeft, {EInputCodeType::DIK_COMMA});
    EXPECT_THAT(text().help.front().names,
                ElementsAre(named({{.code = EInputCodeType::DIK_UP}}), named({}),
                            named({{.code = EInputCodeType::DIK_LEFT}}),
                            named({{.code = EInputCodeType::DIK_RIGHT}})));
}

TEST_F(CAutomapNamesTest, WithoutKeysForBothTurnsPanNamesTheStrafes) {
    bind(EGameAction::Left, {EInputCodeType::DIK_LEFT});
    bind(EGameAction::Right, {EInputCodeType::PAD_B});
    bind(EGameAction::StrafeLeft, {EInputCodeType::DIK_COMMA});
    EXPECT_THAT(
        text().help.front().names,
        ElementsAre(named({}), named({}), named({{.code = EInputCodeType::DIK_COMMA}}), named({})));
    bind(EGameAction::Left, {});
    bind(EGameAction::Right, {EInputCodeType::DIK_RIGHT});
    EXPECT_THAT(
        text().help.front().names,
        ElementsAre(named({}), named({}), named({{.code = EInputCodeType::DIK_COMMA}}), named({})));
}

} // namespace
} // namespace nocturne::core
