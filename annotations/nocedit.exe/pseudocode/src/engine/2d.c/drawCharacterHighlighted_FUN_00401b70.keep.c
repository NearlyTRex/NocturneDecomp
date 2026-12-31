// Name: engine_2d.c_drawCharacterHighlighted_FUN_00401b70
// Address: 00401b70
// MANUAL RECONSTRUCTION
// Address Range: [[00401b70, 00401c5a]]
// Convention: __cdecl
// Signature: int __cdecl engine_2d_c_drawCharacterHighlighted_FUN_00401b70(int char_code,int x_pos,int y_pos)

#include "nocturne.h"

int __cdecl engine_2d_c_drawCharacterHighlighted_FUN_00401b70(int char_code,int x_pos,int y_pos)

{
  int iVar1;
  uchar *puVar1;
  int iVar2;
  byte *puVar3;
  ushort *puVar4;
  int iVar5;
  int iVar3;
  uint uVar6;
  int iVar7;
  
  uVar6 = (uint)g_FontTable[char_code + -0x20].width;
  if ((((x_pos < g_ClipLeft) || (y_pos < g_ClipTop)) || ((int)((g_ClipRight + 1) - uVar6) < x_pos))
     || (g_ClipBottom + -10 < y_pos)) {
    iVar5 = 0;
  }
  else {
#if !NOCTURNE_AUTHENTIC_MENU
    nocturne_screen_settle();
#endif
    iVar7 = y_pos * 4;
    puVar1 = g_FontTable[char_code + -0x20].bitmap;
    iVar1 = iVar7 + 0x2c;
    if (g_BitsPerPixel == 8) {
      do {
        iVar3 = 0;
        puVar3 = (byte *)g_ScreenBufferArray[iVar7 / 4] + x_pos;
        if (uVar6 != 0) {
          do {
            if (*puVar1 != '\0') {
              *puVar3 = 0xff;
            }
            puVar1 = puVar1 + 1;
            iVar3 = iVar3 + 1;
            puVar3 = puVar3 + 1;
          } while (iVar3 < (int)uVar6);
        }
        iVar7 = iVar7 + 4;
      } while (iVar7 != iVar1);
    }
    else {
      do {
        iVar2 = 0;
        puVar4 = (ushort *)g_ScreenBufferArray[iVar7 / 4] + x_pos;
        if (uVar6 != 0) {
          do {
            if (*puVar1 != '\0') {
              *puVar4 = g_ColorTable16[0xff];
            }
            puVar1 = puVar1 + 1;
            iVar2 = iVar2 + 1;
            puVar4 = puVar4 + 1;
          } while (iVar2 < (int)uVar6);
        }
        iVar7 = iVar7 + 4;
      } while (iVar7 != iVar1);
    }
    iVar5 = uVar6 + 1;
  }
  return iVar5;
}
