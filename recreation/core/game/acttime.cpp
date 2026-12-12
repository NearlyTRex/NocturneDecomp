#include "core/game/acttime.h"

#include <cmath>
#include <format>
#include <string>

namespace nocturne::core {
namespace {

constexpr double kSecondsPerHour = 3600.0;
constexpr double kSecondsPerMinute = 60.0;
constexpr double kHundredthsPerSecond = 100.0;

[[nodiscard]] int chop(double value) {
    return static_cast<int>(std::trunc(value));
}

} // namespace

// The original multiplied by the reciprocals of 3600 and 60, which fall short at a whole hour or
// minute: an hour showed as 00:59:60.00. Dividing is exact for any float time.
std::string formatActTime(float seconds) {
    const double time = seconds;
    const int hours = chop(time / kSecondsPerHour);
    const double past_hours = time - (hours * kSecondsPerHour);
    const int minutes = chop(past_hours / kSecondsPerMinute);
    const double past_minutes = past_hours - (minutes * kSecondsPerMinute);
    const int whole_seconds = chop(past_minutes);
    const int hundredths = chop((past_minutes - whole_seconds) * kHundredthsPerSecond);
    return std::format("{:02}:{:02}:{:02}.{:02}", hours, minutes, whole_seconds, hundredths);
}

} // namespace nocturne::core
