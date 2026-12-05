#include "core/game/automapnames.h"

#include "core/frontend.h"
#include "core/game/controlbindings.h"
#include "core/game/gameaction.h"
#include "core/game/keychord.h"
#include "core/game/keynames.h"
#include "engine/keys/inputcodetype.h"
#include "engine/package/gamecontent.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <iterator>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {

SAutomapText getAutomapText(const SAutomapNameSources &sources) {
    const SKeyNameOwners names{.gamepad = sources.gamepad, .messages = sources.messages};
    const auto bound = [&](EGameAction action) {
        return getBindingNames(names, sources.bindings.getBindings(action));
    };
    const auto keyboard = [&](EGameAction action) {
        std::vector<SKeyChord> keys;
        std::ranges::copy_if(
            sources.bindings.getBindings(action), std::back_inserter(keys),
            [](const SKeyChord &chord) { return chord.code < engine::EInputCodeType::PAD_A; });
        return keys;
    };
    const auto label = [&](std::string_view id) {
        return getLabel(sources.content, sources.messages, id);
    };
    const std::vector<SKeyChord> turn_left = keyboard(EGameAction::Left);
    const std::vector<SKeyChord> turn_right = keyboard(EGameAction::Right);
    std::vector<std::string> pan{bound(EGameAction::Walk), bound(EGameAction::Backup)};
    if (!turn_left.empty() && !turn_right.empty()) {
        pan.push_back(getBindingNames(names, turn_left));
        pan.push_back(getBindingNames(names, turn_right));
    } else {
        pan.push_back(bound(EGameAction::StrafeLeft));
        pan.push_back(bound(EGameAction::StrafeRight));
    }
    std::vector<std::string> legend;
    legend.reserve(sources.legend.size());
    for (const engine::SAutomapLegendItem &item : sources.legend) {
        legend.emplace_back(sources.messages.getLocalizedString(item.label));
    }
    std::optional<std::string> place =
        getChapterPlace(sources.content, sources.messages, sources.mission);
    return SAutomapText{
        .font = sources.font,
        .place = place ? std::move(*place) : label("automap_title"),
        .complete = label("automap_complete"),
        .legend = std::move(legend),
        .help = {{.label = label("automap_pan"), .names = std::move(pan)},
                 {.label = label("automap_zoom"),
                  .names = {bound(EGameAction::NextWeapon), bound(EGameAction::PrevWeapon)}},
                 {.label = label("automap_floors"),
                  .names = {bound(EGameAction::Fire), bound(EGameAction::Draw)}},
                 {.label = label("automap_centre"), .names = {bound(EGameAction::Run)}},
                 {.label = label("automap_legend"), .names = {bound(EGameAction::ItemDesc)}},
                 {.label = label("automap_close"), .names = {bound(EGameAction::Map)}}}};
}

} // namespace nocturne::core
