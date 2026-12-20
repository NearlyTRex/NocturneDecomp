#include "core/game/game.h"
#include "core/menu/graphicoptionspage.h"
#include "core/menu/menu.h"

namespace nocturne::core {

// The original also listed the subtitles and the rating, which the enhanced game moves to
// Gameplay, and pinned the 3dfx cards before the Banshee, the i740 and the Riva 128 to 640x480 at
// 16 bits; no renderer here reports those cards. The page is the enhanced game's Graphic
// Options (the decomp's NOCTURNE_AUTHENTIC_MENU).
// dropped: getVideoMemory, the shipped screen's DirectDraw memory query, which the enhanced
//   page's resolution table never asks
// nocedit 0x00510c80
void CMenu::configureGraphicsOptions() {
    owners_.game.saveClockTime();
    CGraphicOptionsPage page(*this, owners_);
    runPage(page);
}

} // namespace nocturne::core
