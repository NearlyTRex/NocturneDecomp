// Name: core_setdir.cpp_CZThumb_render_FUN_00574f20
// Address: 00574f20
// MANUAL RECONSTRUCTION
// Address Range: [[00574f20, 0057509f]]
// Convention: __cdecl
// Signature: void __cdecl core_setdir_cpp_CZThumb_render_FUN_00574f20(CZThumb *this_ptr,int screen_x,int screen_y)

#include "nocturne.h"

void __cdecl core_setdir_cpp_CZThumb_render_FUN_00574f20(CZThumb *this_ptr,int screen_x,int screen_y)

{
  int iVar1;
  uint uVar2;
  uint uVar1;
  int iVar3;
  int iVar4;
  int iVar2;
  int iVar5;
  int local_20;
  int local_1c;
  int local_14;

#if !NOCTURNE_AUTHENTIC_HOTKEYS
  if (nocturne_scene_overlay_keep_thumb(this_ptr,screen_x,screen_y) != 0) {
    return;
  }
#endif
  if ((((-1 < screen_x) && (-1 < screen_y)) && (screen_x + this_ptr->width < g_WindowWidth)) &&
     (this_ptr->height + screen_y < g_WindowHeight)) {
    if (g_BitsPerPixel == 0x20) {
      iVar5 = screen_y * 4;
      for (local_14 = 1; local_1c = iVar5 + 4, local_14 < this_ptr->height + -1;
          local_14 = local_14 + 1) {
        iVar1 = screen_x << 2;
        for (iVar3 = 1; iVar1 = iVar1 + 4, iVar3 < this_ptr->width + -1; iVar3 = iVar3 + 1) {
          uVar2 = (uint)(0xffffff /
                        (ulonglong)
                        (((int *)this_ptr->zbuffer_data)[local_14 * this_ptr->width + iVar3] + 1));
          if (0xff < uVar2) {
            uVar2 = 0xff;
          }
          ((uint *)g_ScreenBufferArray[(iVar5 + 4) / 4])[iVar1 / 4] = uVar2 * 0x10101;
        }
        iVar5 = local_1c;
      }
    }
    else {
      for (iVar4 = 1; local_20 = screen_y + 1, iVar4 < this_ptr->height + -1; iVar4 = iVar4 + 1) {
        iVar5 = screen_x;
        for (iVar2 = 1; iVar5 = iVar5 + 1, iVar2 < this_ptr->width + -1; iVar2 = iVar2 + 1) {
          uVar1 = (uint)(0xffffff /
                        (ulonglong)
                        (((int *)this_ptr->zbuffer_data)[this_ptr->width * iVar4 + iVar2] + 1));
          if (0xff < uVar1) {
            uVar1 = 0xff;
          }
          g_ActiveRenderColor = (int)g_ColorCubeLookup[(uVar1 >> 3) * 0x421];
          engine_2d_c_plotPixel_FUN_00401140(iVar5,local_20);
        }
        screen_y = local_20;
      }
    }
  }
  return;
}
