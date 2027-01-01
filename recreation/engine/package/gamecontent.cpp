#include "engine/package/gamecontent.h"

#include "common/text/ascii.h"

#include <algorithm>
#include <format>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::engine {
namespace {

// The sets' table for the sets without their own.
constexpr std::string_view kDefaultSet = "default";

template <typename T>
void mergeValue(std::optional<T> &into, const std::optional<T> &from) {
    if (from) {
        into = from;
    }
}

// Each of from's replaces into's with its id, or goes at the end.
template <typename T>
void mergeById(std::vector<T> &into, const std::vector<T> &from) {
    for (const T &item : from) {
        const auto found = std::ranges::find(into, item.id, &T::id);
        if (found == into.end()) {
            into.push_back(item);
        } else {
            *found = item;
        }
    }
}

// Whether the set's name is name, ignoring case.
auto isSetNamed(std::string_view name) {
    return [name](const SSetMeaning &set) { return common::equalsIgnoringAsciiCase(set.id, name); };
}

// The set's meaning by its name, or none.
const SSetMeaning *findSet(const std::vector<SSetMeaning> &sets, std::string_view name) {
    const auto found = std::ranges::find_if(sets, isSetNamed(name));
    return found == sets.end() ? nullptr : &*found;
}

// Each of from's replaces into's with its name, or goes at the end.
void mergeSets(std::vector<SSetMeaning> &into, const std::vector<SSetMeaning> &from) {
    for (const SSetMeaning &set : from) {
        const auto found = std::ranges::find_if(into, isSetNamed(set.id));
        if (found == into.end()) {
            into.push_back(set);
        } else {
            *found = set;
        }
    }
}

void noteMissingReferences(const SGameContent &content, std::vector<std::string> &notes) {
    for (const SSetMeaning &set : content.sets) {
        if (set.act_stats &&
            !std::ranges::contains(content.act_stats, *set.act_stats, &SActStats::id)) {
            notes.push_back(std::format("the set {} names act stats {} no package has", set.id,
                                        *set.act_stats));
        }
    }
    if (const std::optional<SFinishedAct> &finished = content.finished_act;
        finished && finished->act_stats && findActStats(content, *finished->act_stats) == nullptr) {
        notes.push_back(std::format("the finished act names act stats {} no package has",
                                    *finished->act_stats));
    }
    for (const SGameStory &story : content.stories) {
        if (!story.loading.empty() &&
            !std::ranges::contains(content.loading, story.loading, &SLoadingPicture::id)) {
            notes.push_back(std::format("the story {} names a loading picture {} no package has",
                                        story.id, story.loading));
        }
        for (const std::string &required : story.required_stories) {
            if (!std::ranges::contains(content.stories, required, &SGameStory::id)) {
                notes.push_back(std::format("the story {} needs a story {} no package has, so it "
                                            "isn't listed",
                                            story.id, required));
            }
        }
    }
}

} // namespace

SMergedGameContent mergeGameContent(std::span<const SGameContent *const> in_order) {
    SMergedGameContent merged;
    SGameContent &content = merged.content;
    for (const SGameContent *from : in_order) {
        mergeValue(content.title, from->title);
        mergeValue(content.front_end.title_backdrop, from->front_end.title_backdrop);
        mergeValue(content.front_end.loading_indicator, from->front_end.loading_indicator);
        mergeValue(content.front_end.credits, from->front_end.credits);
        mergeValue(content.front_end.story_select, from->front_end.story_select);
        mergeValue(content.copyright, from->copyright);
        mergeValue(content.death_banner, from->death_banner);
        mergeValue(content.iris, from->iris);
        mergeValue(content.battery, from->battery);
        mergeValue(content.battery_gauge, from->battery_gauge);
        mergeValue(content.difficulty, from->difficulty);
        mergeValue(content.flashlight, from->flashlight);
        mergeValue(content.script, from->script);
        mergeValue(content.death, from->death);
        mergeValue(content.next_mission, from->next_mission);
        mergeValue(content.save_format, from->save_format);
        mergeValue(content.finished_act, from->finished_act);
        mergeValue(content.automap, from->automap);
        mergeValue(content.flame, from->flame);
        mergeValue(content.smoke, from->smoke);
        mergeValue(content.bullet_holes, from->bullet_holes);
        mergeValue(content.blood, from->blood);
        mergeValue(content.walk_timeout, from->walk_timeout);
        mergeSets(content.sets, from->sets);
        mergeValue(content.health_bar, from->health_bar);
        mergeValue(content.inventory_panel, from->inventory_panel);
        mergeById(content.inventory_views, from->inventory_views);
        mergeValue(content.inventory_detail_view, from->inventory_detail_view);
        mergeById(content.weapons, from->weapons);
        mergeValue(content.status_bars, from->status_bars);
        mergeValue(content.message_line, from->message_line);
        mergeValue(content.credits, from->credits);
        mergeById(content.act_stats, from->act_stats);
        mergeValue(content.menu, from->menu);
        mergeById(content.fonts, from->fonts);
        mergeValue(content.controls, from->controls);
        mergeValue(content.list, from->list);
        mergeValue(content.dialog, from->dialog);
        mergeValue(content.automap_look, from->automap_look);
        mergeValue(content.startup, from->startup);
        mergeValue(content.sky_scene, from->sky_scene);
        mergeValue(content.figure_scene, from->figure_scene);
        mergeValue(content.tiled_scroll, from->tiled_scroll);
        mergeById(content.loading, from->loading);
        mergeValue(content.loading_min_seconds, from->loading_min_seconds);
        mergeValue(content.moon_indicator, from->moon_indicator);
        mergeValue(content.progress_bar_indicator, from->progress_bar_indicator);
        mergeValue(content.icon_indicator, from->icon_indicator);
        mergeById(content.stories, from->stories);
        mergeValue(content.story_select, from->story_select);
        mergeValue(content.direct_start, from->direct_start);
        mergeValue(content.chapter_title, from->chapter_title);
        for (const auto &[english, text] : from->labels) {
            content.labels.insert_or_assign(english, text);
        }
        for (const auto &[language, table] : from->translations) {
            TranslationTable &into = content.translations[language];
            for (const auto &[english, translated] : table) {
                into.insert_or_assign(english, translated);
            }
        }
    }
    noteMissingReferences(content, merged.notes);
    if (content.automap && !content.automap_look) {
        merged.notes.emplace_back("the automap has no [looks.automap] in any package, so the game "
                                  "has no automap");
        content.automap.reset();
    }
    return merged;
}

const SSetMeaning *findSetMeaning(const SGameContent &content, std::string_view set_name) {
    const SSetMeaning *set = findSet(content.sets, set_name);
    return set == nullptr ? findSet(content.sets, kDefaultSet) : set;
}

const SActStats *findActStats(const SGameContent &content, std::string_view id) {
    const auto found = std::ranges::find(content.act_stats, id, &SActStats::id);
    return found == content.act_stats.end() ? nullptr : &*found;
}

} // namespace nocturne::engine
