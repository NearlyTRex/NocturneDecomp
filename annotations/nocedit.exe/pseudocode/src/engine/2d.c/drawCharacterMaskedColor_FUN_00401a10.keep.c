// Name: engine_2d.c_drawCharacterMaskedColor_FUN_00401a10
// Address: 00401a10
// MANUAL RECONSTRUCTION
// Address Range: [[00401a10, 00401b66]]
// Convention: __cdecl
// Signature: int __cdecl engine_2d_c_drawCharacterMaskedColor_FUN_00401a10(int char_code,int x_pos,int y_pos,int color)

#include "nocturne.h"

int __cdecl engine_2d_c_drawCharacterMaskedColor_FUN_00401a10(int char_code,int x_pos,int y_pos,int color)

{
  int iVar1;
  uchar *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  byte *puVar7;
  ushort *puVar8;
  
  uVar5 = (uint)g_FontTable[char_code + -0x20].width;
  if ((((x_pos < g_ClipLeft) || (y_pos < g_ClipTop)) || ((int)((g_ClipRight + 1) - uVar5) < x_pos))
     || (g_ClipBottom + -10 < y_pos)) {
    iVar3 = 0;
  }
  else {
#if !NOCTURNE_AUTHENTIC_MENU
    if (nocturne_screen_glyph(char_code,x_pos,y_pos,color,1) != 0) {
      return uVar5 + 1;
    }
#endif
    iVar6 = y_pos * 4;
    puVar1 = g_FontTable[char_code + -0x20].bitmap;
    iVar1 = iVar6 + 0x2c;
    if (g_BitsPerPixel == 8) {
      do {
        puVar7 = (byte *)g_ScreenBufferArray[iVar6 / 4] + x_pos;
        iVar2 = 0;
        if (uVar5 != 0) {
          do {
            if (*puVar1 != '\0') {
              *puVar7 = (byte)color;
            }
            puVar1 = puVar1 + 1;
            iVar2 = iVar2 + 1;
            puVar7 = puVar7 + 1;
          } while (iVar2 < (int)uVar5);
        }
        iVar6 = iVar6 + 4;
      } while (iVar6 != iVar1);
    }
    else if (g_BitsPerPixel == 0x10) {
      do {
        puVar8 = (ushort *)g_ScreenBufferArray[iVar6 / 4] + x_pos;
        iVar4 = 0;
        if (uVar5 != 0) {
          do {
            if (*puVar1 != '\0') {
              *puVar8 = g_ColorTable16[color];
            }
            puVar1 = puVar1 + 1;
            iVar4 = iVar4 + 1;
            puVar8 = puVar8 + 1;
          } while (iVar4 < (int)uVar5);
        }
        iVar6 = iVar6 + 4;
      } while (iVar6 != iVar1);
    }
    else {
      do {
        iVar4 = 0;
        puVar4 = (uint *)g_ScreenBufferArray[iVar6 / 4] + x_pos;
        if (uVar5 != 0) {
          do {
            if (*puVar1 != '\0') {
              *puVar4 = g_ColorTable32[color];
            }
            puVar1 = puVar1 + 1;
            iVar4 = iVar4 + 1;
            puVar4 = puVar4 + 1;
          } while (iVar4 < (int)uVar5);
        }
        iVar6 = iVar6 + 4;
      } while (iVar6 != iVar1);
    }
    iVar3 = uVar5 + 1;
  }
  return iVar3;
}
