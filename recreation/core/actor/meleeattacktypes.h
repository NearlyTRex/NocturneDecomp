#pragma once

namespace nocturne::core {

// The bits of getAllowedMeleeAttackTypes: what a hero can do with an actor he holds in his hand.
// Stabbing and swinging it are his attacks hand to hand; one held out is pitched toward what he
// aims at.
constexpr int kStabAttack = 1;
constexpr int kSwingAttack = 2;
constexpr int kHeldOutAttack = 4;
constexpr int kHandToHandAttacks = kStabAttack | kSwingAttack;

} // namespace nocturne::core
