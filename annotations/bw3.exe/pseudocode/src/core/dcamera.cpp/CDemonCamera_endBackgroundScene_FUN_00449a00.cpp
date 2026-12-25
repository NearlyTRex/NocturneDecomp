// Name: core_dcamera.cpp_CDemonCamera_endBackgroundScene_FUN_00449a00
// Address: 00449a00
// Address Range: [[00449a00, 00449b2b]]
// Convention: __cdecl
// Signature: void __cdecl core_dcamera_cpp_CDemonCamera_endBackgroundScene_FUN_00449a00(CDemonCamera *this_ptr,int restore_zbuffer)

#include "nocturne.h"

void __cdecl core_dcamera_cpp_CDemonCamera_endBackgroundScene_FUN_00449a00(CDemonCamera *this_ptr,int restore_zbuffer)

{
  int *piVar1;
  int byte_count;
  uint uVar2;
  int iVar3;
  int iVar4;
  byte **ppuVar5;
  byte **ppuVar6;
  int iVar7;
  byte bVar8;
  int in_stack_0000000c;
  
  bVar8 = 0;
  g_BackgroundSceneDepth = g_BackgroundSceneDepth + -1;
  if (g_BackgroundSceneDepth == 0) {
    engine_drender_cpp_CDemonRenderer_popViewport_FUN_0046d320(g_CDemonRenderer_PTR_005f2afc);
    (this_ptr->cached_projection).half_width_fixed = g_INT_01c6b598;
    (this_ptr->cached_projection).neg_half_height_fixed = g_INT_01c6b59c;
    (this_ptr->cached_projection).center_x_fixed = g_INT_01c6b5a0;
    iVar3 = g_INT_005fba1c;
    (this_ptr->cached_projection).center_y_fixed = g_INT_01c6b5a4;
    g_INT_005fba20 = g_BackgroundSavedBitsPerPixel;
    g_INT_01c6cee8 = g_BackgroundSavedUseExternalRenderer;
    ppuVar5 = g_BackgroundSavedScreenBufferArray;
    ppuVar6 = g_ScreenBufferArray;
    for (uVar2 = iVar3 & 0x3fffffff; uVar2 != 0; uVar2 = uVar2 - 1) {
      *ppuVar6 = *ppuVar5;
      ppuVar5 = ppuVar5 + (uint)bVar8 * -2 + 1;
      ppuVar6 = ppuVar6 + (uint)bVar8 * -2 + 1;
    }
    for (iVar3 = 0; iVar3 != 0; iVar3 = iVar3 + -1) {
      *(byte *)ppuVar6 = *(byte *)ppuVar5;
      ppuVar5 = (byte **)((int)ppuVar5 + (uint)bVar8 * -2 + 1);
      ppuVar6 = (byte **)((int)ppuVar6 + (uint)bVar8 * -2 + 1);
    }
    g_BIT_INTEGER32_01c6af74.dword = g_BackgroundSavedRedBitPosition;
    g_BIT_INTEGER32_01c6af80.dword = g_BackgroundSavedGreenBitPosition;
    g_BIT_INTEGER32_01c6af8c.dword = g_BackgroundSavedBlueBitPosition;
    if (in_stack_0000000c != 0) {
      iVar3 = 0;
      if (0 < this_ptr->framebuffer_height) {
        iVar7 = 0;
        do {
          iVar4 = this_ptr->framebuffer_width * iVar3;
          piVar1 = (int *)((int)g_ZBufferScanlineArray + iVar7);
          byte_count = this_ptr->framebuffer_width * 4;
          iVar7 = iVar7 + 4;
          iVar3 = iVar3 + 1;
          core_dstrendr_cpp_memcpyMMX_FUN_00471271
                    ((void *)(iVar4 * 4 + (int)this_ptr->zbuffer_aligned),
                     (void *)(*piVar1 + byte_count),byte_count);
        } while (iVar3 < this_ptr->framebuffer_height);
      }
      if (g_INT_01c6cee8 != 0) {
        engine_special_cpp_masterZBuffer_FUN_00566350(0);
        return;
      }
    }
  }
  return;
}
