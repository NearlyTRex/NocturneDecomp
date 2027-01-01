#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace nocturne::savegame {

// What the original formats' reader and writer share.

// The save versions that add a section, or change one.
inline constexpr std::int64_t kOldestSaveVersion = 3;
inline constexpr std::int64_t kOldGoreVersion = 4;
inline constexpr std::int64_t kLightsVersion = 6;
inline constexpr std::int64_t kFireVersion = 7;
inline constexpr std::int64_t kStatsVersion = 8;
inline constexpr std::int64_t kSetStateVersion = 9;
inline constexpr std::int64_t kFieldNotesVersion = 10;
// BW3's own, with its longer stats.
inline constexpr std::int64_t kLongStatsVersion = 12;

inline constexpr std::int64_t kEventsVersion = 5;
inline constexpr std::int64_t kScriptVersion = 6;
// The set state's versions that add each camera's light, and its group.
inline constexpr std::int64_t kCameraLightVersion = 2;
inline constexpr std::int64_t kCameraGroupVersion = 3;
inline constexpr std::int64_t kFieldNotesMapsVersion = 2;

inline constexpr std::size_t kCraterCount = 20;
// The centre, three smokes and four corners.
inline constexpr std::size_t kCraterPointCount = 8;

// A timer that isn't running, and an actor there isn't.
inline constexpr double kNoTimer = -1;
inline constexpr std::string_view kNoActor = "(none)";

// The lines framing a block after the last section, before its label.
inline constexpr std::string_view kBlockBegin = "//-- BEGIN ";
inline constexpr std::string_view kBlockEnd = "//-- END ";
inline constexpr std::string_view kAutomapBlock = "Automap";
inline constexpr std::string_view kWalksBlock = "Walks";
inline constexpr std::string_view kCamerasBlock = "Cameras";
inline constexpr std::string_view kFieldNotesBegin = "//-- BEGIN FIELD NOTES";
inline constexpr std::string_view kFieldNotesEnd = "//-- END FIELD NOTES";

} // namespace nocturne::savegame
