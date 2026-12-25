// Name: core_main.c_finalizeGameSystems_FUN_00503a30
// Address: 00503a30
// Address Range: [[00503a30, 00503ab8]]
// Convention: __cdecl
// Signature: void __cdecl core_main_c_finalizeGameSystems_FUN_00503a30(void)

#include "nocturne.h"

void __cdecl core_main_c_finalizeGameSystems_FUN_00503a30(void)

{
  core_bmppuzzl_cpp_resetAllPuzzles_FUN_00415c20();
  core_netgame_cpp_CNetGame_shutdown_FUN_0052c5d0(g_CNetGamePtr);
  engine_ncursfx_cpp_CMouse_reset_FUN_005313a0(g_CMousePtr);
  core_mission_cpp_CDemonMission_clearMission_FUN_0051a3a0(g_CDemonMission_PTR_0061f650);
  core_sound_cpp_CSound_dtor_FUN_0057cb90(g_CSound_PTR_006236b8);
  core_dmodel_cpp_freeAllModels_FUN_00468830();
  core_skeleton_cpp_freeAllModels_FUN_0056b610();
  core_skeleton_cpp_freeAllSkeletons_FUN_0056b740();
  core_marquee_cpp_freeTrigTables_FUN_00507340();
  wincore_winrun_cpp_endPeriod_FUN_005b2410();
  engine_2d_c_cleanupGraphicsSystem_FUN_00401120();
  engine_3d_c_freeTextureCache_FUN_004037a0();
  core_dfont_cpp_freeFonts_FUN_0045e7a0();
  wincore_winrun_cpp_doNothing2_FUN_005b3b10();
  engine_pod_cpp_CPod_cleanup_FUN_0053c8f0(&g_CDemonPodPtr->base);
  core_inivar_cpp_writeIniData_FUN_004f5760();
  return;
}
