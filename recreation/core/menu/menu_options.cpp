#include "core/actor/notported.h"
#include "core/game/game.h"
#include "core/inivar/inivar.h"
#include "core/menu/gameplaypage.h"
#include "core/menu/menu.h"
#include "core/menu/menupage.h"
#include "core/sound/sound.h"
#include "engine/package/gamecontent.h"
#include "support/newmsg/newmsg.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

enum class EOptionsLine : std::uint8_t {
    Gameplay,
    Graphic,
    Display,
    Sound,
    Control,
    Cheats,
    Credits,
};

constexpr std::array<std::pair<EOptionsLine, std::string_view>, 7> kOptionsLines{{
    {EOptionsLine::Gameplay, "options_gameplay"},
    {EOptionsLine::Graphic, "options_graphic"},
    {EOptionsLine::Display, "options_display"},
    {EOptionsLine::Sound, "options_sound"},
    {EOptionsLine::Control, "options_controls"},
    {EOptionsLine::Cheats, "options_cheats"},
    {EOptionsLine::Credits, "options_credits"},
}};

} // namespace

// The enhanced game's: Gameplay first, Cheats, and Credits last.
class CMenu::COptionsPage final : public CMenuPage {
public:
    COptionsPage(CMenu &menu, const SMenuOwners &owners) : CMenuPage(menu), owners_(owners) {}

    std::optional<std::string> title() override {
        return getLabel(owners_.content, owners_.messages, "options_title");
    }

    [[nodiscard]] std::string_view getLayoutId() const override {
        return "options";
    }

    // Whoever is playing, Options shows the controls of the hero the menus name.
    void build(std::vector<SMenuLine> &lines) override {
        const engine::SMenuLayout &menu = getMenu().getMenuLayout();
        owners_.game.hero_number = static_cast<EHeroType>(menu.options_hero);
        for (const auto &[line, id] : kOptionsLines) {
            lines.push_back({.id = std::to_underlying(line),
                             .text = getLabel(owners_.content, owners_.messages, id)});
        }
    }

    // Credits, the last line.
    EMenuOutcome choose(int id, EMenuStep /*step*/) override {
        switch (static_cast<EOptionsLine>(id)) {
        case EOptionsLine::Gameplay:
            getMenu().showGameplayOptions();
            break;
        case EOptionsLine::Graphic:
            getMenu().configureGraphicsOptions();
            break;
        case EOptionsLine::Display:
            getMenu().configureDisplayOptions();
            break;
        case EOptionsLine::Sound:
            getMenu().configureSoundOptions();
            break;
        case EOptionsLine::Control:
            configureControls();
            break;
        case EOptionsLine::Cheats:
            quitNotPorted("CMenu", "showCheatsMenu");
        default:
            owners_.game.rollCredits();
            owners_.sound.configure();
            break;
        }
        return EMenuOutcome::Stay;
    }

private:
    // A control type left changed goes on to its bindings.
    void configureControls() {
        const EControlMode before = owners_.game.game_control;
        getMenu().configureCustomKeys();
        if (owners_.game.game_control != before) {
            getMenu().configureCustomKeyBindings();
        }
    }

    const SMenuOwners &owners_;
};

// The original's lines were Graphic, Sound and Control options, and Credits, and it left on
// Escape alone, not on the window closing. BW1 listed its difficulty lines here, before Credits;
// they are the Gameplay page's.
// deferred: the cheats, which nothing in the original lists (the decomp's cheats.h
//   nocturne_cheats_menu), with the cheats menu
// deferred: over the sound the pause menu holds, the menu music started without configure's
//   reset, and only the menu's own sounds stopped after it in place of reset (the decomp's
//   PAUSE_SOUND), with the pause menu's Options
// nocedit 0x00512d30
void CMenu::showOptionsScreen(int initialize_systems) {
    if (initialize_systems != 0) {
        owners_.sound.configure();
        moon_.init();
    }
    in_mission_ = initialize_systems != 0;
    owners_.game.saveClockTime();
    COptionsPage page(*this, owners_);
    runPage(page);
    in_mission_ = false;
    if (initialize_systems != 0) {
        moon_.free();
        owners_.sound.reset();
    }
    writeIniData(owners_.ini, owners_.ini_owners);
}

bool CMenu::getInMission() const {
    return in_mission_;
}

void CMenu::showGameplayOptions() {
    owners_.game.saveClockTime();
    CGameplayPage page(*this, owners_);
    runPage(page);
}

} // namespace nocturne::core
