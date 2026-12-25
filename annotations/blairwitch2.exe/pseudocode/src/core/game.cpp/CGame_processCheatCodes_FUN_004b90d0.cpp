// Name: core_game.cpp_CGame_processCheatCodes_FUN_004b90d0
// Address: 004b90d0
// Address Range: [[004b90d0, 004bb047]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_processCheatCodes_FUN_004b90d0(CGame *this_ptr)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

void __cdecl core_game_cpp_CGame_processCheatCodes_FUN_004b90d0(CGame *this_ptr)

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
  CAmmo *pCVar13;
  CSkeleton *pCVar14;
  int iVar15;
  int iVar16;
  CSkeleton *pCVar17;
  byte *pbVar18;
  byte bVar19;
  float afStackY_11b0 [907];
  CDemonSet *this_ptr_01;
  float fVar20;
  char local_368 [256];
  byte abStack_268 [100];
  SDamageInfo SStack_204;
  float fStack_1c8;
  float afStack_1c4 [4];
  float fStack_1b4;
  ulonglong local_1b0;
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
  int local_17c;
  int local_178;
  int local_174;
  int local_170;
  int local_16c;
  int local_168;
  int local_164;
  int local_160;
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
  int iStack_134;
  int iStack_130;
  float *local_12c;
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
  int iStack_f8;
  int iStack_f4;
  int iStack_f0;
  float fStack_ec;
  CDeformableModelInstance *pCStack_e8;
  CSkeleton *pCStack_e4;
  CDeformableModelInstance *pCStack_e0;
  float fStack_dc;
  int iStack_d8;
  CDeformableModelInstance *pCStack_d4;
  float fStack_d0;
  int iStack_cc;
  CDeformableModelInstance *pCStack_c8;
  float fStack_c4;
  int iStack_c0;
  int iStack_bc;
  int iStack_b8;
  int iStack_b4;
  int iStack_b0;
  int iStack_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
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
  uint local_18;
  
  bVar19 = 0;
  if (g_INT_01cb7788 == 0) {
    iVar7 = core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                      (g_CEventListPtr,"headOfHorror");
    if ((iVar7 != 0) && (g_CGamePtr->head_of_horror_cheat != 0x29a)) {
      fVar20 = 5.0;
      g_CGamePtr->head_of_horror_cheat = 0x29a;
      pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80
                         ("The horror has been unleashed.");
      core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
    }
    iVar7 = this_ptr->subtitle_system_enabled;
    if ((iVar7 == 0) &&
       (iVar15 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_F10), iVar15 != 0)) {
      iVar15 = 100;
      pbVar18 = abStack_268;
      pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Enter cheat code");
      iVar7 = shape_edittool_cpp_CEditorTools_showCheatInputDialog_FUN_0047db10
                        (g_CEditorToolsPtr,pcVar8,(char *)pbVar18,iVar15,iVar7);
      if (iVar7 != 0) {
        iVar7 = 0;
        while (abStack_268[0] != 0) {
          wincore_winrun_cpp_enqueueInput_FUN_0058eb70((uint)abStack_268[iVar7]);
          iVar15 = iVar7 + 1;
          iVar7 = iVar7 + 1;
          abStack_268[0] = abStack_268[iVar15];
        }
      }
    }
    local_12c = &this_ptr->time_scale_factor;
    while( true ) {
      iVar7 = wincore_winrun_cpp_wasKeyPressed_FUN_0058eb40();
      if (iVar7 == 0) break;
      uVar9 = engine_keys_cpp_CKeys_getUppercasedInputKey_FUN_004dfea0(g_CKeysPtr);
      iVar7 = (uVar9 & 0xff) << 8;
      iVar15 = 0x13;
      do {
        iVar10 = iVar7;
        iVar16 = iVar15 + -1;
        bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
        (&g_BYTE_01cb80f8)[iVar15] = bVar1;
        iVar7 = CONCAT31((int3)((uint)iVar10 >> 8),bVar1);
        iVar15 = iVar16;
      } while (0 < iVar16);
      g_BYTE_01cb80f8 = (byte)((uint)iVar10 >> 8);
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_DebugMode);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      local_1a8 = iVar15;
      if (0 < iVar15) {
        local_a8 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_a8 < iVar15);
      }
      if (iVar7 == local_1a8) {
LAB_004b9228:
        g_BYTE_01cb80f8 = 0;
        fVar20 = 5.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("<!>");
        core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        this_ptr->developer_mode_enabled = (uint)(this_ptr->developer_mode_enabled == 0);
      }
      else {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00
                                    (g_CheatStr_DebugMode + 0x34);
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_1a0 = 0;
        local_1a4 = iVar7;
        if (0 < iVar7) {
          local_a4 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_1a0 = local_1a0 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_a4 < iVar7);
        }
        if (local_1a0 == local_1a4) goto LAB_004b9228;
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d7b05);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      local_19c = iVar15;
      if (0 < iVar15) {
        local_a0 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_a0 < iVar15);
      }
      if (iVar7 == local_19c) {
        g_BYTE_01cb80f8 = 0;
        if (this_ptr->skip_frame_render == 0) {
          iVar7 = wincore_winrun_cpp_getTime_FUN_0058e9e0();
          this_ptr->skip_frame_render = 1;
          this_ptr->timing_related_flag = iVar7;
          this_ptr->frame_counter = 0;
        }
        else {
          iVar7 = wincore_winrun_cpp_getTime_FUN_0058e9e0();
          local_18 = iVar7 - this_ptr->timing_related_flag;
          dVar4 = (double)(int)local_18 * 0.055555555555555601;
          this_ptr->skip_frame_render = 0;
          dVar4 = (double)this_ptr->frame_counter / (dVar4 * 1.52587890625e-05);
          local_1b0._4_4_ = (uint)((ulonglong)dVar4 >> 0x20);
          uVar5 = local_1b0._4_4_;
          local_1b0._0_4_ = SUB84(__BITCAST_UINT64(dVar4),0);
          uVar6 = (uint)local_1b0;
          local_1b0 = dVar4;
          _sprintf(local_368,"FPS: %3.2lf",uVar6,uVar5);
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,local_368,5.0);
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d7b45);
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_194 = 0;
        local_198 = iVar7;
        if (0 < iVar7) {
          local_9c = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_194 = local_194 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_9c < iVar7);
        }
        if (local_194 == local_198) {
          iVar7 = this_ptr->profile_mode + 1;
          g_BYTE_01cb80f8 = 0;
          this_ptr->profile_mode = iVar7;
          if (2 < iVar7) {
            this_ptr->profile_mode = 0;
          }
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_EventDebug);
        local_18c = 0;
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_190 = iVar7;
        if (0 < iVar7) {
          local_98 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_18c = local_18c + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_98 < iVar7);
        }
        if (local_18c == local_190) {
          g_BYTE_01cb80f8 = 0;
          uVar9 = (uint)(this_ptr->event_processing_enabled == 0);
          this_ptr->event_processing_enabled = uVar9;
          if (uVar9 == 0) {
            pcVar8 = "Event debug off";
          }
          else {
            pcVar8 = "Event debug on";
          }
          fVar20 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80(pcVar8);
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_MemoryDebug);
        local_184 = 0;
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_188 = iVar7;
        if (0 < iVar7) {
          local_94 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_184 = local_184 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_94 < iVar7);
        }
        if (local_184 == local_188) {
          g_BYTE_01cb80f8 = (byte)local_184 ^ (byte)local_188;
          uVar9 = (uint)(this_ptr->subtitle_system_enabled == 0);
          this_ptr->subtitle_system_enabled = uVar9;
          if (uVar9 == 0) {
            fVar20 = 5.0;
            pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Script debug off")
            ;
            core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
            this_ptr_01 = g_CDemonSetPtr;
            iVar7 = g_INT_006141bc;
            this_ptr->screen_clear_enabled = 0;
          }
          else {
            fVar20 = 5.0;
            pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Script debug on");
            core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
            this_ptr_01 = g_CDemonSetPtr;
            iVar7 = 0xf0;
            this_ptr->screen_clear_enabled = 1;
          }
          core_set_cpp_CDemonSet_reinitCamera_FUN_0052e910(this_ptr_01,0,0,iVar7);
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_ManualAim);
        local_17c = 0;
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_180 = iVar7;
        if (0 < iVar7) {
          local_90 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_17c = local_17c + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_90 < iVar7);
        }
        if (local_17c == local_180) {
          g_BYTE_01cb80f8 = (byte)((uint)local_17c >> 8) ^ (byte)((uint)local_180 >> 8);
          uVar9 = (uint)(this_ptr->editor_tools_enabled == 0);
          this_ptr->editor_tools_enabled = uVar9;
          if (uVar9 == 0) {
            pcVar8 = "Memory debugging off";
          }
          else {
            pcVar8 = "Memory debugging on";
          }
          fVar20 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80(pcVar8);
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d7c7e);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      local_178 = iVar15;
      if (0 < iVar15) {
        local_8c = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_8c < iVar15);
      }
      if (iVar7 == local_178) {
        fVar20 = 5.0;
        g_BYTE_01cb80f8 = 0;
        this_ptr->aim_mode = AIM_MODE_MANUAL;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Manual aim enabled");
        core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->aim_mode = this_ptr->aim_mode;
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_MovieRecording);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      local_174 = iVar15;
      if (0 < iVar15) {
        local_88 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_88 < iVar15);
      }
      if (iVar7 == local_174) {
        fVar20 = 5.0;
        g_BYTE_01cb80f8 = 0;
        this_ptr->aim_mode = AIM_MODE_AUTO;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80
                           (g_CheatStr_MovieRecording + 0x32);
        core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->aim_mode = this_ptr->aim_mode;
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d7d08);
        local_16c = 0;
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_170 = iVar7;
        if (0 < iVar7) {
          local_84 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_16c = local_16c + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_84 < iVar7);
        }
        if (local_16c == local_170) {
          g_BYTE_01cb80f8 = 0;
          g_MovieRecordingActive = 0;
          g_MovieRecordingFrameCounter = 0;
          iVar7 = shape_edittool_cpp_CEditorTools_promptForValidFloat_FUN_0047d800
                            (g_CEditorToolsPtr,"Enter Movie FPS",&g_MovieRecordingTargetFPS
                             ,1,0.25,240.0,1);
          if ((((iVar7 != 0) &&
               (iVar7 = shape_edittool_cpp_CEditorTools_promptForValidInteger_FUN_0047d730
                                  (g_CEditorToolsPtr,"Enter number of frames to record (or 0 to record until CTRL+V is pressed)",
                                   &g_MovieRecordingMaxFrames,1,0,99999,1), iVar7 != 0)) &&
              (iVar7 = shape_edittool_cpp_CEditorTools_promptForValidInteger_FUN_0047d730
                                 (g_CEditorToolsPtr,"Enter image width",
                                  &g_MovieRecordingWidth,1,1,9999,1), iVar7 != 0)) &&
             (iVar7 = shape_edittool_cpp_CEditorTools_promptForValidInteger_FUN_0047d730
                                (g_CEditorToolsPtr,"Enter image height",
                                 &g_MovieRecordingHeight,1,1,9999,1), iVar7 != 0)) {
            shape_edittool_cpp_CEditorTools_showMessage_FUN_0047bda0
                      (g_CEditorToolsPtr,"Press CTRL+V to begin recording.");
            g_MovieRecordingArmed = 1;
          }
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_CollisionDebug);
        local_164 = 0;
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        local_168 = iVar7;
        if (0 < iVar7) {
          local_80 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              local_164 = local_164 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (local_80 < iVar7);
        }
        if (local_164 == local_168) {
          g_BYTE_01cb80f8 = 0;
          this_ptr->collision_render_enabled = (uint)(this_ptr->collision_render_enabled == 0);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_SkeletonKey);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      local_160 = iVar15;
      if (0 < iVar15) {
        local_7c = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (local_7c < iVar15);
      }
      if (iVar7 == local_160) {
        g_BYTE_01cb80f8 = 0;
        pCVar12 = core_inv_cpp_CInventory_findItemByName_FUN_004db830
                            (g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->inventories,
                             "Skeleton_key");
        if (pCVar12 == (CDemonActor *)0x0) {
          this_ptr_00 = core_actor_cpp_createActorByName_FUN_0040c5a0("CKeyActor");
          pcVar8 = "Skeleton_key";
          (*((this_ptr_00->vtable)._ub)->setup)(this_ptr_00);
          this_ptr_00[1].particle_systems[0].fade_end = -NAN;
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
          core_inv_cpp_CInventory_addItem_FUN_004dadb0
                    (g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->inventories,this_ptr_00,1,0);
          fVar20 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80
                             ("You have the skeleton key");
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_FreezeEnemies);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_15c = iVar15;
      if (0 < iVar15) {
        iStack_78 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_78 < iVar15);
      }
      if (iVar7 == iStack_15c) {
        g_BYTE_01cb80f8 = 0;
        uVar9 = (uint)(this_ptr->god_mode_enabled == 0);
        this_ptr->god_mode_enabled = uVar9;
        if (uVar9 == 0) {
          fVar20 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("God mode disabled");
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        }
        else {
          fVar20 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("God mode enabled");
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
          (g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->base).hit_points = 100.0;
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d7e42);
      iStack_154 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_158 = iVar7;
      if (0 < iVar7) {
        iStack_74 = 0;
        do {
          bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_154 = iStack_154 + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_74 < iVar7);
      }
      if (iStack_154 == iStack_158) {
        g_BYTE_01cb80f8 = (byte)iStack_154 ^ (byte)iStack_158;
        uVar9 = (uint)(this_ptr->freeze_enemies_enabled == 0);
        this_ptr->freeze_enemies_enabled = uVar9;
        if (uVar9 == 0) {
          pcVar8 = "Enemies thawed";
        }
        else {
          pcVar8 = "Enemies frozen";
        }
        fVar20 = 5.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80(pcVar8);
        core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_AllWeapons);
      iStack_14c = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_150 = iVar7;
      if (0 < iVar7) {
        iStack_70 = 0;
        do {
          bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_14c = iStack_14c + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_70 < iVar7);
      }
      if (iStack_14c == iStack_150) {
        g_BYTE_01cb80f8 = (byte)((uint)iStack_14c >> 8) ^ (byte)((uint)iStack_150 >> 8);
        core_game_cpp_giveHeroWeapon_FUN_004b8e10("CGun",(char *)0x0);
        core_game_cpp_giveHeroWeapon_FUN_004b8e10("CMelee",(char *)0x0);
        core_game_cpp_giveHeroWeapon_FUN_004b8e10("CMeleeAxe",(char *)0x0);
        core_game_cpp_giveHeroWeapon_FUN_004b8e10("CCross",(char *)0x0);
        core_game_cpp_giveHeroWeapon_FUN_004b8e10("CBoxActor","Lantern");
        pCVar13 = operator_new(0x47c);
        if (pCVar13 == (CAmmo *)0x0) {
          pCVar13 = (CAmmo *)0x0;
        }
        else {
          pCVar13 = core_ammo_cpp_CAmmo_ctor_FUN_0040ddb0(pCVar13);
        }
        if (pCVar13 != (CAmmo *)0x0) {
          core_mission_cpp_CDemonMission_generateActorName_FUN_004fcda0
                    (g_CDemonMission_PTR_00618170,&pCVar13->base);
          (*((pCVar13->base).vtable._ub)->setup)(&pCVar13->base);
          pCVar13->ammo_type = AMMO_TYPE_GENERIC;
          core_ammo_cpp_CAmmo_setWeaponClass_FUN_0040e240(pCVar13,"CGun");
          iVar7 = g_INT_01cedef4;
          pCVar13->ammo_count = 500;
          core_inv_cpp_CInventory_addItem_FUN_004dadb0
                    (g_CHero_PTR_ARRAY_01cedee4[iVar7]->inventories,&pCVar13->base,1,0);
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_MoreAmmo);
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_144 = 0;
        iStack_148 = iVar7;
        if (0 < iVar7) {
          iStack_6c = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_144 = iStack_144 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_6c < iVar7);
        }
        if (iStack_144 == iStack_148) {
          g_BYTE_01cb80f8 = 0;
        }
        else {
          iVar7 = (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr,DIK_LCONTROL);
          if ((iVar7 == 0) ||
             (iVar7 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,DIK_R), iVar7 == 0))
          goto LAB_004ba142;
        }
        while (iVar7 = shape_edittool_cpp_CEditorTools_showTextInputDialog_FUN_0047dae0
                                 (g_CEditorToolsPtr,g_CheatStr_MoreAmmo + 0x33,g_EventCommandBuffer,
                                  100,1), iVar7 != 0) {
          pcVar8 = core_event_cpp_CEventList_validateCommands_FUN_0048e3e0
                             (g_CEventListPtr,g_EventCommandBuffer);
          if (pcVar8 == (char *)0x0) {
            core_event_cpp_CEventList_executeCommands_FUN_004894f0
                      (g_CEventListPtr,g_EventCommandBuffer);
            break;
          }
          shape_edittool_cpp_CEditorTools_showError_FUN_0047be40(g_CEditorToolsPtr,pcVar8);
        }
      }
LAB_004ba142:
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_KillNearby);
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_13c = 0;
      iStack_140 = iVar7;
      if (0 < iVar7) {
        iStack_68 = 0;
        do {
          bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_13c = iStack_13c + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_68 < iVar7);
      }
      if (iStack_13c == iStack_140) {
        g_BYTE_01cb80f8 = 0;
        iStack_64 = 0;
        for (iStack_1c = 0; iStack_1c < g_CDemonSetPtr->enemy_count; iStack_1c = iStack_1c + 1) {
          iVar7 = *(int *)((int)g_CDemonSetPtr->enemies + iStack_64);
          pCVar3 = g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4];
          fStack_1c8 = (pCVar3->base).base.location.position.x - *(float *)(iVar7 + 0x20);
          afStack_1c4[0] = (pCVar3->base).base.location.position.y - *(float *)(iVar7 + 0x24);
          afStack_1c4[1] = (pCVar3->base).base.location.position.z - *(float *)(iVar7 + 0x28);
          afStack_1c4[2] = fStack_1c8;
          afStack_1c4[(uint)bVar19 * -2 + 3] = afStack_1c4[(uint)bVar19 * -2];
          afStack_1c4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
               afStack_1c4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
          if (SQRT(fStack_1b4 * fStack_1b4 +
                   afStack_1c4[2] * afStack_1c4[2] + afStack_1c4[3] * afStack_1c4[3]) <=
              (float)50) {
            core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0(&SStack_204);
            SStack_204.damage_amount = 100.0;
            (**(code **)(*(int *)(iVar7 + 0x2b0) + 0x110))(iVar7,&SStack_204);
          }
          iStack_64 = iStack_64 + 4;
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_Dismemberment);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_138 = iVar15;
      if (0 < iVar15) {
        iStack_60 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_60 < iVar15);
      }
      if (iVar7 == iStack_138) {
        g_BYTE_01cb80f8 = 0;
        uVar9 = (uint)(this_ptr->gratuitous_dismemberment == 0);
        this_ptr->gratuitous_dismemberment = uVar9;
        if (uVar9 == 0) {
          pcVar8 = "Gratuitous dismemberment disabled";
        }
        else {
          pcVar8 = "Gratuitous dismemberment enabled";
        }
        fVar20 = 5.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80(pcVar8);
        core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_TimeFactor);
        iStack_130 = 0;
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_134 = iVar7;
        if (0 < iVar7) {
          iStack_5c = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_130 = iStack_130 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_5c < iVar7);
        }
        if (iStack_130 == iStack_134) {
          g_BYTE_01cb80f8 = 0;
          shape_edittool_cpp_CEditorTools_promptForValidFloat_FUN_0047d800
                    (g_CEditorToolsPtr,"Enter time factor",local_12c,1,0.01,4.0,1);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_NoD3D);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_128 = iVar15;
      if (0 < iVar15) {
        iStack_58 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_58 < iVar15);
      }
      if (iVar7 == iStack_128) {
        g_BYTE_01cb80f8 = 0;
        this_ptr->suppress_set_geometry = (uint)(this_ptr->suppress_set_geometry == 0);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d8066);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_124 = iVar15;
      if (0 < iVar15) {
        iStack_54 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_54 < iVar15);
      }
      if (iVar7 == iStack_124) {
        g_BYTE_01cb80f8 = 0;
        this_ptr->render_mode = (uint)(this_ptr->render_mode == 0);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_ToggleRenderMode);
      iStack_11c = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_120 = iVar7;
      if (0 < iVar7) {
        iStack_50 = 0;
        do {
          bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_11c = iStack_11c + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_50 < iVar7);
      }
      if (iStack_11c == iStack_120) {
        g_BYTE_01cb80f8 = (byte)iStack_11c ^ (byte)iStack_120;
        actor_ptr = g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->inventories[0].selected_weapons
                    [g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->inventories[0].current_group];
        if (actor_ptr != (CWeapon *)0x0) {
          if (*(EAmmoType *)((int)(&actor_ptr->physics_box + 1) + 8) == AMMO_TYPE_FLAMING) {
            fVar20 = 5.0;
            *(EAmmoType *)((int)(&actor_ptr->physics_box + 1) + 8) = AMMO_TYPE_GENERIC;
            pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80
                               ("Flaming ammo disabled");
          }
          else {
            iVar7 = core_actor_cpp_isOfClass_FUN_0040c840(&actor_ptr->base,"CCrossbow");
            if (iVar7 == 0) {
              fVar20 = 5.0;
              pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80
                                 ("You can only use flaming ammo on the crossbow.");
            }
            else {
              fVar20 = 5.0;
              *(EAmmoType *)((int)(&actor_ptr->physics_box + 1) + 8) = AMMO_TYPE_FLAMING;
              pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80
                                 ("Flaming ammo enabled.");
            }
          }
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00
                                    (g_CheatStr_ClearFramebuffer);
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_114 = 0;
        iStack_118 = iVar7;
        if (0 < iVar7) {
          iStack_4c = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_114 = iStack_114 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_4c < iVar7);
        }
        if (iStack_114 == iStack_118) {
          g_BYTE_01cb80f8 = (byte)((uint)iStack_114 >> 8) ^ (byte)((uint)iStack_118 >> 8);
          core_dcamera_cpp_CDemonCamera_clearFramebufferAndWorkBuffers_FUN_00443240
                    (&g_CDemonCameraInstance,0xff00ff);
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_ResetEffects);
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_10c = 0;
        iStack_110 = iVar7;
        if (0 < iVar7) {
          iStack_48 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_10c = iStack_10c + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_48 < iVar7);
        }
        if (iStack_10c == iStack_110) {
          g_BYTE_01cb80f8 = 0;
          g_CDemonSetPtr->min_ambient_value = 0.0;
          core_dcamera_cpp_CDemonCamera_setEffectIntensity_FUN_00441e80(&g_CDemonCameraInstance,0.0)
          ;
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_SingleStep);
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_104 = 0;
        iStack_108 = iVar7;
        if (0 < iVar7) {
          iStack_44 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_104 = iStack_104 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_44 < iVar7);
        }
        if (iStack_104 == iStack_108) {
          g_BYTE_01cb80f8 = 0;
          uVar9 = (uint)(this_ptr->wait_for_keypress == 0);
          this_ptr->wait_for_keypress = uVar9;
          if (uVar9 == 0) {
            pcVar8 = "Single step disabled";
          }
          else {
            pcVar8 = "Single step enabled";
          }
          fVar20 = 5.0;
          pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80(pcVar8);
          core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_RestoreBattery);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_100 = iVar15;
      if (0 < iVar15) {
        iStack_40 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_40 < iVar15);
      }
      if (iVar7 == iStack_100) {
        fVar20 = 5.0;
        g_BYTE_01cb80f8 = 0;
        g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->inventories[0].battery_charge = 100.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80
                           ("Flashlight battery restored");
        core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d824a);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_fc = iVar15;
      if (0 < iVar15) {
        iStack_3c = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_3c < iVar15);
      }
      if (iVar7 == iStack_fc) {
        g_BYTE_01cb80f8 = 0;
        core_weather_cpp_CWeather_setWeatherType_FUN_0058b470(g_CWeatherPtr,WEATHER_TYPE_RAIN);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(&g_CHAR_005d8284);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_f8 = iVar15;
      if (0 < iVar15) {
        iStack_38 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_38 < iVar15);
      }
      if (iVar7 == iStack_f8) {
        g_BYTE_01cb80f8 = 0;
        core_weather_cpp_CWeather_setWeatherType_FUN_0058b470(g_CWeatherPtr,WEATHER_TYPE_SNOW);
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_WeatherSnow);
      iStack_f0 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar7 = ~uVar9 - 1;
      iStack_f4 = iVar7;
      if (0 < iVar7) {
        iStack_34 = 0;
        do {
          bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (bVar1 == uVar9) {
            iStack_f0 = iStack_f0 + 1;
          }
          iVar7 = iVar7 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_34 < iVar7);
      }
      if (iStack_f0 == iStack_f4) {
        g_BYTE_01cb80f8 = 0;
        uVar9 = (uint)(this_ptr->big_hat_cheat == 0);
        fStack_ec = 0.25;
        this_ptr->big_hat_cheat = uVar9;
        if (uVar9 == 0) {
          pcVar8 = "burp1.wav";
        }
        else {
          pcVar8 = g_CheatStr_WeatherSnow + 0x35;
          fStack_ec = 4.0;
        }
        core_sound_cpp_CSound_playSound_FUN_0055ae30(g_CSound_PTR_0061c068,(void *)0x0,pcVar8);
        iStack_30 = 0;
        for (iStack_20 = 0; iStack_20 < g_CDemonSetPtr->character_count; iStack_20 = iStack_20 + 1)
        {
          iVar7 = *(int *)((int)g_CDemonSetPtr->characters + iStack_30);
          pCStack_e8 = (CDeformableModelInstance *)(iVar7 + 0x2b4);
          if (*(char *)(iVar7 + 0x2514) != '\0') {
            pCVar14 = core_skeleton_cpp_CDeformableModelInstance_getSkeletonPtr_FUN_00547890
                                (pCStack_e8);
            pCStack_e4 = pCVar14;
            iVar7 = core_skeleton_cpp_CSkeleton_findBone_FUN_00540e80
                              (pCVar14,"Bip01 head",0);
            if (iVar7 != -1) {
              pCStack_e0 = pCStack_e8;
              fStack_dc = fStack_ec;
              pCStack_e8->rest_bone_scales[iVar7] = pCStack_e8->rest_bone_scales[iVar7] * fStack_ec;
              iVar15 = 0;
              pCVar17 = pCVar14;
              iStack_d8 = iVar7;
              if (0 < pCVar14->bone_count) {
                do {
                  if (iStack_d8 == pCVar17->bone_list[0].parent_index) {
                    core_game_cpp_scaleBoneRecursive_FUN_004b9060
                              (pCStack_e0,pCVar14,fStack_dc,iVar15);
                  }
                  iVar15 = iVar15 + 1;
                  pCVar17 = (CSkeleton *)((pCVar17->motion_list).state_names[1] + 2);
                } while (iVar15 < pCVar14->bone_count);
              }
            }
            iVar7 = core_skeleton_cpp_CSkeleton_findBone_FUN_00540e80
                              (pCStack_e4,"bipltit02",0);
            pCVar14 = pCStack_e4;
            if (iVar7 != -1) {
              pCStack_d4 = pCStack_e8;
              fStack_d0 = fStack_ec;
              pCStack_e8->rest_bone_scales[iVar7] = pCStack_e8->rest_bone_scales[iVar7] * fStack_ec;
              iVar15 = 0;
              pCVar17 = pCStack_e4;
              iStack_cc = iVar7;
              if (0 < pCStack_e4->bone_count) {
                do {
                  if (iStack_cc == pCVar17->bone_list[0].parent_index) {
                    core_game_cpp_scaleBoneRecursive_FUN_004b9060
                              (pCStack_d4,pCVar14,fStack_d0,iVar15);
                  }
                  iVar15 = iVar15 + 1;
                  pCVar17 = (CSkeleton *)((pCVar17->motion_list).state_names[1] + 2);
                } while (iVar15 < pCVar14->bone_count);
              }
            }
            iVar7 = core_skeleton_cpp_CSkeleton_findBone_FUN_00540e80
                              (pCStack_e4,"biprtit02",0);
            pCVar14 = pCStack_e4;
            if (iVar7 != -1) {
              pCStack_c8 = pCStack_e8;
              fStack_c4 = fStack_ec;
              pCStack_e8->rest_bone_scales[iVar7] = pCStack_e8->rest_bone_scales[iVar7] * fStack_ec;
              iVar15 = 0;
              pCVar17 = pCStack_e4;
              iStack_c0 = iVar7;
              if (0 < pCStack_e4->bone_count) {
                do {
                  if (iStack_c0 == pCVar17->bone_list[0].parent_index) {
                    core_game_cpp_scaleBoneRecursive_FUN_004b9060
                              (pCStack_c8,pCVar14,fStack_c4,iVar15);
                  }
                  iVar15 = iVar15 + 1;
                  pCVar17 = (CSkeleton *)((pCVar17->motion_list).state_names[1] + 2);
                } while (iVar15 < pCVar14->bone_count);
              }
            }
          }
          iStack_30 = iStack_30 + 4;
        }
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_GeometryDebug);
        iStack_b8 = 0;
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_bc = iVar7;
        if (0 < iVar7) {
          iStack_2c = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_b8 = iStack_b8 + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_2c < iVar7);
        }
        if (iStack_b8 == iStack_bc) {
          g_BYTE_01cb80f8 = 0;
          this_ptr->geometry_debug_enabled = (uint)(this_ptr->geometry_debug_enabled == 0);
        }
      }
      pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_GasMask);
      iVar7 = 0;
      uVar9 = 0xffffffff;
      pbVar18 = pbVar11;
      do {
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        bVar1 = *pbVar18;
        pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
      } while (bVar1 != 0);
      iVar15 = ~uVar9 - 1;
      iStack_b4 = iVar15;
      if (0 < iVar15) {
        iStack_28 = 0;
        do {
          local_18 = (uint)*(byte *)((int)&g_HelpCharWidth + iVar15 + 3);
          uVar9 = toupper((uint)*pbVar11);
          if (uVar9 == local_18) {
            iVar7 = iVar7 + 1;
          }
          iVar15 = iVar15 + -1;
          pbVar11 = pbVar11 + 1;
        } while (iStack_28 < iVar15);
      }
      if (iVar7 == iStack_b4) {
        fVar20 = 5.0;
        g_BYTE_01cb80f8 = 0;
        (g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->base).hit_points = 100.0;
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80(g_CheatStr_GasMask + 0x34);
        core_game_cpp_CGame_displayMessage_FUN_004b31a0(this_ptr,pcVar8,fVar20);
      }
      if (this_ptr->developer_mode_enabled != 0) {
        pbVar11 = (byte *)support_newmsg_cpp_decryptMessage_FUN_0050ff00(g_CheatStr_LithiumAmmo);
        uVar9 = 0xffffffff;
        pbVar18 = pbVar11;
        do {
          if (uVar9 == 0) break;
          uVar9 = uVar9 - 1;
          bVar1 = *pbVar18;
          pbVar18 = pbVar18 + (uint)bVar19 * -2 + 1;
        } while (bVar1 != 0);
        iVar7 = ~uVar9 - 1;
        iStack_ac = 0;
        iStack_b0 = iVar7;
        if (0 < iVar7) {
          iStack_24 = 0;
          do {
            bVar1 = *(byte *)((int)&g_HelpCharWidth + iVar7 + 3);
            uVar9 = toupper((uint)*pbVar11);
            if (bVar1 == uVar9) {
              iStack_ac = iStack_ac + 1;
            }
            iVar7 = iVar7 + -1;
            pbVar11 = pbVar11 + 1;
          } while (iStack_24 < iVar7);
        }
        if (iStack_ac == iStack_b0) {
          g_BYTE_01cb80f8 = 0;
          g_SoundDebugEnabled = (int)(g_SoundDebugEnabled == 0);
        }
      }
    }
  }
  return;
}
