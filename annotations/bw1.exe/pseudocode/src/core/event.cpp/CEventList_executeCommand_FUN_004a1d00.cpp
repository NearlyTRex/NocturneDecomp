// Name: core_event.cpp_CEventList_executeCommand_FUN_004a1d00
// Address: 004a1d00
// Address Range: [[004a1d00, 004a6b9a]]
// Convention: __cdecl
// Signature: int __cdecl core_event_cpp_CEventList_executeCommand_FUN_004a1d00(CEventList *this_ptr,char *command_buffer)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

int __cdecl core_event_cpp_CEventList_executeCommand_FUN_004a1d00(CEventList *this_ptr,char *command_buffer)

{
  byte *pbVar1;
  UOrientationVector *pUVar2;
  char cVar3;
  CDemonMission *this_ptr_00;
  int iVar4;
  int iVar5;
  CDemonActor *pCVar6;
  float fVar7;
  int iVar8;
  CCharacter *pCVar9;
  CDemonActor *pCVar10;
  byte *pbVar11;
  int iVar12;
  CDoor *this_ptr_01;
  EDoorState state;
  CLever *this_ptr_02;
  CMotionList *pCVar13;
  EWeatherType type;
  SMotion *pSVar14;
  CHero *pCVar15;
  uint uVar16;
  SIZE_T SVar17;
  byte *puVar18;
  float *pfVar19;
  char *pcVar20;
  char *pcVar21;
  char (*str1) [32];
  uint *puVar22;
  CPuzzle *puzzle;
  byte bVar23;
  uint in_stack_ffffd574;
  char local_298d [256];
  char local_288d [257];
  char local_278c [256];
  char local_268c [255];
  char local_258d [256];
  char local_248d [256];
  char local_238d [256];
  char local_228d [256];
  char local_218d [256];
  char local_208d [256];
  char local_1f8d [256];
  char local_1e8d [201];
  char local_1dc4 [199];
  char local_1cfd [200];
  char local_1c35 [200];
  char local_1b6d [200];
  char local_1aa5 [200];
  char local_19dd [200];
  char local_1915 [200];
  char local_184d [200];
  char local_1785 [200];
  char local_16bd [200];
  char local_15f5 [200];
  char local_152d [200];
  char local_1465 [200];
  char local_139d [200];
  char local_12d5 [200];
  char local_120d [200];
  char local_1145 [200];
  char local_107d [201];
  char local_fb4 [199];
  char local_eed [200];
  char local_e25 [200];
  char local_d5d [200];
  char local_c95 [200];
  char local_bcd [200];
  char local_b05 [200];
  char local_a3d [2];
  uint local_a3b [49];
  char local_975 [200];
  char local_8ad [200];
  char local_7e5 [201];
  char local_71c [199];
  char local_655 [200];
  char local_58d [200];
  char local_4c5 [200];
  char local_3fd [100];
  char local_399 [101];
  char local_334 [100];
  char local_2d0 [100];
  CMatrix3x4f local_26c;
  char local_23c [32];
  char local_21c [32];
  char local_1fc [32];
  char local_1dc [32];
  CLocation local_1bc;
  CVector3f local_1ac;
  CVector3f local_1a0;
  CVector3f local_194;
  float local_188;
  float local_184;
  float local_180;
  CVector3f local_17c;
  CVector3f local_170;
  uint local_164;
  uint uStack_160;
  uint local_15c;
  byte *local_158;
  _FILE *local_154;
  int local_150;
  char *local_14c;
  int local_148;
  int local_144;
  CDemonLight *local_140;
  int local_13c;
  int local_138;
  int local_134;
  int local_130;
  float local_12c;
  int local_128;
  int local_124;
  int local_120;
  float local_11c;
  int local_118;
  int local_114;
  CCharacter *local_110;
  int local_10c;
  int local_108;
  int local_104;
  float local_100;
  float local_fc;
  int local_f8;
  float local_f4;
  float local_f0;
  int local_ec;
  int local_e8;
  float local_e4;
  int local_e0;
  int local_dc;
  int local_d8;
  int local_d4;
  CVector3f *local_d0;
  float local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  float local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  float local_9c;
  int local_98;
  int local_94;
  char *local_90;
  int local_8c;
  int local_88;
  int local_84;
  float local_80;
  int local_7c;
  int local_78;
  int local_74;
  C3DSLight *local_70;
  CDemonLight *local_6c;
  int local_68;
  C3DSLight *local_64;
  int local_60;
  float local_5c;
  int local_58;
  float local_54;
  float local_4c;
  int local_48;
  float local_44;
  int local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  int local_2c;
  int local_28;
  int local_24;
  float local_20;
  int local_1c;
  int local_18;
  uint local_14;
  
  bVar23 = 0;
  g_EventErrorMessageBuffer[0] = '\0';
  if (((command_buffer != (char *)0x0) && (*command_buffer != '\0')) &&
     (iVar4 = _stricmp(command_buffer,"none"), iVar4 != 0)) {
    if (*command_buffer == '.') {
      command_buffer = command_buffer + 1;
    }
    local_15c = (uint)(g_EventDryRun == 0);
    local_158 = &DAT_005dcd97;
    pcVar21 = command_buffer;
    do {
      pcVar20 = pcVar21;
      if (*pcVar21 == '(') goto LAB_004a1d87;
      if (*pcVar21 == '\0') break;
      pcVar20 = pcVar21 + 1;
      if (*pcVar20 == '(') goto LAB_004a1d87;
      pcVar21 = pcVar21 + 2;
    } while (*pcVar20 != '\0');
    pcVar20 = (char *)0x0;
LAB_004a1d87:
    if (pcVar20 == (char *)0x0) {
      iVar4 = 0;
      if (0 < (this_ptr->events).count) {
        str1 = (this_ptr->events).names;
        do {
          iVar5 = _stricmp(*str1,command_buffer);
          if (iVar5 == 0) {
            return 1;
          }
          iVar4 = iVar4 + 1;
          str1 = str1 + 1;
        } while (iVar4 < (this_ptr->events).count);
      }
      uVar16 = 0xffffffff;
      pcVar21 = command_buffer;
      do {
        if (uVar16 == 0) break;
        uVar16 = uVar16 - 1;
        cVar3 = *pcVar21;
        pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
      } while (cVar3 != '\0');
      if (0x1f < ~uVar16 - 1) {
        iVar4 = core_event_cpp_formatEventError_FUN_004a1210("Event name %s is too long");
        return iVar4;
      }
      if (99 < (this_ptr->events).count) {
        local_154 = _fopen("events.txt","wt");
        if (local_154 != (_FILE *)0x0) {
          iVar4 = 0;
          if (0 < (this_ptr->events).count) {
            do {
              _fprintf(local_154,"%s\n");
              iVar4 = iVar4 + 1;
            } while (iVar4 < (this_ptr->events).count);
          }
          _fclose(local_154);
        }
        g_CurrentFilename = "..\\core\\event.cpp";
        g_CurrentLineNumber = 646;
        core_main_c_displayErrorAndQuit_FUN_005030e0("Too many events - check events.txt");
      }
      pcVar20 = (this_ptr->events).names[(this_ptr->events).count];
      pcVar21 = pcVar20;
      do {
        cVar3 = *command_buffer;
        *pcVar21 = cVar3;
        if (cVar3 == '\0') break;
        cVar3 = command_buffer[1];
        command_buffer = command_buffer + 2;
        pcVar21[1] = cVar3;
        pcVar21 = pcVar21 + 2;
      } while (cVar3 != '\0');
      local_14 = 0;
      local_90 = pcVar20;
      do {
        uVar16 = 0xffffffff;
        pcVar21 = local_90;
        do {
          if (uVar16 == 0) break;
          uVar16 = uVar16 - 1;
          cVar3 = *pcVar21;
          pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
        } while (cVar3 != '\0');
        if (~uVar16 - 1 <= local_14) {
          if (local_15c == 0) {
            return 1;
          }
          (this_ptr->events).count = (this_ptr->events).count + 1;
          return 1;
        }
        iVar4 = toupper((uint)(byte)*pcVar20);
        *pcVar20 = (byte)iVar4;
        iVar4 = core_event_cpp_isValidIdentifierChar_FUN_004aa5e0((uint)(byte)*pcVar20);
        if (iVar4 == 0) {
          iVar4 = core_event_cpp_formatEventError_FUN_004a1210("Event name %s is not valid");
          return iVar4;
        }
        local_14 = local_14 + 1;
        pcVar20 = pcVar20 + 1;
      } while( true );
    }
    iVar4 = _strnicmp(command_buffer,"activateGadget",0xe);
    if ((iVar4 == 0) &&
       ((g_CharacterClassificationTable[(byte)(command_buffer[0xe] + 1)] & 0xe0) == 0)) {
      local_158 = (byte *)(command_buffer + 0xe);
      while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
        local_158 = local_158 + 1;
      }
      local_150 = -1;
      sscanf((char *)local_158,"(%[^,], %[^,], %n",local_238d + 1,local_248d + 1);
      if (local_150 < 3) {
        iVar4 = core_event_cpp_formatEventError_FUN_004a1210("Error parsing activateGadget command");
        return iVar4;
      }
      local_158 = local_158 + local_150;
      uVar16 = 0xffffffff;
      pcVar21 = local_238d + 1;
      do {
        if (uVar16 == 0) break;
        uVar16 = uVar16 - 1;
        cVar3 = *pcVar21;
        pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
      } while (cVar3 != '\0');
      SVar17 = ~uVar16 - 1;
      if (0 < (int)SVar17) {
        pcVar21 = local_238d + ~uVar16;
        do {
          if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
          SVar17 = SVar17 - 1;
          pcVar21 = pcVar21 + -1;
        } while (0 < (int)SVar17);
      }
      (local_238d + 1)[SVar17] = '\0';
      while ((g_CharacterClassificationTable[(byte)(local_238d[1] + 1)] & 2) != 0) {
        memmove(local_238d + 1,local_238d + 2,SVar17);
        SVar17 = SVar17 - 1;
      }
      local_14c = local_248d + 1;
      uVar16 = 0xffffffff;
      pcVar21 = local_248d + 1;
      do {
        if (uVar16 == 0) break;
        uVar16 = uVar16 - 1;
        cVar3 = *pcVar21;
        pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
      } while (cVar3 != '\0');
      SVar17 = ~uVar16 - 1;
      if (0 < (int)SVar17) {
        pcVar21 = local_248d + ~uVar16;
        do {
          if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
          SVar17 = SVar17 - 1;
          pcVar21 = pcVar21 + -1;
        } while (0 < (int)SVar17);
      }
      (local_248d + 1)[SVar17] = '\0';
      while ((g_CharacterClassificationTable[(byte)(*local_14c + 1)] & 2) != 0) {
        memmove(local_14c,local_248d + 2,SVar17);
        SVar17 = SVar17 - 1;
      }
      pcVar21 = core_event_cpp_extractParenArg_FUN_004a1630
                          ((char **)&local_158,&stack0xffffd574,0x100,0);
      if (pcVar21 != (char *)0x0) goto LAB_004a2140;
      uVar16 = 0xffffffff;
      pcVar21 = &stack0xffffd574;
      do {
        if (uVar16 == 0) break;
        uVar16 = uVar16 - 1;
        cVar3 = *pcVar21;
        pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
      } while (cVar3 != '\0');
      SVar17 = ~uVar16 - 1;
      if (0 < (int)SVar17) {
        puVar18 = &stack0xffffd573 + ~uVar16;
        do {
          if ((g_CharacterClassificationTable[(byte)(puVar18[-1] + 1)] & 2) == 0) break;
          SVar17 = SVar17 - 1;
          puVar18 = puVar18 + -1;
        } while (0 < (int)SVar17);
      }
      (&stack0xffffd574)[SVar17] = 0;
      while ((g_CharacterClassificationTable[(byte)((char)in_stack_ffffd574 + 1)] & 2) != 0) {
        memmove(&stack0xffffd574,&stack0xffffd575,SVar17);
        SVar17 = SVar17 - 1;
      }
      pCVar6 = core_event_cpp_resolveActorByName_FUN_004a1370
                         (local_238d + 1,g_CHeroClassInfo.name_hash,g_CHeroClassInfo.class_name);
      if (pCVar6 == (CDemonActor *)0x0) {
        return 0;
      }
      if (pCVar6 == g_ActorNameSentinel) {
        local_15c = (uint)pCVar6 ^ (uint)g_ActorNameSentinel;
      }
      pfVar19 = (float *)0x0;
      iVar4 = _stricmp(local_248d + 1,"compass");
      if (iVar4 == 0) {
        pfVar19 = &pCVar6[0x179].orient_matrix.m[2].y;
      }
      iVar4 = _stricmp(local_248d + 1,"sps");
      if (iVar4 == 0) {
        pfVar19 = &pCVar6[0x179].orient_matrix.m[2].z;
      }
      if (pfVar19 == (float *)0x0) {
        iVar4 = core_event_cpp_formatEventError_FUN_004a1210("Invalid gadget type: %s");
        return iVar4;
      }
      if (g_EventDryRun == 0) {
        if (local_15c != 0) {
          fVar7 = (float)core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                                   (this_ptr,&stack0xffffd574);
          *pfVar19 = fVar7;
        }
      }
      else {
        pcVar21 = core_event_cpp_CEventList_validateCondition_FUN_004a6c90
                            (this_ptr,&stack0xffffd574);
        if (pcVar21 != (char *)0x0) {
          return 0;
        }
      }
    }
    else {
      iVar4 = _strnicmp(command_buffer,"activatePuzzle",0xe);
      if ((iVar4 == 0) &&
         ((g_CharacterClassificationTable[(byte)(command_buffer[0xe] + 1)] & 0xe0) == 0)) {
        local_158 = (byte *)(command_buffer + 0xe);
        while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
          local_158 = local_158 + 1;
        }
        local_148 = -1;
        sscanf((char *)local_158,"(%[^)])%n",local_1f8d + 1);
        if (local_148 < 3) {
          iVar4 = core_event_cpp_formatEventError_FUN_004a1210("Error parsing activatePuzzle command");
          return iVar4;
        }
        local_158 = local_158 + local_148;
        uVar16 = 0xffffffff;
        pcVar21 = local_1f8d + 1;
        do {
          if (uVar16 == 0) break;
          uVar16 = uVar16 - 1;
          cVar3 = *pcVar21;
          pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
        } while (cVar3 != '\0');
        SVar17 = ~uVar16 - 1;
        if (0 < (int)SVar17) {
          pcVar21 = local_1f8d + ~uVar16;
          do {
            if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
            SVar17 = SVar17 - 1;
            pcVar21 = pcVar21 + -1;
          } while (0 < (int)SVar17);
        }
        (local_1f8d + 1)[SVar17] = '\0';
        while ((g_CharacterClassificationTable[(byte)(local_1f8d[1] + 1)] & 2) != 0) {
          memmove(local_1f8d + 1,local_1f8d + 2,SVar17);
          SVar17 = SVar17 - 1;
        }
        iVar4 = 0;
        puzzle = (CPuzzle *)0x0;
        if (0 < g_INT_ARRAY_007c394c[0]) {
          iVar5 = 0;
          do {
            pcVar21 = (char *)(**(code **)(**(int **)((int)&DAT_007c3950 + iVar5) + 4))();
            iVar8 = _stricmp(local_1f8d + 1,pcVar21);
            if (iVar8 == 0) {
              puzzle = *(CPuzzle **)((int)&DAT_007c3950 + iVar5);
              break;
            }
            iVar4 = iVar4 + 1;
            iVar5 = iVar5 + 4;
          } while (iVar4 < g_INT_ARRAY_007c394c[0]);
        }
        if (puzzle == (CPuzzle *)0x0) {
          iVar4 = core_event_cpp_formatEventError_FUN_004a1210("No such puzzle '%s'");
          return iVar4;
        }
        if (local_15c != 0) {
          if (g_CPuzzle_PTR_007c3978 != (CPuzzle *)0x0) {
            core_bmppuzzl_cpp_activatePuzzle_FUN_00415be0(g_CPuzzle_PTR_007c3978,0);
          }
          core_bmppuzzl_cpp_activatePuzzle_FUN_00415be0(puzzle,1);
        }
      }
      else {
        iVar4 = _strnicmp
                          (command_buffer,"addFieldNotesTask",0x11);
        if ((iVar4 == 0) &&
           ((g_CharacterClassificationTable[(byte)(command_buffer[0x11] + 1)] & 0xe0) == 0)) {
          local_158 = (byte *)(command_buffer + 0x11);
          while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
            local_158 = local_158 + 1;
          }
          local_144 = -1;
          sscanf((char *)local_158,"(%[^)])%n",local_228d + 1);
          if (local_144 < 3) {
            iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                              ("Error parsing addFieldNotesTask command");
            return iVar4;
          }
          local_158 = local_158 + local_144;
          uVar16 = 0xffffffff;
          pcVar21 = local_228d + 1;
          do {
            if (uVar16 == 0) break;
            uVar16 = uVar16 - 1;
            cVar3 = *pcVar21;
            pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
          } while (cVar3 != '\0');
          SVar17 = ~uVar16 - 1;
          if (0 < (int)SVar17) {
            pcVar21 = local_228d + ~uVar16;
            do {
              if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
              SVar17 = SVar17 - 1;
              pcVar21 = pcVar21 + -1;
            } while (0 < (int)SVar17);
          }
          (local_228d + 1)[SVar17] = '\0';
          while ((g_CharacterClassificationTable[(byte)(local_228d[1] + 1)] & 2) != 0) {
            memmove(local_228d + 1,local_228d + 2,SVar17);
            SVar17 = SVar17 - 1;
          }
          if (g_EventDryRun != 0) {
            iVar4 = core_fldnotes_cpp_CFieldNotes_getEntryKind_FUN_004bde20
                              (g_CFieldNotesPtr,local_228d + 1);
            switch(iVar4) {
            default:
              iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                ("Field notes entry '%s' is not a task");
              return iVar4;
            case 2:
            case 3:
            case 4:
              goto switchD_004a2582_caseD_2;
            case -1:
              iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                ("Field notes entry '%s' not found");
              return iVar4;
            }
          }
          core_fldnotes_cpp_CFieldNotes_enableEntry_FUN_004bdd00(g_CFieldNotesPtr,local_228d + 1);
        }
        else {
          iVar4 = _strnicmp
                            (command_buffer,"advanceLightFilter",0x12);
          if ((iVar4 == 0) &&
             ((g_CharacterClassificationTable[(byte)(command_buffer[0x12] + 1)] & 0xe0) == 0)) {
            local_158 = (byte *)(command_buffer + 0x12);
            while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
              local_158 = local_158 + 1;
            }
            pcVar21 = core_event_cpp_extractParenArg_FUN_004a1630
                                ((char **)&local_158,local_fb4,200,1);
            if (pcVar21 != (char *)0x0) goto LAB_004a2140;
            core_set_cpp_CDemonSet_addLightFilter_FUN_00555a20
                      (g_CDemonSetPtr,local_fb4,&local_64,&local_140);
            if (local_64 == (C3DSLight *)0x0) {
              iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                ("SpotLight %s doesn't exist.");
              return iVar4;
            }
            if (local_15c != 0) {
              if (local_140 == (CDemonLight *)0x0) {
                g_CurrentFilename = "..\\core\\event.cpp";
                g_CurrentLineNumber = 823;
                core_main_c_displayErrorAndQuit_FUN_005030e0("Can't find CDemonLight for light %s in advanceLightFilter meta-command");
              }
              core_setutil_cpp_C3DSLight_advanceFilter_FUN_0055d360(local_64,local_140);
            }
          }
          else {
            iVar4 = _strnicmp
                              (command_buffer,"beginCarryItem",0xe);
            if ((iVar4 == 0) &&
               ((g_CharacterClassificationTable[(byte)(command_buffer[0xe] + 1)] & 0xe0) == 0)) {
              local_158 = (byte *)(command_buffer + 0xe);
              while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                local_158 = local_158 + 1;
              }
              local_138 = -1;
              sscanf
                        ((char *)local_158,"( %[^,], %[^,], %d, %f , %f , %f , %f , %f , %f )%n",local_15f5 + 1,local_1cfd + 1,
                         &local_13c,&local_194,&local_194.y,&local_194.z,&local_170,&local_170.z,
                         &local_170.y);
              if (local_138 < 0) {
                iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                  ("Error parsing beginCarryItem() parms");
                return iVar4;
              }
              local_158 = local_158 + local_138;
              uVar16 = 0xffffffff;
              pcVar21 = local_1cfd + 1;
              do {
                if (uVar16 == 0) break;
                uVar16 = uVar16 - 1;
                cVar3 = *pcVar21;
                pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
              } while (cVar3 != '\0');
              SVar17 = ~uVar16 - 1;
              if (0 < (int)SVar17) {
                pcVar21 = local_1cfd + ~uVar16;
                do {
                  if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
                  SVar17 = SVar17 - 1;
                  pcVar21 = pcVar21 + -1;
                } while (0 < (int)SVar17);
              }
              (local_1cfd + 1)[SVar17] = '\0';
              while ((g_CharacterClassificationTable[(byte)(local_1cfd[1] + 1)] & 2) != 0) {
                memmove(local_1cfd + 1,local_1cfd + 2,SVar17);
                SVar17 = SVar17 - 1;
              }
              uVar16 = 0xffffffff;
              pcVar21 = local_15f5 + 1;
              do {
                if (uVar16 == 0) break;
                uVar16 = uVar16 - 1;
                cVar3 = *pcVar21;
                pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
              } while (cVar3 != '\0');
              SVar17 = ~uVar16 - 1;
              if (0 < (int)SVar17) {
                pcVar21 = local_15f5 + ~uVar16;
                do {
                  if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
                  SVar17 = SVar17 - 1;
                  pcVar21 = pcVar21 + -1;
                } while (0 < (int)SVar17);
              }
              (local_15f5 + 1)[SVar17] = '\0';
              while ((g_CharacterClassificationTable[(byte)(local_15f5[1] + 1)] & 2) != 0) {
                memmove(local_15f5 + 1,local_15f5 + 2,SVar17);
                SVar17 = SVar17 - 1;
              }
              if ((local_13c < 0) || (1 < local_13c)) {
                iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                  ("Invalid hand index: %d");
                return iVar4;
              }
              pCVar9 = (CCharacter *)
                       core_event_cpp_resolveActorByName_FUN_004a1370
                                 (local_15f5 + 1,g_CCharacterClassInfo.name_hash,
                                  g_CCharacterClassInfo.class_name);
              if (pCVar9 == (CCharacter *)0x0) {
                return 0;
              }
              if (pCVar9 == (CCharacter *)g_ActorNameSentinel) {
                local_15c = 0;
              }
              else if (pCVar9->carry_hands[local_13c].bone_index < 0) {
                iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                  ("%s doesn't have hand %d",pCVar9,local_13c);
                return iVar4;
              }
              pCVar6 = core_event_cpp_resolveActorByName_FUN_004a1370
                                 (local_1cfd + 1,g_CDemonActorClassInfo.name_hash,
                                  g_CDemonActorClassInfo.class_name);
              if (pCVar6 == (CDemonActor *)0x0) {
                return 0;
              }
              if ((pCVar6 != g_ActorNameSentinel) && (local_15c != 0)) {
                core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_005b5760
                          (&local_26c,&local_194,&local_170);
                core_charactr_cpp_CCharacter_pickupObjectNow_FUN_004325b0
                          (pCVar9,local_13c,pCVar6,0.0,&local_26c);
              }
            }
            else {
              iVar4 = _strnicmp
                                (command_buffer,"completeFieldNotesTask",0x16);
              if ((iVar4 == 0) &&
                 ((g_CharacterClassificationTable[(byte)(command_buffer[0x16] + 1)] & 0xe0) == 0)) {
                local_158 = (byte *)(command_buffer + 0x16);
                while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                  local_158 = local_158 + 1;
                }
                local_134 = -1;
                sscanf((char *)local_158,"(%[^)])%n",local_208d + 1);
                if (local_134 < 3) {
                  iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                    ("Error parsing completeFieldNotesTask command");
                  return iVar4;
                }
                local_158 = local_158 + local_134;
                uVar16 = 0xffffffff;
                pcVar21 = local_208d + 1;
                do {
                  if (uVar16 == 0) break;
                  uVar16 = uVar16 - 1;
                  cVar3 = *pcVar21;
                  pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                } while (cVar3 != '\0');
                SVar17 = ~uVar16 - 1;
                if (0 < (int)SVar17) {
                  pcVar21 = local_208d + ~uVar16;
                  do {
                    if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
                    SVar17 = SVar17 - 1;
                    pcVar21 = pcVar21 + -1;
                  } while (0 < (int)SVar17);
                }
                (local_208d + 1)[SVar17] = '\0';
                while ((g_CharacterClassificationTable[(byte)(local_208d[1] + 1)] & 2) != 0) {
                  memmove(local_208d + 1,local_208d + 2,SVar17);
                  SVar17 = SVar17 - 1;
                }
                if (g_EventDryRun != 0) {
                  iVar4 = core_fldnotes_cpp_CFieldNotes_getEntryKind_FUN_004bde20
                                    (g_CFieldNotesPtr,local_208d + 1);
                  switch(iVar4) {
                  case 0:
                  case 1:
                  case 5:
                  case 6:
                    iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                      ("Field notes entry '%s' is not a task");
                    return iVar4;
                  case 2:
                  case 3:
                  case 4:
                    goto switchD_004a2582_caseD_2;
                  default:
                    iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                      ("Field notes entry '%s' not found");
                    return iVar4;
                  }
                }
                core_fldnotes_cpp_CFieldNotes_completeTask_FUN_004bdfa0
                          (g_CFieldNotesPtr,local_208d + 1);
              }
              else {
                iVar4 = _strnicmp
                                  (command_buffer,"createExplosion",0xf);
                if ((iVar4 == 0) &&
                   ((g_CharacterClassificationTable[(byte)(command_buffer[0xf] + 1)] & 0xe0) == 0))
                {
                  local_158 = (byte *)(command_buffer + 0xf);
                  while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                    local_158 = local_158 + 1;
                  }
                  local_130 = -1;
                  sscanf((char *)local_158,"( %f , %n",&local_44);
                  if (local_130 < 0) {
                    iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                      ("Error parsing createExplosion() parms");
                    return iVar4;
                  }
                  local_158 = local_158 + local_130;
                  local_130 = -1;
                  sscanf
                            ((char *)local_158,"%f , %f , %f %n",&local_17c,&local_17c.y,
                             &local_17c.z);
                  if ((local_130 < 0) &&
                     (sscanf((char *)local_158," %[^,)] %n",local_eed + 1),
                     -1 < local_130)) {
                    uVar16 = 0xffffffff;
                    pcVar21 = local_eed + 1;
                    do {
                      if (uVar16 == 0) break;
                      uVar16 = uVar16 - 1;
                      cVar3 = *pcVar21;
                      pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                    } while (cVar3 != '\0');
                    SVar17 = ~uVar16 - 1;
                    if (0 < (int)SVar17) {
                      pcVar21 = local_eed + ~uVar16;
                      do {
                        if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0)
                        break;
                        SVar17 = SVar17 - 1;
                        pcVar21 = pcVar21 + -1;
                      } while (0 < (int)SVar17);
                    }
                    (local_eed + 1)[SVar17] = '\0';
                    while ((g_CharacterClassificationTable[(byte)(local_eed[1] + 1)] & 2) != 0) {
                      memmove(local_eed + 1,local_eed + 2,SVar17);
                      SVar17 = SVar17 - 1;
                    }
                    pCVar6 = core_event_cpp_resolveActorByName_FUN_004a1370
                                       (local_eed + 1,g_CDemonActorClassInfo.name_hash,
                                        g_CDemonActorClassInfo.class_name);
                    if (pCVar6 == (CDemonActor *)0x0) {
                      return 0;
                    }
                    if (pCVar6 == g_ActorNameSentinel) {
                      local_15c = 0;
                    }
                    else if ((CLocation *)&local_17c != &pCVar6->location) {
                      local_17c.x = (pCVar6->location).position.x;
                      local_17c.y = (pCVar6->location).position.y;
                      local_17c.z = (pCVar6->location).position.z;
                    }
                  }
                  if (local_130 < 0) {
                    iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                      ("Error parsing createExplosion() parms");
                    return iVar4;
                  }
                  local_158 = local_158 + local_130;
                  while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                    local_158 = local_158 + 1;
                  }
                  local_12c = 4.0;
                  if (*local_158 == 0x2c) {
                    local_130 = -1;
                    sscanf((char *)local_158,", %f %n",&local_12c);
                    if (local_130 < 0) {
                      iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                        ("Error parsing createExplosion() parms");
                      return iVar4;
                    }
                    local_158 = local_158 + local_130;
                    while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                      local_158 = local_158 + 1;
                    }
                  }
                  if (*local_158 != 0x29) {
                    iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                      ("Error parsing createExplosion() parms, expected matching ')'");
                    return iVar4;
                  }
                  local_158 = local_158 + 1;
                  if (local_15c != 0) {
                    core_fire_cpp_CFireEffect_createExplosion_FUN_004b6c60
                              (g_CFireEffectPtr,&local_17c,local_44,1500.0,local_12c);
                  }
                }
                else {
                  iVar4 = _strnicmp
                                    (command_buffer,"deleteActor",0xb);
                  if ((iVar4 == 0) &&
                     ((g_CharacterClassificationTable[(byte)(command_buffer[0xb] + 1)] & 0xe0) == 0)
                     ) {
                    local_158 = (byte *)(command_buffer + 0xb);
                    while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                      local_158 = local_158 + 1;
                    }
                    pcVar21 = core_event_cpp_extractParenArg_FUN_004a1630
                                        ((char **)&local_158,local_1dc4,200,1);
                    if (pcVar21 != (char *)0x0) goto LAB_004a2140;
                    pCVar6 = core_event_cpp_resolveActorByName_FUN_004a1370
                                       (local_1dc4,g_CDemonActorClassInfo.name_hash,
                                        g_CDemonActorClassInfo.class_name);
                    uVar16 = g_CBoxActorClassInfo.name_hash;
                    if (pCVar6 == (CDemonActor *)0x0) {
                      if (g_EventDryRun != 0) {
                        return 0;
                      }
                      local_15c = 0;
                    }
                    if ((pCVar6 != g_ActorNameSentinel) && (local_15c != 0)) {
                      pCVar6->lifecycle_state = ACTOR_DESTROYED;
                      pCVar10 = core_actor_cpp_castToClassHash_FUN_0040c600(pCVar6,uVar16);
                      if (pCVar10 != (CDemonActor *)0x0) {
                        fVar7 = pCVar10[2].orient_matrix.m[1].y;
                        *(byte *)&pCVar10[2].location.position.y = 0;
                        sound_sndmain_cpp_killSfx_FUN_00573a80((uint)fVar7);
                      }
                      pCVar6 = core_actor_cpp_castToClassHash_FUN_0040c600
                                         (pCVar6,g_CChainClassInfo.name_hash);
                      if (pCVar6 != (CDemonActor *)0x0) {
                        uVar16 = pCVar6[1].dead2;
                        *(byte *)&pCVar6[1].orient_matrix.m[2].z = 0;
                        pCVar6[1].create_event[0x4c] = '\0';
                        sound_sndmain_cpp_killSfx_FUN_00573a80(uVar16);
                      }
                    }
                  }
                  else {
                    iVar4 = _strnicmp
                                      (command_buffer,"displayBitmap",0xd);
                    if ((iVar4 == 0) &&
                       ((g_CharacterClassificationTable[(byte)(command_buffer[0xd] + 1)] & 0xe0) ==
                        0)) {
                      local_158 = (byte *)(command_buffer + 0xd);
                      while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                        local_158 = local_158 + 1;
                      }
                      local_120 = -1;
                      sscanf
                                ((char *)local_158,"( %[^ ,] , %d , %d%n",local_268c,&local_128,&local_124
                                );
                      if (local_120 < 0) {
                        iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                          ("Error parsing displayBitmap() parms");
                        return iVar4;
                      }
                      local_158 = local_158 + local_120;
                      while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                        local_158 = local_158 + 1;
                      }
                      local_11c = 0.0;
                      pbVar11 = local_158;
                      if (*local_158 == 0x2c) {
                        local_120 = -1;
                        sscanf((char *)local_158,", %f %n",&local_11c)
                        ;
                        if (local_120 < 1) {
                          _sprintf(g_EventErrorMessageBuffer,"Error parsing displayBitmap time argument");
                          return 0;
                        }
                        pbVar11 = local_158 + local_120;
                        while ((g_CharacterClassificationTable[(byte)(*pbVar11 + 1)] & 2) != 0) {
                          pbVar11 = pbVar11 + 1;
                        }
                      }
                      do {
                        local_158 = pbVar11;
                        pbVar11 = local_158 + 1;
                      } while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0);
                      if (*local_158 != 0x29) {
                        _sprintf(g_EventErrorMessageBuffer,"Can't find matching ) in displayBitmap command");
                        return 0;
                      }
                      local_158 = local_158 + 1;
                      iVar4 = engine_dosio_cpp_getFileSize_FUN_00478fb0("art",local_268c);
                      if (iVar4 < 0) {
                        iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                          ("Bitmap doesn't exist");
                        return iVar4;
                      }
                      if (iVar4 != local_128 * local_124) {
                        iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                          ("Bitmap file size does not match specified dimensions");
                        return iVar4;
                      }
                      if (local_15c != 0) {
                        core_game_cpp_CGame_displayBitmap_FUN_004d7730
                                  (g_CGamePtr,local_268c,local_128,local_124,local_11c);
                      }
                    }
                    else {
                      iVar4 = _strnicmp
                                        (command_buffer,"displayFieldNotes",0x11);
                      if ((iVar4 == 0) &&
                         ((g_CharacterClassificationTable[(byte)(command_buffer[0x11] + 1)] & 0xe0)
                          == 0)) {
                        local_158 = (byte *)(command_buffer + 0x11);
                        while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
                          local_158 = local_158 + 1;
                        }
                        local_118 = -1;
                        sscanf
                                  ((char *)local_158,"(%[^)])%n",local_bcd + 1);
                        if (local_118 < 5) {
                          _sprintf(g_EventErrorMessageBuffer,"Error parsing displayFieldNotes command parms");
                          return 0;
                        }
                        local_158 = local_158 + local_118;
                        uVar16 = 0xffffffff;
                        pcVar21 = local_bcd + 1;
                        do {
                          if (uVar16 == 0) break;
                          uVar16 = uVar16 - 1;
                          cVar3 = *pcVar21;
                          pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                        } while (cVar3 != '\0');
                        SVar17 = ~uVar16 - 1;
                        if (0 < (int)SVar17) {
                          pcVar21 = local_bcd + ~uVar16;
                          do {
                            if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0)
                            break;
                            SVar17 = SVar17 - 1;
                            pcVar21 = pcVar21 + -1;
                          } while (0 < (int)SVar17);
                        }
                        (local_bcd + 1)[SVar17] = '\0';
                        while ((g_CharacterClassificationTable[(byte)(local_bcd[1] + 1)] & 2) != 0)
                        {
                          memmove(local_bcd + 1,local_bcd + 2,SVar17);
                          SVar17 = SVar17 - 1;
                        }
                        if (local_15c == 0) {
                          pcVar21 = core_event_cpp_CEventList_validateCondition_FUN_004a6c90
                                              (this_ptr,local_bcd + 1);
                          if (pcVar21 != (char *)0x0) {
                            return 0;
                          }
                        }
                        else {
                          iVar4 = core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                                            (g_CEventListPtr,local_bcd + 1);
                          g_CFieldNotesPtr->is_displayed = iVar4;
                        }
                      }
                      else {
                        iVar4 = _strnicmp
                                          (command_buffer,"dropItem",8);
                        if ((iVar4 == 0) &&
                           ((g_CharacterClassificationTable[(byte)(command_buffer[8] + 1)] & 0xe0)
                            == 0)) {
                          local_158 = (byte *)(command_buffer + 8);
                          while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0)
                          {
                            local_158 = local_158 + 1;
                          }
                          local_114 = -1;
                          sscanf
                                    ((char *)local_158,"( %[^,],%n",local_1465 + 1);
                          if (local_114 < 0) {
                            iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                              ("Error parsing dropItem() parms");
                            return iVar4;
                          }
                          local_158 = local_158 + local_114;
                          uVar16 = 0xffffffff;
                          pcVar21 = local_1465 + 1;
                          do {
                            if (uVar16 == 0) break;
                            uVar16 = uVar16 - 1;
                            cVar3 = *pcVar21;
                            pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                          } while (cVar3 != '\0');
                          SVar17 = ~uVar16 - 1;
                          if (0 < (int)SVar17) {
                            pcVar21 = local_1465 + ~uVar16;
                            do {
                              if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) == 0
                                 ) break;
                              SVar17 = SVar17 - 1;
                              pcVar21 = pcVar21 + -1;
                            } while (0 < (int)SVar17);
                          }
                          (local_1465 + 1)[SVar17] = '\0';
                          while ((g_CharacterClassificationTable[(byte)(local_1465[1] + 1)] & 2) !=
                                 0) {
                            memmove(local_1465 + 1,local_1465 + 2,SVar17);
                            SVar17 = SVar17 - 1;
                          }
                          local_110 = (CCharacter *)
                                      core_event_cpp_resolveActorByName_FUN_004a1370
                                                (local_1465 + 1,g_CCharacterClassInfo.name_hash,
                                                 g_CCharacterClassInfo.class_name);
                          if (local_110 == (CCharacter *)0x0) {
                            return 0;
                          }
                          if (local_110 == (CCharacter *)g_ActorNameSentinel) {
                            local_15c = 0;
                          }
                          local_114 = -1;
                          local_10c = -1;
                          sscanf
                                    ((char *)local_158,"%d )%n",&local_10c);
                          if (local_114 < 1) {
                            sscanf
                                      ((char *)local_158,"%[^)])%n",local_1785 + 1);
                            if (local_114 < 0) {
                              iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                ("Error parsing dropItem() parms");
                              return iVar4;
                            }
                            uVar16 = 0xffffffff;
                            pcVar21 = local_1785 + 1;
                            do {
                              if (uVar16 == 0) break;
                              uVar16 = uVar16 - 1;
                              cVar3 = *pcVar21;
                              pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                            } while (cVar3 != '\0');
                            SVar17 = ~uVar16 - 1;
                            if (0 < (int)SVar17) {
                              pcVar21 = local_1785 + ~uVar16;
                              do {
                                if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) ==
                                    0) break;
                                SVar17 = SVar17 - 1;
                                pcVar21 = pcVar21 + -1;
                              } while (0 < (int)SVar17);
                            }
                            (local_1785 + 1)[SVar17] = '\0';
                            while ((g_CharacterClassificationTable[(byte)(local_1785[1] + 1)] & 2)
                                   != 0) {
                              memmove
                                        (local_1785 + 1,local_1785 + 2,SVar17);
                              SVar17 = SVar17 - 1;
                            }
                            local_10c = -1;
                            iVar4 = local_10c;
                            if (local_110 != (CCharacter *)g_ActorNameSentinel) {
                              iVar5 = 0;
                              pCVar9 = local_110;
                              do {
                                pCVar6 = pCVar9->carry_hands[0].carry_actor;
                                if ((pCVar6 != (CDemonActor *)0x0) &&
                                   (iVar8 = _stricmp
                                                      (pCVar6->actor_name,local_1785 + 1),
                                   iVar4 = iVar5, iVar8 == 0)) break;
                                iVar5 = iVar5 + 1;
                                pCVar9 = (CCharacter *)(pCVar9->base).create_event;
                                iVar4 = local_10c;
                              } while (iVar5 < 2);
                            }
                          }
                          else if ((local_10c < 0) || (iVar4 = local_10c, 1 < local_10c)) {
                            iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                              ("Invalid hand index: %d");
                            return iVar4;
                          }
                          local_10c = iVar4;
                          local_158 = local_158 + local_114;
                          if ((local_110 != (CCharacter *)g_ActorNameSentinel) &&
                             (local_110->carry_hands[local_10c].bone_index < 0)) {
                            iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                              ("%s doesn't have hand %d",local_110,local_10c)
                            ;
                            return iVar4;
                          }
                          if ((local_15c != 0) && (-1 < local_10c)) {
                            (*(((local_110->base).vtable._uc)->_uc).dropCarriedObject)
                                      (local_110,local_10c,(CVector3f *)0x0);
                          }
                        }
                        else {
                          iVar4 = _strnicmp
                                            (command_buffer,"enableFieldNotesEntry",0x15);
                          if ((iVar4 == 0) &&
                             ((g_CharacterClassificationTable[(byte)(command_buffer[0x15] + 1)] &
                              0xe0) == 0)) {
                            local_158 = (byte *)(command_buffer + 0x15);
                            while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0
                                  ) {
                              local_158 = local_158 + 1;
                            }
                            local_108 = -1;
                            sscanf
                                      ((char *)local_158,"(%[^)])%n",local_258d + 1);
                            if (local_108 < 3) {
                              iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                ("Error parsing enableFieldNotesEntry command");
                              return iVar4;
                            }
                            local_158 = local_158 + local_108;
                            uVar16 = 0xffffffff;
                            pcVar21 = local_258d + 1;
                            do {
                              if (uVar16 == 0) break;
                              uVar16 = uVar16 - 1;
                              cVar3 = *pcVar21;
                              pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                            } while (cVar3 != '\0');
                            SVar17 = ~uVar16 - 1;
                            if (0 < (int)SVar17) {
                              pcVar21 = local_258d + ~uVar16;
                              do {
                                if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2) ==
                                    0) break;
                                SVar17 = SVar17 - 1;
                                pcVar21 = pcVar21 + -1;
                              } while (0 < (int)SVar17);
                            }
                            (local_258d + 1)[SVar17] = '\0';
                            while ((g_CharacterClassificationTable[(byte)(local_258d[1] + 1)] & 2)
                                   != 0) {
                              memmove
                                        (local_258d + 1,local_258d + 2,SVar17);
                              SVar17 = SVar17 - 1;
                            }
                            if (g_EventDryRun != 0) {
                              iVar4 = core_fldnotes_cpp_CFieldNotes_getEntryKind_FUN_004bde20
                                                (g_CFieldNotesPtr,local_258d + 1);
                              switch(iVar4) {
                              case 0:
                              case 1:
                              case 5:
                              case 6:
                                goto switchD_004a2582_caseD_2;
                              case 2:
                              case 3:
                              case 4:
                                iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                  ("Field notes entry '%s' is a task (use addFieldNotesTask for this)");
                                return iVar4;
                              default:
                                iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                  ("Field notes entry '%s' not found");
                                return iVar4;
                              }
                            }
                            core_fldnotes_cpp_CFieldNotes_enableEntry_FUN_004bdd00
                                      (g_CFieldNotesPtr,local_258d + 1);
                          }
                          else {
                            iVar4 = _strnicmp
                                              (command_buffer,"enableFieldNotesAnnotation",
                                               0x1a);
                            if ((iVar4 == 0) &&
                               ((g_CharacterClassificationTable[(byte)(command_buffer[0x1a] + 1)] &
                                0xe0) == 0)) {
                              local_158 = (byte *)(command_buffer + 0x1a);
                              while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) !=
                                     0) {
                                local_158 = local_158 + 1;
                              }
                              local_104 = -1;
                              sscanf
                                        ((char *)local_158,"(%[^,], %[^)])%n",local_288d + 1,
                                         local_298d + 1);
                              if (local_104 < 4) {
                                iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                  ("Error parsing enableFieldNotesAnnotation command");
                                return iVar4;
                              }
                              local_158 = local_158 + local_104;
                              uVar16 = 0xffffffff;
                              pcVar21 = local_298d + 1;
                              do {
                                if (uVar16 == 0) break;
                                uVar16 = uVar16 - 1;
                                cVar3 = *pcVar21;
                                pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                              } while (cVar3 != '\0');
                              SVar17 = ~uVar16 - 1;
                              if (0 < (int)SVar17) {
                                pcVar21 = local_298d + ~uVar16;
                                do {
                                  if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2)
                                      == 0) break;
                                  SVar17 = SVar17 - 1;
                                  pcVar21 = pcVar21 + -1;
                                } while (0 < (int)SVar17);
                              }
                              (local_298d + 1)[SVar17] = '\0';
                              while ((g_CharacterClassificationTable[(byte)(local_298d[1] + 1)] & 2)
                                     != 0) {
                                memmove
                                          (local_298d + 1,local_298d + 2,SVar17);
                                SVar17 = SVar17 - 1;
                              }
                              uVar16 = 0xffffffff;
                              pcVar21 = local_288d + 1;
                              do {
                                if (uVar16 == 0) break;
                                uVar16 = uVar16 - 1;
                                cVar3 = *pcVar21;
                                pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                              } while (cVar3 != '\0');
                              SVar17 = ~uVar16 - 1;
                              if (0 < (int)SVar17) {
                                pcVar21 = local_288d + ~uVar16;
                                do {
                                  if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] & 2)
                                      == 0) break;
                                  SVar17 = SVar17 - 1;
                                  pcVar21 = pcVar21 + -1;
                                } while (0 < (int)SVar17);
                              }
                              (local_288d + 1)[SVar17] = '\0';
                              while ((g_CharacterClassificationTable[(byte)(local_288d[1] + 1)] & 2)
                                     != 0) {
                                memmove
                                          (local_288d + 1,local_288d + 2,SVar17);
                                SVar17 = SVar17 - 1;
                              }
                              if (g_EventDryRun != 0) {
                                iVar4 = core_fldnotes_cpp_CFieldNotes_getEntryKind_FUN_004bde20
                                                  (g_CFieldNotesPtr,local_298d + 1);
                                switch(iVar4) {
                                case 0:
                                case 1:
                                case 5:
                                case 6:
                                  goto switchD_004a2582_caseD_2;
                                case 2:
                                case 3:
                                case 4:
                                  iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                    ("Field notes entry '%s' is a task (use addFieldNotesTask for this)");
                                  return iVar4;
                                default:
                                  iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                    ("Field notes entry '%s' not found");
                                  return iVar4;
                                }
                              }
                              iVar4 = core_fldnotes_cpp_CFieldNotes_showMapAnnotation_FUN_004bdbf0
                                                (g_CFieldNotesPtr,local_288d + 1,local_298d + 1,
                                                 local_278c);
                              if (iVar4 == 0) {
                                iVar4 = core_event_cpp_formatEventError_FUN_004a1210(local_278c);
                                return iVar4;
                              }
                            }
                            else {
                              iVar4 = _strnicmp
                                                (command_buffer,"fadeAmbientSound",0x10);
                              if ((iVar4 == 0) &&
                                 ((g_CharacterClassificationTable[(byte)(command_buffer[0x10] + 1)]
                                  & 0xe0) == 0)) {
                                local_158 = (byte *)(command_buffer + 0x10);
                                while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2)
                                       != 0) {
                                  local_158 = local_158 + 1;
                                }
                                local_f8 = -1;
                                sscanf
                                          ((char *)local_158,"(%f, %f )%n",&local_100,&local_fc);
                                if (local_f8 < 0) {
                                  _sprintf(g_EventErrorMessageBuffer,
                                             "Error parsing fadeAmbientSound parms");
                                  return 0;
                                }
                                local_158 = local_158 + local_f8;
                                if (local_15c != 0) {
                                  core_sound_cpp_CSound_setVolumeFade_FUN_0057dc00
                                            (g_CSound_PTR_006236b8,local_100,local_fc);
                                }
                              }
                              else {
                                iVar4 = _strnicmp
                                                  (command_buffer,"fadeSfx",7);
                                if ((iVar4 == 0) &&
                                   ((g_CharacterClassificationTable[(byte)(command_buffer[7] + 1)] &
                                    0xe0) == 0)) {
                                  local_158 = (byte *)(command_buffer + 7);
                                  while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2
                                         ) != 0) {
                                    local_158 = local_158 + 1;
                                  }
                                  local_ec = -1;
                                  sscanf
                                            ((char *)local_158,"(%[^,], %f, %f )%n",local_8ad + 1,
                                             &local_f4,&local_f0);
                                  if (local_ec < 0) {
                                    _sprintf(g_EventErrorMessageBuffer,
                                               "Error parsing fadeSfx parms");
                                    return 0;
                                  }
                                  local_158 = local_158 + local_ec;
                                  uVar16 = 0xffffffff;
                                  pcVar21 = local_8ad + 1;
                                  do {
                                    if (uVar16 == 0) break;
                                    uVar16 = uVar16 - 1;
                                    cVar3 = *pcVar21;
                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                  } while (cVar3 != '\0');
                                  SVar17 = ~uVar16 - 1;
                                  if (0 < (int)SVar17) {
                                    pcVar21 = local_8ad + ~uVar16;
                                    do {
                                      if ((g_CharacterClassificationTable[(byte)(pcVar21[-1] + 1)] &
                                          2) == 0) break;
                                      SVar17 = SVar17 - 1;
                                      pcVar21 = pcVar21 + -1;
                                    } while (0 < (int)SVar17);
                                  }
                                  (local_8ad + 1)[SVar17] = '\0';
                                  while ((g_CharacterClassificationTable[(byte)(local_8ad[1] + 1)] &
                                         2) != 0) {
                                    memmove
                                              (local_8ad + 1,local_8ad + 2,SVar17);
                                    SVar17 = SVar17 - 1;
                                  }
                                  if (local_15c != 0) {
                                    uVar16 = core_event_cpp_CEventList_getSfxHandle_FUN_004aa290
                                                       (this_ptr,local_8ad + 1);
                                    if (local_f0 <= 0.0) {
                                      sound_sndmain_cpp_setSfxVolume_FUN_00573950(uVar16,local_f4);
                                    }
                                    else {
                                      sound_sndmain_cpp_setSfxFade_FUN_00573ab0
                                                (uVar16,local_f4,local_f0,0);
                                    }
                                  }
                                }
                                else {
                                  iVar4 = _strnicmp
                                                    (command_buffer,"flagOn",6);
                                  if ((iVar4 == 0) &&
                                     ((g_CharacterClassificationTable[(byte)(command_buffer[6] + 1)]
                                      & 0xe0) == 0)) {
                                    local_158 = (byte *)(command_buffer + 6);
                                    while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] &
                                           2) != 0) {
                                      local_158 = local_158 + 1;
                                    }
                                    pcVar21 = core_event_cpp_extractParenArg_FUN_004a1630
                                                        ((char **)&local_158,local_1fc,0x20,1);
                                    if (pcVar21 != (char *)0x0) {
LAB_004a2140:
                                      pcVar20 = g_EventErrorMessageBuffer;
                                      do {
                                        cVar3 = *pcVar21;
                                        *pcVar20 = cVar3;
                                        if (cVar3 == '\0') {
                                          return 0;
                                        }
                                        cVar3 = pcVar21[1];
                                        pcVar21 = pcVar21 + 2;
                                        pcVar20[1] = cVar3;
                                        pcVar20 = pcVar20 + 2;
                                      } while (cVar3 != '\0');
                                      return 0;
                                    }
                                    if (local_15c != 0) {
                                      core_event_cpp_CEventList_addOrRemovePersistentEvent_FUN_004a9870
                                                (this_ptr,local_1fc,1);
                                    }
                                  }
                                  else {
                                    iVar4 = _strnicmp
                                                      (command_buffer,"flagOff",7);
                                    if ((iVar4 == 0) &&
                                       ((g_CharacterClassificationTable
                                         [(byte)(command_buffer[7] + 1)] & 0xe0) == 0)) {
                                      local_158 = (byte *)(command_buffer + 7);
                                      while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)]
                                             & 2) != 0) {
                                        local_158 = local_158 + 1;
                                      }
                                      pcVar21 = core_event_cpp_extractParenArg_FUN_004a1630
                                                          ((char **)&local_158,local_23c,0x20,1);
                                      if (pcVar21 != (char *)0x0) goto LAB_004a2140;
                                      if (local_15c != 0) {
                                        core_event_cpp_CEventList_addOrRemovePersistentEvent_FUN_004a9870
                                                  (this_ptr,local_23c,0);
                                      }
                                    }
                                    else {
                                      iVar4 = _strnicmp
                                                        (command_buffer,"gameFlagOn",10);
                                      if ((iVar4 == 0) &&
                                         ((g_CharacterClassificationTable
                                           [(byte)(command_buffer[10] + 1)] & 0xe0) == 0)) {
                                        local_158 = (byte *)(command_buffer + 10);
                                        while ((g_CharacterClassificationTable
                                                [(byte)(*local_158 + 1)] & 2) != 0) {
                                          local_158 = local_158 + 1;
                                        }
                                        pcVar21 = core_event_cpp_extractParenArg_FUN_004a1630
                                                            ((char **)&local_158,local_1dc,0x20,1);
                                        if (pcVar21 != (char *)0x0) goto LAB_004a2140;
                                        if (local_15c != 0) {
                                          core_event_cpp_CEventList_addOrRemoveGameFlag_FUN_004a9a60
                                                    (this_ptr,local_1dc,1);
                                        }
                                      }
                                      else {
                                        iVar4 = _strnicmp
                                                          (command_buffer,"gameFlagOff",0xb
                                                          );
                                        if ((iVar4 == 0) &&
                                           ((g_CharacterClassificationTable
                                             [(byte)(command_buffer[0xb] + 1)] & 0xe0) == 0)) {
                                          local_158 = (byte *)(command_buffer + 0xb);
                                          while ((g_CharacterClassificationTable
                                                  [(byte)(*local_158 + 1)] & 2) != 0) {
                                            local_158 = local_158 + 1;
                                          }
                                          pcVar21 = core_event_cpp_extractParenArg_FUN_004a1630
                                                              ((char **)&local_158,local_21c,0x20,1)
                                          ;
                                          if (pcVar21 != (char *)0x0) goto LAB_004a2140;
                                          if (local_15c != 0) {
                                            core_event_cpp_CEventList_addOrRemoveGameFlag_FUN_004a9a60
                                                      (this_ptr,local_21c,0);
                                          }
                                        }
                                        else {
                                          iVar4 = _strnicmp
                                                            (command_buffer,"hurtCharacter"
                                                             ,0xd);
                                          if ((iVar4 == 0) &&
                                             ((g_CharacterClassificationTable
                                               [(byte)(command_buffer[0xd] + 1)] & 0xe0) == 0)) {
                                            local_158 = (byte *)(command_buffer + 0xd);
                                            while ((g_CharacterClassificationTable
                                                    [(byte)(*local_158 + 1)] & 2) != 0) {
                                              local_158 = local_158 + 1;
                                            }
                                            local_e8 = -1;
                                            sscanf
                                                      ((char *)local_158," ( %[^,], %[^,],%f)%n",
                                                       local_1915 + 1,local_3fd + 1,&local_e4);
                                            if (local_e8 < 2) {
                                              iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                                ("Syntax error in killHero() parms"
                                                                );
                                              return iVar4;
                                            }
                                            uVar16 = 0xffffffff;
                                            pcVar21 = local_1915 + 1;
                                            do {
                                              if (uVar16 == 0) break;
                                              uVar16 = uVar16 - 1;
                                              cVar3 = *pcVar21;
                                              pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                            } while (cVar3 != '\0');
                                            SVar17 = ~uVar16 - 1;
                                            if (0 < (int)SVar17) {
                                              pcVar21 = local_1915 + ~uVar16;
                                              do {
                                                if ((g_CharacterClassificationTable
                                                     [(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
                                                SVar17 = SVar17 - 1;
                                                pcVar21 = pcVar21 + -1;
                                              } while (0 < (int)SVar17);
                                            }
                                            (local_1915 + 1)[SVar17] = '\0';
                                            while ((g_CharacterClassificationTable
                                                    [(byte)(local_1915[1] + 1)] & 2) != 0) {
                                              memmove
                                                        (local_1915 + 1,local_1915 + 2,SVar17);
                                              SVar17 = SVar17 - 1;
                                            }
                                            uVar16 = 0xffffffff;
                                            pcVar21 = local_3fd + 1;
                                            do {
                                              if (uVar16 == 0) break;
                                              uVar16 = uVar16 - 1;
                                              cVar3 = *pcVar21;
                                              pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                            } while (cVar3 != '\0');
                                            SVar17 = ~uVar16 - 1;
                                            if (0 < (int)SVar17) {
                                              pcVar21 = local_3fd + ~uVar16;
                                              do {
                                                if ((g_CharacterClassificationTable
                                                     [(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
                                                SVar17 = SVar17 - 1;
                                                pcVar21 = pcVar21 + -1;
                                              } while (0 < (int)SVar17);
                                            }
                                            (local_3fd + 1)[SVar17] = '\0';
                                            while ((g_CharacterClassificationTable
                                                    [(byte)(local_3fd[1] + 1)] & 2) != 0) {
                                              memmove
                                                        (local_3fd + 1,local_3fd + 2,SVar17);
                                              SVar17 = SVar17 - 1;
                                            }
                                            local_158 = local_158 + local_e8;
                                            while ((g_CharacterClassificationTable
                                                    [(byte)(*local_158 + 1)] & 2) != 0) {
                                              local_158 = local_158 + 1;
                                            }
                                            pCVar9 = (CCharacter *)
                                                     core_event_cpp_resolveActorByName_FUN_004a1370
                                                               (local_1915 + 1,
                                                                g_CCharacterClassInfo.name_hash,
                                                                g_CCharacterClassInfo.class_name);
                                            if (pCVar9 == (CCharacter *)0x0) {
                                              return 0;
                                            }
                                            if (pCVar9 == (CCharacter *)g_ActorNameSentinel) {
                                              local_15c = 0;
                                            }
                                            iVar4 = core_event_cpp_parseDamageType_FUN_004a18e0
                                                              (local_3fd + 1,&local_e0);
                                            if (iVar4 == 0) {
                                              iVar4 = core_event_cpp_formatEventError_FUN_004a1210
                                                                ("Unknown damage type \"%s\" in hurtCharacter command."
                                                                );
                                              return iVar4;
                                            }
                                            if (local_15c != 0) {
                                              (*(((pCVar9->base).vtable._uc)->_uc).applyDamage)
                                                        (pCVar9,local_e0,local_e4);
                                            }
                                          }
                                          else {
                                            iVar4 = _strnicmp
                                                              (command_buffer,"incCounter",
                                                               10);
                                            if ((iVar4 == 0) &&
                                               ((g_CharacterClassificationTable
                                                 [(byte)(command_buffer[10] + 1)] & 0xe0) == 0)) {
                                              local_158 = (byte *)(command_buffer + 10);
                                              while ((g_CharacterClassificationTable
                                                      [(byte)(*local_158 + 1)] & 2) != 0) {
                                                local_158 = local_158 + 1;
                                              }
                                              local_dc = -1;
                                              sscanf
                                                        ((char *)local_158,"( %[^ )] )%n",
                                                         local_d5d + 1);
                                              if (local_dc < 5) {
                                                _sprintf(g_EventErrorMessageBuffer,
                                                           "Error parsing incCounter arguments");
                                                return 0;
                                              }
                                              local_158 = local_158 + local_dc;
                                              uVar16 = 0xffffffff;
                                              pcVar21 = local_d5d + 1;
                                              do {
                                                if (uVar16 == 0) break;
                                                uVar16 = uVar16 - 1;
                                                cVar3 = *pcVar21;
                                                pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                              } while (cVar3 != '\0');
                                              SVar17 = ~uVar16 - 1;
                                              if (0 < (int)SVar17) {
                                                pcVar21 = local_d5d + ~uVar16;
                                                do {
                                                  if ((g_CharacterClassificationTable
                                                       [(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
                                                  SVar17 = SVar17 - 1;
                                                  pcVar21 = pcVar21 + -1;
                                                } while (0 < (int)SVar17);
                                              }
                                              (local_d5d + 1)[SVar17] = '\0';
                                              while ((g_CharacterClassificationTable
                                                      [(byte)(local_d5d[1] + 1)] & 2) != 0) {
                                                memmove
                                                          (local_d5d + 1,local_d5d + 2,SVar17);
                                                SVar17 = SVar17 - 1;
                                              }
                                              if (local_15c != 0) {
                                                iVar4 = 
                                                  core_event_cpp_CEventList_getCounterValue_FUN_004a9e80
                                                            (this_ptr,local_d5d + 1);
                                                core_event_cpp_CEventList_setCounter_FUN_004a9d70
                                                          (this_ptr,local_d5d + 1,iVar4 + 1);
                                              }
                                            }
                                            else {
                                              iVar4 = _strnicmp
                                                                (command_buffer,
                                                                 "decCounter",10);
                                              if ((iVar4 == 0) &&
                                                 ((g_CharacterClassificationTable
                                                   [(byte)(command_buffer[10] + 1)] & 0xe0) == 0)) {
                                                local_158 = (byte *)(command_buffer + 10);
                                                while ((g_CharacterClassificationTable
                                                        [(byte)(*local_158 + 1)] & 2) != 0) {
                                                  local_158 = local_158 + 1;
                                                }
                                                local_d8 = -1;
                                                sscanf
                                                          ((char *)local_158,"( %[^ )] )%n",
                                                           local_1c35 + 1);
                                                if (local_d8 < 5) {
                                                  _sprintf(g_EventErrorMessageBuffer,
                                                             "Error parsing decCounter arguments");
                                                  return 0;
                                                }
                                                local_158 = local_158 + local_d8;
                                                uVar16 = 0xffffffff;
                                                pcVar21 = local_1c35 + 1;
                                                do {
                                                  if (uVar16 == 0) break;
                                                  uVar16 = uVar16 - 1;
                                                  cVar3 = *pcVar21;
                                                  pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                } while (cVar3 != '\0');
                                                SVar17 = ~uVar16 - 1;
                                                if (0 < (int)SVar17) {
                                                  pcVar21 = local_1c35 + ~uVar16;
                                                  do {
                                                    if ((g_CharacterClassificationTable
                                                         [(byte)(pcVar21[-1] + 1)] & 2) == 0) break;
                                                    SVar17 = SVar17 - 1;
                                                    pcVar21 = pcVar21 + -1;
                                                  } while (0 < (int)SVar17);
                                                }
                                                (local_1c35 + 1)[SVar17] = '\0';
                                                while ((g_CharacterClassificationTable
                                                        [(byte)(local_1c35[1] + 1)] & 2) != 0) {
                                                  memmove
                                                            (local_1c35 + 1,local_1c35 + 2,SVar17);
                                                  SVar17 = SVar17 - 1;
                                                }
                                                if (local_15c != 0) {
                                                  iVar4 = 
                                                  core_event_cpp_CEventList_getCounterValue_FUN_004a9e80
                                                            (this_ptr,local_1c35 + 1);
                                                  core_event_cpp_CEventList_setCounter_FUN_004a9d70
                                                            (this_ptr,local_1c35 + 1,iVar4 + -1);
                                                }
                                              }
                                              else {
                                                iVar4 = _strnicmp
                                                                  (command_buffer,
                                                                   "killCharacter",0xd);
                                                if ((iVar4 == 0) &&
                                                   ((g_CharacterClassificationTable
                                                     [(byte)(command_buffer[0xd] + 1)] & 0xe0) == 0)
                                                   ) {
                                                  local_158 = (byte *)(command_buffer + 0xd);
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(*local_158 + 1)] & 2) != 0) {
                                                    local_158 = local_158 + 1;
                                                  }
                                                  local_d0 = &local_1a0;
                                                  local_cc = 0.0;
                                                  local_d4 = -1;
                                                  sscanf
                                                            ((char *)local_158," ( %[^,], %[^,], %f , %f , %f , %f)%n",
                                                             local_4c5 + 1,local_399 + 1,&local_1a0,
                                                             &local_1a0.y,&local_1a0.z,&local_cc);
                                                  local_cc = local_cc * 0.01745329f;
                                                  if (local_d4 < 0) {
                                                    local_cc = -1.0;
                                                    sscanf
                                                              ((char *)local_158," ( %[^,], %[^,], %f , %f , %f )%n",
                                                               local_4c5 + 1,local_399 + 1,
                                                               &local_1a0,&local_1a0.y,&local_1a0.z)
                                                    ;
                                                  }
                                                  if (local_d4 < 0) {
                                                    local_d0 = (CVector3f *)0x0;
                                                    sscanf
                                                              ((char *)local_158," ( %[^,], %[^)])%n",
                                                               local_4c5 + 1,local_399 + 1);
                                                  }
                                                  if (local_d4 < 0) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Syntax error in killCharacter() parms");
                                                  return iVar4;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_4c5 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_4c5 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_4c5 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_4c5[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_4c5 + 1,local_4c5 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_399 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_399 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_399 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_399[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_399 + 1,local_399 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  local_158 = local_158 + local_d4;
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(*local_158 + 1)] & 2) != 0) {
                                                    local_158 = local_158 + 1;
                                                  }
                                                  pCVar9 = (CCharacter *)
                                                                                                                      
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_4c5 + 1,
                                                             g_CCharacterClassInfo.name_hash,
                                                             g_CCharacterClassInfo.class_name);
                                                  if (pCVar9 == (CCharacter *)0x0) {
                                                    return 0;
                                                  }
                                                  if (pCVar9 == (CCharacter *)g_ActorNameSentinel) {
                                                    local_15c = 0;
                                                  }
                                                  iVar4 = core_event_cpp_parseDeathType_FUN_004a1750
                                                                    (local_399 + 1,&local_c8);
                                                  if (iVar4 == 0) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Unknown death type \"%s\" in killCharacter command.");
                                                  return iVar4;
                                                  }
                                                  if (local_15c != 0) {
                                                    (*(((pCVar9->base).vtable._uc)->_uc).kill)
                                                              (pCVar9,local_c8,local_d0,local_cc);
                                                  }
                                                }
                                                else {
                                                  iVar4 = _strnicmp
                                                                    (command_buffer,
                                                                     "killHero",8);
                                                  if ((iVar4 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(command_buffer[8] + 1)] & 0xe0) == 0)
                                                     ) {
                                                    local_158 = (byte *)(command_buffer + 8);
                                                    while ((g_CharacterClassificationTable
                                                            [(byte)(*local_158 + 1)] & 2) != 0) {
                                                      local_158 = local_158 + 1;
                                                    }
                                                    if (g_CNetGamePtr->connection_type !=
                                                        CONNECTION_NONE) {
                                                      iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Can't use killHero command in multi-player");
                                                  return iVar4;
                                                  }
                                                  local_c4 = -1;
                                                  sscanf
                                                            ((char *)local_158," ( %[^)])%n",
                                                             local_334);
                                                  if (local_c4 < 2) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Syntax error in killHero() parms");
                                                  return iVar4;
                                                  }
                                                  local_158 = local_158 + local_c4;
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(*local_158 + 1)] & 2) != 0) {
                                                    local_158 = local_158 + 1;
                                                  }
                                                  iVar4 = core_event_cpp_parseDeathType_FUN_004a1750
                                                                    (local_334,&local_c0);
                                                  if (iVar4 == 0) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Unknown death type \"%s\" in killHero command.");
                                                  return iVar4;
                                                  }
                                                  if ((local_15c != 0) &&
                                                     (pCVar15 = g_CHero_PTR_ARRAY_01d06aa4
                                                                [g_INT_01d06ab4],
                                                     pCVar15 != (CHero *)0x0)) {
                                                    (*(((pCVar15->base).base.vtable._uc)->_uc).kill)
                                                              (&pCVar15->base,local_c0,
                                                               (CVector3f *)0x0,-1.0);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "killSfx",7);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[7] + 1)] & 0xe0) ==
                                                        0)) {
                                                      local_158 = (byte *)(command_buffer + 7);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_bc = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,)]%n",
                                                                 local_19dd + 1);
                                                      if (local_bc < 3) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing killSfx parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_bc;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_19dd + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_19dd + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_19dd + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_19dd[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_19dd + 1,local_19dd + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  local_b8 = 0.0;
                                                  pbVar11 = local_158;
                                                  if (*local_158 == 0x2c) {
                                                    local_bc = -1;
                                                    sscanf
                                                              ((char *)local_158,",%f%n",
                                                               &local_b8);
                                                    if (local_bc < 3) {
                                                      _sprintf(g_EventErrorMessageBuffer,
                                                                 "Error parsing killSfx parms"
                                                                );
                                                      return 0;
                                                    }
                                                    pbVar11 = local_158 + local_bc;
                                                  }
                                                  do {
                                                    local_158 = pbVar11;
                                                    pbVar11 = local_158 + 1;
                                                  } while ((g_CharacterClassificationTable
                                                            [(byte)(*local_158 + 1)] & 2) != 0);
                                                  if (*local_158 != 0x29) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Can't find matching ) in killSfx command");
                                                    return 0;
                                                  }
                                                  local_158 = pbVar11;
                                                  if (local_15c != 0) {
                                                    uVar16 = 
                                                  core_event_cpp_CEventList_getSfxHandle_FUN_004aa290
                                                            (this_ptr,local_19dd + 1);
                                                  if (local_b8 <= 0.0) {
                                                    sound_sndmain_cpp_killSfx_FUN_00573a80(uVar16);
                                                                                                        
                                                  core_event_cpp_CEventList_updateSfxEntries_FUN_004aa400
                                                            (this_ptr);
                                                  }
                                                  else {
                                                    sound_sndmain_cpp_setSfxFade_FUN_00573ab0
                                                              (uVar16,0.0,local_b8,1);
                                                                                                        
                                                  core_event_cpp_CEventList_updateSfxEntries_FUN_004aa400
                                                            (this_ptr);
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "lightning",9);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[9] + 1)] & 0xe0) ==
                                                        0)) {
                                                      local_158 = (byte *)(command_buffer + 9);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_b4 = -1;
                                                      sscanf
                                                                ((char *)local_158,"( )%n");
                                                      if (local_b4 < 2) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing lightning command");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_b4;
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_weather_cpp_CWeather_createLightningStrike_FUN_005ae580
                                                            (g_CWeatherPtr,0.1,1);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "playSfx",7);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[7] + 1)] & 0xe0) ==
                                                        0)) {
                                                      local_158 = (byte *)(command_buffer + 7);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_b0 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,)]%n",
                                                                 local_7e5 + 1);
                                                      if (local_b0 < 3) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing playSfx parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_b0;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_7e5 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_7e5 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_7e5 + 1)[SVar17] = '\0';
                                                  while (pbVar11 = local_158,
                                                        (g_CharacterClassificationTable
                                                         [(byte)(local_7e5[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_7e5 + 1,local_7e5 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  puVar22 = &DAT_0061b568;
                                                  pcVar21 = local_a3d + 1;
                                                  for (iVar4 = 0x32; iVar4 != 0; iVar4 = iVar4 + -1)
                                                  {
                                                    *(uint *)pcVar21 = *puVar22;
                                                    puVar22 = puVar22 + (uint)bVar23 * -2 + 1;
                                                    pcVar21 = (char *)((int)pcVar21 +
                                                                      ((uint)bVar23 * -2 + 1) * 4);
                                                  }
                                                  pbVar1 = local_158;
                                                  if (*pbVar11 == 0x2c) {
                                                    local_b0 = -1;
                                                    sscanf
                                                              ((char *)local_158,",%[^)]%n",
                                                               local_a3d + 1);
                                                    if (local_b0 < 3) {
                                                      _sprintf(g_EventErrorMessageBuffer,
                                                                 "Error parsing playSfx parms"
                                                                );
                                                      return 0;
                                                    }
                                                    local_158 = local_158 + local_b0;
                                                    uVar16 = 0xffffffff;
                                                    pcVar21 = local_a3d + 1;
                                                    do {
                                                      if (uVar16 == 0) break;
                                                      uVar16 = uVar16 - 1;
                                                      cVar3 = *pcVar21;
                                                      pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                    } while (cVar3 != '\0');
                                                    SVar17 = ~uVar16 - 1;
                                                    if (0 < (int)SVar17) {
                                                      pcVar21 = local_a3d + ~uVar16;
                                                      do {
                                                        if ((g_CharacterClassificationTable
                                                             [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                        break;
                                                        SVar17 = SVar17 - 1;
                                                        pcVar21 = pcVar21 + -1;
                                                      } while (0 < (int)SVar17);
                                                    }
                                                    (local_a3d + 1)[SVar17] = 0;
                                                    while ((g_CharacterClassificationTable
                                                            [(byte)(local_a3d[1] + 1)] & 2) != 0) {
                                                      memmove
                                                                (local_a3d + 1,local_a3d + 2,SVar17)
                                                      ;
                                                      SVar17 = SVar17 - 1;
                                                    }
                                                    uVar16 = 0xffffffff;
                                                    pcVar21 = local_a3d + 1;
                                                    do {
                                                      if (uVar16 == 0) break;
                                                      uVar16 = uVar16 - 1;
                                                      cVar3 = *pcVar21;
                                                      pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                    } while (cVar3 != '\0');
                                                    pbVar1 = local_158;
                                                    if (0x13 < ~uVar16 - 1) {
                                                      _sprintf(g_EventErrorMessageBuffer,
                                                                 "handle name %s is too long, max %d chars"
                                                                 ,local_a3d + 1,0x13);
                                                      return 0;
                                                    }
                                                  }
                                                  do {
                                                    local_158 = pbVar1;
                                                    pbVar1 = local_158 + 1;
                                                  } while ((g_CharacterClassificationTable
                                                            [(byte)(*local_158 + 1)] & 2) != 0);
                                                  if (*local_158 != 0x29) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Can't find matching ) in playSfx command");
                                                    return 0;
                                                  }
                                                  local_158 = pbVar1;
                                                  if (local_15c != 0) {
                                                    iVar4 = _strnicmp
                                                                      (local_7e5 + 1,"cue",
                                                                       3);
                                                    if (iVar4 == 0) {
                                                      iVar4 = 
                                                  sound_sndmain_cpp_isSfxChannelEnabled_FUN_00573cd0
                                                            (1);
                                                  if (iVar4 != 0) {
                                                    sound_sndmain_cpp_pushSfxOptions_FUN_00572ac0();
                                                    sound_sndmain_cpp_setNextSfxChannel_FUN_00572980
                                                              (1);
                                                    uVar16 = 
                                                  core_sound_cpp_CSound_playSound_FUN_0057d880
                                                            (g_CSound_PTR_006236b8,this_ptr,
                                                             local_7e5 + 1);
                                                  sound_sndmain_cpp_popSfxOptions_FUN_00572b40();
                                                  if (local_a3d[1] != '\0') {
                                                                                                        
                                                  core_event_cpp_CEventList_setSfxHandle_FUN_004aa2d0
                                                            (this_ptr,local_a3d + 1,uVar16);
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    uVar16 = 
                                                  core_sound_cpp_CSound_playSound_FUN_0057d880
                                                            (g_CSound_PTR_006236b8,this_ptr,
                                                             local_7e5 + 1);
                                                  if (local_a3d[1] != '\0') {
                                                                                                        
                                                  core_event_cpp_CEventList_setSfxHandle_FUN_004aa2d0
                                                            (this_ptr,local_a3d + 1,uVar16);
                                                  }
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "resetGore",9);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[9] + 1)] & 0xe0) ==
                                                        0)) {
                                                      local_158 = (byte *)(command_buffer + 9);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_ac = -1;
                                                      sscanf
                                                                ((char *)local_158,"( )%n");
                                                      if (local_ac < 2) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing resetGore command");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_ac;
                                                  if (local_15c != 0) {
                                                    core_gore_cpp_CGore_reset_FUN_004e5c00
                                                              (g_CGorePtr);
                                                    core_fire_cpp_CFireEffect_init_FUN_004b4b30
                                                              (g_CFireEffectPtr);
                                                    local_a8 = g_CDemonMission_PTR_0061f650->
                                                               current_set_index;
                                                    for (iVar4 = 0;
                                                        this_ptr_00 = g_CDemonMission_PTR_0061f650,
                                                        iVar4 < g_CDemonMission_PTR_0061f650->
                                                                num_sets; iVar4 = iVar4 + 1) {
                                                      g_CDemonMission_PTR_0061f650->
                                                      current_set_index = iVar4;
                                                                                                            
                                                  core_mission_cpp_CDemonMission_buildSetActorList_FUN_0051b420
                                                            (this_ptr_00);
                                                  iVar5 = 0;
                                                  for (iVar8 = 0;
                                                      iVar8 < g_CDemonSetPtr->actor_count;
                                                      iVar8 = iVar8 + 1) {
                                                    pCVar6 = 
                                                  core_actor_cpp_castToClassHash_FUN_0040c600
                                                            (*(CDemonActor **)
                                                              ((int)g_CDemonSetPtr->actors + iVar5),
                                                             g_CBodyPartClassInfo.name_hash);
                                                  if ((pCVar6 != (CDemonActor *)0x0) &&
                                                     (pCVar6->lifecycle_state == ACTOR_CREATED)) {
                                                    pCVar6->lifecycle_state = ACTOR_DESTROYED;
                                                  }
                                                  iVar5 = iVar5 + 4;
                                                  }
                                                  }
                                                  g_CDemonMission_PTR_0061f650->current_set_index =
                                                       local_a8;
                                                  core_mission_cpp_CDemonMission_buildActiveSetActorList_FUN_0051b7b0
                                                            (this_ptr_00);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setActorBool",0xc);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xc] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0xc);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_a4 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,], %[^,], %[^)])%n",
                                                                 local_58d + 1,local_e25 + 1,
                                                                 local_139d + 1);
                                                      if (local_a4 < 3) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setActorBool parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_a4;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_58d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_58d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_58d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_58d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_58d + 1,local_58d + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_e25 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_e25 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_e25 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_e25[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_e25 + 1,local_e25 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_139d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_139d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_139d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_139d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_139d + 1,local_139d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  iVar5 = 0;
                                                  local_a0 = 0;
                                                  iVar4 = local_a0;
                                                  if (0 < g_INT_0061b564) {
                                                    iVar8 = 0;
                                                    do {
                                                      if (*(int *)((int)&DAT_0061b4d4 + iVar8) == 0)
                                                      {
                                                        iVar12 = _stricmp
                                                                           ("spectralFlag"
                                                                            + iVar8,local_e25 + 1);
                                                        iVar4 = (int)&DAT_0061b4d4 + iVar8;
                                                        if (iVar12 == 0) break;
                                                      }
                                                      iVar5 = iVar5 + 1;
                                                      iVar8 = iVar8 + 0x48;
                                                      iVar4 = local_a0;
                                                    } while (iVar5 < g_INT_0061b564);
                                                  }
                                                  local_a0 = iVar4;
                                                  if (local_a0 == 0) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "%s is not a valid boolean actor variable name");
                                                    return 0;
                                                  }
                                                  pCVar6 = 
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_58d + 1,
                                                             *(uint *)(local_a0 + 0x44),
                                                             (char *)(local_a0 + 0x22));
                                                  if (pCVar6 == (CDemonActor *)0x0) {
                                                    return 0;
                                                  }
                                                  if ((pCVar6 == g_ActorNameSentinel) ||
                                                     (local_15c == 0)) {
                                                    pcVar21 = 
                                                  core_event_cpp_CEventList_validateCondition_FUN_004a6c90
                                                            (this_ptr,local_139d + 1);
                                                  if (pcVar21 != (char *)0x0) {
                                                    return 0;
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                                                            (g_CEventListPtr,local_139d + 1);
                                                  *(int *)(pCVar6->actor_name +
                                                          *(int *)(local_a0 + 0x40)) = iVar4;
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setCameraAmbient",
                                                                       0x10);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0x10] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0x10);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_98 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,], %f)%n",
                                                                 local_b05 + 1,&local_9c);
                                                      if (local_98 < 3) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setCameraAmbient parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_98;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_b05 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_b05 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_b05 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_b05[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_b05 + 1,local_b05 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  iVar4 = 
                                                  core_set_cpp_CDemonSet_findCameraByName_FUN_0054fba0
                                                            (g_CDemonSetPtr,local_b05 + 1);
                                                  if (iVar4 < 0) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Camera \"%s\" does not exist.");
                                                    return 0;
                                                  }
                                                  if ((local_9c < 0.0) ||
                                                     (0x42c80000 < (int)local_9c)) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Ambient value %g is out of range (1..100)",
                                                               (double)local_9c);
                                                    return 0;
                                                  }
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_set_cpp_CDemonSet_setCameraAmbientValue_FUN_005558f0
                                                            (g_CDemonSetPtr,iVar4,
                                                             local_9c * (float)0.01);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setCounter",10);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[10] + 1)] & 0xe0) ==
                                                        0)) {
                                                      local_158 = (byte *)(command_buffer + 10);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_94 = -1;
                                                      sscanf
                                                                ((char *)local_158,"( %[^,)]%n",
                                                                 local_107d + 1);
                                                      if (local_94 < 5) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setCounter arguments");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_94;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_107d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_107d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_107d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_107d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_107d + 1,local_107d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  local_8c = 0;
                                                  if (*local_158 == 0x2c) {
                                                    local_94 = -1;
                                                    sscanf
                                                              ((char *)local_158,",%d%n",
                                                               &local_8c);
                                                    if (local_94 < 1) {
                                                      _sprintf(g_EventErrorMessageBuffer,
                                                                 "Error parsing setCounter value argument"
                                                                );
                                                      return 0;
                                                    }
                                                    local_158 = local_158 + local_94;
                                                    while ((g_CharacterClassificationTable
                                                            [(byte)(*local_158 + 1)] & 2) != 0) {
                                                      local_158 = local_158 + 1;
                                                    }
                                                  }
                                                  if (*local_158 != 0x29) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Error parsing setCounter arguments");
                                                    return 0;
                                                  }
                                                  local_158 = local_158 + 1;
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_event_cpp_CEventList_setCounter_FUN_004a9d70
                                                            (this_ptr,local_107d + 1,local_8c);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setDoorState",0xc);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xc] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0xc);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_88 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,], %[^)])%n",
                                                                 local_120d + 1,local_1145 + 1);
                                                      if (local_88 < 5) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setDoorState command parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_88;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_120d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_120d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_120d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_120d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_120d + 1,local_120d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_1145 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_1145 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_1145 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_1145[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_1145 + 1,local_1145 + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  this_ptr_01 = (CDoor *)
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_120d + 1,
                                                             g_CDoorClassInfo.name_hash,
                                                             g_CDoorClassInfo.class_name);
                                                  if (this_ptr_01 == (CDoor *)0x0) {
                                                    return 0;
                                                  }
                                                  if (this_ptr_01 == (CDoor *)g_ActorNameSentinel) {
                                                    local_15c = (uint)this_ptr_01 ^
                                                                (uint)g_ActorNameSentinel;
                                                  }
                                                  iVar4 = _stricmp
                                                                    (local_1145 + 1,"open")
                                                  ;
                                                  if (iVar4 == 0) {
                                                    state = DOOR_STATE_OPEN;
                                                  }
                                                  else {
                                                    iVar4 = _stricmp
                                                                      (local_1145 + 1,
                                                                       "closed");
                                                    state = DOOR_STATE_CLOSED;
                                                    if (iVar4 != 0) {
                                                      iVar4 = _stricmp
                                                                        (local_1145 + 1,
                                                                         "opening");
                                                      if (iVar4 == 0) {
                                                        state = DOOR_STATE_OPENING;
                                                      }
                                                      else {
                                                        iVar4 = _stricmp
                                                                          (local_1145 + 1,
                                                                           "closing");
                                                        if (iVar4 != 0) {
                                                          _sprintf(g_EventErrorMessageBuffer,
                                                                     "Invalid door state '%s'"
                                                                    );
                                                          return 0;
                                                        }
                                                        state = DOOR_STATE_CLOSING;
                                                      }
                                                    }
                                                  }
                                                  if (local_15c != 0) {
                                                    core_door_cpp_CDoor_setState_FUN_004774f0
                                                              (this_ptr_01,state);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setGroupAmbient",
                                                                       0xf);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xf] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0xf);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_7c = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%d, %f)%n",
                                                                 &local_84,&local_80);
                                                      if (local_7c < 3) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setGroupAmbient parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_7c;
                                                  if ((local_80 < 0.0) ||
                                                     (0x42c80000 < (int)local_80)) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Ambient value %g is out of range (1..100)",
                                                               (double)local_80);
                                                    return 0;
                                                  }
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_set_cpp_CDemonSet_setCameraAmbientValueByGroup_FUN_00555970
                                                            (g_CDemonSetPtr,local_84,
                                                             local_80 * (float)0.01);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                                                                                              
                                                  "setLightFilterFrame",0x13);
                                                  if ((iVar4 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(command_buffer[0x13] + 1)] & 0xe0) ==
                                                      0)) {
                                                    local_158 = (byte *)(command_buffer + 0x13);
                                                    while ((g_CharacterClassificationTable
                                                            [(byte)(*local_158 + 1)] & 2) != 0) {
                                                      local_158 = local_158 + 1;
                                                    }
                                                    local_78 = -1;
                                                    sscanf
                                                              ((char *)local_158,"( %[^ ,] , %d )%n",
                                                               local_71c,&local_74);
                                                    if (local_78 < 0) {
                                                      iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Error parsing setLightFilterFrame parms");
                                                  return iVar4;
                                                  }
                                                  local_158 = local_158 + local_78;
                                                  core_set_cpp_CDemonSet_addLightFilter_FUN_00555a20
                                                            (g_CDemonSetPtr,local_71c,&local_70,
                                                             &local_6c);
                                                  if (local_70 == (C3DSLight *)0x0) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("SpotLight %s doesn't exist.");
                                                  return iVar4;
                                                  }
                                                  if ((local_74 < 0) ||
                                                     (local_70->filter_count <= local_74)) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Invalid filter frame, %s has %d filters",
                                                             local_71c,local_70->filter_count);
                                                  return iVar4;
                                                  }
                                                  if (local_15c != 0) {
                                                    if (local_6c == (CDemonLight *)0x0) {
                                                      g_CurrentFilename = "..\\core\\event.cpp";
                                                      g_CurrentLineNumber = 1882;
                                                      core_main_c_displayErrorAndQuit_FUN_005030e0
                                                                ("Can't find CDemonLight for light %s in setLightFilterFrame meta-command"
                                                                );
                                                    }
                                                                                                        
                                                  core_setutil_cpp_C3DSLight_setFilterFrame_FUN_0055d3f0
                                                            (local_70,local_74,local_6c);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setLeverState",0xd)
                                                    ;
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xd] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0xd);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_68 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,], %[^)])%n",
                                                                 local_1b6d + 1,local_12d5 + 1);
                                                      if (local_68 < 5) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setLeverState command parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_68;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_1b6d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_1b6d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_1b6d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_1b6d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_1b6d + 1,local_1b6d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_12d5 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_12d5 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_12d5 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_12d5[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_12d5 + 1,local_12d5 + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  this_ptr_02 = (CLever *)
                                                                                                                                
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_1b6d + 1,
                                                             g_CLeverClassInfo.name_hash,
                                                             g_CLeverClassInfo.class_name);
                                                  if (this_ptr_02 == (CLever *)0x0) {
                                                    return 0;
                                                  }
                                                  if ((this_ptr_02 == (CLever *)g_ActorNameSentinel)
                                                     || (local_15c == 0)) {
                                                    pcVar21 = 
                                                  core_event_cpp_CEventList_validateCondition_FUN_004a6c90
                                                            (this_ptr,local_12d5 + 1);
                                                  if (pcVar21 != (char *)0x0) {
                                                    return 0;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = 1;
                                                    iVar4 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                                                            (g_CEventListPtr,local_12d5 + 1);
                                                  if (iVar4 == 0) {
                                                    uStack_160 = 0;
                                                  }
                                                  else {
                                                    uStack_160 = 0x3ff00000;
                                                  }
                                                  local_164 = 0;
                                                  core_lever_cpp_CLever_setState_FUN_004ff3f0
                                                            (this_ptr_02,
                                                             (float)(double)((ulonglong)uStack_160
                                                                            << 0x20),iVar5);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setModelState",0xd)
                                                    ;
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xd] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0xd);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_60 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,], %[^)])%n",
                                                                 local_655 + 1,local_975 + 1);
                                                      if (local_60 < 5) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setModelState command parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_60;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_655 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_655 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_655 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_655[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_655 + 1,local_655 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_975 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_975 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_975 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_975[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_975 + 1,local_975 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  pCVar6 = 
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_655 + 1,
                                                             g_CCharacterClassInfo.name_hash,
                                                             g_CCharacterClassInfo.class_name);
                                                  if (pCVar6 == (CDemonActor *)0x0) {
                                                    return 0;
                                                  }
                                                  if (pCVar6 != g_ActorNameSentinel) {
                                                    pcVar21 = local_975 + 1;
                                                    iVar4 = 0;
                                                    pCVar13 = 
                                                  core_motion_cpp_CMotionController_getMotionList_FUN_00524a00
                                                            ((CMotionController *)(pCVar6 + 1));
                                                  iVar4 = 
                                                  core_motion_cpp_CMotionList_findStateIndex_FUN_00524150
                                                            (pCVar13,pcVar21,iVar4);
                                                  if (iVar4 < 0) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Model %s does not have state %s",
                                                               &pCVar6[0x1b].runtime_state,
                                                               local_975 + 1);
                                                    return 0;
                                                  }
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                                                            ((CMotionController *)(pCVar6 + 1),iVar4
                                                             ,1);
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setSunlight",0xb);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xb] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0xb);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_58 = -1;
                                                      sscanf
                                                                ((char *)local_158,
                                                                 "(%f , %f , %f , %f )%n",&local_188,
                                                                 &local_184,&local_180,&local_5c);
                                                      if (local_58 < 5) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setSunlight command parms");
                                                  return 0;
                                                  }
                                                  local_54 = SQRT(local_180 * local_180 +
                                                                  local_188 * local_188 +
                                                                  local_184 * local_184);
                                                  local_158 = local_158 + local_58;
                                                  if (local_54 <= 0.0) {
                                                    local_184 = 0.0;
                                                    local_188 = 0.0;
                                                    local_180 = 0.0;
                                                  }
                                                  else {
                                                    fVar7 = 1.0 / local_54;
                                                    local_188 = local_188 * fVar7;
                                                    local_184 = local_184 * fVar7;
                                                    local_180 = local_180 * fVar7;
                                                  }
                                                  if (local_15c != 0) {
                                                    core_set_cpp_CDemonSet_setSunlight_FUN_00555930
                                                              (g_CDemonSetPtr,local_188,local_184,
                                                               local_180,local_5c);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setTimer",8);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[8] + 1)] & 0xe0) ==
                                                        0)) {
                                                      local_158 = (byte *)(command_buffer + 8);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_48 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,], %f)%n",
                                                                 local_16bd + 1,&local_4c);
                                                      if (local_48 < 3) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setTimer command parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_48;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_16bd + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_16bd + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_16bd + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_16bd[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_16bd + 1,local_16bd + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_16bd + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  if (0x1f < ~uVar16 - 1) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Timer name \"%s\" is too long, (max %d chars)",
                                                               local_16bd + 1,0x1f);
                                                    return 0;
                                                  }
                                                  if (local_4c < 0.0) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Invalid timer duration");
                                                    return 0;
                                                  }
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_event_cpp_CEventList_setTimerEvent_FUN_004a9bf0
                                                            (this_ptr,local_16bd + 1,local_4c);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "setWeather",10);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[10] + 1)] & 0xe0) ==
                                                        0)) {
                                                      local_158 = (byte *)(command_buffer + 10);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_40 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^)])%n",
                                                                 local_184d + 1);
                                                      if (local_40 < 3) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing setWeather command parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_40;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_184d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_184d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_184d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_184d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_184d + 1,local_184d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  iVar4 = _stricmp
                                                                    (local_184d + 1,"none")
                                                  ;
                                                  type = WEATHER_TYPE_NONE;
                                                  if (iVar4 != 0) {
                                                    iVar4 = _stricmp
                                                                      (local_184d + 1,
                                                                       "rain");
                                                    if (iVar4 == 0) {
                                                      type = WEATHER_TYPE_RAIN;
                                                    }
                                                    else {
                                                      iVar4 = _stricmp
                                                                        (local_184d + 1,
                                                                         "snow");
                                                      if (iVar4 != 0) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                   "Invalid weather type: %s"
                                                                  );
                                                        return 0;
                                                      }
                                                      type = WEATHER_TYPE_SNOW;
                                                    }
                                                  }
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_weather_cpp_CWeather_setWeatherType_FUN_005aefc0
                                                            (g_CWeatherPtr,type);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "shakeScreen",0xb);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xb] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0xb);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_2c = -1;
                                                      sscanf
                                                                ((char *)local_158,
                                                                 "( %f, %f, %f, %f )%n",&local_3c,
                                                                 &local_38,&local_34,&local_30);
                                                      if (local_2c < 5) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing shakeScreen command parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_2c;
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_set_cpp_CDemonSet_initCameraShake_FUN_00555ab0
                                                            (g_CDemonSetPtr,local_3c,local_38,
                                                             local_34,local_30);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "slamModelToMotion",
                                                                       0x11);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0x11] + 1)] & 0xe0)
                                                        == 0)) {
                                                      local_158 = (byte *)(command_buffer + 0x11);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*local_158 + 1)] & 2) != 0) {
                                                        local_158 = local_158 + 1;
                                                      }
                                                      local_28 = -1;
                                                      sscanf
                                                                ((char *)local_158,"(%[^,], %[^)])%n",
                                                                 local_1e8d + 1,local_1aa5 + 1);
                                                      if (local_28 < 5) {
                                                        _sprintf(g_EventErrorMessageBuffer,
                                                                                                                                      
                                                  "Error parsing slamModelToMotion command parms");
                                                  return 0;
                                                  }
                                                  local_158 = local_158 + local_28;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_1e8d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_1e8d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_1e8d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_1e8d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_1e8d + 1,local_1e8d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_1aa5 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_1aa5 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_1aa5 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_1aa5[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_1aa5 + 1,local_1aa5 + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  pCVar6 = 
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_1e8d + 1,
                                                             g_CCharacterClassInfo.name_hash,
                                                             g_CCharacterClassInfo.class_name);
                                                  if (pCVar6 == (CDemonActor *)0x0) {
                                                    return 0;
                                                  }
                                                  if (pCVar6 != g_ActorNameSentinel) {
                                                    pcVar21 = local_1aa5 + 1;
                                                    iVar4 = 0;
                                                    pCVar10 = pCVar6 + 1;
                                                    pCVar13 = 
                                                  core_motion_cpp_CMotionController_getMotionList_FUN_00524a00
                                                            ((CMotionController *)pCVar10);
                                                  iVar4 = 
                                                  core_motion_cpp_CMotionList_findMotionIndex_FUN_005240c0
                                                            (pCVar13,pcVar21,iVar4);
                                                  if (iVar4 < 0) {
                                                    _sprintf(g_EventErrorMessageBuffer,
                                                               "Model %s does not have motion %s",
                                                               &pCVar6[0x1b].runtime_state,
                                                               local_1aa5 + 1);
                                                    return 0;
                                                  }
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_motion_cpp_CMotionController_jumpToMotion_FUN_00524b10
                                                            ((CMotionController *)pCVar10,iVar4,0.0)
                                                  ;
                                                  iVar4 = 1;
                                                  pSVar14 = 
                                                  core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                                                            ((CMotionController *)pCVar10);
                                                  core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                                                            ((CMotionController *)pCVar10,
                                                             pSVar14->state_index,iVar4);
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "switchCamera",0xc);
                                                    if ((iVar4 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[0xc] + 1)] & 0xe0)
                                                        == 0)) {
                                                      pbVar11 = (byte *)(command_buffer + 0xc);
                                                      while ((g_CharacterClassificationTable
                                                              [(byte)(*pbVar11 + 1)] & 2) != 0) {
                                                        pbVar11 = pbVar11 + 1;
                                                      }
                                                      local_24 = -1;
                                                      puVar22 = &DAT_0061b630;
                                                      pcVar21 = local_2d0;
                                                      for (iVar4 = 0x19; iVar4 != 0;
                                                          iVar4 = iVar4 + -1) {
                                                        *(uint *)pcVar21 = *puVar22;
                                                        puVar22 = puVar22 + (uint)bVar23 * -2 + 1;
                                                        pcVar21 = pcVar21 + ((uint)bVar23 * -2 + 1)
                                                                            * 4;
                                                      }
                                                      local_158 = pbVar11;
                                                      sscanf
                                                                ((char *)pbVar11," ( %[^ ,)]%n",
                                                                 local_2d0);
                                                      if (local_24 < 2) {
                                                        iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Syntax error in switchCamera() parms");
                                                  return iVar4;
                                                  }
                                                  local_158 = local_158 + local_24;
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(*local_158 + 1)] & 2) != 0) {
                                                    local_158 = local_158 + 1;
                                                  }
                                                  iVar4 = 
                                                  core_set_cpp_CDemonSet_findCameraByName_FUN_0054fba0
                                                            (g_CDemonSetPtr,local_2d0);
                                                  if (iVar4 < 0) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Camera \"%s\" doesn't exist");
                                                  return iVar4;
                                                  }
                                                  local_20 = 3.0;
                                                  if (*local_158 == 0x2c) {
                                                    local_24 = -1;
                                                    sscanf
                                                              ((char *)local_158,",%f%n",
                                                               &local_20);
                                                    if (local_24 < 2) {
                                                      iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Syntax error in switchCamera() parms");
                                                  return iVar4;
                                                  }
                                                  local_158 = local_158 + local_24;
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(*local_158 + 1)] & 2) != 0) {
                                                    local_158 = local_158 + 1;
                                                  }
                                                  }
                                                  if (*local_158 != 0x29) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Missing ')' in switchCamera() statement");
                                                  return iVar4;
                                                  }
                                                  local_158 = local_158 + 1;
                                                  if (local_15c != 0) {
                                                                                                        
                                                  core_setdir_cpp_CDemonSet_setPendingCamera_FUN_0055b1e0
                                                            (g_CDemonSetPtr,iVar4,local_20);
                                                  }
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                                                                                              
                                                  "turnToFieldNotesEntry",0x15);
                                                  if ((iVar4 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(command_buffer[0x15] + 1)] & 0xe0) ==
                                                      0)) {
                                                    local_158 = (byte *)(command_buffer + 0x15);
                                                    while ((g_CharacterClassificationTable
                                                            [(byte)(*local_158 + 1)] & 2) != 0) {
                                                      local_158 = local_158 + 1;
                                                    }
                                                    local_1c = -1;
                                                    sscanf
                                                              ((char *)local_158,"(%[^)])%n",
                                                               local_218d + 1);
                                                    if (local_1c < 3) {
                                                      iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Error parsing turnToFieldNotesEntry command");
                                                  return iVar4;
                                                  }
                                                  local_158 = local_158 + local_1c;
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_218d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_218d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_218d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_218d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_218d + 1,local_218d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  if (g_EventDryRun != 0) {
                                                    iVar4 = 
                                                  core_fldnotes_cpp_CFieldNotes_getEntryKind_FUN_004bde20
                                                            (g_CFieldNotesPtr,local_218d + 1);
                                                  switch(iVar4) {
                                                  case 0:
                                                  case 1:
                                                  case 2:
                                                  case 3:
                                                  case 4:
                                                  case 5:
                                                  case 6:
                                                    goto switchD_004a2582_caseD_2;
                                                  default:
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Field notes entry '%s' not found");
                                                  return iVar4;
                                                  }
                                                  }
                                                  core_fldnotes_cpp_CFieldNotes_turnToEntry_FUN_004bde80
                                                            (g_CFieldNotesPtr,local_218d + 1);
                                                  }
                                                  else {
                                                    iVar4 = _strnicmp
                                                                      (command_buffer,
                                                                       "warpTo",6);
                                                    if ((iVar4 != 0) ||
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(command_buffer[6] + 1)] & 0xe0) !=
                                                        0)) {
                                                      iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Unknown meta-function starting at %s");
                                                  return iVar4;
                                                  }
                                                  local_158 = (byte *)(command_buffer + 6);
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(*local_158 + 1)] & 2) != 0) {
                                                    local_158 = local_158 + 1;
                                                  }
                                                  local_18 = -1;
                                                  sscanf
                                                            ((char *)local_158,"(%[^,], %[^)])%n",
                                                             local_152d + 1,local_c95 + 1);
                                                  if (local_18 < 5) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Error parsing warpTo command parms");
                                                  return iVar4;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_152d + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_152d + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_152d + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_152d[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_152d + 1,local_152d + 2,SVar17)
                                                    ;
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_c95 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  SVar17 = ~uVar16 - 1;
                                                  if (0 < (int)SVar17) {
                                                    pcVar21 = local_c95 + ~uVar16;
                                                    do {
                                                      if ((g_CharacterClassificationTable
                                                           [(byte)(pcVar21[-1] + 1)] & 2) == 0)
                                                      break;
                                                      SVar17 = SVar17 - 1;
                                                      pcVar21 = pcVar21 + -1;
                                                    } while (0 < (int)SVar17);
                                                  }
                                                  (local_c95 + 1)[SVar17] = '\0';
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(local_c95[1] + 1)] & 2) != 0) {
                                                    memmove
                                                              (local_c95 + 1,local_c95 + 2,SVar17);
                                                    SVar17 = SVar17 - 1;
                                                  }
                                                  local_158 = local_158 + local_18;
                                                  while ((g_CharacterClassificationTable
                                                          [(byte)(*local_158 + 1)] & 2) != 0) {
                                                    local_158 = local_158 + 1;
                                                  }
                                                  pCVar15 = (CHero *)
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_152d + 1,
                                                             g_CDemonActorClassInfo.name_hash,
                                                             g_CDemonActorClassInfo.class_name);
                                                  if (pCVar15 == (CHero *)0x0) {
                                                    return 0;
                                                  }
                                                  if (pCVar15 == (CHero *)g_ActorNameSentinel) {
                                                    local_15c = 0;
                                                  }
                                                  else if (local_15c != 0) {
                                                    local_1bc.area_id =
                                                         (pCVar15->base).base.location.area_id;
                                                  }
                                                  local_18 = -1;
                                                  sscanf
                                                            (local_c95 + 1,"%f,%f,%f,%f,%f,%f%n",
                                                             &local_1bc,&local_1bc.position.y,
                                                             &local_1bc.position.z,&local_1ac,
                                                             &local_1ac.z,&local_1ac.y);
                                                  if (local_18 < 0) {
                                                    if ((local_15c != 0) &&
                                                       (pUVar2 = &(pCVar15->base).base.orient,
                                                       &local_1ac != (CVector3f *)pUVar2)) {
                                                      local_1ac.x = (pUVar2->vec).x;
                                                      local_1ac.y = (pCVar15->base).base.orient.vec.
                                                                    y;
                                                      local_1ac.z = (pCVar15->base).base.orient.vec.
                                                                    z;
                                                    }
                                                    sscanf
                                                              (local_c95 + 1,"%f,%f,%f,%f%n",
                                                               &local_1bc,&local_1bc.position.y,
                                                               &local_1bc.position.z,&local_1ac.y);
                                                  }
                                                  if (local_18 < 0) {
                                                    if ((local_15c != 0) &&
                                                       (pUVar2 = &(pCVar15->base).base.orient,
                                                       &local_1ac != (CVector3f *)pUVar2)) {
                                                      local_1ac.x = (pUVar2->vec).x;
                                                      local_1ac.y = (pCVar15->base).base.orient.vec.
                                                                    y;
                                                      local_1ac.z = (pCVar15->base).base.orient.vec.
                                                                    z;
                                                    }
                                                    sscanf
                                                              (local_c95 + 1,"%f,%f,%f%n",
                                                               &local_1bc,&local_1bc.position.y,
                                                               &local_1bc.position.z);
                                                  }
                                                  if (local_18 < 0) {
                                                    pCVar6 = 
                                                  core_event_cpp_resolveActorByName_FUN_004a1370
                                                            (local_c95 + 1,
                                                             g_CDemonActorClassInfo.name_hash,
                                                             g_CDemonActorClassInfo.class_name);
                                                  if (pCVar6 == (CDemonActor *)0x0) {
                                                    return 0;
                                                  }
                                                  if (pCVar6 == g_ActorNameSentinel) {
                                                    local_15c = 0;
                                                  }
                                                  else {
                                                    local_1bc.position.x =
                                                         (pCVar6->location).position.x;
                                                    local_1bc.position.y =
                                                         (pCVar6->location).position.y;
                                                    local_1bc.position.z =
                                                         (pCVar6->location).position.z;
                                                    local_1bc.area_id = (pCVar6->location).area_id;
                                                    if (&local_1ac != (CVector3f *)&pCVar6->orient)
                                                    {
                                                      local_1ac.x = (pCVar6->orient).vec.x;
                                                      local_1ac.y = (pCVar6->orient).vec.y;
                                                      local_1ac.z = (pCVar6->orient).vec.z;
                                                    }
                                                  }
                                                  uVar16 = 0xffffffff;
                                                  pcVar21 = local_c95 + 1;
                                                  do {
                                                    if (uVar16 == 0) break;
                                                    uVar16 = uVar16 - 1;
                                                    cVar3 = *pcVar21;
                                                    pcVar21 = pcVar21 + (uint)bVar23 * -2 + 1;
                                                  } while (cVar3 != '\0');
                                                  local_18 = ~uVar16 - 1;
                                                  }
                                                  if ((local_18 < 0) ||
                                                     (local_c95[local_18 + 1] != '\0')) {
                                                    iVar4 = 
                                                  core_event_cpp_formatEventError_FUN_004a1210
                                                            ("Error parsing warpTo command parms");
                                                  return iVar4;
                                                  }
                                                  if (local_15c != 0) {
                                                    if (local_1bc.area_id !=
                                                        (pCVar15->base).base.location.area_id) {
                                                      (*((pCVar15->base).base.vtable._ub)->setup)
                                                                ((CDemonActor *)pCVar15);
                                                    }
                                                    pCVar9 = (CCharacter *)
                                                                                                                          
                                                  core_actor_cpp_castToClassHash_FUN_0040c600
                                                            ((CDemonActor *)pCVar15,
                                                             g_CCharacterClassInfo.name_hash);
                                                  if (pCVar9 != (CCharacter *)0x0) {
                                                    (*(((pCVar9->base).vtable._uc)->_uc).
                                                      releaseFromGrab)(pCVar9);
                                                    (*(((pCVar9->base).vtable._uc)->_uc).
                                                      releaseVictim)(pCVar9);
                                                  }
                                                  (pCVar15->base).base.location.area_id =
                                                       local_1bc.area_id;
                                                  (*((pCVar15->base).base.vtable._ub)->
                                                    setPositionAndOrientation)
                                                            ((CDemonActor *)pCVar15,
                                                             &local_1bc.position,&local_1ac);
                                                  if (pCVar15 ==
                                                      g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]) {
                                                                                                        
                                                  core_mission_cpp_CDemonMission_setTeleportTarget_FUN_0051b700
                                                            (g_CDemonMission_PTR_0061f650,&local_1bc
                                                            );
                                                  }
                                                  if (pCVar15 == (CHero *)g_CScriptPtr->focus_actor)
                                                  {
                                                    g_CScriptPtr->focus_actor_changed = 1;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
switchD_004a2582_caseD_2:
    while ((g_CharacterClassificationTable[(byte)(*local_158 + 1)] & 2) != 0) {
      local_158 = local_158 + 1;
    }
    if (*local_158 != 0) {
      iVar4 = core_event_cpp_formatEventError_FUN_004a1210("Extra characters found");
      return iVar4;
    }
  }
  return 1;
}
