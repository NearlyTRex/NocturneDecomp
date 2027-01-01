#include "savegame/numbers.h"
#include "savegame/originalformat.h"
#include "savegame/originallayout.h"
#include "savegame/save.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iterator>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::savegame {
namespace {

constexpr std::array<SOriginalLayout, 4> kLayouts{{
    {"nocturne", 9, 1, 0, "noc"},
    {"blairwitch1", 10, 3, 2, "noc"},
    {"blairwitch2", 10, 1, 1, "noc"},
    {"blairwitch3", 12, 3, 2, "sav"},
}};

class CTextWriter {
public:
    void line(std::initializer_list<std::string_view> parts) {
        for (const std::string_view part : parts) {
            text_ += part;
        }
        text_ += '\n';
    }
    void whole(std::int64_t value) {
        line({std::to_string(value)});
    }
    void count(std::size_t value) {
        line({std::to_string(value)});
    }
    // A value under its comment.
    void value(std::string_view comment, std::string_view value) {
        line({comment});
        line({value});
    }
    [[nodiscard]] const std::string &getText() const {
        return text_;
    }

private:
    std::string text_;
};

const char *flagDigit(bool flag) {
    return flag ? "1" : "0";
}

// An empty name would be a line the games can't read back, so it is left out.
void writeNames(CTextWriter &out, std::string_view comment, const std::vector<std::string> &names) {
    std::vector<std::string> kept;
    std::copy_if(names.begin(), names.end(), std::back_inserter(kept),
                 [](const std::string &name) { return !name.empty(); });
    out.line({comment});
    out.count(kept.size());
    for (const std::string &name : kept) {
        out.line({name});
    }
}

void writeHeader(CTextWriter &out, const SOriginalLayout &layout) {
    std::string extension(layout.extension);
    std::transform(extension.begin(), extension.end(), extension.begin(),
                   [](char letter) { return static_cast<char>(letter - 'a' + 'A'); });
    out.line({"// .", extension, " file version"});
    out.whole(layout.save_version);
}

void writeHeroes(CTextWriter &out, const SHeroes &heroes) {
    out.line({"// Hero count, local hero index, hero list"});
    out.line({std::to_string(heroes.names.size()), ", ", std::to_string(heroes.local)});
    for (const std::string &name : heroes.names) {
        out.line({name});
    }
}

void writeEvents(CTextWriter &out, const SEvents &events) {
    out.value("// CEventList version", std::to_string(kEventsVersion));
    writeNames(out, "// eventCount, list", events.events);
    writeNames(out, "// currentEventCount, list", events.current_events);
    writeNames(out, "// persistentEventCount, list", events.persistent_events);
    std::vector<std::string> timers;
    timers.reserve(events.timers.size());
    for (const SEventTimer &timer : events.timers) {
        timers.push_back(timer.event.empty() ? ""
                                             : formatFixed(timer.seconds) + ", " + timer.event);
    }
    writeNames(out, "// timerCount, list(duration, name)", timers);
    std::vector<std::string> counters;
    counters.reserve(events.counters.size());
    for (const SEventCounter &counter : events.counters) {
        counters.push_back(
            counter.name.empty() ? "" : std::to_string(counter.value) + ", " + counter.name);
    }
    writeNames(out, "// counterCount, list(value, name)", counters);
    out.line({"// actorVarCount, list(varName, actorName)"});
    out.count(events.actor_variables.size());
    for (const SActorVariable &variable : events.actor_variables) {
        out.line({"\"", variable.variable, "\", \"", variable.actor, "\""});
    }
    writeNames(out, "// gameFlagCount, list", events.game_flags);
}

void writeActor(CTextWriter &out, std::string_view comment,
                const std::optional<std::string> &actor) {
    out.line({comment});
    out.line({"\"", actor ? std::string_view(*actor) : kNoActor, "\""});
}

// The message is read back up to its first quote, so one inside it is written as an apostrophe.
void writeScript(CTextWriter &out, const SScript &script) {
    std::string message = script.message;
    std::replace(message.begin(), message.end(), '"', '\'');
    out.value("// CScript version", std::to_string(kScriptVersion));
    out.value("// gGame->letterboxMode", std::to_string(script.letterbox));
    out.value("// gGame->allowDamageFlag", flagDigit(script.damage_allowed));
    out.value("// gGame->allowEnemyAttackFlag", flagDigit(script.enemy_attack_allowed));
    out.value("// letterBoxBlackT", formatReal(script.letterbox_black));
    out.value("// nextCmd", std::to_string(script.next_line));
    out.value("// currentMessage", "\"" + message + "\"");
    out.value("// cmdTimer", formatReal(script.command_seconds.value_or(kNoTimer)));
    out.value("// dialogWavTime", formatReal(script.dialogue_seconds.value_or(kNoTimer)));
    writeActor(out, "// whoIsSpeaking", script.speaker);
    writeActor(out, "// focusActor", script.focus);
    out.value("// focusActorLocked", flagDigit(script.focus_locked));
    out.value("// callStack count, list", std::to_string(script.return_lines.size()));
    for (const std::int64_t line : script.return_lines) {
        out.whole(line);
    }
    out.value("// CRC", std::to_string(script.crc.value_or(0)));
}

void writeCrater(CTextWriter &out, const SCrater *crater) {
    const SCrater none;
    const SCrater &shown = crater == nullptr ? none : *crater;
    out.line({flagDigit(crater != nullptr), ",", flagDigit(shown.has_smoke), ",",
              formatFixed(shown.smoke_delay), ",", formatFixed(shown.smoke_timer)});
    std::vector<SPoint> points = shown.points;
    points.resize(kCraterPointCount);
    for (const SPoint &point : points) {
        out.line({formatFixed(point.x), ",", formatFixed(point.y), ",", formatFixed(point.z)});
    }
}

void writeCraters(CTextWriter &out, const std::vector<SCrater> &craters) {
    out.value("Fire state", "1");
    for (std::size_t place = 0; place < kCraterCount; ++place) {
        const auto found = std::find_if(craters.begin(), craters.end(), [&](const SCrater &each) {
            return each.place == static_cast<std::int64_t>(place);
        });
        writeCrater(out, found == craters.end() ? nullptr : &*found);
    }
}

void writeLights(CTextWriter &out, const std::vector<bool> &lights) {
    out.value("Light state", std::to_string(lights.size()));
    for (const bool light : lights) {
        out.line({flagDigit(light)});
    }
}

void writeStats(CTextWriter &out, const SStats &stats, bool with_long) {
    const std::string seconds =
        formatFixed(stats.act_seconds) + "," + formatFixed(stats.earlier_seconds) + ",";
    const std::string kills =
        std::to_string(stats.act_kills) + "," + std::to_string(stats.earlier_kills);
    out.line({"Game stats"});
    if (with_long) {
        out.line({seconds, formatFixed(stats.end_seconds.value_or(0)), ",", kills});
        out.line({stats.music.value_or("")});
    } else {
        out.line({seconds, kills});
    }
}

// BW1 and BW3 leave a set's two camera comments unread when it has no cameras, so they are left
// out then.
void writeSetState(CTextWriter &out, const std::vector<SCamera> &cameras, int version) {
    out.value("// Set state version", std::to_string(version));
    out.value("// Camera count, enabled list", std::to_string(cameras.size()));
    for (const SCamera &camera : cameras) {
        out.line({flagDigit(camera.enabled)});
    }
    if (version < kCameraGroupVersion || cameras.empty()) {
        return;
    }
    out.line({"// Camera ambient light"});
    for (const SCamera &camera : cameras) {
        out.line({formatReal(camera.ambient.value_or(0))});
    }
    out.line({"// Camera groups"});
    for (const SCamera &camera : cameras) {
        out.whole(camera.group.value_or(0));
    }
}

void writeFieldNotesMap(CTextWriter &out, const SFieldNotesMap &map) {
    out.line({"// map entry name, xSize, ySize"});
    out.line({map.name, ", ", std::to_string(map.width), ", ", std::to_string(map.height)});
    out.line({"\t// map coverage data"});
    for (const std::string &row : map.rows) {
        out.line({"\t\t", row});
    }
    out.line({"\t// map annotation count, list"});
    out.line({"\t", std::to_string(map.annotations.size())});
    for (const std::string &annotation : map.annotations) {
        out.line({"\t\t", annotation});
    }
}

void writeFieldNotes(CTextWriter &out, const SFieldNotes &notes, int version) {
    out.line({kFieldNotesBegin, " ------------------------------"});
    out.value("// field notes file version", std::to_string(version));
    out.value("// filename", "\"" + notes.file + "\"");
    out.value("// entry count, list(\"name\", type)", std::to_string(notes.entries.size()));
    for (const SFieldNotesEntry &entry : notes.entries) {
        out.line({"\"", entry.name, "\", ", std::to_string(entry.kind)});
    }
    if (version >= kFieldNotesMapsVersion) {
        out.value("// map coverage count", std::to_string(notes.maps.size()));
        for (const SFieldNotesMap &map : notes.maps) {
            writeFieldNotesMap(out, map);
        }
    }
    out.line({kFieldNotesEnd, " --------------------------------"});
}

void writeBlock(CTextWriter &out, std::string_view label, const std::vector<std::string> &lines) {
    out.line({kBlockBegin, label, " ", std::to_string(lines.size())});
    for (const std::string &line : lines) {
        out.line({line});
    }
    out.line({kBlockEnd, label});
}

void writeAutomapBlock(CTextWriter &out, const SAutomap &map) {
    constexpr std::size_t kRunsPerLine = 20;
    std::vector<std::string> lines{
        map.geometry, std::to_string(map.size_x) + "," + std::to_string(map.size_y) + "," +
                          std::to_string(map.size_z) + "," + flagDigit(map.complete)};
    for (std::size_t index = 0; index < map.runs.size(); ++index) {
        if (index % kRunsPerLine == 0) {
            lines.push_back(std::to_string(map.runs[index]));
        } else {
            lines.back() += " " + std::to_string(map.runs[index]);
        }
    }
    writeBlock(out, kAutomapBlock, lines);
}

void writeWalksBlock(CTextWriter &out, const std::vector<SWalk> &walks) {
    const auto quoted = [](const std::string &name) {
        return "\"" + (name.empty() ? std::string(kNoActor) : name) + "\",";
    };
    std::vector<std::string> lines;
    lines.reserve(walks.size());
    for (const SWalk &walk : walks) {
        lines.push_back(quoted(walk.walker) + quoted(walk.target) + quoted(walk.door) +
                        std::to_string(walk.state) + "," + formatReal(walk.near_distance) + "," +
                        formatReal(walk.behind_distance) + "," + formatReal(walk.timeout) + "," +
                        flagDigit(walk.turn));
    }
    writeBlock(out, kWalksBlock, lines);
}

// Only where every camera has both: a line left out would put the rest on the wrong cameras.
void writeCamerasBlock(CTextWriter &out, const std::vector<SCamera> &cameras) {
    std::vector<std::string> lines;
    for (const SCamera &camera : cameras) {
        if (!camera.ambient || !camera.group) {
            return;
        }
        lines.push_back(formatReal(*camera.ambient) + "," + std::to_string(*camera.group));
    }
    if (!lines.empty()) {
        writeBlock(out, kCamerasBlock, lines);
    }
}

} // namespace

const SOriginalLayout *findOriginalLayout(std::string_view game) {
    const auto *const found =
        std::find_if(kLayouts.begin(), kLayouts.end(),
                     [game](const SOriginalLayout &layout) { return layout.game == game; });
    return found == kLayouts.end() ? nullptr : &*found;
}

std::string writeOriginalText(const SSave &save, const SOriginalLayout &layout) {
    CTextWriter out;
    writeHeader(out, layout);
    for (const std::string &line : save.mission) {
        out.line({line});
    }
    writeHeroes(out, save.heroes);
    writeEvents(out, save.events);
    writeScript(out, save.script);
    writeCraters(out, save.craters.value_or(std::vector<SCrater>()));
    writeLights(out, save.lights.value_or(std::vector<bool>()));
    writeStats(out, save.stats.value_or(SStats()), layout.save_version >= kLongStatsVersion);
    writeSetState(out, save.cameras.value_or(std::vector<SCamera>()), layout.set_state_version);
    if (layout.field_notes_version > 0) {
        writeFieldNotes(out, save.field_notes.value_or(SFieldNotes()), layout.field_notes_version);
    }
    return out.getText();
}

std::string writeTextWithBlocks(const SSave &save, const SOriginalLayout &layout) {
    CTextWriter blocks;
    if (save.automap) {
        writeAutomapBlock(blocks, *save.automap);
    }
    if (save.walks) {
        writeWalksBlock(blocks, *save.walks);
    }
    if (layout.set_state_version < kCameraGroupVersion) {
        writeCamerasBlock(blocks, save.cameras.value_or(std::vector<SCamera>()));
    }
    return writeOriginalText(save, layout) + blocks.getText();
}

} // namespace nocturne::savegame
