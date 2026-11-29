#include "core/actor/savetext.h"
#include "core/game/game.h"

#include <format>

namespace nocturne::core {

// The original wrote these in saveGame.
void CGame::saveGameStats(CSaveText &save) const {
    save.write(std::format("Game stats\n{:f},{:f},{},{}\n", static_cast<double>(total_play_time_),
                           static_cast<double>(total_game_time_), damageable_enemy_count_,
                           total_kill_count_));
}

} // namespace nocturne::core
