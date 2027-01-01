#include "common/error/fatalerror.h"
#include "core/game/gameaction.h"
#include "core/game/keychord.h"
#include "tests/mocks/core/keychords.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <optional>
#include <set>
#include <span>
#include <string_view>

namespace nocturne::core {
namespace {

TEST(GameAction, EveryActionHasItsOwnIniKey) {
    std::set<std::string_view> keys;
    for (std::size_t index = 0; index < kGameActionCount; ++index) {
        const std::string_view key = getGameActionInfo(static_cast<EGameAction>(index)).ini_key;
        EXPECT_TRUE(key.starts_with("key")) << key;
        EXPECT_TRUE(keys.insert(key).second) << key;
    }
}

// The INI keys are frozen, so the rows must line up with the actions they name.
TEST(GameAction, RowsAreInActionOrder) {
    EXPECT_EQ(getGameActionInfo(EGameAction::Walk).ini_key, "keyWalk");
    EXPECT_EQ(getGameActionInfo(EGameAction::StrafeRight).ini_key, "keyStrafeRight");
    EXPECT_EQ(getGameActionInfo(EGameAction::PointDown).ini_key, "keyPointDown");
    EXPECT_EQ(getGameActionInfo(EGameAction::Weapon5).ini_key, "keyWeapon5");
    EXPECT_EQ(getGameActionInfo(EGameAction::NextAmmo).ini_key, "keyNextAmmo");
    EXPECT_EQ(getGameActionInfo(EGameAction::Map).ini_key, "keyMap");
    EXPECT_EQ(getGameActionInfo(EGameAction::ViewUp).ini_key, "keyViewUp");
    EXPECT_EQ(getGameActionInfo(EGameAction::ViewDown).ini_key, "keyViewDown");
}

// The hotkeys follow the play actions, with processHotkeys' keys.
TEST(GameAction, TheHotkeysHaveTheOriginalsKeys) {
    using engine::EInputCodeType;
    const SGameActionInfo &mute = getGameActionInfo(EGameAction::Mute);
    EXPECT_EQ(mute.ini_key, "keyMute");
    EXPECT_EQ(mute.keyboard, (SKeyChord{.code = EInputCodeType::DIK_F5}));
    EXPECT_EQ(mute.also, (SKeyChord{.code = EInputCodeType::DIK_M, .control = true}));
    EXPECT_FALSE(mute.developer);
    EXPECT_TRUE(getGameActionInfo(EGameAction::MotionDebug).developer);
    // The original read F4 in processFrame, for its developers alone; any player can take one now.
    const SGameActionInfo &screenshot = getGameActionInfo(EGameAction::Screenshot);
    EXPECT_EQ(screenshot.keyboard, (SKeyChord{.code = EInputCodeType::DIK_F4}));
    EXPECT_FALSE(screenshot.developer);
    const SGameActionInfo &perf_stats = getGameActionInfo(EGameAction::PerfStats);
    EXPECT_EQ(perf_stats.keyboard, (SKeyChord{.code = EInputCodeType::DIK_F7}));
    EXPECT_FALSE(perf_stats.developer);
    const SGameActionInfo &ambient_down = getGameActionInfo(EGameAction::AmbientDown);
    EXPECT_EQ(ambient_down.keyboard,
              (SKeyChord{.code = EInputCodeType::DIK_A, .alt = true, .shift = true}));
    EXPECT_TRUE(ambient_down.developer);
    EXPECT_EQ(getGameActionInfo(EGameAction::ScriptResetDialog).ini_key, "keyScriptResetDialog");
}

// Every hotkey has one label, and none of the play actions has one.
TEST(GameAction, EveryHotkeyHasOneLabel) {
    const std::span<const SActionLabel> labels = getHotkeyLabels();
    ASSERT_EQ(labels.size(), kGameActionCount - static_cast<std::size_t>(kFirstHotkey));
    std::set<EGameAction> listed;
    for (const SActionLabel &label : labels) {
        EXPECT_TRUE(isHotkeyAction(label.action));
        EXPECT_TRUE(listed.insert(label.action).second);
        EXPECT_TRUE(label.label.starts_with("hotkey_"));
    }
    EXPECT_EQ(labels.front().label, "hotkey_mute");
    const auto set_lights =
        std::ranges::find(labels, EGameAction::SetLights, &SActionLabel::action);
    ASSERT_NE(set_lights, labels.end());
    EXPECT_EQ(set_lights->label, "hotkey_set_lights");
}

// The keys the original reused in script debug and in edit mode are theirs there.
TEST(GameAction, ScriptDebugAndEditModeHaveContextsOfTheirOwn) {
    EXPECT_EQ(getGameActionInfo(EGameAction::Fire).context, EActionContext::Play);
    EXPECT_EQ(getGameActionInfo(EGameAction::Mute).context, EActionContext::Play);
    EXPECT_EQ(getGameActionInfo(EGameAction::NextCamera).context, EActionContext::EditMode);
    EXPECT_EQ(getGameActionInfo(EGameAction::PrevCamera).context, EActionContext::EditMode);
    EXPECT_EQ(getGameActionInfo(EGameAction::ScriptRun).context, EActionContext::ScriptDebug);
    EXPECT_EQ(getGameActionInfo(EGameAction::ScriptResume).context, EActionContext::ScriptDebug);
    EXPECT_EQ(getGameActionInfo(EGameAction::ScriptResetDialog).context,
              EActionContext::ScriptDebug);
}

// A package names an action by its INI key, snake cased.
TEST(GameAction, AnActionsIdIsItsIniKeySnakeCased) {
    EXPECT_EQ(getGameActionId(EGameAction::Walk), "walk");
    EXPECT_EQ(getGameActionId(EGameAction::StrafeLeft), "strafe_left");
    EXPECT_EQ(getGameActionId(EGameAction::Weapon1), "weapon1");
    EXPECT_EQ(getGameActionId(EGameAction::ScriptResetDialog), "script_reset_dialog");
    // A run of capitals is one word.
    EXPECT_EQ(getGameActionId(EGameAction::Sps), "sps");
    EXPECT_EQ(getGameActionId(EGameAction::VoodooDoll), "voodoo_doll");
    EXPECT_EQ(findGameAction("field_notes"), EGameAction::FieldNotes);
    EXPECT_EQ(findGameAction("next_ammo"), EGameAction::NextAmmo);
    EXPECT_EQ(findGameAction("NextAmmo"), std::nullopt);
}

// A play action is found by its id; any other id, or a hotkey's, is fatal, naming where.
TEST(GameAction, APlayActionIsRequiredByItsId) {
    EXPECT_EQ(requirePlayAction("next_ammo", "Here"), EGameAction::NextAmmo);
    EXPECT_THAT([] { static_cast<void>(requirePlayAction("NextAmmo", "Here")); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("Here: NextAmmo isn't an action")));
    EXPECT_THAT([] { static_cast<void>(requirePlayAction("mute", "Here")); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("Here: mute is a hotkey, the same in every game")));
}

TEST(GameAction, TheHotkeysFollowThePlayActions) {
    EXPECT_FALSE(isHotkeyAction(EGameAction::Map));
    EXPECT_TRUE(isHotkeyAction(EGameAction::Mute));
    EXPECT_TRUE(isHotkeyAction(EGameAction::ScriptResetDialog));
}

// The pad codes are frozen once a player's INI holds them.
TEST(GameAction, PadButtonsStartAtTheReservedSpan) {
    EXPECT_EQ(static_cast<int>(engine::EInputCodeType::PAD_A), 0x160);
    EXPECT_EQ(static_cast<int>(engine::EInputCodeType::PAD_BACK), 0x164);
}

} // namespace
} // namespace nocturne::core
