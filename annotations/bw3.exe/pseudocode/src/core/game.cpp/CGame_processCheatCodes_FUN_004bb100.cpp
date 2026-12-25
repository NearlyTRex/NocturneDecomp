// Name: core_game.cpp_CGame_processCheatCodes_FUN_004bb100
// Address: 004bb100
// Address Range: [[004bb100, 004bd42d]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_processCheatCodes_FUN_004bb100(CGame *this_ptr)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

void __cdecl core_game_cpp_CGame_processCheatCodes_FUN_004bb100(CGame *this_ptr)

{
  byte bVar1;
  char cVar2;
  CHero *pCVar3;
  CWeapon *actor_ptr;
  double dVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  uint uVar9;
  int iVar10;
  byte *pbVar11;
  CDemonActor *pCVar12;
  CDemonActor *this_ptr_00;
  CSkeleton *pCVar13;
  int iVar14;
  int iVar15;
  CSkeleton *pCVar16;
  byte *pbVar17;
  byte bVar18;
  float afStackY_11d0 [907];
  CDemonSet *this_ptr_01;
  float fVar19;
  char local_388 [256];
  byte abStack_288 [100];
  SDamageInfo SStack_224;
  float fStack_1e8;
  float afStack_1e4 [4];
  float fStack_1d4;
  ulonglong local_1d0;
  int local_1c8;
  int local_1c4;
  int local_1c0;
  int local_1bc;
  int local_1b8;
  int local_1b4;
  int local_1b0;
  int local_1ac;
  int local_1a8;
  int local_1a4;
  int local_1a0;
  int local_19c;
  int local_198;
  int local_194;
  int local_190;
  int local_18c;
  int local_188;
  int local_184;
  int local_180;
  int iStack_17c;
  int iStack_178;
  int iStack_174;
  int iStack_170;
  int iStack_16c;
  int iStack_168;
  int iStack_164;
  int iStack_160;
  int iStack_15c;
  int iStack_158;
  int iStack_154;
  int iStack_150;
  int iStack_14c;
  int iStack_148;
  int iStack_144;
  int iStack_140;
  int iStack_13c;
  int iStack_138;
  float *local_134;
  int iStack_130;
  int iStack_12c;
  int iStack_128;
  int iStack_124;
  int iStack_120;
  int iStack_11c;
  int iStack_118;
  int iStack_114;
  int iStack_110;
  int iStack_10c;
  int iStack_108;
  int iStack_104;
  int iStack_100;
  int iStack_fc;
  float fStack_f8;
  CDeformableModelInstance *pCStack_f4;
  CSkeleton *pCStack_f0;
  CDeformableModelInstance *pCStack_ec;
  float fStack_e8;
  int iStack_e4;
  CDeformableModelInstance *pCStack_e0;
  float fStack_dc;
  int iStack_d8;
  CDeformableModelInstance *pCStack_d4;
  float fStack_d0;
  int iStack_cc;
  int iStack_c8;
  int iStack_c4;
  int iStack_c0;
  int iStack_bc;
  int iStack_b8;
  int iStack_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int iStack_84;
  int iStack_80;
  int iStack_7c;
  int iStack_78;
  int iStack_74;
  int iStack_70;
  int iStack_6c;
  int iStack_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  uint local_14;
  
  bVar18 = 0;
  if (g_INT_01d22200 == 0) {
    iVar7 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,"headOfHorror");
    if ((iVar7 != 0) && (g_CGamePtr->head_of_horror_cheat != 0x29a)) {
      fVar19 = 5.0;
      g_CGamePtr->head_of_horror_cheat = 0x29a;
      pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                         ("The horror has been unleashed.");
      core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
      core_sound_cpp_CSound_playSound_FUN_005609b0
                (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
    }
    if ((this_ptr->subtitle_system_enabled == 0) &&
       (iVar7 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F10), iVar7 != 0)) {
      iVar14 = 0;
      iVar7 = 100;
      pbVar17 = abStack_288;
      pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("Enter cheat code");
      iVar7 = shape_edittool_cpp_CEditorTools_showCheatInputDialog_FUN_0047ed20
                        (g_CEditorToolsPtr,pcVar8,(char *)pbVar17,iVar7,iVar14);
      if (iVar7 != 0) {
        iVar7 = 0;
        while (abStack_288[0] != 0) {
          wincore_winrun_cpp_enqueueInput_FUN_00580830((uint)abStack_288[iVar7]);
          iVar14 = iVar7 + 1;
          iVar7 = iVar7 + 1;
          abStack_288[0] = abStack_288[iVar14];
        }
      }
    }
    local_134 = &this_ptr->time_scale_factor;
    while( true ) {
      iVar7 = wincore_winrun_cpp_wasKeyPressed_FUN_00580800();
      if (iVar7 == 0) break;
      uVar9 = engine_keys_cpp_CKeys_getUppercasedInputKey_FUN_004df590(g_CKeysPtr);
      iVar7 = (uVar9 & 0xff) << 8;
      iVar14 = 0x13;
      do {
        iVar10 = iVar7;
        iVar15 = iVar14 + -1;
        g_CHAR_ARRAY_01d22c6f[iVar14 + 1] = g_CHAR_ARRAY_01d22c6f[iVar14];
        iVar7 = CONCAT31((int3)((uint)iVar10 >> 8),g_CHAR_ARRAY_01d22c6f[iVar14]);
        iVar14 = iVar15;
      } while (0 < iVar15);
      g_CHAR_ARRAY_01d22c6f[1] = (char)((uint)iVar10 >> 8);
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_DebugMode);
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      local_1c4 = 0;
      local_1c8 = iVar7;
      if (0 < iVar7) {
        local_b0 = 0;
        do {
          bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            local_1c4 = local_1c4 + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_b0 < iVar7);
      }
      if (local_1c4 == local_1c8) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        uVar9 = (uint)(this_ptr->developer_mode_enabled == 0);
        this_ptr->developer_mode_enabled = uVar9;
        if (uVar9 == 0) {
          pcVar8 = "Cheats turned off";
        }
        else {
          pcVar8 = "Cheats turned on";
        }
        fVar19 = 5.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960(pcVar8);
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_ShowFPS);
      local_1bc = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      local_1c0 = iVar7;
      if (0 < iVar7) {
        local_ac = 0;
        do {
          bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            local_1bc = local_1bc + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_ac < iVar7);
      }
      if (local_1bc == local_1c0) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        if (this_ptr->skip_frame_render == 0) {
          iVar7 = wincore_winrun_cpp_getTime_FUN_005806a0();
          this_ptr->skip_frame_render = 1;
          this_ptr->timing_related_flag = iVar7;
          this_ptr->frame_counter = 0;
        }
        else {
          iVar7 = wincore_winrun_cpp_getTime_FUN_005806a0();
          local_14 = iVar7 - this_ptr->timing_related_flag;
          dVar4 = (double)(int)local_14 * 0.055555555555555601;
          this_ptr->skip_frame_render = 0;
          dVar4 = (double)this_ptr->frame_counter / (dVar4 * 1.52587890625e-05);
          local_1d0._4_4_ = (uint)((ulonglong)dVar4 >> 0x20);
          uVar5 = local_1d0._4_4_;
          local_1d0._0_4_ = SUB84(__BITCAST_UINT64(dVar4),0);
          uVar6 = (uint)local_1d0;
          local_1d0 = dVar4;
          _sprintf(local_388,"FPS: %3.2lf",uVar6,uVar5);
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,local_388,5.0);
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_ProfileMode);
        local_1b4 = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_1b8 = iVar7;
        if (0 < iVar7) {
          local_a8 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_1b4 = local_1b4 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_a8 < iVar7);
        }
        if (local_1b4 == local_1b8) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          iVar7 = this_ptr->profile_mode + 1;
          this_ptr->profile_mode = iVar7;
          if (2 < iVar7) {
            this_ptr->profile_mode = 0;
          }
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_EventDebug);
        local_1ac = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_1b0 = iVar7;
        if (0 < iVar7) {
          local_a4 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_1ac = local_1ac + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_a4 < iVar7);
        }
        if (local_1ac == local_1b0) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          uVar9 = (uint)(this_ptr->event_processing_enabled == 0);
          this_ptr->event_processing_enabled = uVar9;
          if (uVar9 == 0) {
            pcVar8 = "Event debug off";
          }
          else {
            pcVar8 = "Event debug on";
          }
          fVar19 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960(pcVar8);
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
          core_sound_cpp_CSound_playSound_FUN_005609b0
                    (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_ScriptDebug);
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_1a4 = 0;
        local_1a8 = iVar7;
        if (0 < iVar7) {
          local_a0 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_1a4 = local_1a4 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_a0 < iVar7);
        }
        if (local_1a4 == local_1a8) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          uVar9 = (uint)(this_ptr->subtitle_system_enabled == 0);
          this_ptr->subtitle_system_enabled = uVar9;
          if (uVar9 == 0) {
            fVar19 = 5.0;
            pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("Script debug off")
            ;
            core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
            this_ptr_01 = g_CDemonSetPtr;
            iVar7 = g_INT_005fba1c;
            this_ptr->screen_clear_enabled = 0;
          }
          else {
            fVar19 = 5.0;
            pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("Script debug on");
            core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
            this_ptr_01 = g_CDemonSetPtr;
            iVar7 = 0xf0;
            this_ptr->screen_clear_enabled = 1;
          }
          core_set_cpp_CDemonSet_reinitCamera_FUN_005353b0(this_ptr_01,0,0,iVar7);
          core_sound_cpp_CSound_playSound_FUN_005609b0
                    (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_MemoryDebug);
        local_19c = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_1a0 = iVar7;
        if (0 < iVar7) {
          local_9c = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_19c = local_19c + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_9c < iVar7);
        }
        if (local_19c == local_1a0) {
          g_CHAR_ARRAY_01d22c6f[1] = (byte)local_19c ^ (byte)local_1a0;
          uVar9 = (uint)(this_ptr->editor_tools_enabled == 0);
          this_ptr->editor_tools_enabled = uVar9;
          if (uVar9 == 0) {
            pcVar8 = "Memory debugging off";
          }
          else {
            pcVar8 = "Memory debugging on";
          }
          fVar19 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960(pcVar8);
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
          core_sound_cpp_CSound_playSound_FUN_005609b0
                    (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_ManualAim);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      local_198 = iVar14;
      if (0 < iVar14) {
        local_98 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_98 < iVar14);
      }
      if (iVar7 == local_198) {
        fVar19 = 5.0;
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        this_ptr->aim_mode = AIM_MODE_MANUAL;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("Manual aim enabled");
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->aim_mode = this_ptr->aim_mode;
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_AutoAim);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      local_194 = iVar14;
      if (0 < iVar14) {
        local_94 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_94 < iVar14);
      }
      if (iVar7 == local_194) {
        fVar19 = 5.0;
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        this_ptr->aim_mode = AIM_MODE_AUTO;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("Auto aim enabled");
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->aim_mode = this_ptr->aim_mode;
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_MovieRecording);
        local_18c = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_190 = iVar7;
        if (0 < iVar7) {
          local_90 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_18c = local_18c + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_90 < iVar7);
        }
        if (local_18c == local_190) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          g_MovieRecordingActive = 0;
          g_MovieRecordingFrameCounter = 0;
          iVar7 = shape_edittool_cpp_CEditorTools_promptForValidFloat_FUN_0047ea10
                            (g_CEditorToolsPtr,"Enter Movie FPS",&g_MovieRecordingTargetFPS
                             ,1,0.25,240.0,1);
          if ((((iVar7 != 0) &&
               (iVar7 = shape_edittool_cpp_CEditorTools_promptForValidInteger_FUN_0047e940
                                  (g_CEditorToolsPtr,"Enter number of frames to record (or 0 to record until CTRL+V is pressed)",
                                   &g_MovieRecordingMaxFrames,1,0,99999,1), iVar7 != 0)) &&
              (iVar7 = shape_edittool_cpp_CEditorTools_promptForValidInteger_FUN_0047e940
                                 (g_CEditorToolsPtr,"Enter image width",
                                  &g_MovieRecordingWidth,1,1,9999,1), iVar7 != 0)) &&
             (iVar7 = shape_edittool_cpp_CEditorTools_promptForValidInteger_FUN_0047e940
                                (g_CEditorToolsPtr,"Enter image height",
                                 &g_MovieRecordingHeight,1,1,9999,1), iVar7 != 0)) {
            shape_edittool_cpp_CEditorTools_showMessage_FUN_0047ce80
                      (g_CEditorToolsPtr,"Press CTRL+V to begin recording.");
            g_MovieRecordingArmed = 1;
          }
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_CollisionDebug);
        local_184 = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_188 = iVar7;
        if (0 < iVar7) {
          local_8c = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_184 = local_184 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_8c < iVar7);
        }
        if (local_184 == local_188) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          this_ptr->collision_render_enabled = (uint)(this_ptr->collision_render_enabled == 0);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_SkeletonKey);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      local_180 = iVar14;
      if (0 < iVar14) {
        local_88 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_88 < iVar14);
      }
      if (iVar7 == local_180) {
        g_CHAR_ARRAY_01d22c6f[1] = (byte)((uint)iVar7 >> 8) ^ (byte)((uint)local_180 >> 8);
        pCVar12 = core_inv_cpp_CInventory_findItemByName_FUN_004db990
                            (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,
                             "Skeleton_key");
        if (pCVar12 == (CDemonActor *)0x0) {
          this_ptr_00 = core_actor_cpp_createActorByName_FUN_0040c4f0("CKeyActor");
          pcVar8 = "Skeleton_key";
          (*((this_ptr_00->vtable)._ub)->setup)(this_ptr_00);
          this_ptr_00[2].location.position.y = -NAN;
          pCVar12 = this_ptr_00;
          do {
            cVar2 = *pcVar8;
            pCVar12->actor_name[0] = cVar2;
            if (cVar2 == '\0') break;
            cVar2 = pcVar8[1];
            pcVar8 = pcVar8 + 2;
            pCVar12->actor_name[1] = cVar2;
            pCVar12 = (CDemonActor *)(pCVar12->actor_name + 2);
          } while (cVar2 != '\0');
          core_sound_cpp_CSound_playSound_FUN_005609b0
                    (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
          core_inv_cpp_CInventory_addItem_FUN_004da880
                    (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,this_ptr_00,1);
          fVar19 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                             ("You have the skeleton key");
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_GodMode);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_17c = iVar14;
      if (0 < iVar14) {
        iStack_84 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_84 < iVar14);
      }
      if (iVar7 == iStack_17c) {
LAB_004bbc61:
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        uVar9 = (uint)(this_ptr->god_mode_enabled == 0);
        this_ptr->god_mode_enabled = uVar9;
        if (uVar9 == 0) {
          fVar19 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("God mode disabled");
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        }
        else {
          fVar19 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("God mode enabled");
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
          (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).hit_points = 100.0;
        }
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
      }
      else {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(&g_CHAR_005c2d63);
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_174 = 0;
        iStack_178 = iVar7;
        if (0 < iVar7) {
          iStack_80 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_174 = iStack_174 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_80 < iVar7);
        }
        if (iStack_174 == iStack_178) goto LAB_004bbc61;
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_FreezeEnemies);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_170 = iVar14;
      if (0 < iVar14) {
        iStack_7c = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_7c < iVar14);
      }
      if (iVar7 == iStack_170) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        uVar9 = (uint)(this_ptr->freeze_enemies_enabled == 0);
        this_ptr->freeze_enemies_enabled = uVar9;
        if (uVar9 == 0) {
          pcVar8 = "Enemies thawed";
        }
        else {
          pcVar8 = "Enemies frozen";
        }
        fVar19 = 5.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960(pcVar8);
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(&g_CHAR_005c2e22);
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_168 = 0;
      iStack_16c = iVar7;
      if (0 < iVar7) {
        iStack_78 = 0;
        do {
          bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_168 = iStack_168 + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_78 < iVar7);
      }
      if (iStack_168 == iStack_16c) {
LAB_004bbe1c:
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CFlintlock");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CBlunderbus");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CFirestaff");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CBurncross");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CExorcism");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CStorm");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CBindEvil");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CDisease");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CHeal");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CLightStaff");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CHolycross");
        core_game_cpp_giveHeroWeapon_FUN_004bafd0("CSps");
        fVar19 = 5.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                           ("You've got all the weapons");
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
      }
      else {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(&g_CHAR_005c2e58);
        iStack_160 = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_164 = iVar7;
        if (0 < iVar7) {
          iStack_74 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_160 = iStack_160 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_74 < iVar7);
        }
        if (iStack_160 == iStack_164) goto LAB_004bbe1c;
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_AllWeapons);
      iStack_158 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_15c = iVar7;
      if (0 < iVar7) {
        iStack_70 = 0;
        do {
          bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_158 = iStack_158 + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_70 < iVar7);
      }
      iVar7 = g_INT_01d5ba14;
      if (iStack_158 == iStack_15c) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).hit_points = 100.0;
        g_CHero_PTR_ARRAY_01d5ba04[iVar7]->mana = 100;
        fVar19 = 5.0;
        g_CHero_PTR_ARRAY_01d5ba04[iVar7]->bullets = 0x32;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960(g_CheatStr_AllWeapons + 0x34);
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(&g_CHAR_005c2f87);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_154 = iVar14;
      if (0 < iVar14) {
        iStack_6c = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_6c < iVar14);
      }
      if (iVar7 == iStack_154) {
        fVar19 = 5.0;
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->bullets = 0x32;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                           ("You just got more bullets");
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_RaiseEvent);
        iStack_14c = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_150 = iVar7;
        if (0 < iVar7) {
          iStack_68 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_14c = iStack_14c + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_68 < iVar7);
        }
        if (iStack_14c == iStack_150) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
        }
        else {
          iVar7 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL);
          if ((iVar7 == 0) ||
             (iVar7 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_R), iVar7 == 0))
          goto LAB_004bc479;
        }
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        while (iVar7 = shape_edittool_cpp_CEditorTools_showTextInputDialog_FUN_0047ecf0
                                 (g_CEditorToolsPtr,"Raise an event",g_EventCommandBuffer,
                                  100,1), iVar7 != 0) {
          pcVar8 = core_event_cpp_CEventList_validateCommands_FUN_00491b40
                             (g_CEventListPtr,g_EventCommandBuffer);
          if (pcVar8 == (char *)0x0) {
            core_event_cpp_CEventList_executeCommands_FUN_0048c150
                      (g_CEventListPtr,g_EventCommandBuffer);
            break;
          }
          shape_edittool_cpp_CEditorTools_showError_FUN_0047cf40(g_CEditorToolsPtr,pcVar8);
        }
      }
LAB_004bc479:
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_KillNearby);
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_144 = 0;
      iStack_148 = iVar7;
      if (0 < iVar7) {
        iStack_64 = 0;
        do {
          bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_144 = iStack_144 + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_64 < iVar7);
      }
      if (iStack_144 == iStack_148) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        iStack_60 = 0;
        for (iStack_18 = 0; iStack_18 < g_CDemonSetPtr->enemy_count; iStack_18 = iStack_18 + 1) {
          iVar7 = *(int *)((int)g_CDemonSetPtr->enemies + iStack_60);
          pCVar3 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
          afStack_1e4[2] = (pCVar3->base).base.location.position.x - *(float *)(iVar7 + 0x20);
          afStack_1e4[3] = (pCVar3->base).base.location.position.y - *(float *)(iVar7 + 0x24);
          fStack_1d4 = (pCVar3->base).base.location.position.z - *(float *)(iVar7 + 0x28);
          fStack_1e8 = afStack_1e4[2];
          afStack_1e4[(uint)bVar18 * -2] = afStack_1e4[(uint)bVar18 * -2 + 3];
          afStack_1e4[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
               afStack_1e4[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4];
          if (SQRT(afStack_1e4[1] * afStack_1e4[1] +
                   fStack_1e8 * fStack_1e8 + afStack_1e4[0] * afStack_1e4[0]) <=
              (float)50) {
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0(&SStack_224);
            SStack_224.damage_amount = 100.0;
            (**(code **)(*(int *)(iVar7 + 0x154) + 0x108))(iVar7,&SStack_224);
          }
          iStack_60 = iStack_60 + 4;
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_Dismemberment);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_140 = iVar14;
      if (0 < iVar14) {
        iStack_5c = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_5c < iVar14);
      }
      if (iVar7 == iStack_140) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        uVar9 = (uint)(this_ptr->gratuitous_dismemberment == 0);
        this_ptr->gratuitous_dismemberment = uVar9;
        if (uVar9 == 0) {
          pcVar8 = "Gratuitous dismemberment disabled";
        }
        else {
          pcVar8 = "Gratuitous dismemberment enabled";
        }
        fVar19 = 5.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960(pcVar8);
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_TimeFactor);
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_138 = 0;
        iStack_13c = iVar7;
        if (0 < iVar7) {
          iStack_58 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_138 = iStack_138 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_58 < iVar7);
        }
        if (iStack_138 == iStack_13c) {
          g_CHAR_ARRAY_01d22c6f[1] = (byte)iStack_138 ^ (byte)iStack_13c;
          core_sound_cpp_CSound_playSound_FUN_005609b0
                    (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
          this_ptr->slow_motion_mode = 2;
          shape_edittool_cpp_CEditorTools_promptForValidFloat_FUN_0047ea10
                    (g_CEditorToolsPtr,"Enter time factor",local_134,1,0.01,4.0,1);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_NoD3D);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_130 = iVar14;
      if (0 < iVar14) {
        iStack_54 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_54 < iVar14);
      }
      if (iVar7 == iStack_130) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        this_ptr->suppress_set_geometry = (uint)(this_ptr->suppress_set_geometry == 0);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_ToggleRenderMode);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_12c = iVar14;
      if (0 < iVar14) {
        iStack_50 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_50 < iVar14);
      }
      if (iVar7 == iStack_12c) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        this_ptr->render_mode = (uint)(this_ptr->render_mode == 0);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_FlamingAmmo);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_128 = iVar14;
      if (0 < iVar14) {
        iStack_4c = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_4c < iVar14);
      }
      if (iVar7 == iStack_128) {
        actor_ptr = (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory).selected_weapon;
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        if (actor_ptr != (CWeapon *)0x0) {
          if (*(EAmmoType *)((int)(&actor_ptr->physics_box + 1) + 8) == AMMO_TYPE_FLAMING) {
            fVar19 = 5.0;
            *(EAmmoType *)((int)(&actor_ptr->physics_box + 1) + 8) = AMMO_TYPE_GENERIC;
            pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                               ("Flaming ammo disabled");
          }
          else {
            iVar7 = core_actor_cpp_isOfClass_FUN_0040c790(&actor_ptr->base,"CCrossbow");
            if (iVar7 == 0) {
              fVar19 = 5.0;
              pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                                 ("You can only use flaming ammo on the crossbow.");
            }
            else {
              fVar19 = 5.0;
              *(EAmmoType *)((int)(&actor_ptr->physics_box + 1) + 8) = AMMO_TYPE_FLAMING;
              pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                                 ("Flaming ammo enabled.");
            }
          }
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        }
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0
                                    (g_CheatStr_ClearFramebuffer);
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_120 = 0;
        iStack_124 = iVar7;
        if (0 < iVar7) {
          iStack_48 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_120 = iStack_120 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_48 < iVar7);
        }
        if (iStack_120 == iStack_124) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          core_dcamera_cpp_CDemonCamera_clearFramebufferAndWorkBuffers_FUN_00450a40
                    (&g_CDemonCameraInstance,0xff00ff);
          core_sound_cpp_CSound_playSound_FUN_005609b0
                    (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_ResetEffects);
        iStack_118 = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_11c = iVar7;
        if (0 < iVar7) {
          iStack_44 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_118 = iStack_118 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_44 < iVar7);
        }
        if (iStack_118 == iStack_11c) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          g_CDemonSetPtr->min_ambient_value = 0.0;
          core_dcamera_cpp_CDemonCamera_setEffectIntensity_FUN_0044f680(&g_CDemonCameraInstance,0.0)
          ;
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_SingleStep);
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_110 = 0;
        iStack_114 = iVar7;
        if (0 < iVar7) {
          iStack_40 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_110 = iStack_110 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_40 < iVar7);
        }
        if (iStack_110 == iStack_114) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          uVar9 = (uint)(this_ptr->wait_for_keypress == 0);
          this_ptr->wait_for_keypress = uVar9;
          if (uVar9 == 0) {
            pcVar8 = "Single step disabled";
          }
          else {
            pcVar8 = "Single step enabled";
          }
          fVar19 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960(pcVar8);
          core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_RestoreBattery);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_10c = iVar14;
      if (0 < iVar14) {
        iStack_3c = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_3c < iVar14);
      }
      if (iVar7 == iStack_10c) {
        fVar19 = 5.0;
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory).battery_charge = 100.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                           ("Flashlight battery restored");
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
        core_sound_cpp_CSound_playSound_FUN_005609b0
                  (g_CSound_PTR_006045f8,(void *)0x0,"cheat-1.wav");
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_WeatherRain);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_108 = iVar14;
      if (0 < iVar14) {
        iStack_38 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_38 < iVar14);
      }
      if (iVar7 == iStack_108) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        core_weather_cpp_CWeather_setWeatherType_FUN_0057d050(g_CWeatherPtr,WEATHER_TYPE_RAIN);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(&g_CHAR_005c33d4);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar14 = ~uVar9 - 1;
      iStack_104 = iVar14;
      if (0 < iVar14) {
        iStack_34 = 0;
        do {
          local_14 = (uint)(byte)g_CHAR_ARRAY_01d22c6f[iVar14];
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_14) {
            iVar7 = iVar7 + 1;
          }
          iVar14 = iVar14 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_34 < iVar14);
      }
      if (iVar7 == iStack_104) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        core_weather_cpp_CWeather_setWeatherType_FUN_0057d050(g_CWeatherPtr,WEATHER_TYPE_SNOW);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_WeatherSnow);
      iStack_fc = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_100 = iVar7;
      if (0 < iVar7) {
        iStack_30 = 0;
        do {
          bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_fc = iStack_fc + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_30 < iVar7);
      }
      if (iStack_fc == iStack_100) {
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        uVar9 = (uint)(this_ptr->big_hat_cheat == 0);
        fStack_f8 = 0.25;
        this_ptr->big_hat_cheat = uVar9;
        if (uVar9 == 0) {
          pcVar8 = "burp1.wav";
        }
        else {
          pcVar8 = g_CheatStr_WeatherSnow + 0x35;
          fStack_f8 = 4.0;
        }
        core_sound_cpp_CSound_playSound_FUN_005609b0(g_CSound_PTR_006045f8,(void *)0x0,pcVar8);
        iStack_2c = 0;
        for (iStack_1c = 0; iStack_1c < g_CDemonSetPtr->character_count; iStack_1c = iStack_1c + 1)
        {
          iVar7 = *(int *)((int)g_CDemonSetPtr->characters + iStack_2c);
          pCStack_f4 = (CDeformableModelInstance *)(iVar7 + 0x158);
          if (*(char *)(iVar7 + 0x24a8) != '\0') {
            pCVar13 = core_skeleton_cpp_CDeformableModelInstance_getSkeletonPtr_FUN_0054eac0
                                (pCStack_f4);
            pCStack_f0 = pCVar13;
            iVar7 = core_skeleton_cpp_CSkeleton_findBone_FUN_00548090
                              (pCVar13,"Bip01 head",0);
            if (iVar7 != -1) {
              pCStack_ec = pCStack_f4;
              fStack_e8 = fStack_f8;
              pCStack_f4->rest_bone_scales[iVar7] = pCStack_f4->rest_bone_scales[iVar7] * fStack_f8;
              iVar14 = 0;
              pCVar16 = pCVar13;
              iStack_e4 = iVar7;
              if (0 < pCVar13->bone_count) {
                do {
                  if (iStack_e4 == pCVar16->bone_list[0].parent_index) {
                    core_game_cpp_scaleBoneRecursive_FUN_004bb090
                              (pCStack_ec,pCVar13,fStack_e8,iVar14);
                  }
                  iVar14 = iVar14 + 1;
                  pCVar16 = (CSkeleton *)((pCVar16->motion_list).state_names[1] + 2);
                } while (iVar14 < pCVar13->bone_count);
              }
            }
            iVar7 = core_skeleton_cpp_CSkeleton_findBone_FUN_00548090
                              (pCStack_f0,"bipltit02",0);
            pCVar13 = pCStack_f0;
            if (iVar7 != -1) {
              pCStack_e0 = pCStack_f4;
              fStack_dc = fStack_f8;
              pCStack_f4->rest_bone_scales[iVar7] = pCStack_f4->rest_bone_scales[iVar7] * fStack_f8;
              iVar14 = 0;
              pCVar16 = pCStack_f0;
              iStack_d8 = iVar7;
              if (0 < pCStack_f0->bone_count) {
                do {
                  if (iStack_d8 == pCVar16->bone_list[0].parent_index) {
                    core_game_cpp_scaleBoneRecursive_FUN_004bb090
                              (pCStack_e0,pCVar13,fStack_dc,iVar14);
                  }
                  iVar14 = iVar14 + 1;
                  pCVar16 = (CSkeleton *)((pCVar16->motion_list).state_names[1] + 2);
                } while (iVar14 < pCVar13->bone_count);
              }
            }
            iVar7 = core_skeleton_cpp_CSkeleton_findBone_FUN_00548090
                              (pCStack_f0,"biprtit02",0);
            pCVar13 = pCStack_f0;
            if (iVar7 != -1) {
              pCStack_d4 = pCStack_f4;
              fStack_d0 = fStack_f8;
              pCStack_f4->rest_bone_scales[iVar7] = pCStack_f4->rest_bone_scales[iVar7] * fStack_f8;
              iVar14 = 0;
              pCVar16 = pCStack_f0;
              iStack_cc = iVar7;
              if (0 < pCStack_f0->bone_count) {
                do {
                  if (iStack_cc == pCVar16->bone_list[0].parent_index) {
                    core_game_cpp_scaleBoneRecursive_FUN_004bb090
                              (pCStack_d4,pCVar13,fStack_d0,iVar14);
                  }
                  iVar14 = iVar14 + 1;
                  pCVar16 = (CSkeleton *)((pCVar16->motion_list).state_names[1] + 2);
                } while (iVar14 < pCVar13->bone_count);
              }
            }
          }
          iStack_2c = iStack_2c + 4;
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_GeometryDebug);
        iStack_c4 = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_c8 = iVar7;
        if (0 < iVar7) {
          iStack_28 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_c4 = iStack_c4 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_28 < iVar7);
        }
        if (iStack_c4 == iStack_c8) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          this_ptr->geometry_debug_enabled = (uint)(this_ptr->geometry_debug_enabled == 0);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_RestoreHealth);
      iStack_bc = 0;
      uVar9 = 0xffffffff;
      pbVar17 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar17;
        pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_c0 = iVar7;
      if (0 < iVar7) {
        iStack_24 = 0;
        do {
          bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_bc = iStack_bc + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_24 < iVar7);
      }
      if (iStack_bc == iStack_c0) {
        fVar19 = 5.0;
        g_CHAR_ARRAY_01d22c6f[1] = '\0';
        (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).hit_points = 100.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960("Health restored.");
        core_game_cpp_CGame_displayMessage_FUN_004b46b0(this_ptr,pcVar8,fVar19);
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_005089e0(g_CheatStr_SoundDebug);
        iStack_b4 = 0;
        uVar9 = 0xffffffff;
        pbVar17 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar17;
          pbVar17 = pbVar17 + (uint)bVar18 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_b8 = iVar7;
        if (0 < iVar7) {
          iStack_20 = 0;
          do {
            bVar1 = g_CHAR_ARRAY_01d22c6f[iVar7];
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_b4 = iStack_b4 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_20 < iVar7);
        }
        if (iStack_b4 == iStack_b8) {
          g_CHAR_ARRAY_01d22c6f[1] = '\0';
          g_SoundDebugEnabled = (int)(g_SoundDebugEnabled == 0);
        }
      }
    }
  }
  return;
}
