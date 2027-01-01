#include "savegame/numbers.h"
#include "savegame/originalformat.h"
#include "savegame/originallayout.h"
#include "savegame/save.h"
#include "savegame/saveerror.h"
#include "savegame/textlines.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::savegame {
namespace {

bool startsWith(std::string_view text, std::string_view start) {
    return text.substr(0, start.size()) == start;
}

std::string_view trimIndent(std::string_view line) {
    line.remove_prefix(std::min(line.find_first_not_of(" \t"), line.size()));
    return line;
}

std::vector<std::string_view> split(std::string_view line, char separator) {
    std::vector<std::string_view> parts;
    std::size_t start = 0;
    for (std::size_t end = line.find(separator); end != std::string_view::npos;
         end = line.find(separator, start)) {
        parts.push_back(line.substr(start, end - start));
        start = end + 1;
    }
    parts.push_back(line.substr(start));
    return parts;
}

// What is between the line's first quote and its last; the line itself without two.
std::string unquote(std::string_view line) {
    const std::size_t first = line.find('"');
    const std::size_t last = line.rfind('"');
    if (first == last) {
        return std::string(line);
    }
    return std::string(line.substr(first + 1, last - first - 1));
}

std::int64_t toWhole(const CTextLines &lines, std::string_view text) {
    const std::optional<std::int64_t> value = parseWhole(text);
    if (!value) {
        lines.fail("a whole number should be here");
    }
    return *value;
}

double toReal(const CTextLines &lines, std::string_view text) {
    const std::optional<double> value = parseReal(text);
    if (!value) {
        lines.fail("a number should be here");
    }
    return *value;
}

// The line's values between its commas, which must be this many or more.
std::vector<std::string_view> takeValues(CTextLines &lines, std::size_t least) {
    std::vector<std::string_view> values = split(lines.take(), ',');
    if (values.size() < least) {
        lines.fail("the line has too few values");
    }
    return values;
}

std::int64_t takeWhole(CTextLines &lines) {
    return toWhole(lines, lines.take());
}

std::size_t takeCount(CTextLines &lines) {
    const std::int64_t count = takeWhole(lines);
    if (count < 0) {
        lines.fail("a count is below 0");
    }
    return static_cast<std::size_t>(count);
}

void expect(CTextLines &lines, std::string_view start) {
    if (!startsWith(trimIndent(lines.take()), start)) {
        lines.fail("'" + std::string(start) + "' should be here");
    }
}

// The line under a comment.
std::string_view takeUnder(CTextLines &lines, std::string_view comment) {
    expect(lines, comment);
    return lines.take();
}

std::int64_t takeWholeUnder(CTextLines &lines, std::string_view comment) {
    return toWhole(lines, takeUnder(lines, comment));
}

std::size_t takeCountUnder(CTextLines &lines, std::string_view comment) {
    expect(lines, comment);
    return takeCount(lines);
}

// The mission block's lines, kept as they are; only their counts are followed.
class CMissionReader {
public:
    explicit CMissionReader(CTextLines &lines) : lines_(lines) {}

    std::vector<std::string> read() {
        constexpr std::int64_t kClassesVersion = 3;
        constexpr std::int64_t kNoSkipVersion = 4;
        constexpr std::int64_t kCarriedVersion = 6;
        constexpr std::int64_t kGoreVersion = 7;
        keepComment("// mission version, actor version");
        const std::int64_t version = toWhole(lines_, split(keep(), ',').front());
        keepComment("// Root name of mission");
        keep();
        keepComment("// setList");
        keepMany(keepCount());
        if (version >= kClassesVersion) {
            keepComment("// actorTypeList");
            keepMany(keepCount());
        }
        keepComment("// actor count");
        const std::size_t actors = keepCount();
        std::size_t carried = 0;
        if (version >= kCarriedVersion) {
            keepComment("// inventory actor count");
            carried = keepCount();
        }
        keepComment("// actor name list");
        keepMany(actors);
        keepMany(carried);
        keepComment("// actor data list");
        for (std::size_t actor = 0; actor < actors; ++actor) {
            keepActor();
        }
        if (version < kNoSkipVersion) {
            keepMany(2);
        }
        if (version >= kGoreVersion) {
            keepGore();
        }
        return std::move(kept_);
    }

    void keepGore() {
        constexpr std::size_t kPoolLines = 3;
        constexpr std::size_t kSplatLines = 4;
        keepComment("--- Gore ---");
        for (const std::size_t record_lines : {kPoolLines, kSplatLines}) {
            const std::size_t records = keepCount();
            for (std::size_t record = 0; record < records; ++record) {
                keepMany(record_lines);
            }
        }
    }

private:
    std::string_view keep() {
        const std::string_view line = lines_.take();
        kept_.emplace_back(line);
        return line;
    }
    void keepMany(std::size_t count) {
        const std::vector<std::string> lines = lines_.takeMany(count);
        kept_.insert(kept_.end(), lines.begin(), lines.end());
    }
    void keepComment(std::string_view start) {
        if (!startsWith(trimIndent(keep()), start)) {
            lines_.fail("'" + std::string(start) + "' should be here");
        }
    }
    std::size_t keepCount() {
        const std::int64_t count = toWhole(lines_, keep());
        if (count < 0) {
            lines_.fail("a count is below 0");
        }
        return static_cast<std::size_t>(count);
    }
    // From "{ <class> "<name>"" to "} <class> "<name>"".
    void keepActor() {
        const std::string_view start = keep();
        if (!startsWith(start, "{ ")) {
            lines_.fail("an actor should start here");
        }
        const std::string end = "}" + std::string(start.substr(1));
        while (keep() != end) {
        }
    }

    CTextLines &lines_;
    std::vector<std::string> kept_;
};

SHeroes readHeroes(CTextLines &lines) {
    expect(lines, "// Hero count, local hero index, hero list");
    const std::vector<std::string_view> values = takeValues(lines, 2);
    const std::int64_t count = toWhole(lines, values[0]);
    if (count < 0) {
        lines.fail("a count is below 0");
    }
    return {toWhole(lines, values[1]), lines.takeMany(static_cast<std::size_t>(count))};
}

std::vector<std::string> readNames(CTextLines &lines, std::string_view comment) {
    return lines.takeMany(takeCountUnder(lines, comment));
}

// "<value>, <name>", the name everything past the comma and its space.
struct SValueAndName {
    std::string_view value;
    std::string name;
};
SValueAndName splitName(const CTextLines &lines, std::string_view line) {
    const std::size_t comma = line.find(',');
    if (comma == std::string_view::npos) {
        lines.fail("a value and a name should be here");
    }
    return {line.substr(0, comma), std::string(trimIndent(line.substr(comma + 1)))};
}

SEvents readEvents(CTextLines &lines) {
    constexpr std::int64_t kTimersVersion = 2;
    constexpr std::int64_t kCountersVersion = 3;
    constexpr std::int64_t kActorVariablesVersion = 4;
    constexpr std::int64_t kGameFlagsVersion = 5;
    SEvents events;
    const std::int64_t version = takeWholeUnder(lines, "// CEventList version");
    events.events = readNames(lines, "// eventCount");
    events.current_events = readNames(lines, "// currentEventCount");
    events.persistent_events = readNames(lines, "// persistentEventCount");
    if (version >= kTimersVersion) {
        for (const std::string &line : readNames(lines, "// timerCount")) {
            const SValueAndName timer = splitName(lines, line);
            events.timers.push_back({toReal(lines, timer.value), timer.name});
        }
    }
    if (version >= kCountersVersion) {
        for (const std::string &line : readNames(lines, "// counterCount")) {
            const SValueAndName counter = splitName(lines, line);
            events.counters.push_back({toWhole(lines, counter.value), counter.name});
        }
    }
    if (version >= kActorVariablesVersion) {
        // "\"<variable>\", \"<actor>\"" split at its quotes.
        constexpr std::size_t kActorPart = 3;
        for (const std::string &line : readNames(lines, "// actorVarCount")) {
            const std::vector<std::string_view> parts = split(line, '"');
            if (parts.size() <= kActorPart) {
                lines.fail("an actor variable should be here");
            }
            events.actor_variables.push_back(
                {std::string(parts[1]), std::string(parts[kActorPart])});
        }
    }
    if (version >= kGameFlagsVersion) {
        events.game_flags = readNames(lines, "// gameFlagCount");
    }
    return events;
}

// The message in its quotes, which may run over several lines, up to the comment after it.
std::string readMessage(CTextLines &lines) {
    expect(lines, "// currentMessage");
    std::string message(lines.take());
    while (!lines.isAtEnd() && !startsWith(lines.peek(), "// cmdTimer")) {
        message += '\n';
        message += lines.take();
    }
    return unquote(message);
}

std::optional<double> readTimer(CTextLines &lines, std::string_view comment) {
    const double seconds = toReal(lines, takeUnder(lines, comment));
    return seconds == kNoTimer ? std::nullopt : std::optional<double>(seconds);
}

std::optional<std::string> readActor(CTextLines &lines, std::string_view comment) {
    const std::string name = unquote(takeUnder(lines, comment));
    return name == kNoActor ? std::nullopt : std::optional<std::string>(name);
}

SScript readScript(CTextLines &lines) {
    constexpr std::int64_t kDamageVersion = 2;
    constexpr std::int64_t kAttackVersion = 3;
    constexpr std::int64_t kCallStackVersion = 4;
    constexpr std::int64_t kFocusLockVersion = 5;
    constexpr std::int64_t kCrcVersion = 6;
    SScript script;
    const std::int64_t version = takeWholeUnder(lines, "// CScript version");
    script.letterbox = takeWholeUnder(lines, "// gGame->letterboxMode");
    if (version >= kDamageVersion) {
        script.damage_allowed = takeWholeUnder(lines, "// gGame->allowDamageFlag") != 0;
    }
    if (version >= kAttackVersion) {
        script.enemy_attack_allowed = takeWholeUnder(lines, "// gGame->allowEnemyAttackFlag") != 0;
    }
    script.letterbox_black = toReal(lines, takeUnder(lines, "// letterBoxBlackT"));
    script.next_line = takeWholeUnder(lines, "// nextCmd");
    script.message = readMessage(lines);
    script.command_seconds = readTimer(lines, "// cmdTimer");
    script.dialogue_seconds = readTimer(lines, "// dialogWavTime");
    script.speaker = readActor(lines, "// whoIsSpeaking");
    script.focus = readActor(lines, "// focusActor");
    if (version >= kFocusLockVersion) {
        script.focus_locked = takeWholeUnder(lines, "// focusActorLocked") != 0;
    }
    if (version >= kCallStackVersion) {
        const std::size_t count = takeCountUnder(lines, "// callStack count");
        for (std::size_t call = 0; call < count; ++call) {
            script.return_lines.push_back(takeWhole(lines));
        }
    }
    if (version >= kCrcVersion) {
        script.crc = takeWholeUnder(lines, "// CRC");
    }
    return script;
}

std::vector<SCrater> readCraters(CTextLines &lines) {
    constexpr std::size_t kStateValues = 4;
    constexpr std::size_t kPointValues = 3;
    takeUnder(lines, "Fire state");
    std::vector<SCrater> craters;
    for (std::size_t place = 0; place < kCraterCount; ++place) {
        const std::vector<std::string_view> state = takeValues(lines, kStateValues);
        SCrater crater{static_cast<std::int64_t>(place),
                       toWhole(lines, state[1]) != 0,
                       toReal(lines, state[2]),
                       toReal(lines, state[3]),
                       {}};
        const bool active = toWhole(lines, state[0]) != 0;
        for (std::size_t point = 0; point < kCraterPointCount; ++point) {
            const std::vector<std::string_view> values = takeValues(lines, kPointValues);
            crater.points.push_back(
                {toReal(lines, values[0]), toReal(lines, values[1]), toReal(lines, values[2])});
        }
        if (active) {
            craters.push_back(crater);
        }
    }
    return craters;
}

std::vector<bool> readLights(CTextLines &lines) {
    const std::size_t count = takeCountUnder(lines, "Light state");
    std::vector<bool> lights;
    // No room is made ahead: a damaged save's count could be anything.
    std::generate_n(std::back_inserter(lights), count, [&lines] { return takeWhole(lines) != 0; });
    return lights;
}

SStats readStats(CTextLines &lines, bool with_long) {
    constexpr std::size_t kValues = 4;
    expect(lines, "Game stats");
    std::vector<std::string_view> values = takeValues(lines, with_long ? kValues + 1 : kValues);
    SStats stats;
    if (with_long) {
        stats.end_seconds = toReal(lines, values[2]);
        values.erase(values.begin() + 2);
        stats.music = lines.take();
    }
    stats.act_seconds = toReal(lines, values[0]);
    stats.earlier_seconds = toReal(lines, values[1]);
    stats.act_kills = toWhole(lines, values[2]);
    stats.earlier_kills = toWhole(lines, values[3]);
    return stats;
}

struct SSetState {
    std::int64_t version = 0;
    std::vector<SCamera> cameras;
};

// With no cameras the two later comments may or may not be there.
SSetState readSetState(CTextLines &lines) {
    SSetState state;
    state.version = takeWholeUnder(lines, "// Set state version");
    const std::size_t count = takeCountUnder(lines, "// Camera count");
    for (std::size_t camera = 0; camera < count; ++camera) {
        state.cameras.push_back({takeWhole(lines) != 0, std::nullopt, std::nullopt});
    }
    constexpr std::string_view kLight = "// Camera ambient light";
    constexpr std::string_view kGroups = "// Camera groups";
    if (state.version >= kCameraLightVersion && (count > 0 || startsWith(lines.peek(), kLight))) {
        expect(lines, kLight);
        for (SCamera &camera : state.cameras) {
            camera.ambient = toReal(lines, lines.take());
        }
    }
    if (state.version >= kCameraGroupVersion && (count > 0 || startsWith(lines.peek(), kGroups))) {
        expect(lines, kGroups);
        for (SCamera &camera : state.cameras) {
            camera.group = takeWhole(lines);
        }
    }
    return state;
}

SFieldNotesMap readFieldNotesMap(CTextLines &lines) {
    const std::string_view line = takeUnder(lines, "// map entry name");
    const std::size_t height_comma = line.rfind(',');
    const std::size_t width_comma =
        height_comma == 0 ? std::string_view::npos : line.rfind(',', height_comma - 1);
    if (height_comma == std::string_view::npos || width_comma == std::string_view::npos) {
        lines.fail("a map's name and size should be here");
    }
    SFieldNotesMap map;
    map.name = line.substr(0, width_comma);
    map.width = toWhole(lines, line.substr(width_comma + 1, height_comma - width_comma - 1));
    map.height = toWhole(lines, line.substr(height_comma + 1));
    expect(lines, "// map coverage data");
    for (std::int64_t row = 0; row < map.height; ++row) {
        map.rows.emplace_back(trimIndent(lines.take()));
    }
    const std::size_t annotations = takeCountUnder(lines, "// map annotation count");
    for (std::size_t annotation = 0; annotation < annotations; ++annotation) {
        map.annotations.emplace_back(trimIndent(lines.take()));
    }
    return map;
}

SFieldNotes readFieldNotes(CTextLines &lines) {
    SFieldNotes notes;
    expect(lines, kFieldNotesBegin);
    const std::int64_t version = takeWholeUnder(lines, "// field notes file version");
    notes.file = unquote(takeUnder(lines, "// filename"));
    for (const std::string &line : readNames(lines, "// entry count")) {
        const std::size_t comma = line.rfind(',');
        if (comma == std::string::npos) {
            lines.fail("a field notes entry should be here");
        }
        notes.entries.push_back({unquote(std::string_view(line).substr(0, comma)),
                                 toWhole(lines, std::string_view(line).substr(comma + 1))});
    }
    if (version >= kFieldNotesMapsVersion) {
        const std::size_t maps = takeCountUnder(lines, "// map coverage count");
        for (std::size_t map = 0; map < maps; ++map) {
            notes.maps.push_back(readFieldNotesMap(lines));
        }
    }
    expect(lines, kFieldNotesEnd);
    return notes;
}

// A block's lines read as the engines read them: one that can't be is passed over.

std::optional<SAutomap> readAutomapBlock(const std::vector<std::string> &lines) {
    constexpr std::size_t kHeadLines = 2;
    constexpr std::size_t kGridValues = 4;
    if (lines.size() < kHeadLines) {
        return std::nullopt;
    }
    std::vector<std::int64_t> grid;
    for (const std::string_view value : split(lines[1], ',')) {
        grid.push_back(parseWhole(value).value_or(0));
    }
    grid.resize(kGridValues);
    SAutomap map{lines[0], grid[0], grid[1], grid[2], grid[3] != 0, {}};
    for (std::size_t line = kHeadLines; line < lines.size(); ++line) {
        std::istringstream runs(lines[line]);
        for (std::int64_t run = 0; runs >> run;) {
            map.runs.push_back(run);
        }
    }
    return map;
}

std::optional<SWalk> readWalk(std::string_view line) {
    // The names are every other part of the line split at its quotes, and the values after them
    // start with a comma.
    constexpr std::size_t kNameParts = 7;
    constexpr std::size_t kValues = 6;
    const std::vector<std::string_view> names = split(line, '"');
    if (names.size() != kNameParts) {
        return std::nullopt;
    }
    const std::vector<std::string_view> values = split(names.back(), ',');
    if (values.size() != kValues) {
        return std::nullopt;
    }
    const auto real = [&values](std::size_t index) { return parseReal(values[index]).value_or(0); };
    const auto name = [&names](std::size_t index) {
        return names[index] == kNoActor ? std::string() : std::string(names[index]);
    };
    return SWalk{name(1), name(3), name(5), parseWhole(values[1]).value_or(0),
                 real(2), real(3), real(4), parseWhole(values[5]).value_or(0) != 0};
}

std::vector<SWalk> readWalksBlock(const std::vector<std::string> &lines) {
    std::vector<SWalk> walks;
    for (const std::string &line : lines) {
        if (const std::optional<SWalk> walk = readWalk(line)) {
            walks.push_back(*walk);
        }
    }
    return walks;
}

void readCamerasBlock(const std::vector<std::string> &lines, std::vector<SCamera> &cameras) {
    const std::size_t count = std::min(lines.size(), cameras.size());
    for (std::size_t index = 0; index < count; ++index) {
        const std::vector<std::string_view> values = split(lines[index], ',');
        const std::optional<double> ambient = parseReal(values.front());
        const std::optional<std::int64_t> group = parseWhole(values.back());
        if (ambient && group) {
            cameras[index].ambient = ambient;
            cameras[index].group = group;
        }
    }
}

void readBlock(std::string_view label, const std::vector<std::string> &lines, SSave &save) {
    if (label == kAutomapBlock) {
        save.automap = readAutomapBlock(lines);
    } else if (label == kWalksBlock) {
        save.walks = readWalksBlock(lines);
    } else if (label == kCamerasBlock && save.cameras) {
        readCamerasBlock(lines, *save.cameras);
    }
}

// The blocks after the last section. A damaged one ends them, as it does for the engines.
void readBlocks(CTextLines &lines, SSave &save) {
    // The automap's older form has no frame, and runs to the end.
    if (lines.peek() == kAutomapBlock) {
        lines.take();
        std::vector<std::string> body;
        while (!lines.isAtEnd()) {
            body.emplace_back(lines.take());
        }
        readBlock(kAutomapBlock, body, save);
        return;
    }
    while (startsWith(lines.peek(), kBlockBegin)) {
        const std::vector<std::string_view> head =
            split(lines.take().substr(kBlockBegin.size()), ' ');
        std::vector<std::string> body;
        for (std::int64_t left = parseWhole(head.back()).value_or(0); left > 0 && !lines.isAtEnd();
             --left) {
            body.emplace_back(lines.take());
        }
        if (lines.isAtEnd() || lines.take() != std::string(kBlockEnd) + std::string(head.front())) {
            return;
        }
        readBlock(head.front(), body, save);
    }
}

// The game whose layout only it writes; the one given for a layout several do.
std::string_view findGame(std::int64_t save_version, std::int64_t set_state_version,
                          std::string_view game) {
    if (save_version >= kLongStatsVersion) {
        return "blairwitch3";
    }
    if (save_version >= kFieldNotesVersion) {
        return set_state_version >= kCameraGroupVersion ? "blairwitch1" : "blairwitch2";
    }
    return game;
}

SSave readSections(CTextLines &lines, std::string_view game) {
    lines.take();
    const std::int64_t version = takeWhole(lines);
    if (version < kOldestSaveVersion) {
        lines.fail("the save is too old to read");
    }
    SSave save;
    save.mission = CMissionReader(lines).read();
    save.heroes = readHeroes(lines);
    save.events = readEvents(lines);
    save.script = readScript(lines);
    if (version == kOldGoreVersion) {
        CMissionReader(lines).keepGore();
    }
    if (version >= kFireVersion) {
        save.craters = readCraters(lines);
    }
    if (version >= kLightsVersion) {
        save.lights = readLights(lines);
    }
    if (version >= kStatsVersion) {
        save.stats = readStats(lines, version >= kLongStatsVersion);
    }
    std::int64_t set_state_version = 0;
    if (version >= kSetStateVersion) {
        const SSetState state = readSetState(lines);
        set_state_version = state.version;
        save.cameras = state.cameras;
    }
    if (version >= kFieldNotesVersion) {
        save.field_notes = readFieldNotes(lines);
    }
    readBlocks(lines, save);
    save.game = findGame(version, set_state_version, game);
    return save;
}

} // namespace

SReadResult readOriginalText(std::string_view text, std::string_view game) {
    CTextLines lines(text);
    try {
        return {readSections(lines, game), {}};
    } catch (const CSaveError &error) {
        return {std::nullopt, error.what()};
    }
}

} // namespace nocturne::savegame
