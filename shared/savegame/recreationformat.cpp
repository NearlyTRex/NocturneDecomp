#include "savegame/recreationformat.h"

#include "savegame/fields.h"
#include "savegame/numbers.h"
#include "savegame/save.h"
#include "savegame/saveerror.h"
#include "savegame/textlines.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::savegame {
namespace {

constexpr std::int64_t kFormatVersion = 1;
// Every section is still at its first version.
constexpr std::int64_t kSectionVersion = 1;
constexpr std::string_view kSectionStart = "section ";
constexpr std::string_view kEnd = "end";
constexpr const char *kTooNew = "the save is from a newer version of the game";
constexpr std::size_t kCraterPoints = 8;
constexpr std::size_t kRunsPerLine = 20;

// A section's lines as they are gathered.
class CSectionWriter {
public:
    void add(std::string_view key, std::initializer_list<std::string> values) {
        lines_.push_back(formatField(key, values));
    }
    void addTexts(std::string_view key, const std::vector<std::string> &texts) {
        for (const std::string &text : texts) {
            add(key, {quoteText(text)});
        }
    }
    void addLine(const std::string &line) {
        lines_.push_back(line);
    }
    [[nodiscard]] const std::vector<std::string> &getLines() const {
        return lines_;
    }

private:
    std::vector<std::string> lines_;
};

std::vector<std::string> gatherLines(const std::function<void(CSectionWriter &)> &write) {
    CSectionWriter out;
    write(out);
    return out.getLines();
}

std::string formatWhole(std::int64_t value) {
    return std::to_string(value);
}

void appendSection(std::string &text, std::string_view name,
                   const std::vector<std::string> &lines) {
    text += kSectionStart;
    text += name;
    text += ' ' + formatWhole(kSectionVersion) + ' ' + std::to_string(lines.size()) + '\n';
    for (const std::string &line : lines) {
        text += line;
        text += '\n';
    }
}

void writeOrigin(CSectionWriter &out, const SSave &save) {
    out.add("game", {quoteText(save.game)});
    out.addTexts("package", save.packages);
    out.add("writer", {quoteText(save.writer)});
}

void writeHeroes(CSectionWriter &out, const SHeroes &heroes) {
    out.add("local", {formatWhole(heroes.local)});
    out.addTexts("hero", heroes.names);
}

void writeEvents(CSectionWriter &out, const SEvents &events) {
    out.addTexts("event", events.events);
    out.addTexts("current_event", events.current_events);
    out.addTexts("persistent_event", events.persistent_events);
    for (const SEventTimer &timer : events.timers) {
        out.add("timer", {formatReal(timer.seconds), quoteText(timer.event)});
    }
    for (const SEventCounter &counter : events.counters) {
        out.add("counter", {formatWhole(counter.value), quoteText(counter.name)});
    }
    for (const SActorVariable &variable : events.actor_variables) {
        out.add("actor_variable", {quoteText(variable.variable), quoteText(variable.actor)});
    }
    out.addTexts("game_flag", events.game_flags);
}

void writeScript(CSectionWriter &out, const SScript &script) {
    out.add("letterbox", {formatWhole(script.letterbox)});
    out.add("letterbox_black", {formatReal(script.letterbox_black)});
    out.add("damage_allowed", {formatFlag(script.damage_allowed)});
    out.add("enemy_attack_allowed", {formatFlag(script.enemy_attack_allowed)});
    out.add("next_line", {formatWhole(script.next_line)});
    out.add("message", {quoteText(script.message)});
    if (script.command_seconds) {
        out.add("command_seconds", {formatReal(*script.command_seconds)});
    }
    if (script.dialogue_seconds) {
        out.add("dialogue_seconds", {formatReal(*script.dialogue_seconds)});
    }
    if (script.speaker) {
        out.add("speaker", {quoteText(*script.speaker)});
    }
    if (script.focus) {
        out.add("focus", {quoteText(*script.focus)});
    }
    out.add("focus_locked", {formatFlag(script.focus_locked)});
    for (const std::int64_t line : script.return_lines) {
        out.add("return_line", {formatWhole(line)});
    }
    if (script.crc) {
        out.add("crc", {formatWhole(*script.crc)});
    }
}

void writeCraters(CSectionWriter &out, const std::vector<SCrater> &craters) {
    for (const SCrater &crater : craters) {
        std::string line =
            formatField("crater", {formatWhole(crater.place), formatFlag(crater.has_smoke),
                                   formatReal(crater.smoke_delay), formatReal(crater.smoke_timer)});
        for (const SPoint &point : crater.points) {
            for (const double value : {point.x, point.y, point.z}) {
                line += ", " + formatReal(value);
            }
        }
        out.addLine(line);
    }
}

void writeLights(CSectionWriter &out, const std::vector<bool> &lights) {
    for (const bool light : lights) {
        out.add("master", {formatFlag(light)});
    }
}

void writeStats(CSectionWriter &out, const SStats &stats) {
    out.add("act_seconds", {formatReal(stats.act_seconds)});
    out.add("earlier_seconds", {formatReal(stats.earlier_seconds)});
    out.add("act_kills", {formatWhole(stats.act_kills)});
    out.add("earlier_kills", {formatWhole(stats.earlier_kills)});
    if (stats.end_seconds) {
        out.add("end_seconds", {formatReal(*stats.end_seconds)});
    }
    if (stats.music) {
        out.add("music", {quoteText(*stats.music)});
    }
}

void writeCameras(CSectionWriter &out, const std::vector<SCamera> &cameras) {
    for (const SCamera &camera : cameras) {
        if (camera.ambient && camera.group) {
            out.add("camera", {formatFlag(camera.enabled), formatReal(*camera.ambient),
                               formatWhole(*camera.group)});
        } else if (camera.ambient) {
            out.add("camera", {formatFlag(camera.enabled), formatReal(*camera.ambient)});
        } else {
            out.add("camera", {formatFlag(camera.enabled)});
        }
    }
}

void writeFieldNotes(CSectionWriter &out, const SFieldNotes &notes) {
    out.add("file", {quoteText(notes.file)});
    for (const SFieldNotesEntry &entry : notes.entries) {
        out.add("entry", {quoteText(entry.name), formatWhole(entry.kind)});
    }
    for (const SFieldNotesMap &map : notes.maps) {
        out.add("map", {quoteText(map.name), formatWhole(map.width), formatWhole(map.height)});
        out.addTexts("map_row", map.rows);
        out.addTexts("map_annotation", map.annotations);
    }
}

void writeWalks(CSectionWriter &out, const std::vector<SWalk> &walks) {
    for (const SWalk &walk : walks) {
        out.add("walk", {quoteText(walk.walker), quoteText(walk.target), quoteText(walk.door),
                         formatWhole(walk.state), formatReal(walk.near_distance),
                         formatReal(walk.behind_distance), formatReal(walk.timeout),
                         formatFlag(walk.turn)});
    }
}

void writeAutomap(CSectionWriter &out, const SAutomap &map) {
    out.add("geometry", {quoteText(map.geometry)});
    out.add("grid", {formatWhole(map.size_x), formatWhole(map.size_y), formatWhole(map.size_z)});
    out.add("complete", {formatFlag(map.complete)});
    for (std::size_t start = 0; start < map.runs.size(); start += kRunsPerLine) {
        const std::size_t end = std::min(start + kRunsPerLine, map.runs.size());
        std::string line = formatField("runs", {formatWhole(map.runs[start])});
        for (std::size_t index = start + 1; index < end; ++index) {
            line += ", " + formatWhole(map.runs[index]);
        }
        out.addLine(line);
    }
}

using CHandlers = std::map<std::string_view, std::function<void(const CField &)>>;

// Each line goes to its key's handler; a key with none is a later writer's, and passed over.
void readFields(const std::vector<std::string> &lines, const CHandlers &handlers) {
    for (const std::string &line : lines) {
        const CField field(line);
        if (const auto found = handlers.find(field.getKey()); found != handlers.end()) {
            found->second(field);
        }
    }
}

// Handlers for the commonest fields: a value kept, or one more in a list.
auto intoTexts(std::vector<std::string> &texts) {
    return [&texts](const CField &field) { texts.push_back(field.getText(0)); };
}
template <typename T>
auto intoText(T &text) {
    return [&text](const CField &field) { text = field.getText(0); };
}
template <typename T>
auto intoWhole(T &value) {
    return [&value](const CField &field) { value = field.getWhole(0); };
}
template <typename T>
auto intoReal(T &value) {
    return [&value](const CField &field) { value = field.getReal(0); };
}
auto intoFlag(bool &value) {
    return [&value](const CField &field) { value = field.getFlag(0); };
}

using CLines = std::vector<std::string>;

void readOrigin(const CLines &lines, SSave &save) {
    readFields(lines, {{"game", intoText(save.game)},
                       {"package", intoTexts(save.packages)},
                       {"writer", intoText(save.writer)}});
}

void readMission(const CLines &lines, SSave &save) {
    save.mission = lines;
}

void readHeroes(const CLines &lines, SSave &save) {
    readFields(lines,
               {{"local", intoWhole(save.heroes.local)}, {"hero", intoTexts(save.heroes.names)}});
}

void readEvents(const CLines &lines, SSave &save) {
    SEvents &events = save.events;
    readFields(lines, {{"event", intoTexts(events.events)},
                       {"current_event", intoTexts(events.current_events)},
                       {"persistent_event", intoTexts(events.persistent_events)},
                       {"timer",
                        [&](const CField &field) {
                            events.timers.push_back({field.getReal(0), field.getText(1)});
                        }},
                       {"counter",
                        [&](const CField &field) {
                            events.counters.push_back({field.getWhole(0), field.getText(1)});
                        }},
                       {"actor_variable",
                        [&](const CField &field) {
                            events.actor_variables.push_back({field.getText(0), field.getText(1)});
                        }},
                       {"game_flag", intoTexts(events.game_flags)}});
}

void readScript(const CLines &lines, SSave &save) {
    SScript &script = save.script;
    readFields(lines,
               {{"letterbox", intoWhole(script.letterbox)},
                {"letterbox_black", intoReal(script.letterbox_black)},
                {"damage_allowed", intoFlag(script.damage_allowed)},
                {"enemy_attack_allowed", intoFlag(script.enemy_attack_allowed)},
                {"next_line", intoWhole(script.next_line)},
                {"message", intoText(script.message)},
                {"command_seconds", intoReal(script.command_seconds)},
                {"dialogue_seconds", intoReal(script.dialogue_seconds)},
                {"speaker", intoText(script.speaker)},
                {"focus", intoText(script.focus)},
                {"focus_locked", intoFlag(script.focus_locked)},
                {"return_line",
                 [&](const CField &field) { script.return_lines.push_back(field.getWhole(0)); }},
                {"crc", intoWhole(script.crc)}});
}

SCrater readCrater(const CField &field) {
    constexpr std::size_t kFirstPoint = 4;
    constexpr std::size_t kPointValues = 3;
    SCrater crater{field.getWhole(0), field.getFlag(1), field.getReal(2), field.getReal(3), {}};
    for (std::size_t point = 0; point < kCraterPoints; ++point) {
        const std::size_t first = kFirstPoint + (point * kPointValues);
        crater.points.push_back(
            {field.getReal(first), field.getReal(first + 1), field.getReal(first + 2)});
    }
    return crater;
}

void readCraters(const CLines &lines, SSave &save) {
    std::vector<SCrater> &craters = save.craters.emplace();
    readFields(lines,
               {{"crater", [&](const CField &field) { craters.push_back(readCrater(field)); }}});
}

void readLights(const CLines &lines, SSave &save) {
    std::vector<bool> &lights = save.lights.emplace();
    readFields(lines,
               {{"master", [&](const CField &field) { lights.push_back(field.getFlag(0)); }}});
}

void readStats(const CLines &lines, SSave &save) {
    SStats &stats = save.stats.emplace();
    readFields(lines, {{"act_seconds", intoReal(stats.act_seconds)},
                       {"earlier_seconds", intoReal(stats.earlier_seconds)},
                       {"act_kills", intoWhole(stats.act_kills)},
                       {"earlier_kills", intoWhole(stats.earlier_kills)},
                       {"end_seconds", intoReal(stats.end_seconds)},
                       {"music", intoText(stats.music)}});
}

void readCameras(const CLines &lines, SSave &save) {
    std::vector<SCamera> &cameras = save.cameras.emplace();
    readFields(lines, {{"camera", [&](const CField &field) {
                            SCamera camera{field.getFlag(0), std::nullopt, std::nullopt};
                            if (field.getCount() > 1) {
                                camera.ambient = field.getReal(1);
                            }
                            if (field.getCount() > 2) {
                                camera.group = field.getWhole(2);
                            }
                            cameras.push_back(camera);
                        }}});
}

void readFieldNotes(const CLines &lines, SSave &save) {
    SFieldNotes &notes = save.field_notes.emplace();
    const auto last_map = [&]() -> SFieldNotesMap & {
        if (notes.maps.empty()) {
            throw CSaveError("the field notes have a map's row or annotation before any map");
        }
        return notes.maps.back();
    };
    readFields(lines, {{"file", intoText(notes.file)},
                       {"entry",
                        [&](const CField &field) {
                            notes.entries.push_back({field.getText(0), field.getWhole(1)});
                        }},
                       {"map",
                        [&](const CField &field) {
                            notes.maps.push_back(
                                {field.getText(0), field.getWhole(1), field.getWhole(2), {}, {}});
                        }},
                       {"map_row",
                        [&](const CField &field) { last_map().rows.push_back(field.getText(0)); }},
                       {"map_annotation", [&](const CField &field) {
                            last_map().annotations.push_back(field.getText(0));
                        }}});
}

void readWalks(const CLines &lines, SSave &save) {
    std::vector<SWalk> &walks = save.walks.emplace();
    readFields(lines, {{"walk", [&](const CField &field) {
                            walks.push_back({field.getText(0), field.getText(1), field.getText(2),
                                             field.getWhole(3), field.getReal(4), field.getReal(5),
                                             field.getReal(6), field.getFlag(7)});
                        }}});
}

void readAutomap(const CLines &lines, SSave &save) {
    SAutomap &map = save.automap.emplace();
    readFields(lines, {{"geometry", intoText(map.geometry)},
                       {"grid",
                        [&](const CField &field) {
                            map.size_x = field.getWhole(0);
                            map.size_y = field.getWhole(1);
                            map.size_z = field.getWhole(2);
                        }},
                       {"complete", intoFlag(map.complete)},
                       {"runs", [&](const CField &field) {
                            for (std::size_t index = 0; index < field.getCount(); ++index) {
                                map.runs.push_back(field.getWhole(index));
                            }
                        }}});
}

struct SSectionReader {
    std::string_view name;
    bool needed = false;
    void (*read)(const CLines &, SSave &) = nullptr;
};

constexpr std::array<SSectionReader, 12> kSections{{
    {"save", true, readOrigin},
    {"mission", true, readMission},
    {"heroes", true, readHeroes},
    {"events", true, readEvents},
    {"script", true, readScript},
    {"craters", false, readCraters},
    {"lights", false, readLights},
    {"stats", false, readStats},
    {"cameras", false, readCameras},
    {"field_notes", false, readFieldNotes},
    {"walks", false, readWalks},
    {"automap", false, readAutomap},
}};

struct SSectionHead {
    std::string name;
    std::int64_t version = 0;
    std::size_t lines = 0;
};

// "section <name> <version> <lines>"
SSectionHead readSectionHead(CTextLines &lines) {
    std::string_view line = lines.take();
    if (line.substr(0, kSectionStart.size()) != kSectionStart) {
        lines.fail("a section should start here");
    }
    line.remove_prefix(kSectionStart.size());
    const std::size_t name_end = std::min(line.find(' '), line.size());
    const std::size_t version_end = std::min(line.find(' ', name_end + 1), line.size());
    const std::optional<std::int64_t> version =
        parseWhole(line.substr(name_end, version_end - name_end));
    const std::optional<std::int64_t> count = parseWhole(line.substr(version_end));
    if (!version || !count || *count < 0) {
        lines.fail("a section's start can't be read");
    }
    return {std::string(line.substr(0, name_end)), *version, static_cast<std::size_t>(*count)};
}

void checkFormatVersion(CTextLines &lines) {
    const std::string_view first = lines.take();
    if (first.substr(0, kRecreationTextStart.size()) != kRecreationTextStart) {
        lines.fail("this isn't a save in the recreation's format");
    }
    const std::optional<std::int64_t> version =
        parseWhole(first.substr(kRecreationTextStart.size()));
    if (!version) {
        lines.fail("the format's version can't be read");
    }
    if (*version > kFormatVersion) {
        lines.fail(kTooNew);
    }
}

SSave readSections(CTextLines &lines) {
    checkFormatVersion(lines);
    SSave save;
    std::set<std::string, std::less<>> seen;
    while (lines.peek() != kEnd) {
        const SSectionHead head = readSectionHead(lines);
        if (!seen.insert(head.name).second) {
            lines.fail("the section '" + head.name + "' is there twice");
        }
        const auto *const section =
            std::find_if(kSections.begin(), kSections.end(),
                         [&](const SSectionReader &each) { return each.name == head.name; });
        if (section != kSections.end() && head.version > kSectionVersion) {
            lines.fail(kTooNew);
        }
        const CLines body = lines.takeMany(head.lines);
        if (section != kSections.end()) {
            section->read(body, save);
        }
    }
    for (const SSectionReader &section : kSections) {
        if (section.needed && seen.find(section.name) == seen.end()) {
            throw CSaveError("the section '" + std::string(section.name) + "' is missing");
        }
    }
    return save;
}

} // namespace

std::string writeRecreationText(const SSave &save) {
    std::string text(kRecreationTextStart);
    text += formatWhole(kFormatVersion) + '\n';
    const auto write = [&text](std::string_view name, const auto &writer, const auto &part) {
        appendSection(text, name, gatherLines([&](CSectionWriter &out) { writer(out, part); }));
    };
    const auto write_optional = [&write](std::string_view name, const auto &writer,
                                         const auto &part) {
        if (part) {
            write(name, writer, *part);
        }
    };
    write("save", writeOrigin, save);
    appendSection(text, "mission", save.mission);
    write("heroes", writeHeroes, save.heroes);
    write("events", writeEvents, save.events);
    write("script", writeScript, save.script);
    write_optional("craters", writeCraters, save.craters);
    write_optional("lights", writeLights, save.lights);
    write_optional("stats", writeStats, save.stats);
    write_optional("cameras", writeCameras, save.cameras);
    write_optional("field_notes", writeFieldNotes, save.field_notes);
    write_optional("walks", writeWalks, save.walks);
    write_optional("automap", writeAutomap, save.automap);
    text += kEnd;
    text += '\n';
    return text;
}

SReadResult readRecreationText(std::string_view text) {
    CTextLines lines(text);
    try {
        return {readSections(lines), {}};
    } catch (const CSaveError &error) {
        return {std::nullopt, error.what()};
    }
}

} // namespace nocturne::savegame
