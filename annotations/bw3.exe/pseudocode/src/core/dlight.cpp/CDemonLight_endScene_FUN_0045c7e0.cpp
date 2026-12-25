// Name: core_dlight.cpp_CDemonLight_endScene_FUN_0045c7e0
// Address: 0045c7e0
// Address Range: [[0045c7e0, 0045c8e1]]
// Convention: __cdecl
// Signature: void __cdecl core_dlight_cpp_CDemonLight_endScene_FUN_0045c7e0(CDemonLight *this_ptr,int restore_viewport_state)

#include "nocturne.h"

void __cdecl core_dlight_cpp_CDemonLight_endScene_FUN_0045c7e0(CDemonLight *this_ptr,int restore_viewport_state)

{
  ushort uVar1;
  ushort *puVar2;
  int iVar3;
  CDemonLight *pCVar4;
  ushort uVar5;
  
  if ((this_ptr->base).scene_open_flag == 0) {
    g_CurrentFilename = "..\\core\\dlight.cpp";
    g_CurrentLineNumber = 356;
    core_main_c_displayErrorAndQuit_FUN_004e4330("CDemonLight::endScene - Scene not open");
  }
  if ((this_ptr->base).skip_clear_buffer_flag == 0) {
    puVar2 = this_ptr->shadow_depth_buffer;
    uVar5 = 0;
    for (iVar3 = this_ptr->shadow_map_width * this_ptr->shadow_map_height; 0 < iVar3;
        iVar3 = iVar3 + -1) {
      uVar1 = *puVar2;
      if ((uVar1 != 0xffff) && (uVar5 < uVar1)) {
        uVar5 = uVar1;
      }
      puVar2 = puVar2 + 1;
    }
    (this_ptr->base).max_distance = (float)uVar5 * (float)0.00390625;
  }
  engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_0046d520(g_CDemonRenderer_PTR_005f2afc,0);
  engine_drender_cpp_CDemonRenderer_popViewport_FUN_0046d320(g_CDemonRenderer_PTR_005f2afc);
  iVar3 = 0;
  pCVar4 = this_ptr;
  if (0 < this_ptr->shadow_map_height) {
    do {
      g_ScreenBufferArray[iVar3] = pCVar4->saved_screen_buffer_rows[0];
      iVar3 = iVar3 + 1;
      pCVar4 = (CDemonLight *)&(pCVar4->base).base.position;
    } while (iVar3 < this_ptr->shadow_map_height);
  }
  core_dcamera_cpp_CDemonCamera_resetSceneCamera_FUN_00448fd0(&this_ptr->base);
  (this_ptr->base).scene_open_flag = 0;
  return;
}
