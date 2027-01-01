#pragma once

#include "savegame/originalformat.h"
#include "savegame/save.h"

#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::savegame::test {

// A Nocturne save as the game writes one, with a value in every section.
inline std::string nocturneText() {
    std::string text = R"save(// .NOC file version
9
// mission version, actor version
7,4
// Root name of mission
castle
// setList
1
castle.set
// actorTypeList
2
CHero 14
CKey 1
// actor count
2
// inventory actor count
1
// actor name list
CHero "Stranger"
CDoor "Gate"
CKey "Brass key"
// actor data list
{ CHero "Stranger"
	1,2.5,0,-4
	{ CKey "Brass key"
		1
	} CKey "Brass key"
} CHero "Stranger"
{ CDoor "Gate"
	0
} CDoor "Gate"
--- Gore ---
1
1,2,3
0,1
2,0.5,10,20,30
1
4,5,6
1,0,0
0,0,0
1,2,3,4,5,6,7
// Hero count, local hero index, hero list
1, 0
Stranger
// CEventList version
5
// eventCount, list
1
opened
// currentEventCount, list
1
opening
// persistentEventCount, list
1
met
// timerCount, list(duration, name)
1
2.500000, bell
// counterCount, list(value, name)
1
-3, wolves
// actorVarCount, list(varName, actorName)
1
"@guest", "Gate"
// gameFlagCount, list
1
has_key
// CScript version
6
// gGame->letterboxMode
2
// gGame->allowDamageFlag
0
// gGame->allowEnemyAttackFlag
1
// letterBoxBlackT
0.25
// nextCmd
17
// currentMessage
"Who's there?"
// cmdTimer
1.5
// dialogWavTime
-1
// whoIsSpeaking
"Stranger"
// focusActor
"(none)"
// focusActorLocked
1
// callStack count, list
2
4
9
// CRC
4294967295
Fire state
1
)save";
    constexpr std::size_t kUnusedCraters = 19;
    constexpr std::size_t kPoints = 8;
    text += "1,1,0.500000,0.250000\n";
    for (std::size_t point = 0; point < kPoints; ++point) {
        text += std::to_string(point) + ".000000,0.500000,-1.000000\n";
    }
    for (std::size_t crater = 0; crater < kUnusedCraters; ++crater) {
        text += "0,0,0.000000,0.000000\n";
        for (std::size_t point = 0; point < kPoints; ++point) {
            text += "0.000000,0.000000,0.000000\n";
        }
    }
    text += R"(Light state
2
1
0
Game stats
60.500000,120.000000,3,11
// Set state version
1
// Camera count, enabled list
2
1
0
)";
    return text;
}

// The blocks after the last section, as the recreation and the decompilation write them.
inline constexpr std::string_view kBlocks = R"save(//-- BEGIN Automap 4
castle.geo
5,5,1,0
0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
6
//-- END Automap
//-- BEGIN Walks 1
"Stranger","Gate","(none)",1,2,-1,30.5,1
//-- END Walks
//-- BEGIN Cameras 2
0.3,2
1,-1
//-- END Cameras
)save";

// What BW1's and BW3's set state adds, and their field notes.
inline constexpr std::string_view kCameraLists = R"(// Camera ambient light
0.3
1
// Camera groups
2
-1
)";
inline constexpr std::string_view kFieldNotes =
    R"(//-- BEGIN FIELD NOTES ------------------------------
// field notes file version
2
// filename
"notes.txt"
// entry count, list("name", type)
1
"Rustin, Parr", 3
// map coverage count
1
// map entry name, xSize, ySize
Woods, north, 2, 2
	// map coverage data
		00FF
		FF00
	// map annotation count, list
	1
		camp
//-- END FIELD NOTES --------------------------------
)";

// The text with the first of one piece changed for another; a piece that isn't there is a test's
// own mistake, and gives nothing.
inline std::string replaced(std::string text, std::string_view piece, std::string_view with) {
    const std::size_t found = text.find(piece);
    return found == std::string::npos ? std::string() : text.replace(found, piece.size(), with);
}

inline std::string blairWitch1Text() {
    std::string text = replaced(nocturneText(), "version\n9\n", "version\n10\n");
    text = replaced(text, "// Set state version\n1\n", "// Set state version\n3\n");
    return text + std::string(kCameraLists) + std::string(kFieldNotes);
}

inline std::string blairWitch3Text() {
    const std::string text =
        replaced(blairWitch1Text(), ".NOC file version\n10\n", ".SAV file version\n12\n");
    return replaced(text, "60.500000,120.000000,3,11\n",
                    "60.500000,120.000000,9.000000,3,11\nchase\n");
}

// Every part of a save, from the texts above.
inline SSave everything() {
    const std::string text = blairWitch3Text() + std::string(kBlocks);
    SSave save = readOriginalText(text, "nocturne").save.value_or(SSave());
    save.packages = {"blairwitch3", "mod"};
    save.writer = "test 1";
    return save;
}

} // namespace nocturne::savegame::test
