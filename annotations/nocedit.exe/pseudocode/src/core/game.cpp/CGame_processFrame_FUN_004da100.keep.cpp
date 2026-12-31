// Name: core_game.cpp_CGame_processFrame_FUN_004da100
// Address: 004da100
// MANUAL RECONSTRUCTION
// Address Range: [[004da100, 004dadd2] [0060a649, 0060a685]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_processFrame_FUN_004da100(CGame *this_ptr)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_processFrame_FUN_004da100(CGame *this_ptr)

{
  CHero *pCVar2;
  uint uVar3;
  double dVar4;
  int iVar9;
  int iVar5;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  int iVar6;
  EDeathState EVar15;
  char *pcVar16;
  char *pcVar7;
  uint *puVar19;
  int iVar8;
  int iVar14;
  CSfxSample local_62c;
  int death_message_y;
  int death_message_h;
  int death_at_top;
  char death_message[64];
  char local_3dc [256];
  char local_2dc [256];
  char local_1dc [200];
  char local_114 [100];
  CSlew local_b0;
  CVector3i local_94;
  CVector3i local_88;
  CVector3f local_7c;
  CVector3i local_70;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  _FILE *local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  double dVar8;
  CNetGame *this_ptr_00;
  CVector3f *pCVar5;
  double dVar6;
  double dVar7;
  double dVar1;
  double dVar2;
  CHero *pCVar4;
#if !NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME
  int goggles_at_frame_start;
#endif

  local_40 = 0;
  if (this_ptr->profile_mode != 0) {
    local_44 = wincore_winrun_cpp_getTime_FUN_005f2dc0();
  }
  this_ptr_00 = g_CNetGamePtr;
  g_RenderedTriangleCount = 0;
  if ((this_ptr->cinematic_skip_in_progress == 0) && (g_CNetGamePtr->has_pending_sim_frame == 0)) {
    if (g_UseExternalRenderer != 0) {
      wincore_wddvmem_cpp_openScreenDevice_FUN_005ed580();
      local_40 = 1;
    }
    if ((this_ptr->screen_clear_enabled != 0) || (this_ptr->screen_clear_condition != 0)) {
      engine_special_cpp_clearScreen_FUN_005b3e70();
    }
#if !NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME
    goggles_at_frame_start = this_ptr->goggles_active;
#endif
    if (this_ptr->goggles_active == 0) {
      core_set_cpp_CDemonSet_renderScene_FUN_0056c1a0(g_CDemonSetPtr,1);
    }
    core_netgame_cpp_CNetGame_processClientFrame_FUN_005435a0(g_CNetGamePtr);
    if (this_ptr->is_paused == 0) {
#if !NOCTURNE_AUTHENTIC_AUTOMAP
      if (nocturne_automap_freezes_world() == 0)
#endif
      {
        core_game_cpp_CGame_process_FUN_004e3190(this_ptr);
      }
#if !NOCTURNE_AUTHENTIC_AUTOMAP
      else {
        nocturne_automap_clear_frame_effects();
      }
#endif
      core_sound_cpp_CSound_process_FUN_005b2fd0(g_CSoundPtr);
    }
    else {
      core_slew_cpp_CSlew_init_FUN_005a2060(&local_b0);
      pCVar4 = g_HeroActors[g_LocalHeroIndex];
      local_b0.position = (pCVar4->base).base.location.position;
      local_b0.orientation.vec = (pCVar4->base).base.orient.vec;
      core_slew_cpp_CSlew_processInput_FUN_005a20b0(&local_b0);
      (*((g_HeroActors[g_LocalHeroIndex]->base).base.vtable._ub)->setPositionAndOrientation)
                ((CDemonActor *)g_HeroActors[g_LocalHeroIndex],&local_b0.position,
                 &local_b0.orientation.vec);
      if ((g_MouseButtonFlags.bytes[0] & 1) != 0) {
        core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_0044d2a0
                  (&g_CDemonCameraInstance,g_MouseX,g_MouseY,&local_88);
        local_70 = local_88;
        core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044d370
                  (&g_CDemonCameraInstance,&local_70,&local_94);
        local_7c.x = (float)local_94.x * 0.00390625f;
        local_7c.y = (float)local_94.y * 0.00390625f;
        local_7c.z = (float)local_94.z * 0.00390625f;
        pCVar2 = g_HeroActors[g_LocalHeroIndex];
        (*((pCVar2->base).base.vtable._ub)->setPositionAndOrientation)
                  ((CDemonActor *)pCVar2,&local_7c,(CVector3f *)&(pCVar2->base).base.orient);
        g_MouseButtonFlags.bytes[0] = g_MouseButtonFlags.bytes[0] & 0xfe;
      }
    }
    core_game_cpp_CGame_updateDT_FUN_004d7d90(this_ptr);
#if NOCTURNE_CUTSCENE_SIM
    nocturne_cutscene_sim_frame(this_ptr);
#endif
#if !NOCTURNE_AUTHENTIC_AUTOMAP
    nocturne_automap_update();
#endif
    core_netgame_cpp_CNetGame_processServerFrame_FUN_00543150(g_CNetGamePtr);
#if !NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME
    if ((goggles_at_frame_start != 0) && (this_ptr->goggles_active == 0)) {
      core_set_cpp_CDemonSet_renderScene_FUN_0056c1a0(g_CDemonSetPtr,1);
    }
#endif
    if (this_ptr->goggles_active == 0) {
      core_set_cpp_CDemonSet_renderStaticLights_FUN_0056be80(g_CDemonSetPtr);
    }
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0048ca60(g_CDemonRendererPtr2,0xffff);
    if (this_ptr->profile_mode != 0) {
      iVar9 = wincore_winrun_cpp_getTime_FUN_005f2dc0();
      local_14 = iVar9 - local_44;
      dVar4 = ((double)local_14 * 0.055555555555555601 * 1.52587890625e-05 * 1000) /
              (double)g_CGamePtr->delta_time_float;
      engine_console_cpp_CConsole_printf_FUN_00441890
                (g_CConsolePtr,"screen paint : %3.2f ms\n",(double)dVar4);
    }
    if (this_ptr->skip_frame_render == 0) {
#if !NOCTURNE_AUTHENTIC_MENU
      if (nocturne_screen_frame_begin(this_ptr) == 0)
#endif
      engine_special_cpp_lockFrame_FUN_005b7210();
      if (this_ptr->goggles_active != 0) {
        core_set_cpp_CDemonSet_renderGogglesView_FUN_0056c990(g_CDemonSetPtr);
      }
#if !NOCTURNE_AUTHENTIC_HOTKEYS
      nocturne_scene_overlay_draw();
#endif
#if NOCTURNE_AUTHENTIC_HOTKEYS
      if (((this_ptr->developer_mode_enabled != 0) ||
          (pcVar7 = getenv("SPOOKHOUSE"), pcVar7 != (char *)0x0)) &&
         (iVar5 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F4), iVar5 != 0)) {
        g_ScreenshotIndex = g_ScreenshotIndex + 1;
        _sprintf(g_ScreenshotFilename,"demon%d.pcx",g_ScreenshotIndex);
        engine_pcx_c_saveScreenshotGeneral_FUN_005490c0(g_ScreenshotFilename);
      }
#endif
#if !NOCTURNE_AUTHENTIC_NETPLAY
      if (g_ModalDialogActive != 0) {
        nocturne_ui_push_screen_clip();
      }
#endif
      core_inv_cpp_CInventory_renderAllItems_FUN_00500690
                (&g_HeroActors[g_LocalHeroIndex]->inventory);
#if NOCTURNE_AUTHENTIC_DEBUG_WINDOW
      if (this_ptr->screen_clear_enabled != 0) {
        core_set_cpp_CDemonSet_renderLightDebugView_FUN_0056d190(g_CDemonSetPtr);
      }
#endif
      core_game_cpp_CGame_drawScreenBorder_FUN_004d7e50(this_ptr);
#if !NOCTURNE_AUTHENTIC_NETPLAY
      if (g_ModalDialogActive != 0) {
        nocturne_ui_pop_clip();
      }
#endif
#if !NOCTURNE_AUTHENTIC_AUTOMAP
      nocturne_automap_render();
#endif
      if (g_MovieRecordingArmed != 0) {
        iVar5 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL);
        if ((iVar5 != 0) &&
           (iVar5 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_V), iVar5 != 0)) {
          iVar5 = g_MovieRecordingActive;
          if (g_MovieRecordingActive == 0) {
            g_MovieRecordingActive = 1;
            g_MovieRecordingFrameCounter = iVar5;
          }
          else {
            g_MovieRecordingActive = 0;
          }
        }
        if ((g_MovieRecordingMaxFrames < 1) ||
           (g_MovieRecordingFrameCounter < g_MovieRecordingMaxFrames)) {
          if (g_MovieRecordingActive != 0) {
            _sprintf
                      (local_114,"noc%05d.raw",g_MovieRecordingFrameCounter);
            _sprintf
                      (local_1dc,"Movie recording active: movie\\%s",local_114);
            local_34 = engine_dosio_cpp_getFile_FUN_00481a50("movie",local_114,"wb")
            ;
            if (local_34 != (_FILE *)0x0) {
              local_38 = 0;
              if (0 < g_MovieRecordingHeight) {
                do {
                  local_30 = 0;
                  if (0 < g_MovieRecordingWidth) {
                    local_3c = local_38 + 1;
                    do {
                      local_28 = (local_30 * g_WindowWidth) / g_MovieRecordingWidth;
                      local_20 = ((local_30 + 1) * g_WindowWidth) / g_MovieRecordingWidth;
                      iVar5 = (local_38 * g_WindowHeight) / g_MovieRecordingHeight;
                      iVar6 = (local_3c * g_WindowHeight) / g_MovieRecordingHeight;
                      iVar8 = 0;
                      local_18 = 0;
                      local_1c = 0;
                      iVar14 = 0;
                      if (iVar5 < iVar6) {
                        local_24 = iVar5;
                        local_2c = iVar6;
                        do {
                          if (local_28 < local_20) {
                            puVar19 = (uint *)g_ScreenBufferArray[local_24] + local_28;
                            iVar5 = local_28;
                            do {
                              uVar3 = *puVar19;
                              iVar8 = iVar8 + (uVar3 >> 0x10 & 0xff);
                              puVar19 = puVar19 + 1;
                              iVar14 = iVar14 + (uVar3 >> 8 & 0xff);
                              iVar5 = iVar5 + 1;
                              local_1c = local_1c + (uVar3 & 0xff);
                              local_18 = local_18 + 1;
                            } while (iVar5 < local_20);
                          }
                          local_24 = local_24 + 1;
                        } while (local_24 < local_2c);
                      }
                      iVar14 = iVar14 / local_18;
                      local_1c = local_1c / local_18;
                      _fputc(iVar8 / local_18,local_34);
                      _fputc(iVar14,local_34);
                      iVar5 = local_30 + 1;
                      _fputc(local_1c,local_34);
                      local_30 = iVar5;
                    } while (iVar5 < g_MovieRecordingWidth);
                  }
                  local_38 = local_38 + 1;
                } while (local_38 < g_MovieRecordingHeight);
              }
              shape_memdbg_cpp_closeFile_FUN_0050f9b0(local_34,"..\\core\\game.cpp",272);
              engine_2d_c_drawText_FUN_00401fd0(local_1dc,0,0);
              g_MovieRecordingFrameCounter = g_MovieRecordingFrameCounter + 1;
            }
          }
        }
        else {
          g_MovieRecordingActive = 0;
        }
      }
#if !NOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA
      engine_3d_c_setRenderAlpha_FUN_00406d80(0xffff);
#endif
      core_script_cpp_CScript_renderSubtitles_FUN_00559b20(g_CScriptPtr);
      core_game_cpp_CGame_renderOverlay_FUN_004d8040(this_ptr);
      core_game_cpp_CGame_renderIrisFade_FUN_004e0aa0(this_ptr);
#if !NOCTURNE_AUTHENTIC_HOTKEYS
      nocturne_perf_overlay_render();
#endif
      if (this_ptr->camera_debug_enabled == 0) {
        DOUBLE_02d7c2e0 = 0.0;
        FLOAT_02d7c2e8 = 0.0;
      }
      else {
        _sprintf
                  (local_3dc,"Camera: \"%s\" Group %d",g_CDemonCameraInstance.camera_name,
                   g_CDemonSetPtr->cameras[g_CDemonSetPtr->selected_camera_index].camera_group);
        engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,g_WindowHeight + -0x16);
        FLOAT_02d7c2e8 = (float)((int)FLOAT_02d7c2e8 + 1);
        DOUBLE_02d7c2e0 = DOUBLE_02d7c2e0 + (double)this_ptr->delta_time_float;
        dVar4 = 1.0 / (double)this_ptr->delta_time_float;
        _sprintf
                  (local_3dc,"FR: %f, AVG: %f, PC: %d",
                   (double)dVar4,
                   (double)(int)FLOAT_02d7c2e8 / DOUBLE_02d7c2e0,
                   g_RenderedTriangleCount);
        engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,g_WindowHeight + -0xb);
        pCVar2 = g_HeroActors[g_LocalHeroIndex];
        dVar8 = (double)(pCVar2->base).base.orient.vec.y * 0.31830988619288902 * 180;
        dVar7 = (double)(pCVar2->base).base.orient.vec.z * 0.31830988619288902 * 180;
        dVar6 = 180 * (double)(pCVar2->base).base.orient.vec.x * 0.31830988619288902;
        dVar1 = (double)(pCVar2->base).base.location.position.z;
        dVar2 = (double)(pCVar2->base).base.location.position.y;
        _sprintf
                  (local_3dc,"Hero : %4.2f,%4.2f,%4.2f xyz and %3.2f,%3.2f,%3.2f pbh",
                   (double)(pCVar2->base).base.location.position.x,(double)dVar2,
                   (double)dVar1,(double)dVar6,(double)dVar7,(double)dVar8);
        engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,0);
        _sprintf
                  (local_3dc,"Slew : %s, Virtual Director : %s",g_OnOffLabels[this_ptr->is_paused],
                   g_OnOffLabels[this_ptr->is_game_active]);
        engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,0xb);
        pCVar5 = this_ptr->debug_fudge_target;
        if (pCVar5 != (CVector3f *)0x0) {
          _sprintf
                    (local_3dc,"Fudge: %g,%g,%g",
                     (double)pCVar5->x,(double)pCVar5->y,(double)pCVar5->z);
          engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,g_WindowHeight + -0x4d);
        }
        sound_sndmain_cpp_getSoundMemoryStats_FUN_005aa6a0
                  (&local_5c,&local_58,&local_54,&local_50,&local_4c,&local_48);
        local_14 = local_58;
        iVar5 = sound_sndmain_cpp_countActiveSfx_FUN_005a9ff0();
        _sprintf(local_3dc,"SFX: %d Samples: Active: %d/%.1fk Avail: %d/%.1fk Total alloc: %.1fk Free: %.1fk",
                 iVar5,local_5c,(double)local_58 * 0.0009765625,
                 local_54,(double)local_50 * 0.0009765625,
                 (double)(local_58 + local_50) * 0.0009765625,
                 (double)local_48 * 0.0009765625);
        engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,g_WindowHeight + -0x42);
        engine_texture_cpp_getTextureCacheStats_FUN_005dd970(local_3dc);
        engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,g_WindowHeight + -0x37);
        core_skeleton_cpp_getMemoryStats_FUN_005a1ed0(local_3dc);
        engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,g_WindowHeight + -0x2c);
        engine_2d_c_drawText_FUN_00401fd0(this_ptr->debug_info_string,0,g_WindowHeight + -0x21);
        if (g_UseDirect3D != 0) {
          iVar14 = engine_special_cpp_getTextureInfo_FUN_005b7e70(0x400);
          iVar5 = engine_special_cpp_getTextureInfo_FUN_005b7e70(0x200);
          iVar10 = engine_special_cpp_getTextureInfo_FUN_005b7e70(0x100);
          iVar11 = engine_special_cpp_getTextureInfo_FUN_005b7e70(0x80);
          iVar12 = engine_special_cpp_getTextureInfo_FUN_005b7e70(0x40);
          iVar13 = engine_special_cpp_getTextureInfo_FUN_005b7e70(0x20);
          _sprintf
                    (local_3dc,"32:%d,64:%d,128:%d,256:%d,512:%d,1024:%d",iVar13,iVar12,iVar11,iVar10,iVar5,
                     iVar14);
          engine_2d_c_drawText_FUN_00401fd0(local_3dc,0,0x2c);
        }
      }
      if (g_SoundDebugEnabled != 0) {
        uVar14 = sound_sndmain_cpp_getFirstActiveSfx_FUN_005a9ef0();
        iVar5 = 0x37;
        for (; uVar14 != 0; uVar14 = sound_sndmain_cpp_getNextActiveSfx_FUN_005a9f30(uVar14)) {
          sound_sndmain_cpp_CSfxSample_init_FUN_005a8480(&local_62c);
          iVar6 = sound_sndmain_cpp_getSfxSampleInfo_FUN_005a96e0(uVar14,&local_62c);
          if (iVar6 != 0) {
            engine_2d_c_drawTextXY_FUN_00402130(0,iVar5,local_62c.sample_info.name);
            iVar5 = iVar5 + 0xb;
          }
        }
      }
      if (this_ptr->event_processing_enabled != 0) {
        core_event_cpp_CEventList_render_FUN_004addf0(g_CEventListPtr);
      }
#if NOCTURNE_AUTHENTIC_DEBUG_WINDOW
      if ((this_ptr->subtitle_system_enabled != 0) && (this_ptr->screen_clear_enabled != 0)) {
        core_script_cpp_CScript_renderEditor_FUN_00559d80
                  (g_CScriptPtr,0,0xf0,g_WindowWidth + -1,g_WindowHeight + -1);
      }
#else
      nocturne_debug_window_frame();
#endif
      if (this_ptr->editor_tools_enabled != 0) {
        shape_edittool_cpp_CEditorTools_displayMemoryDiagnostics_FUN_004a2590
                  (g_CEditorToolsPtr,local_2dc);
        engine_2d_c_drawText_FUN_00401fd0(local_2dc,0,g_WindowHeight + -0x42);
      }
      EVar15 = (*(((g_HeroActors[g_LocalHeroIndex]->base).base.vtable._uc)->_uc).getDeathState)
                         (&g_HeroActors[g_LocalHeroIndex]->base);
#if !NOCTURNE_AUTHENTIC_NETPLAY
      if ((g_CNetGamePtr->connection_type == CONNECTION_CLIENT) &&
         ((g_HeroActors[g_LocalHeroIndex]->base).base.location.area_id < 0)) {
        EVar15 = DEATH_STATE_DEAD;
      }
#endif
      if (EVar15 == DEATH_STATE_DEAD) {
        death_message_h = g_MediumFont->max_char_height;
        death_message_y = g_WindowHeight - death_message_h * 2;
        death_at_top = 0;
#if !NOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA
        engine_3d_c_setRenderAlpha_FUN_00406d80(0xffff);
#endif
#if !NOCTURNE_AUTHENTIC_NETPLAY
        if (g_CNetGamePtr->connection_type == CONNECTION_CLIENT) {
          pcVar16 = support_newmsg_cpp_getLocalizedString_FUN_005441f0
                              ("Waiting for the host to bring you into the game.");
          death_message_y = death_message_h * 2;
          death_at_top = 1;
        }
        else {
          pcVar16 = support_newmsg_cpp_getLocalizedString_FUN_005441f0
                              ("You're dead.  Game over.");
        }
#else
        pcVar16 = support_newmsg_cpp_getLocalizedString_FUN_005441f0
                            ("You're dead.  Game over.");
#endif
        strcpy(death_message, pcVar16);
#if NOCTURNE_AUTHENTIC_HUD
        engine_font_cpp_CBitFont_drawTextCenterInBounds_FUN_004cdee0
                  (g_MediumFont,0,g_WindowWidth,death_message_y,
                   (uint)g_ColorCubeLookup[0x7c00],0,death_message);
#else
        nocturne_hud_death_banner(death_message,death_at_top);
#endif
      }
      if (this_ptr->show_customizable_keys != 0) {
#if NOCTURNE_AUTHENTIC_HOTKEYS
        core_game_cpp_CGame_showCustomizableKeys_FUN_004d89d0(this_ptr);
#else
        nocturne_keys_help_render(this_ptr);
#endif
      }
      if (this_ptr->console_enabled != 0) {
        engine_console_cpp_CConsole_render_FUN_00441b00(g_CConsolePtr);
      }
      if (0 < g_CPickList.base.item_count) {
        shape_edittool_cpp_CPickList_renderDialog_FUN_004a4d40(&g_CPickList);
      }
      if (this_ptr->is_paused != 0) {
        shape_edittool_cpp_CEditorTools_drawMousePointer_FUN_004a1380(g_CEditorToolsPtr,0);
      }
#if !NOCTURNE_AUTHENTIC_MENU
      if (nocturne_screen_frame_end() == 0)
#endif
      engine_special_cpp_unlockFrame_FUN_005b7250(0);
    }
    if (local_40 != 0) {
      wincore_wddvmem_cpp_closeScreenDevice_FUN_005ed630();
      return;
    }
  }
  else {
    this_ptr->is_paused = 0;
    core_netgame_cpp_CNetGame_processClientFrame_FUN_005435a0(this_ptr_00);
    core_game_cpp_CGame_process_FUN_004e3190(this_ptr);
    if (this_ptr->cinematic_skip_in_progress == 0) {
      core_game_cpp_CGame_updateDT_FUN_004d7d90(this_ptr);
    }
    else {
      core_game_cpp_CGame_slamDT_FUN_004e3080(this_ptr,0.25);
    }
    core_netgame_cpp_CNetGame_processServerFrame_FUN_00543150(g_CNetGamePtr);
  }
  return;
}
