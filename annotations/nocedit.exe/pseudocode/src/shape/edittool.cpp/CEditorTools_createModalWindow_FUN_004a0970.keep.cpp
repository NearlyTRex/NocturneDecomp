// Name: shape_edittool.cpp_CEditorTools_createModalWindow_FUN_004a0970
// Address: 004a0970
// MANUAL RECONSTRUCTION
// Address Range: [[004a0970, 004a0dc2]]
// Convention: __cdecl
// Signature: void __cdecl shape_edittool_cpp_CEditorTools_createModalWindow_FUN_004a0970(CEditorTools *this_ptr,int left,int top,int right,int bottom,char *text_content,uint window_flags)

#include "nocturne.h"

void __cdecl shape_edittool_cpp_CEditorTools_createModalWindow_FUN_004a0970(CEditorTools *this_ptr,int left,int top,int right,int bottom,char *text_content,uint window_flags)

{
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar1;
  uint uVar7;
  void *pvVar8;
  int iVar7;
  SWindow *pSVar10;
  char *buffer;
  int iVar11;
  uint *puVar12;
  char *pcVar13;
  int local_24;
  uint *local_14;
  SWindow *pSVar1;
  CBitFont *this_ptr_00;
  int iVar2;
  byte bVar15;
  
  bVar15 = 0;
  if (g_EditorFont == (CBitFont *)0x0) {
    g_CurrentFilename = "..\\shape\\edittool.cpp";
    g_CurrentLineNumber = 141;
    core_main_c_displayErrorAndQuit_FUN_00506f10("gEdFont must be set by the application.");
  }
#if NOCTURNE_AUTHENTIC_HUD_SCALE
  g_EditorFontMaxCharWidth = g_EditorFont->max_char_width;
  g_EditorFontLineHeight = engine_font_cpp_CBitFont_getCharHeight_FUN_004d01d0(g_EditorFont,0x6a);
#else
  nocturne_ui_editor_metrics();
#endif
  if (4 < g_WindowStackCount) {
    g_CurrentFilename = "..\\shape\\edittool.cpp";
    g_CurrentLineNumber = 1976;
    core_main_c_displayErrorAndQuit_FUN_00506f10("Can't open another window!");
  }
  iVar2 = g_WindowStackCount;
  pSVar10 = g_WindowStack + g_WindowStackCount;
  iVar3 = g_WindowWidth / 0x80;
  iVar4 = g_WindowHeight / 0x60;
  left = left - iVar3;
  top = top - iVar4;
  right = right + iVar3;
  bottom = bottom + iVar4;
  if (left < 0) {
    left = 0;
  }
  if (g_WindowWidth < right) {
    right = g_WindowWidth;
  }
  pSVar1 = g_WindowStack + g_WindowStackCount;
  g_WindowStackCount = g_WindowStackCount + 1;
  pSVar1->text_buffer[0] = '\0';
  local_24 = 0;
  if (text_content != (char *)0x0) {
    buffer = g_WindowStack[iVar2].text_buffer;
    iVar5 = engine_font_cpp_CBitFont_wrapText_FUN_004d0010
                      (g_EditorFont,text_content,g_TextWrapBuffer,0x14,200,
                       (right - left) + iVar3 * -2);
    iVar11 = 0;
    if (0 < iVar5) {
      pcVar13 = g_TextWrapBuffer;
      do {
        iVar11 = iVar11 + 1;
        iVar6 = _sprintf(buffer,"%s\n",pcVar13);
        buffer = buffer + iVar6;
        pcVar13 = pcVar13 + 200;
      } while (iVar11 < iVar5);
    }
    this_ptr_00 = g_EditorFont;
    if (0 < iVar5) {
      buffer[-1] = 0;
#if NOCTURNE_AUTHENTIC_HUD_SCALE
      iVar1 = engine_font_cpp_CBitFont_getTextHeight_FUN_004cff40
                        (this_ptr_00,g_WindowStack[iVar2].text_buffer);
#else
      iVar1 = nocturne_ui_text_height(this_ptr_00,g_WindowStack[iVar2].text_buffer,
                                      nocturne_ui_editor_scale());
#endif
      local_24 = g_EditorFontLineHeight + iVar1;
#if NOCTURNE_AUTHENTIC_HUD_SCALE
      iVar1 = engine_font_cpp_CBitFont_getTextHeight_FUN_004cff40(g_EditorFont,"j");
#else
      iVar1 = nocturne_ui_text_height(g_EditorFont,"j",nocturne_ui_editor_scale());
#endif
      if (local_24 < iVar1 + g_EditorFontLineHeight) {
        local_24 = iVar1 + g_EditorFontLineHeight;
      }
      bottom = bottom + local_24 / 2;
      top = top - local_24 / 2;
    }
  }
  if (top < 0) {
    top = 0;
  }
  if (g_WindowHeight < bottom) {
    bottom = g_WindowHeight;
  }
#if !NOCTURNE_AUTHENTIC_MENU
  if (((window_flags & 1) == 0) && (nocturne_screen_window_hold(iVar2) == 0)) {
#else
  if ((window_flags & 1) == 0) {
#endif
    if (g_WindowStackCount == 1) {
      shape_edittool_cpp_CEditorTools_backupScreen_FUN_0049e410(this_ptr);
    }
    g_WindowStack[iVar2].backup_width = g_WindowWidth;
    iVar1 = g_WindowStack[iVar2].backup_width * g_BitsPerPixel;
    g_WindowStack[iVar2].backup_height = g_WindowHeight;
    uVar7 = iVar1 / 8;
    iVar1 = g_WindowStack[iVar2].backup_height;
    g_WindowStack[iVar2].backup_x_offset = 0;
    g_WindowStack[iVar2].backup_y_offset = 0;
    pvVar8 = shape_memdbg_cpp_debugMalloc_FUN_0050f250
                       (iVar1 * uVar7,"..\\shape\\edittool.cpp",2055);
    g_WindowStack[iVar2].screen_backup_buffer = pvVar8;
    if (pvVar8 == (void *)0x0) {
      g_CurrentFilename = "..\\shape\\edittool.cpp";
      g_CurrentLineNumber = 2057;
      core_main_c_displayErrorAndQuit_FUN_00506f10("Out of memory to open editor window.");
    }
    local_14 = (uint *)g_WindowStack[iVar2].screen_backup_buffer;
    iVar1 = 0;
    if (0 < g_WindowStack[iVar2].backup_height) {
      do {
        iVar7 = g_WindowStack[iVar2].backup_x_offset * g_BitsPerPixel;
        puVar12 = (uint *)
                  ((char *)g_ScreenBufferArray[g_WindowStack[iVar2].backup_y_offset + iVar1] +
                  iVar7 / 8);
        memcpy(local_14,puVar12,uVar7);
        local_14 = (uint *)((char *)local_14 + uVar7);
        iVar1 = iVar1 + 1;
      } while (iVar1 < g_WindowStack[iVar2].backup_height);
    }
  }
  else {
    g_WindowStack[iVar2].screen_backup_buffer = (void *)0x0;
  }
  g_WindowStack[iVar2].saved_clip.left = g_ClipLeft;
  g_WindowStack[iVar2].saved_clip.top = g_ClipTop;
  g_WindowStack[iVar2].saved_clip.right = g_ClipRight;
  g_WindowStack[iVar2].saved_clip.bottom = g_ClipBottom;
  g_WindowStack[iVar2].saved_projection = g_Projection;
  g_WindowStack[iVar2].saved_viewport_width = g_ViewportWidth;
  g_WindowStack[iVar2].saved_viewport_height = g_ViewportHeight;
  pSVar10->rect.left = left;
  g_WindowStack[iVar2].rect.top = top;
  g_WindowStack[iVar2].rect.right = right;
  g_WindowStack[iVar2].rect.bottom = bottom;
  engine_2d_c_setupViewportAndClipping_FUN_00401800
            (left + iVar3,top + iVar4 + local_24,(right - iVar3) + -1,(bottom - iVar4) + -1);
  return;
}
