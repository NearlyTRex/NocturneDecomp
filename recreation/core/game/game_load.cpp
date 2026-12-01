#include "common/text/ascii.h"
#include "common/text/scanformat.h"
#include "common/text/textlines.h"
#include "common/text/textscanner.h"
#include "core/actor/actor_functions.h"
#include "core/dfont/dfont.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/game.h"
#include "core/game/savefile.h"
#include "core/gore/gore.h"
#include "core/hero/hero.h"
#include "core/level/levelloader.h"
#include "core/loadingscreen.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "engine/dosio/dosio.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"

#include <format>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// The frames the loading screen counts out for a save, in every game.
constexpr int kLoadingFrames = 9;
// What a save older than any that can be loaded starts with.
constexpr std::string_view kOldSaveStart = "CInventory";
constexpr int kOldestSaveVersion = 3;
// The one version that held the gore after the script, and those that first held the fire
// effects, the master lights, the game's stats and the set's state.
constexpr int kGoreSaveVersion = 4;
constexpr int kFireSaveVersion = 7;
constexpr int kLightSaveVersion = 6;
constexpr int kStatsSaveVersion = 8;
constexpr int kSetStateSaveVersion = 9;
// A hero's name when its line holds none.
constexpr std::string_view kCorruptHeroName = "(file corrupt)";

// The save's version, after the line before it; none for one too old to load.
std::optional<int> readSaveVersion(common::CTextScanner &scanner) {
    if (common::startsWithIgnoringAsciiCase(scanner.readLine(), kOldSaveStart)) {
        return std::nullopt;
    }
    int version = 0;
    common::scanFormat(scanner, "%d\n", version);
    if (version < kOldestSaveVersion) {
        return std::nullopt;
    }
    return version;
}

} // namespace

// The original decompressed the save through save\$$SAVE$$.TMP, removed before and after; here it
// is decompressed as it is read, which leaves none of that file's errors, nor the check that the
// whole stream was read. Its other mode, for the editor's actor import, read a save without
// playing it. Loading is over however the load ends, where the original's error boxes left it set.
// An old save, a hero not found or a fifth hero ends the load: the original went round again for
// the same file after an old one, read on from the file it had closed after a missing hero, and
// wrote past its list for a fifth. The local hero is the first, as getLocalHero has it, whatever
// the save's index says.
// deferred: asking for a save when none is given: the save list, or with Ctrl the file dialog
//   offering the last .noc (the decomp's SAVE_SLOTS), and asking again after an old save, with the
//   main menu's LOAD and CONTINUE
// deferred: clearing the events' game flags first, with CEventList::resetGameFlags
// deferred: the light filters the script added before its first wait put back (the decomp's
//   LIGHT_FILTER_LOAD), with C3DSLight::addFilter
// deferred: emptying the gore for a save before version 4, with CGore::reset
// deferred: starting the fire effects again for a save before version 7, with CFireEffect::init
// deferred: the rooms the automap has seen (the decomp's AUTOMAP), with the automap
// deferred: BW1-3's field notes cleared before and after, and read at version 10, with
//   CFieldNotes
// deferred: BW3's .sav saves, their longer stats and the JustLoadedGame event raised before the
//   mission runs, with a manifest key for the save's layout
// nocedit 0x004e12b0
// nocturne 0x004a4170
// bw1 0x004d6990
// bw2 0x004bbf70
// bw3 0x004bdfb0
void CGame::loadGame(const SChapterSelectOwners &owners, std::string_view save_filename) {
    engine::CBitFont *const font = owners.editor_tools.getEditorFont();
    owners.editor_tools.setEditorFont(owners_.fonts.getMenuFont());
    is_loading = true;
    if (readSave(owners, save_filename)) {
        playMission(owners);
    }
    is_loading = false;
    owners.editor_tools.setEditorFont(font);
}

void CGame::playMission(const SChapterSelectOwners &owners) {
    engine::CBitFont *const font = owners.editor_tools.getEditorFont();
    owners.mission.run(*this, owners.session);
    while (const std::optional<std::string> reload =
               std::exchange(chapter_reload_filename_, std::nullopt)) {
        owners.editor_tools.setEditorFont(owners_.fonts.getMenuFont());
        is_loading = true;
        if (!readSave(owners, *reload)) {
            break;
        }
        owners.mission.run(*this, owners.session);
    }
    is_loading = false;
    owners.editor_tools.setEditorFont(font);
}

bool CGame::readSave(const SChapterSelectOwners &owners, std::string_view filename) {
    owners.loading_screen.show(kLoadingFrames, false, CLevelLoader::kRandomImage);
    const std::optional<std::string> file = owners_.dosio.readFile(kSaveDirectory, filename);
    if (!file) {
        owners.editor_tools.showError(
            owners.messages.getLocalizedString("Can't open saved game file."));
        return false;
    }
    const bool keep_assets = common::equalsIgnoringAsciiCase(current_save_file_, filename);
    if (!keep_assets) {
        current_save_file_ = filename;
    }
    const std::string text = common::toTextMode(decompressSave(std::as_bytes(std::span(*file))));
    common::CTextScanner scanner(text);
    const std::optional<int> version = readSaveVersion(scanner);
    if (!version) {
        owners.editor_tools.showMessage(
            std::format("Can't load old save game file {}.  Sorry.", filename));
        return false;
    }
    owners.mission.readMissionFile(scanner, keep_assets);
    if (!readSaveHeroes(owners, scanner) || !owners.mission.startMission()) {
        return false;
    }
    readSaveState(owners.session, scanner, *version);
    return true;
}

bool CGame::readSaveHeroes(const SChapterSelectOwners &owners, common::CTextScanner &scanner) {
    scanner.skipLine();
    int count = 0;
    // Which hero this machine played, which the first always is here.
    int saved_local_index = 0;
    common::scanFormat(scanner, "%d, %d\n", count, saved_local_index);
    std::vector<CHero *> heroes;
    for (int index = 0; index < count; ++index) {
        std::string name(kCorruptHeroName);
        common::scanFormat(scanner, "%[^\n]\n", name);
        auto *const hero = castToClass<CHero>(owners.mission.findActorByName(name));
        if (hero == nullptr || heroes.size() == CDemonMission::kMaxHeroes) {
            owners.editor_tools.showError(std::format("Can't find hero {}.  Sorry.", name));
            return false;
        }
        heroes.push_back(hero);
    }
    owners.mission.setHeroes(heroes);
    return true;
}

void CGame::readSaveState(const SGameSessionOwners &session, common::CTextScanner &scanner,
                          int version) {
    session.events.loadState(scanner);
    session.script.loadState(scanner);
    if (version == kGoreSaveVersion) {
        CGore::load(scanner);
    }
    if (version >= kFireSaveVersion) {
        CFireEffect::load(scanner);
    }
    saved_light_states_.reset();
    if (version >= kLightSaveVersion) {
        saved_light_states_ = CDemonSet::readMasterLightStates(scanner);
    }
    if (version >= kStatsSaveVersion) {
        loadGameStats(scanner);
    }
    if (version >= kSetStateSaveVersion && !session.set.loadStateInfo(scanner)) {
        session.editor_tools.showWarning(
            "The set has changed since you saved you game last.\nThere "
            "might be problems with the virtual director.");
    }
}

} // namespace nocturne::core
