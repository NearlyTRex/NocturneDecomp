// Name: core_game.cpp_CGame_processFrame_FUN_004ce580
// Address: 004ce580
// Address Range: [[004ce580, 004cf429]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_processFrame_FUN_004ce580(CGame *this_ptr)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

void __cdecl core_game_cpp_CGame_processFrame_FUN_004ce580(CGame *this_ptr)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  char cVar6;
  CHero *pCVar7;
  CVector3f *pCVar8;
  float fVar9;
  CNetGame *this_ptr_00;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  EDeathState EVar16;
  char *pcVar17;
  CLocation *pCVar18;
  UOrientationVector *pUVar19;
  uint *puVar20;
  char *pcVar21;
  byte bVar22;
  int aiStackY_1074 [579];
  CVector3i *input_ptr;
  int iStack_728;
  CSfxSample CStack_724;
  char acStack_4d4 [256];
  char acStack_3d4 [256];
  char acStack_2d4 [256];
  char acStack_1d4 [200];
  char acStack_10c [100];
  CSlew CStack_a8;
  CVector3i CStack_8c;
  CVector3i CStack_80;
  CVector3f CStack_74;
  CVector3i CStack_68;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  int local_48;
  int local_44;
  int iStack_40;
  int iStack_3c;
  _FILE *p_Stack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  
  bVar22 = 0;
  local_44 = 0;
  if (this_ptr->profile_mode != 0) {
    local_48 = wincore_winrun_cpp_getTime_FUN_005b2420();
  }
  this_ptr_00 = g_CNetGamePtr;
  g_RenderedTriangleCount = 0;
  if ((this_ptr->cinematic_skip_in_progress == 0) && (g_CNetGamePtr->has_pending_sim_frame == 0)) {
    if (g_INT_01c50948 != 0) {
      wincore_wddvmem_cpp_openScreenDevice_FUN_005acb10();
      local_44 = 1;
    }
    if ((this_ptr->screen_clear_enabled != 0) || (this_ptr->screen_clear_condition != 0)) {
      engine_special_cpp_clearScreen_FUN_0057dc40();
    }
    if (((g_CFieldNotesPtr->is_displayed == 0) && (this_ptr->goggles_active == 0)) &&
       (g_CPuzzle_PTR_007c3978 == (CPuzzle *)0x0)) {
      core_set_cpp_CDemonSet_renderScene_FUN_00550580(g_CDemonSetPtr,1);
    }
    if (g_CPuzzle_PTR_007c3978 != (CPuzzle *)0x0) {
      (**(code **)((int)g_CPuzzle_PTR_007c3978->vtable + 0x1c))(g_CPuzzle_PTR_007c3978);
    }
    core_netgame_cpp_CNetGame_processClientFrame_FUN_00530340(g_CNetGamePtr);
    if (this_ptr->is_paused == 0) {
      core_game_cpp_CGame_process_FUN_004d8060(this_ptr);
      core_sound_cpp_CSound_process_FUN_0057ce10(g_CSound_PTR_006236b8);
    }
    else {
      core_slew_cpp_CSlew_init_FUN_0056ba00(&CStack_a8);
      pCVar7 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
      pCVar18 = &(pCVar7->base).base.location;
      if (&CStack_a8 != (CSlew *)pCVar18) {
        CStack_a8.position.x = (pCVar18->position).x;
        CStack_a8.position.y = (pCVar7->base).base.location.position.y;
        CStack_a8.position.z = (pCVar7->base).base.location.position.z;
      }
      pCVar7 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
      pUVar19 = &(pCVar7->base).base.orient;
      if (&CStack_a8.orientation != pUVar19) {
        CStack_a8.orientation.vec.x = (pUVar19->vec).x;
        CStack_a8.orientation.vec.y = (pCVar7->base).base.orient.vec.y;
        CStack_a8.orientation.vec.z = (pCVar7->base).base.orient.vec.z;
      }
      core_slew_cpp_CSlew_processInput_FUN_0056ba50(&CStack_a8);
      (*((g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.vtable._ub)->
        setPositionAndOrientation)
                ((CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4],&CStack_a8.position,
                 (CVector3f *)&CStack_a8.orientation);
      if ((g_MouseButtonFlags.bytes[0] & 1) != 0) {
        core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_0044dd70
                  (&g_CDemonCameraInstance,g_MouseX,g_MouseY,&CStack_68);
        input_ptr = &CStack_8c;
        CStack_8c.x = CStack_68.x;
        *(uint *)((int)&CStack_8c + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_68 + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_8c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
             *(uint *)((int)&CStack_68 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044de40
                  (&g_CDemonCameraInstance,input_ptr,&CStack_80);
        CStack_8c.x = CStack_80.x;
        *(uint *)((int)&CStack_8c + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_80 + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_8c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
             *(uint *)((int)&CStack_80 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        CStack_74.x = (float)CStack_8c.x * 0.00390625f;
        CStack_74.y = (float)CStack_8c.y * 0.00390625f;
        CStack_74.z = (float)CStack_8c.z * 0.00390625f;
        pCVar7 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
        (*((pCVar7->base).base.vtable._ub)->setPositionAndOrientation)
                  ((CDemonActor *)pCVar7,&CStack_74,(CVector3f *)&(pCVar7->base).base.orient);
        g_MouseButtonFlags.bytes[0] = g_MouseButtonFlags.bytes[0] & 0xfe;
      }
    }
    core_game_cpp_CGame_updateDT_FUN_004cbf20(this_ptr);
    core_netgame_cpp_CNetGame_processServerFrame_FUN_0052fee0(g_CNetGamePtr);
    if (((g_CFieldNotesPtr->is_displayed == 0) && (this_ptr->goggles_active == 0)) &&
       (g_CPuzzle_PTR_007c3978 == (CPuzzle *)0x0)) {
      core_set_cpp_CDemonSet_renderStaticLights_FUN_00550260(g_CDemonSetPtr);
    }
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_00483de0
              (g_CDemonRenderer_PTR_00612560,0xffff);
    if (this_ptr->profile_mode != 0) {
      iStack_18 = wincore_winrun_cpp_getTime_FUN_005b2420();
      iStack_18 = iStack_18 - local_48;
      dVar1 = ((double)iStack_18 * 0.055555555555555601 * 1.52587890625e-05 * 1000) /
              (double)g_CGamePtr->delta_time_float;
      engine_console_cpp_CConsole_printf_FUN_00445430
                (g_CConsolePtr,"screen paint : %3.2f ms\n",SUB84(__BITCAST_UINT64(dVar1),0),
                 (int)((ulonglong)dVar1 >> 0x20));
    }
    if (this_ptr->skip_frame_render == 0) {
      engine_special_cpp_lockFrame_FUN_00581f50();
      if (g_CFieldNotesPtr->is_displayed == 0) {
        if (g_CPuzzle_PTR_007c3978 == (CPuzzle *)0x0) {
          if (this_ptr->goggles_active == 0) {
            if (this_ptr->special_view_active != 0) {
              core_set_cpp_CDemonSet_renderMonsterVisionView_FUN_00551170(g_CDemonSetPtr);
            }
          }
          else {
            core_set_cpp_CDemonSet_renderGogglesView_FUN_00550da0(g_CDemonSetPtr);
          }
        }
        else {
          (**(code **)((int)g_CPuzzle_PTR_007c3978->vtable + 0x18))(g_CPuzzle_PTR_007c3978);
        }
      }
      else {
        core_fldnotes_cpp_CFieldNotes_draw_FUN_004be0f0(g_CFieldNotesPtr);
      }
      if (((this_ptr->developer_mode_enabled != 0) ||
          (pcVar21 = getenv("SPOOKHOUSE"), pcVar21 != (char *)0x0))
         && (iVar10 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                                (g_CKeys_PTR_0061f2a4,DIK_F4), iVar10 != 0)) {
        g_ScreenshotIndex = g_ScreenshotIndex + 1;
        _sprintf(g_ScreenshotFilename,"demon%d.pcx",g_ScreenshotIndex);
        engine_pcx_c_saveScreenshotGeneral_FUN_00535d80(g_ScreenshotFilename);
      }
      core_inv_cpp_CInventory_renderAllItems_FUN_004fae10
                (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory);
      if (this_ptr->screen_clear_enabled != 0) {
        core_set_cpp_CDemonSet_renderLightDebugView_FUN_00551a50(g_CDemonSetPtr);
      }
      core_game_cpp_CGame_drawScreenBorder_FUN_004cc0c0(this_ptr);
      if (g_MovieRecordingArmed != 0) {
        iVar10 = (*g_CKeys_PTR_0061f2a4->vtable->getKeyState)(g_CKeys_PTR_0061f2a4,DIK_LCONTROL);
        if ((iVar10 != 0) &&
           (iVar10 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                               (g_CKeys_PTR_0061f2a4,DIK_V), iVar10 != 0)) {
          iVar10 = g_MovieRecordingActive;
          if (g_MovieRecordingActive == 0) {
            g_MovieRecordingActive = 1;
            g_MovieRecordingFrameCounter = iVar10;
          }
          else {
            g_MovieRecordingActive = 0;
          }
        }
        if ((g_MovieRecordingMaxFrames < 1) ||
           (g_MovieRecordingFrameCounter < g_MovieRecordingMaxFrames)) {
          if (g_MovieRecordingActive != 0) {
            _sprintf(acStack_10c,"noc%05d.raw",g_MovieRecordingFrameCounter);
            _sprintf(acStack_1d4,"Movie recording active: movie\\%s",acStack_10c);
            p_Stack_38 = engine_dosio_cpp_getFile_FUN_00479180
                                   ("movie",acStack_10c,"wb");
            if (p_Stack_38 != (_FILE *)0x0) {
              iStack_3c = 0;
              if (0 < g_MovieRecordingHeight) {
                do {
                  iStack_34 = 0;
                  if (0 < g_MovieRecordingWidth) {
                    iStack_40 = iStack_3c + 1;
                    do {
                      iStack_2c = (iStack_34 * g_INT_0061b498) / g_MovieRecordingWidth;
                      iStack_24 = ((iStack_34 + 1) * g_INT_0061b498) / g_MovieRecordingWidth;
                      iVar10 = (iStack_3c * g_INT_0061b49c) / g_MovieRecordingHeight;
                      iVar11 = (iStack_40 * g_INT_0061b49c) / g_MovieRecordingHeight;
                      iStack_1c = 0;
                      iStack_20 = 0;
                      iVar13 = 0;
                      iVar12 = 0;
                      if (iVar10 < iVar11) {
                        iStack_28 = iVar10 << 2;
                        iStack_30 = iVar11 << 2;
                        do {
                          if (iStack_2c < iStack_24) {
                            puVar20 = (uint *)(iStack_2c * 4 +
                                              *(int *)((int)g_ScreenBufferArray + iStack_28));
                            iVar10 = iStack_2c;
                            do {
                              uVar15 = *puVar20;
                              puVar20 = puVar20 + 1;
                              iStack_20 = iStack_20 + (uVar15 >> 0x10 & 0xff);
                              iVar10 = iVar10 + 1;
                              iVar13 = iVar13 + (uVar15 & 0xff);
                              iStack_1c = iStack_1c + 1;
                              iVar12 = iVar12 + (uVar15 >> 8 & 0xff);
                            } while (iVar10 < iStack_24);
                          }
                          iStack_28 = iStack_28 + 4;
                        } while (iStack_28 < iStack_30);
                      }
                      iStack_20 = iStack_20 / iStack_1c;
                      iVar12 = iVar12 / iStack_1c;
                      iVar13 = iVar13 / iStack_1c;
                      _fputc(iStack_20,p_Stack_38);
                      _fputc(iVar12,p_Stack_38);
                      _fputc(iVar13,p_Stack_38);
                      iStack_34 = iStack_34 + 1;
                    } while (iStack_34 < g_MovieRecordingWidth);
                  }
                  iStack_3c = iStack_3c + 1;
                } while (iStack_3c < g_MovieRecordingHeight);
              }
              _fclose(p_Stack_38);
              engine_2d_c_drawText_FUN_00401fe0(acStack_1d4,0,0);
              g_MovieRecordingFrameCounter = g_MovieRecordingFrameCounter + 1;
            }
          }
        }
        else {
          g_MovieRecordingActive = 0;
        }
      }
      core_script_cpp_CScript_renderSubtitles_FUN_005439b0(g_CScriptPtr);
      core_game_cpp_CGame_renderOverlay_FUN_004cc2b0(this_ptr);
      core_game_cpp_CGame_renderIrisFade_FUN_004d61e0(this_ptr);
      if (this_ptr->camera_debug_enabled == 0) {
        g_DOUBLE_01cc9ba0 = 0.0;
        g_INT_01cc9ba8 = 0;
      }
      else {
        engine_dosio_cpp_splitPath_FUN_00479580
                  (g_CDemonSetPtr->geometry_filename,(char *)0x0,(char *)0x0,
                   (char *)&CStack_724.taken,(char *)0x0);
        _sprintf(acStack_2d4,"Set: %s Camera: \"%s\" group %d",&CStack_724.taken,0x1fe382c,
                   g_CDemonSetPtr->cameras[g_CDemonSetPtr->selected_camera_index].camera_group);
        engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,g_INT_0061b49c + -0x16);
        g_INT_01cc9ba8 = g_INT_01cc9ba8 + 1;
        g_DOUBLE_01cc9ba0 = g_DOUBLE_01cc9ba0 + (double)this_ptr->delta_time_float;
        dVar1 = 1.0 / (double)this_ptr->delta_time_float;
        _sprintf(acStack_2d4,"FR: %f, AVG: %f, PC: %d",SUB84(__BITCAST_UINT64(dVar1),0),
                   (int)((ulonglong)dVar1 >> 0x20),
                   SUB84(__BITCAST_UINT64((double)g_INT_01cc9ba8 / g_DOUBLE_01cc9ba0),0),
                   (int)((ulonglong)((double)g_INT_01cc9ba8 / g_DOUBLE_01cc9ba0) >> 0x20),
                   g_RenderedTriangleCount);
        engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,g_INT_0061b49c + -0xb);
        pCVar7 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
        fVar9 = (float)180;
        dVar1 = (double)((pCVar7->base).base.orient.vec.y * 0.3183099f * fVar9);
        dVar2 = (double)((pCVar7->base).base.orient.vec.z * 0.3183099f * fVar9);
        dVar3 = (double)(fVar9 * (pCVar7->base).base.orient.vec.x * 0.3183099f);
        dVar4 = (double)(pCVar7->base).base.location.position.z;
        dVar5 = (double)(pCVar7->base).base.location.position.y;
        _sprintf(acStack_2d4,"Hero : %4.2f,%4.2f,%4.2f xyz and %3.2f,%3.2f,%3.2f pbh",
                   (double)(pCVar7->base).base.location.position.x,SUB84(__BITCAST_UINT64(dVar5),0),
                   (int)((ulonglong)dVar5 >> 0x20),SUB84(__BITCAST_UINT64(dVar4),0),(int)((ulonglong)dVar4 >> 0x20),
                   SUB84(__BITCAST_UINT64(dVar3),0),(int)((ulonglong)dVar3 >> 0x20),SUB84(__BITCAST_UINT64(dVar2),0),
                   (int)((ulonglong)dVar2 >> 0x20),SUB84(__BITCAST_UINT64(dVar1),0),(int)((ulonglong)dVar1 >> 0x20));
        engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,0);
        _sprintf(acStack_2d4,"Slew : %s, Virtual Director : %s",
                   (&PTR_s_Off_0061d960)[this_ptr->is_paused],
                   (&PTR_s_Off_0061d960)[this_ptr->is_game_active]);
        engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,0xb);
        pCVar8 = this_ptr->debug_fudge_target;
        if (pCVar8 != (CVector3f *)0x0) {
          _sprintf(acStack_2d4,"Fudge: %g,%g,%g",SUB84(__BITCAST_UINT64((double)pCVar8->x),0),
                     (int)((ulonglong)(double)pCVar8->x >> 0x20),SUB84(__BITCAST_UINT64((double)pCVar8->y),0),
                     (int)((ulonglong)(double)pCVar8->y >> 0x20),SUB84(__BITCAST_UINT64((double)pCVar8->z),0),
                     (int)((ulonglong)(double)pCVar8->z >> 0x20));
          engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,g_INT_0061b49c + -0x4d);
        }
        sound_sndmain_cpp_getSoundMemoryStats_FUN_005746e0
                  (&iStack_54,&stack0xfffff8d8,&iStack_50,(int *)&stack0xfffff8d4,&iStack_4c,
                   (int *)&stack0xfffff8d0);
        iStack_18 = iStack_728;
        sound_sndmain_cpp_countActiveSfx_FUN_00573e20();
        _sprintf(acStack_2d4,"SFX: %d Samples: Active: %d/%.1fk Avail: %d/%.1fk Total alloc: %.1fk Free: %.1fk");
        engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,g_INT_0061b49c + -0x42);
        engine_texture_cpp_getTextureCacheStats_FUN_00597cd0(acStack_2d4);
        engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,g_INT_0061b49c + -0x37);
        core_skeleton_cpp_getMemoryStats_FUN_0056b780(acStack_2d4);
        engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,g_INT_0061b49c + -0x2c);
        engine_2d_c_drawText_FUN_00401fe0(this_ptr->debug_info_string,0,g_INT_0061b49c + -0x21);
        if (g_INT_02c83370 != 0) {
          engine_special_cpp_getTextureInfo_FUN_00582bf0(0x400);
          iVar10 = engine_special_cpp_getTextureInfo_FUN_00582bf0(0x200);
          iVar11 = engine_special_cpp_getTextureInfo_FUN_00582bf0(0x100);
          iVar12 = engine_special_cpp_getTextureInfo_FUN_00582bf0(0x80);
          iVar13 = engine_special_cpp_getTextureInfo_FUN_00582bf0(0x40);
          iVar14 = engine_special_cpp_getTextureInfo_FUN_00582bf0(0x20);
          _sprintf(acStack_2d4,"32:%d,64:%d,128:%d,256:%d,512:%d,1024:%d",iVar14,iVar13,iVar12,iVar11,
                     iVar10);
          engine_2d_c_drawText_FUN_00401fe0(acStack_2d4,0,0x2c);
        }
      }
      if (g_INT_01cd0c48 != 0) {
        uVar15 = sound_sndmain_cpp_getFirstActiveSfx_FUN_00573d20();
        iVar10 = 0x37;
        for (; uVar15 != 0; uVar15 = sound_sndmain_cpp_getNextActiveSfx_FUN_00573d60(uVar15)) {
          sound_sndmain_cpp_CSfxSample_init_FUN_00572340(&CStack_724);
          iVar11 = sound_sndmain_cpp_getSfxSampleInfo_FUN_00573620(uVar15,&CStack_724);
          if (iVar11 != 0) {
            engine_2d_c_drawTextXY_FUN_00402140(0,iVar10,(char *)&CStack_724);
            iVar10 = iVar10 + 0xb;
          }
        }
      }
      if (this_ptr->event_processing_enabled != 0) {
        core_event_cpp_CEventList_render_FUN_004a6d80(g_CEventListPtr);
      }
      if ((this_ptr->subtitle_system_enabled != 0) && (this_ptr->screen_clear_enabled != 0)) {
        core_script_cpp_CScript_renderEditor_FUN_00543c00
                  (g_CScriptPtr,0,0xf0,g_INT_0061b498 + -1,g_INT_0061b49c + -1);
      }
      if (this_ptr->editor_tools_enabled != 0) {
        shape_edittool_cpp_CEditorTools_displayMemoryDiagnostics_FUN_00498e40
                  (g_CEditorToolsPtr,acStack_4d4);
        engine_2d_c_drawText_FUN_00401fe0(acStack_4d4,0,g_INT_0061b49c + -0x42);
      }
      EVar16 = (*(((g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.vtable._uc)->_uc).
                 getDeathState)(&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base);
      if (EVar16 == DEATH_STATE_DEAD) {
        pcVar17 = support_newmsg_cpp_getLocalizedString_FUN_00531090
                            ("You're dead.  Game over.");
        pcVar21 = acStack_3d4;
        do {
          cVar6 = *pcVar17;
          *pcVar21 = cVar6;
          if (cVar6 == '\0') break;
          cVar6 = pcVar17[1];
          pcVar17 = pcVar17 + 2;
          pcVar21[1] = cVar6;
          pcVar21 = pcVar21 + 2;
        } while (cVar6 != '\0');
      }
      if (this_ptr->show_customizable_keys != 0) {
        core_game_cpp_CGame_showCustomizableKeys_FUN_004ccc40(this_ptr);
      }
      if (this_ptr->console_enabled != 0) {
        engine_console_cpp_CConsole_render_FUN_00445690(g_CConsolePtr);
      }
      if (0 < g_CPickList.base.item_count) {
        shape_edittool_cpp_CPickList_renderDialog_FUN_0049b830(&g_CPickList);
      }
      if (this_ptr->is_paused != 0) {
        shape_edittool_cpp_CEditorTools_drawMousePointer_FUN_00497870(g_CEditorToolsPtr,0);
      }
      if ((this_ptr->game_control == CONTROL_MODE_POINT_AND_CLICK) &&
         (core_event_cpp_CEventList_executeCommands_FUN_004a1b70
                    (g_CEventListPtr,"MouseControlMode"), -1 < g_INT_01cd0b40)) {
        core_game_cpp_CGame_drawCursor_FUN_004dc1a0(this_ptr);
      }
      uVar15 = this_ptr->goggles_active | this_ptr->special_view_active;
      if ((uVar15 == 0) && (g_INT_01cd0c5c != 0)) {
        engine_special_cpp_clearScreen_FUN_0057dc40();
      }
      g_INT_01cd0c5c = uVar15;
      engine_special_cpp_unlockFrame_FUN_00581fa0(0);
    }
    if (local_44 != 0) {
      wincore_wddvmem_cpp_closeScreenDevice_FUN_005acc00();
      return;
    }
  }
  else {
    this_ptr->is_paused = 0;
    core_netgame_cpp_CNetGame_processClientFrame_FUN_00530340(this_ptr_00);
    core_game_cpp_CGame_process_FUN_004d8060(this_ptr);
    if (this_ptr->cinematic_skip_in_progress == 0) {
      core_game_cpp_CGame_updateDT_FUN_004cbf20(this_ptr);
    }
    else {
      core_game_cpp_CGame_slamDT_FUN_004d7f50(this_ptr,0.25);
    }
    core_netgame_cpp_CNetGame_processServerFrame_FUN_0052fee0(g_CNetGamePtr);
  }
  return;
}
