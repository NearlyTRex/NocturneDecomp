#pragma once

#include "core/fwd.h"
#include "core/game/automaptext.h"
#include "engine/fwd.h"
#include "support/fwd.h"

#include <span>
#include <string_view>

namespace nocturne::core {

// What the automap screen's text is named from: the packages' labels and stories, the message
// file, the pad plugged in and the bindings, the font it is drawn in, the running mission, and the
// map's marker key.
struct SAutomapNameSources {
    const engine::SGameContent &content;
    const support::CNewMsg &messages;
    const engine::CGamepadInput &gamepad;
    const CControlBindings &bindings;
    engine::CBitFont *font;
    std::string_view mission;
    std::span<const engine::SAutomapLegendItem> legend;
};

// The chapter's place, or the map's title for a mission the stories don't list; the labels, the
// key's translated; and the controls the screen borrows, each named by its bindings. Pan names
// walk and backup, then the turns where both have a key, as a keyboard's arrows turn and pan on
// the map while a pad turns with the other stick, else the strafes.
[[nodiscard]] SAutomapText getAutomapText(const SAutomapNameSources &sources);

} // namespace nocturne::core
