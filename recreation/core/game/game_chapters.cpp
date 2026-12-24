#include "common/error/error.h"
#include "common/text/ascii.h"
#include "core/event/eventlist.h"
#include "core/frontend.h"
#include "core/game/chapterselectmode.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/inivar/inivar.h"
#include "core/level/levelloader.h"
#include "core/loadingscreen.h"
#include "core/mission/demonmission.h"
#include "engine/dosio/dosio.h"
#include "engine/ini/inifile.h"
#include "engine/package/gamecontent.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "shape/edittool/editortools.h"
#include "shape/edittool/picklist.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

[[noreturn]] void quitWithoutStorySelect() {
    common::displayErrorAndQuit("No package gives the story select's values");
}

constexpr std::string_view kIniSection = "Game";
constexpr int kNoSelection = -1;

struct SChoice {
    std::size_t story;
    std::size_t chapter;
    // The difficulty list's line, when the story select has one.
    std::optional<std::size_t> difficulty;
};

// A story is open when nocturne.ini holds its code.
bool isUnlocked(const engine::CIniFile &file, const engine::SGameStory &story) {
    return story.unlock && file.getInteger(story.unlock->key, 0) == story.unlock->code;
}

// What choosing a story and chapter reads, offers its lists with and remembers between them.
class CChapterChooser {
public:
    // title is the stories list's.
    CChapterChooser(const SChapterSelectOwners &owners, const engine::CDosIo &dosio,
                    std::span<const engine::SGameStory> stories,
                    std::span<const engine::SStoryDifficulty> difficulties, bool full_install,
                    bool show_chapters, std::string title)
        : owners_(owners), dosio_(dosio), stories_(stories), difficulties_(difficulties),
          full_install_(full_install), show_chapters_(show_chapters), title_(std::move(title)) {
        const engine::CIniFile file(owners.ini, kIniFilename, kIniSection);
        for (const engine::SGameStory &story : stories) {
            unlocked_.push_back(isUnlocked(file, story));
        }
        for (std::size_t i = 0; i < stories.size(); ++i) {
            if (isListed(stories[i])) {
                listed_.push_back(i);
            }
        }
    }

    // Backing out of a story's chapters or its difficulty offers the stories again.
    [[nodiscard]] std::optional<SChoice> choose() {
        for (;;) {
            shape::CPickList list(owners_.pick_list);
            const int line = pickStory(list);
            if (line < 0) {
                return std::nullopt;
            }
            const std::size_t index = listed_[static_cast<std::size_t>(line)];
            // Once opened, every story offers its chapters until START is left.
            if (unlocked_[index]) {
                show_chapters_ = true;
            }
            std::size_t chapter = 0;
            if (show_chapters_) {
                const int picked = pickChapter(list, stories_[index]);
                if (picked < 0) {
                    continue;
                }
                chapter = static_cast<std::size_t>(picked);
            }
            if (difficulties_.empty()) {
                return SChoice{.story = index, .chapter = chapter, .difficulty = std::nullopt};
            }
            const int difficulty = pickDifficulty(list, stories_[index]);
            if (difficulty >= 0) {
                return SChoice{.story = index,
                               .chapter = chapter,
                               .difficulty = static_cast<std::size_t>(difficulty)};
            }
        }
    }

private:
    // Once every story it requires is open.
    [[nodiscard]] bool isListed(const engine::SGameStory &story) const {
        return std::ranges::all_of(story.required_stories, [this](const std::string &id) {
            const auto found = std::ranges::find(stories_, id, &engine::SGameStory::id);
            return found != stories_.end() &&
                   unlocked_[static_cast<std::size_t>(found - stories_.begin())];
        });
    }

    [[nodiscard]] bool isMissionPresent(std::string_view mission) const {
        return dosio_.getFile("world", mission, platform::EFileMode::Read) != nullptr;
    }

    void add(shape::CPickList &list, std::string_view name) const {
        list.add(owners_.messages.getLocalizedString(name));
    }

    // A story whose first mission is missing is greyed out only in a whole install.
    int pickStory(shape::CPickList &list) const {
        for (const std::size_t index : listed_) {
            add(list, stories_[index].name);
        }
        for (std::size_t line = 0; full_install_ && line < listed_.size(); ++line) {
            if (!isMissionPresent(stories_[listed_[line]].chapters.front().mission)) {
                list.enableItem(static_cast<int>(line), false);
            }
        }
        return list.displayChoicesAndWaitForInput(title_, kNoSelection);
    }

    // The chapter's index in the story, or -1. The original took the line for the index, which
    // held only while the one chapter a partial install leaves out was the last.
    int pickChapter(shape::CPickList &list, const engine::SGameStory &story) const {
        list.clear();
        std::vector<std::size_t> offered;
        for (std::size_t i = 0; i < story.chapters.size(); ++i) {
            if (full_install_ || !story.chapters[i].needs_full_install) {
                add(list, story.chapters[i].name);
                offered.push_back(i);
            }
        }
        for (std::size_t line = 0; line < offered.size(); ++line) {
            if (!isMissionPresent(story.chapters[offered[line]].mission)) {
                list.enableItem(static_cast<int>(line), false);
            }
        }
        const int line = list.displayChoicesAndWaitForInput(
            owners_.messages.getLocalizedString(story.title), kNoSelection);
        return line < 0 ? line : static_cast<int>(offered[static_cast<std::size_t>(line)]);
    }

    // The difficulty's line under the story's title, or -1.
    int pickDifficulty(shape::CPickList &list, const engine::SGameStory &story) const {
        list.clear();
        for (const engine::SStoryDifficulty &difficulty : difficulties_) {
            add(list, difficulty.label);
        }
        return list.displayChoicesAndWaitForInput(owners_.messages.getLocalizedString(story.title),
                                                  kNoSelection);
    }

    const SChapterSelectOwners &owners_;
    const engine::CDosIo &dosio_;
    std::span<const engine::SGameStory> stories_;
    std::span<const engine::SStoryDifficulty> difficulties_;
    bool full_install_;
    bool show_chapters_;
    std::string title_;
    std::vector<bool> unlocked_;
    // The stories the list offers, by index.
    std::vector<std::size_t> listed_;
};

struct SStoryStart {
    const engine::SGameStory *story = nullptr;
    std::size_t chapter = 0;
};

// The story and chapter picked from the list, its difficulty set on the game; none when the list
// is cancelled. Without the probe file the install is partial: every story offers its chapters,
// the stories aren't greyed for a missing first mission, and chapters needing a full install
// aren't listed.
std::optional<SStoryStart> chooseFromList(const SChapterSelectOwners &owners,
                                          const engine::CDosIo &dosio,
                                          const engine::SGameContent &content,
                                          const engine::SStorySelect &story_list,
                                          EChapterSelectMode select_mode, CGame &game) {
    const bool full_install =
        dosio.getFile("", story_list.full_install_probe, platform::EFileMode::Read) != nullptr;
    CChapterChooser chooser(owners, dosio, content.stories, story_list.difficulties, full_install,
                            select_mode != EChapterSelectMode::kStories || !full_install,
                            getLabel(content, owners.messages, "choose_story"));
    const std::optional<SChoice> choice = chooser.choose();
    if (!choice) {
        return std::nullopt;
    }
    if (choice->difficulty) {
        const engine::SStoryDifficulty &difficulty = story_list.difficulties[*choice->difficulty];
        game.puzzle_difficulty_mode = difficulty.puzzle;
        game.combat_difficulty_mode = difficulty.combat;
    }
    return SStoryStart{.story = &content.stories[choice->story], .chapter = choice->chapter};
}

// The picture's index among the packages', or none.
int findLoadingPicture(const engine::SGameContent &content, std::string_view id) {
    const auto found = std::ranges::find(content.loading, id, &engine::SLoadingPicture::id);
    if (id.empty() || found == content.loading.end()) {
        return CLevelLoader::kNoImage;
    }
    return static_cast<int>(found - content.loading.begin());
}

} // namespace

// The stories are the packages'; the original's table had four acts, each opened by its code,
// and an epilogue listed once all four were. The original also sent START to the browser when
// pod.ini was there, put its lists in the menu font, which the main menu that calls it has them
// in already, and checked the chosen mission's file again, which the lists' greying of every
// missing one makes unneeded. As in the enhanced game, START always offers the lists, the
// browser only by its select mode (the decomp's NOCTURNE_AUTHENTIC_CHAPTER_SELECT), and the
// menu font is the player's Large or Small pick (the decomp's NOCTURNE_AUTHENTIC_MENU_FONT).
// The game's enemy and kill counts and its times start again from none.
// The events' game flags are cleared once the mission is chosen.
// A save the run asks for is loaded and played in its place, as loadGame plays one, and the
// editor's font is as it was after.
// BW2's direct_start plays the first story's first chapter with no list, whichever modifier is
// held but Control alone; its probe for a full install changed nothing.
// bw2 0x004bc840
// nocedit 0x004e1cb0
void CGame::showChapterSelect(const SChapterSelectOwners &owners, EChapterSelectMode select_mode) {
    damageable_enemy_count_ = 0;
    total_kill_count_ = 0;
    total_game_time_ = 0.0F;
    total_play_time_ = 0.0F;
    is_loading = false;
    const engine::SGameContent &content = owners_.content;
    const bool direct =
        requireFrontEndStyle("story select", content.front_end.story_select,
                             {kStoryListSelect, kDirectStartSelect}) == kDirectStartSelect;
    // The list's values, or none for a direct start.
    const engine::SStorySelect *select = nullptr;
    int loading_frames = 0;
    if (direct) {
        if (!content.direct_start) {
            quitWithoutStorySelect();
        }
        loading_frames = content.direct_start->loading_frames;
    } else {
        if (!content.story_select) {
            quitWithoutStorySelect();
        }
        select = &*content.story_select;
        loading_frames = select->loading_frames;
    }
    std::string filename;
    // The browser's mission has no story, and the loading screen picks a picture for it.
    int picture = CLevelLoader::kRandomImage;
    if (select_mode == EChapterSelectMode::kMissionBrowser) {
        if (!owners.editor_tools.showFileSelectionDialog(owners.file_selection,
                                                         "Select mission to play", "world", "*.msn",
                                                         filename, false)) {
            return;
        }
        chapter_year_ = 0;
        chapter_title_.clear();
        chapter_title_timer_ = 0.0F;
    } else {
        const engine::SGameStory *chosen = nullptr;
        std::size_t chapter = 0;
        if (direct) {
            if (content.stories.empty() || content.stories.front().chapters.empty()) {
                common::displayErrorAndQuit("No package gives a story to start");
            }
            chosen = &content.stories.front();
        } else {
            const std::optional<SStoryStart> start =
                chooseFromList(owners, owners_.dosio, content, *select, select_mode, *this);
            if (!start) {
                return;
            }
            chosen = start->story;
            chapter = start->chapter;
        }
        filename = chosen->chapters[chapter].mission;
        picture = findLoadingPicture(content, chosen->loading);
        chapter_year_ = chosen->year;
        chapter_title_ = owners.messages.getLocalizedString(chosen->title);
        chapter_title_timer_ =
            content.chapter_title ? static_cast<float>(content.chapter_title->seconds) : 0.0F;
    }
    owners.session.events.resetGameFlags();
    const bool keep_assets = common::equalsIgnoringAsciiCase(current_save_file_, filename);
    if (!keep_assets) {
        current_save_file_ = filename;
    }
    owners.loading_screen.show(loading_frames, false, picture);
    owners.mission.load(filename, keep_assets);
    if (!owners.mission.createHeros(nullptr)) {
        return;
    }
    // The original ran the mission whether or not it started.
    static_cast<void>(owners.mission.startMission());
    playMission(owners);
}

const std::string &CGame::getCurrentSaveFile() const {
    return current_save_file_;
}

const engine::CDosIo &CGame::getDosIo() const {
    return owners_.dosio;
}

} // namespace nocturne::core
