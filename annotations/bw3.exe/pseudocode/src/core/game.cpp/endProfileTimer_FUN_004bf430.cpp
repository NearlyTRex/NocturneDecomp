// Name: core_game.cpp_endProfileTimer_FUN_004bf430
// Address: 004bf430
// Address Range: [[004bf430, 004bf4a1]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_endProfileTimer_FUN_004bf430(char *timer_name)

#include "nocturne.h"

void __cdecl core_game_cpp_endProfileTimer_FUN_004bf430(char *timer_name)

{
  int iVar1;
  
  if (g_CGamePtr->profile_mode != 1) {
    return;
  }
  iVar1 = wincore_winrun_cpp_getTime_FUN_005806a0();
  engine_console_cpp_CConsole_printf_FUN_00441ff0
            (g_CConsolePtr,"%s : %3.2f ms\n",timer_name,
             ((double)(iVar1 - g_ProfileStartTime) * 0.055555555555555601 * 1.52587890625e-05 *
             1000) / (double)g_CGamePtr->delta_time_float);
  return;
}
