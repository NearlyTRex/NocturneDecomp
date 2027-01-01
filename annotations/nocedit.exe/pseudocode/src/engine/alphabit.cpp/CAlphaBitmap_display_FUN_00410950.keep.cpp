// Name: engine_alphabit.cpp_CAlphaBitmap_display_FUN_00410950
// Address: 00410950
// MANUAL RECONSTRUCTION
// Address Range: [[00410950, 00410af8]]
// Convention: __cdecl
// Signature: void __cdecl engine_alphabit_cpp_CAlphaBitmap_display_FUN_00410950(CAlphaBitmap *this_ptr,int x,int y,int alpha)

#include "nocturne.h"

void __cdecl engine_alphabit_cpp_CAlphaBitmap_display_FUN_00410950(CAlphaBitmap *this_ptr,int x,int y,int alpha)

{
  int iVar1;
  int pixelCount;
  uint *destPixels;
  ushort *destPixels_00;
  int iVar2;
  int iVar3;
  char *pcVar3;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  char *local_14;
  
#if !NOCTURNE_AUTHENTIC_MENU
  if (nocturne_screen_picture(this_ptr,x,y,this_ptr->width,this_ptr->height,alpha,0) != 0) {
    return;
  }
#endif
  if ((((-1 < this_ptr->width + x) && (x < g_WindowWidth)) && (-1 < y + this_ptr->height)) &&
     (y < g_WindowHeight)) {
    engine_alphabit_cpp_CAlphaBitmap_initPalette_FUN_00410cf0(this_ptr);
    local_14 = this_ptr->raw;
    pcVar3 = this_ptr->opa;
    if (g_BitsPerPixel == 0x20) {
      local_24 = 0;
      if (0 < this_ptr->height) {
        local_18 = y;
        do {
          if ((-1 < local_18) && (local_18 < g_WindowHeight)) {
            destPixels = (uint *)g_ScreenBufferArray[local_18];
            iVar1 = this_ptr->width;
            iVar2 = 0;
            if (x < 0) {
              iVar2 = -x;
              iVar1 = iVar1 + x;
            }
            else {
              destPixels = destPixels + x;
            }
            if (g_WindowWidth < x + iVar1) {
              iVar1 = g_WindowWidth - x;
            }
            engine_special_cpp_renderAlphaRow32_FUN_005b555c
                      (destPixels,(uchar *)(local_14 + iVar2),(uchar *)(pcVar3 + iVar2),alpha,iVar1)
            ;
          }
          local_18 = local_18 + 1;
          local_14 = local_14 + this_ptr->width;
          pcVar3 = pcVar3 + this_ptr->width;
          local_24 = local_24 + 1;
        } while (local_24 < this_ptr->height);
      }
    }
    else {
      local_20 = 0;
      if (0 < this_ptr->height) {
        local_1c = y;
        do {
          if ((-1 < local_1c) && (local_1c < g_WindowHeight)) {
            destPixels_00 = (ushort *)g_ScreenBufferArray[local_1c];
            pixelCount = this_ptr->width;
            iVar3 = 0;
            if (x < 0) {
              iVar3 = -x;
              pixelCount = pixelCount + x;
            }
            else {
              destPixels_00 = destPixels_00 + x;
            }
            if (g_WindowWidth < x + pixelCount) {
              pixelCount = g_WindowWidth - x;
            }
            engine_special_cpp_renderAlphaRow16_FUN_005b55f7
                      (destPixels_00,(uchar *)(local_14 + iVar3),(uchar *)(pcVar3 + iVar3),alpha,
                       pixelCount);
          }
          local_1c = local_1c + 1;
          local_14 = local_14 + this_ptr->width;
          pcVar3 = pcVar3 + this_ptr->width;
          local_20 = local_20 + 1;
        } while (local_20 < this_ptr->height);
      }
    }
  }
  return;
}
