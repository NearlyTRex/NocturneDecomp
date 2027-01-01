// Name: core_game.cpp_CGame_processHotkeys_FUN_004dcee0
// Address: 004dcee0
// MANUAL RECONSTRUCTION
// Address Range: [[004dcee0, 004dd7e5]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_processHotkeys_FUN_004dcee0(CGame *this_ptr)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_processHotkeys_FUN_004dcee0(CGame *this_ptr)

{
  CScript *pCVar2;
  CDemonSet *pCVar3;
  int iVar4;
  int iVar5;
  _FILE *file_ptr;
  char *pcVar6;
#if NOCTURNE_AUTHENTIC_HOTKEYS
  uint clear_enabled;
#endif
  float fVar8;
  float fStack_184;
  char acStack_118 [232];
  float fStack_2c;
  int iStack_30;

  if (g_ModalDialogActive == 0) {
    if (this_ptr->cinematic_skip_in_progress == 0) {
#if !NOCTURNE_AUTHENTIC_NETPLAY
      nocturne_net_skip_poll();
#endif
#if !NOCTURNE_AUTHENTIC_HOTKEYS
      iVar5 = this_ptr->is_game_active;
#endif
      if ((((this_ptr->developer_mode_enabled != 0) &&
           (iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL), iVar4 != 0)) &&
          (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_E), iVar4 != 0)) &&
         (iVar4 = 1 - this_ptr->is_game_active, this_ptr->is_game_active = iVar4, iVar4 != 0)) {
        core_setdir_cpp_CDemonSet_evaluateVirtualDirector_FUN_005751d0
                  (g_CDemonSetPtr,g_CScriptPtr->focus_actor,1);
        g_CScriptPtr->focus_actor_changed = 0;
      }
#if !NOCTURNE_AUTHENTIC_HOTKEYS
      if (this_ptr->is_game_active != iVar5) {
        nocturne_hotkeys_edit_mode_changed(this_ptr);
      }
#endif
      if ((this_ptr->is_game_active == 0) &&
         (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_C), iVar4 != 0)) {
        iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LSHIFT);
        pCVar3 = g_CDemonSetPtr;
        if (iVar4 == 0) {
          iVar4 = this_ptr->camera_view_index + 1;
          this_ptr->camera_view_index = iVar4;
          if (pCVar3->camera_count <= iVar4) {
            this_ptr->camera_view_index = 0;
          }
        }
        else {
          iVar4 = this_ptr->camera_view_index + -1;
          this_ptr->camera_view_index = iVar4;
          if (iVar4 < 0) {
            this_ptr->camera_view_index = g_CDemonSetPtr->camera_count + -1;
          }
        }
        core_set_cpp_CDemonSet_setCameraView_FUN_0056ae50
                  (g_CDemonSetPtr,this_ptr->camera_view_index);
      }
    }
    if (((this_ptr->developer_mode_enabled != 0) &&
        (iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL), iVar4 != 0)) &&
       (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_Y), iVar4 != 0)) {
      iVar4 = 1 - this_ptr->is_paused;
      this_ptr->is_paused = iVar4;
      if (iVar4 == 0) {
        core_sound_cpp_CSound_init_FUN_005b2dd0(g_CSoundPtr);
      }
      else {
        g_MouseButtonFlags.dword = 0;
        core_sound_cpp_CSound_shutdown_FUN_005b2f70(g_CSoundPtr);
      }
    }
    if ((((this_ptr->developer_mode_enabled != 0) ||
         (pcVar6 = getenv("SPOOKHOUSE"), pcVar6 != (char *)0x0)) &&
        (iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL), iVar4 != 0)) &&
       (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_Z), iVar4 != 0)) {
#if NOCTURNE_AUTHENTIC_HOTKEYS
      this_ptr->camera_debug_enabled = 1 - this_ptr->camera_debug_enabled;
#else
      nocturne_debug_view_toggle(NOCTURNE_CHEAT_CAMERA_DEBUG);
#endif
    }
    iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LMENU);
#if !NOCTURNE_AUTHENTIC_HOTKEYS
    if (this_ptr->developer_mode_enabled == 0) {
      iVar4 = 0;
    }
#endif
    if ((iVar4 != 0) &&
       (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_M), iVar4 != 0)) {
#if NOCTURNE_AUTHENTIC_HOTKEYS
      g_RenderMotionDebug = (int)(g_RenderMotionDebug == 0);
#else
      nocturne_debug_view_toggle(NOCTURNE_CHEAT_MOTION_DEBUG);
#endif
    }
    if (((this_ptr->subtitle_system_enabled == 0) &&
        (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F5), iVar4 != 0)) ||
       ((iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL), iVar4 != 0 &&
        (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_M), iVar4 != 0)))) {
      iVar4 = sound_sndmain_cpp_isSoundMuted_FUN_005a96b0();
      if (iVar4 == 0) {
        core_sound_cpp_CSound_shutdown_FUN_005b2f70(g_CSoundPtr);
        sound_sndmain_cpp_setSoundMuted_FUN_005a96c0(1);
      }
      else {
        sound_sndmain_cpp_setSoundMuted_FUN_005a96c0(0);
        core_sound_cpp_CSound_init_FUN_005b2dd0(g_CSoundPtr);
      }
    }
    if ((((this_ptr->developer_mode_enabled != 0) &&
         (iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL), iVar4 != 0)) &&
        (iVar5 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_W),
        iVar4 = g_WindowHeight, iVar5 != 0)) && (0x1df < g_WindowHeight)) {
#if NOCTURNE_AUTHENTIC_HOTKEYS
      iVar5 = 1 - this_ptr->screen_clear_enabled;
      this_ptr->screen_clear_enabled = iVar5;
      if (iVar5 != 0) {
        iVar4 = 0xf0;
      }
      clear_enabled = (uint)(iVar5 != 0);
#if NOCTURNE_AUTHENTIC_DEBUG_WINDOW
      core_set_cpp_CDemonSet_reinitCamera_FUN_0056b7e0
                (g_CDemonSetPtr,clear_enabled,clear_enabled,iVar4);
#else
      (void)clear_enabled;
#endif
#else
      nocturne_debug_view_toggle(NOCTURNE_CHEAT_SCRIPT_DEBUG);
#endif
    }
    if (((this_ptr->developer_mode_enabled != 0) && (g_MovieRecordingArmed == 0)) &&
       ((iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL), iVar4 != 0 &&
        ((iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_V), iVar4 != 0 &&
         (0x1df < g_WindowHeight)))))) {
#if NOCTURNE_AUTHENTIC_HOTKEYS
      this_ptr->debug_toggle_flag = (uint)(this_ptr->debug_toggle_flag == 0);
#else
      nocturne_debug_view_toggle(NOCTURNE_CHEAT_DIRECTOR_DEBUG);
#endif
    }
    iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL);
    if (((iVar4 != 0) &&
        (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_S), iVar4 != 0)) &&
       (this_ptr->letterbox_mode == 0)) {
      core_game_cpp_CGame_saveGame_FUN_004e0cd0(this_ptr,(char *)0x0);
    }
    iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_F2);
    if ((iVar4 != 0) && (this_ptr->letterbox_mode == 0)) {
      core_game_cpp_CGame_saveGame_FUN_004e0cd0(this_ptr,(char *)0x0);
    }
    iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_F3);
#if !NOCTURNE_AUTHENTIC_NETPLAY
    if (nocturne_net_session_active() != 0) {
      iVar4 = 0;
    }
#endif
    if (iVar4 != 0) {
      core_game_cpp_CGame_promptLoadGame_FUN_004e36f0(this_ptr);
    }
    iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_F6);
    if ((iVar4 != 0) && (this_ptr->letterbox_mode == 0)) {
      core_game_cpp_CGame_saveGame_FUN_004e0cd0(this_ptr,"quicksavedgame.noc");
      fVar8 = 2.0;
      pcVar6 = support_newmsg_cpp_getLocalizedString_FUN_005441f0("Quick Save");
      core_game_cpp_CGame_displayMessage_FUN_004d7f20(this_ptr,pcVar6,fVar8);
    }
    if ((this_ptr->subtitle_system_enabled == 0) &&
       (iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_F9), iVar4 != 0)) {
      file_ptr = engine_dosio_cpp_getFile_FUN_00481a50
                           ("save",nocturne_save_format_newest("quicksavedgame.noc"),"rb");
      if (file_ptr == (_FILE *)0x0) {
        fVar8 = 2.0;
        pcVar6 = support_newmsg_cpp_getLocalizedString_FUN_005441f0
                           ("No quicked saved game to load");
        core_game_cpp_CGame_displayMessage_FUN_004d7f20(this_ptr,pcVar6,fVar8);
      }
      else {
        shape_memdbg_cpp_closeFile_FUN_0050f9b0(file_ptr,"..\\core\\game.cpp",2421);
        pcVar6 = support_newmsg_cpp_getLocalizedString_FUN_005441f0
                           ("Restore quick saved game?");
        iVar4 = shape_edittool_cpp_CEditorTools_showDestructiveActionConfirmDialog_FUN_0049f060
                          (g_CEditorToolsPtr,pcVar6);
        if (iVar4 != 0) {
          this_ptr->need_chapter_reload = 1;
          strcpy(this_ptr->chapter_reload_filename,nocturne_save_format_newest("quicksavedgame.noc"));
        }
      }
    }
    iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F1);
    if (iVar4 != 0) {
      this_ptr->show_customizable_keys = (uint)(this_ptr->show_customizable_keys == 0);
    }
#if !NOCTURNE_AUTHENTIC_HOTKEYS
    nocturne_hotkeys_poll(this_ptr);
#endif
    if (((this_ptr->developer_mode_enabled != 0) ||
        (pcVar6 = getenv("SPOOKHOUSE"), pcVar6 != (char *)0x0)) &&
       (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_TAB), iVar4 != 0)) {
      this_ptr->console_enabled = (uint)(this_ptr->console_enabled == 0);
    }
    if (this_ptr->is_paused == 0) {
      if ((g_CScriptPtr->script_state != 2) &&
         (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F5),
         pCVar3 = g_CDemonSetPtr, iVar4 != 0)) {
        this_ptr->screen_clear_enabled = 1;
#if NOCTURNE_AUTHENTIC_DEBUG_WINDOW
        core_set_cpp_CDemonSet_reinitCamera_FUN_0056b7e0(pCVar3,0,0,0xf0);
#else
        (void)pCVar3;
#endif
        pCVar2 = g_CScriptPtr;
        this_ptr->subtitle_system_enabled = 1;
        if (pCVar2->script_state == 1) {
          pCVar2->script_state = 0;
        }
        else {
          pCVar2->script_state = 1;
        }
      }
      if (this_ptr->subtitle_system_enabled != 0) {
        if ((g_CScriptPtr->script_state == 2) &&
           (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F10), iVar4 != 0)) {
          g_CScriptPtr->script_state = 1;
        }
        iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F5);
        if (iVar4 != 0) {
          g_CScriptPtr->script_state = 0;
        }
        iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F9);
        if (iVar4 != 0) {
          core_script_cpp_CScript_resetDialogState_FUN_005602b0(g_CScriptPtr);
        }
      }
    }
    iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F11);
    if (iVar4 != 0) {
      iVar4 = this_ptr->gamma + -0x400;
      this_ptr->gamma = iVar4;
      if (iVar4 < 0x8000) {
        this_ptr->gamma = 0x8000;
      }
      _sprintf
                (acStack_118,"Gamma : %f",(double)this_ptr->gamma * 1.52587890625e-05);
      core_game_cpp_CGame_displayMessage_FUN_004d7f20(this_ptr,acStack_118,1.0);
      core_set_cpp_CDemonSet_setGamma_FUN_00570d60(g_CDemonSetPtr,this_ptr->gamma);
    }
    iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F12);
    if (iVar4 != 0) {
      iVar4 = this_ptr->gamma + 0x400;
      this_ptr->gamma = iVar4;
      if (0x10000 < iVar4) {
        this_ptr->gamma = 0x10000;
      }
      _sprintf
                (acStack_118,"Gamma : %f",(double)this_ptr->gamma * 1.52587890625e-05);
      core_game_cpp_CGame_displayMessage_FUN_004d7f20(this_ptr,acStack_118,1.0);
      core_set_cpp_CDemonSet_setGamma_FUN_00570d60(g_CDemonSetPtr,this_ptr->gamma);
    }
    if (((this_ptr->developer_mode_enabled != 0) &&
        (iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL), iVar4 != 0)) &&
       (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_H), iVar4 != 0)) {
      g_CDemonSetPtr->set_lights_enabled = (uint)(g_CDemonSetPtr->set_lights_enabled == 0);
    }
    if (((this_ptr->developer_mode_enabled != 0) &&
        (iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LMENU), iVar4 != 0)) &&
       (iVar4 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_A), iVar4 != 0)) {
      fStack_2c = 0.02;
      iVar4 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LSHIFT);
      if (iVar4 != 0) {
        fStack_2c = -0.02;
      }
      iStack_30 = g_CDemonCameraInstance.corona_blend_factor;
      fStack_184 = (float)iStack_30 * (float)1.5259021896696401e-05 + fStack_2c;
      if (fStack_184 < 0.0) {
        fStack_184 = 0.0;
      }
      if (1.0 < fStack_184) {
        fStack_184 = 1.0;
      }
      for (iVar4 = 0; iVar4 < g_CDemonSetPtr->camera_count; iVar4 = iVar4 + 1) {
        core_set_cpp_CDemonSet_setCameraAmbientValue_FUN_00570e20(g_CDemonSetPtr,iVar4,fStack_184);
      }
    }
  }
  return;
}
