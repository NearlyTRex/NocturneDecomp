// Name: shape_edittool.cpp_CEditorTools_createModalWindow_FUN_00471b50
// Address: 00471b50
// Address Range: [[00471b50, 004720b1]]
// Convention: __cdecl
// Signature: void __cdecl shape_edittool_cpp_CEditorTools_createModalWindow_FUN_00471b50(CEditorTools *this_ptr,int left,int top,int right,int bottom,char *text_content,uint window_flags)

#include "nocturne.h"

void __cdecl shape_edittool_cpp_CEditorTools_createModalWindow_FUN_00471b50(CEditorTools *this_ptr,int left,int top,int right,int bottom,char *text_content,uint window_flags)

{
  CBitFont *this_ptr_00;
  int iVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  uint uVar5;
  int *piVar6;
  char *pcVar7;
  uint *puVar8;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  byte bVar12;
  uint local_12e8 [1200];
  int local_28;
  int local_24;
  int local_20;
  int *local_1c;
  int local_18;
  uint local_14;
  
  bVar12 = 0;
  if (g_CBitFont_PTR_01bcd070 == (CBitFont *)0x0) {
    g_CurrentFilename = "..\\shape\\edittool.cpp";
    g_CurrentLineNumber = 139;
    core_main_c_displayErrorAndQuit_FUN_004c8440("gEdFont must be set by the application.");
  }
  g_EditorFontMaxCharWidth = g_CBitFont_PTR_01bcd070->max_char_width;
  g_INT_01bcd9bc = engine_font_cpp_CBitFont_getCharHeight_FUN_004930e0(g_CBitFont_PTR_01bcd070,0x6a)
  ;
  if (4 < g_INT_01bcd07c) {
    g_CurrentFilename = "..\\shape\\edittool.cpp";
    g_CurrentLineNumber = 1652;
    core_main_c_displayErrorAndQuit_FUN_004c8440("Can't open another window!");
  }
  iVar1 = g_INT_01bcd07c * 0x1d8;
  local_1c = (int *)(g_CHAR_ARRAY_01bcd080 + iVar1);
  local_20 = (int)((g_WindowWidth + (g_WindowWidth >> 0x1f) * -0x80) -
                  (uint)((g_WindowWidth >> 0x1f) << 6 < 0)) >> 7;
  local_24 = g_WindowHeight / 0x60;
  g_INT_01bcd07c = g_INT_01bcd07c + 1;
  left = left - local_20;
  top = top - local_24;
  right = right + local_20;
  bottom = bottom + local_24;
  if (left < 0) {
    left = 0;
  }
  if (g_WindowWidth < right) {
    right = g_WindowWidth;
  }
  local_28 = 0;
  g_CHAR_ARRAY_01bcd080[iVar1 + 0x38] = '\0';
  if (text_content != (char *)0x0) {
    iVar1 = engine_font_cpp_CBitFont_wrapText_FUN_00492f30
                      (g_CBitFont_PTR_01bcd070,text_content,&g_CHAR_01bcc0d0,0x14,200,
                       (right - left) + local_20 * -2);
    iVar9 = 0;
    piVar6 = local_1c + 0xe;
    if (0 < iVar1) {
      pcVar7 = &g_CHAR_01bcc0d0;
      do {
        iVar9 = iVar9 + 1;
        iVar2 = _sprintf((char *)piVar6,"%s\n",pcVar7);
        piVar6 = (int *)((int)piVar6 + iVar2);
        pcVar7 = pcVar7 + 200;
      } while (iVar9 < iVar1);
    }
    this_ptr_00 = g_CBitFont_PTR_01bcd070;
    if (0 < iVar1) {
      *(char *)((int)piVar6 + -1) = '\0';
      local_28 = engine_font_cpp_CBitFont_getTextHeight_FUN_00492e60
                           (this_ptr_00,(char *)(local_1c + 0xe));
      local_28 = g_INT_01bcd9bc + local_28;
      bottom = bottom + local_28 / 2;
      top = top - local_28 / 2;
    }
  }
  if (top < 0) {
    top = 0;
  }
  if (g_WindowHeight < bottom) {
    bottom = g_WindowHeight;
  }
  if ((window_flags & 1) == 0) {
    if (g_UseExternalRenderer != 0) {
      if (0 < g_WindowHeight) {
        iVar1 = 0;
        do {
          iVar9 = iVar1 + 4;
          *(uint *)((int)local_12e8 + iVar1) =
               *(uint *)((int)g_ScreenBufferArray + iVar1);
          iVar1 = iVar9;
        } while (iVar9 < g_WindowHeight * 4);
      }
      engine_special_cpp_lockFrame_FUN_005322e0();
      iVar1 = g_WindowWidth * g_BitsPerPixel >> 0x1f;
      uVar3 = (int)((g_WindowWidth * g_BitsPerPixel + iVar1 * -8) - (uint)(iVar1 << 2 < 0)) >> 3;
      iVar1 = 0;
      if (0 < g_WindowHeight) {
        iVar9 = 0;
        do {
          puVar8 = *(uint **)((int)g_ScreenBufferArray + iVar9);
          puVar10 = *(uint **)((int)local_12e8 + iVar9);
          for (uVar5 = uVar3 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *puVar10 = *puVar8;
            puVar8 = puVar8 + (uint)bVar12 * -2 + 1;
            puVar10 = puVar10 + (uint)bVar12 * -2 + 1;
          }
          for (uVar5 = uVar3 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(byte *)puVar10 = *(byte *)puVar8;
            puVar8 = (uint *)((int)puVar8 + (uint)bVar12 * -2 + 1);
            puVar10 = (uint *)((int)puVar10 + (uint)bVar12 * -2 + 1);
          }
          iVar1 = iVar1 + 1;
          iVar9 = iVar9 + 4;
        } while (iVar1 < g_WindowHeight);
      }
      engine_special_cpp_unlockFrame_FUN_00532320();
    }
    iVar1 = (right - left) * g_BitsPerPixel;
    iVar9 = iVar1 >> 0x1f;
    local_14 = (int)((iVar1 + iVar9 * -8) - (uint)(iVar9 << 2 < 0)) >> 3;
    pvVar4 = malloc((bottom - top) * local_14);
    local_1c[0x72] = (int)pvVar4;
    if (pvVar4 == (void *)0x0) {
      g_CurrentFilename = "..\\shape\\edittool.cpp";
      g_CurrentLineNumber = 1732;
      core_main_c_displayErrorAndQuit_FUN_004c8440("out of memory to open editor window.");
    }
    puVar8 = (uint *)local_1c[0x72];
    if (top < bottom) {
      iVar1 = top * 4;
      local_18 = bottom * 4;
      do {
        iVar9 = left * g_BitsPerPixel >> 0x1f;
        piVar6 = (int *)((int)g_ScreenBufferArray + iVar1);
        iVar1 = iVar1 + 4;
        puVar10 = (uint *)
                  (*piVar6 +
                  ((int)((left * g_BitsPerPixel + iVar9 * -8) - (uint)(iVar9 << 2 < 0)) >> 3));
        puVar11 = puVar8;
        for (uVar3 = local_14 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *puVar11 = *puVar10;
          puVar10 = puVar10 + (uint)bVar12 * -2 + 1;
          puVar11 = puVar11 + (uint)bVar12 * -2 + 1;
        }
        for (uVar3 = local_14 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(byte *)puVar11 = *(byte *)puVar10;
          puVar10 = (uint *)((int)puVar10 + (uint)bVar12 * -2 + 1);
          puVar11 = (uint *)((int)puVar11 + (uint)bVar12 * -2 + 1);
        }
        puVar8 = (uint *)((int)puVar8 + local_14);
      } while (iVar1 < local_18);
    }
  }
  else {
    local_1c[0x72] = 0;
  }
  local_1c[4] = g_ClipLeft;
  local_1c[5] = g_ClipTop;
  local_1c[6] = g_ClipRight;
  local_1c[7] = g_ClipBottom;
  local_1c[8] = g_Projection.half_width_fixed;
  local_1c[9] = g_Projection.neg_half_height_fixed;
  local_1c[10] = g_Projection.center_x_fixed;
  local_1c[0xb] = g_Projection.center_y_fixed;
  local_1c[0xc] = g_ViewportWidth;
  local_1c[0xd] = g_ViewportHeight;
  *local_1c = left;
  local_1c[1] = top;
  local_1c[2] = right;
  local_1c[3] = bottom;
  engine_2d_c_setupViewportAndClipping_FUN_00401e30
            (left + local_20,top + local_24 + local_28,(right - local_20) + -1,
             (bottom - local_24) + -1);
  return;
}
