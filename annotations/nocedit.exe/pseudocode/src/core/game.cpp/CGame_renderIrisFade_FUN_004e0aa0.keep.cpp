// Name: core_game.cpp_CGame_renderIrisFade_FUN_004e0aa0
// Address: 004e0aa0
// MANUAL RECONSTRUCTION
// Address Range: [[004e0aa0, 004e0b8f]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_renderIrisFade_FUN_004e0aa0(CGame *this_ptr)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_renderIrisFade_FUN_004e0aa0(CGame *this_ptr)

{
  float fVar1;
  int iVar2;
  uint *puVar3;
  int iVar5;

  if (g_IrisFadeType != 0) {
    if (((g_IrisFadeType < 4) && (g_IrisFadeType != 1)) && (1.0 <= g_IrisFadeRadius)) {
#if NOCTURNE_AUTHENTIC_IRIS_FADE
      core_game_cpp_calculateIrisFadeCenter_FUN_004e09a0();
#else
      if (g_IrisFadeType != 2) {
        core_game_cpp_calculateIrisFadeCenter_FUN_004e09a0();
      }
#endif
      if (g_BitsPerPixel == 0x20) {
        fVar1 = g_IrisFadeRadius * g_IrisFadeRadius;
#if !NOCTURNE_AUTHENTIC_MENU
        if (nocturne_screen_iris(g_IrisFadeCenterX,g_IrisFadeCenterY,(int)ROUND(ROUND(fVar1))) != 0) {
          return;
        }
#endif
        for (iVar5 = 0; iVar5 < g_WindowHeight; iVar5 = iVar5 + 1) {
          puVar3 = (uint *)g_ScreenBufferArray[iVar5];
          for (iVar2 = 0; iVar2 < g_WindowWidth; iVar2 = iVar2 + 1) {
            if ((int)ROUND(ROUND(fVar1)) <
                (g_IrisFadeCenterY - iVar5) * (g_IrisFadeCenterY - iVar5) +
                (g_IrisFadeCenterX - iVar2) * (g_IrisFadeCenterX - iVar2)) {
              puVar3[iVar2] = 0;
            }
          }
        }
      }
    }
    else {
      engine_2d_c_fillRectColor_FUN_00403170(0,0,g_WindowWidth + -1,g_WindowHeight + -1,0);
    }
  }
  return;
}
