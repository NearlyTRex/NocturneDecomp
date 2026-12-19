#pragma once

#include <array>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::core {

// The motions of the Stranger's layer actions, which his setup needs.
inline constexpr auto kStrangerLayerMotions = std::to_array<std::string_view>(
    {"draw_stand2holsters", "draw_holsters2aimPistols", "draw_stand2coatPocket",
     "draw_coatPocket2aimShotgun", "draw_coatPocket2aimFlameThrower", "draw_holsters2CoatPocket",
     "draw_stand2TossAim", "draw_tossAim2Stand", "draw_shotGunRecoil", "draw_coatPocket2aimTommy",
     "draw_tommyRecoil", "draw_stand2spearhold", "draw_spearStab", "draw_spearOverheadswing",
     "draw_holdCrate", "draw_coatPocket2GasMask", "draw_gasMask2Stand"});

// The motions, then his layer actions'.
inline std::vector<std::string_view>
withStrangerLayerMotions(std::span<const std::string_view> motions) {
    std::vector<std::string_view> all(motions.begin(), motions.end());
    all.insert(all.end(), kStrangerLayerMotions.begin(), kStrangerLayerMotions.end());
    return all;
}

} // namespace nocturne::core
