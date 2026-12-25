// Name: core_dcamera.cpp_CDemonCamera_endScene_FUN_0044d610
// Address: 0044d610
// Address Range: [[0044d610, 0044d6f1]]
// Convention: __cdecl
// Signature: void __cdecl core_dcamera_cpp_CDemonCamera_endScene_FUN_0044d610(CDemonCamera *this_ptr,int skip_zbuffer_copy)

#include "nocturne.h"

void __cdecl core_dcamera_cpp_CDemonCamera_endScene_FUN_0044d610(CDemonCamera *this_ptr,int skip_zbuffer_copy)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (this_ptr->scene_open_flag == 0) {
    g_CurrentFilename = "..\\core\\dcamera.cpp";
    g_CurrentLineNumber = 1010;
    core_main_c_displayErrorAndQuit_FUN_005030e0("CDemonCamera::endScene - Scene not open!");
  }
  else {
    this_ptr->scene_open_flag = 0;
  }
  if (g_INT_02c83370 != 0) {
    engine_special_cpp_endScene_FUN_00582000();
  }
  if ((this_ptr->skip_clear_buffer_flag == 0) && (skip_zbuffer_copy == 0)) {
    if (g_INT_01c50948 != 0) {
      engine_special_cpp_masterZBuffer_FUN_00582a80(0);
    }
    iVar2 = 0;
    if (0 < this_ptr->framebuffer_height) {
      iVar3 = 0;
      do {
        iVar1 = this_ptr->framebuffer_width * iVar2;
        iVar2 = iVar2 + 1;
        _memcpy
                  ((void *)(iVar1 * 4 + (int)this_ptr->zbuffer_aligned),
                   *(void **)((int)g_ZBufferScanlineArray + iVar3),this_ptr->framebuffer_width << 2)
        ;
        iVar3 = iVar3 + 4;
      } while (iVar2 < this_ptr->framebuffer_height);
    }
  }
  engine_drender_cpp_CDemonRenderer_popViewport_FUN_00483c40(g_CDemonRenderer_PTR_00612560);
  core_dcamera_cpp_CDemonCamera_resetSceneCamera_FUN_0044ce90(this_ptr);
  return;
}
