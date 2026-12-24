// Name: core_script.cpp_CScript_step_FUN_00522350
// Address: 00522350
// Address Range: [[00522350, 00529744]]
// Convention: __cdecl
// Signature: int __cdecl core_script_cpp_CScript_step_FUN_00522350(CScript *this_ptr,float *time_remaining)

#include "nocturne.h"

/* WARNING: Removing unreachable block (ram,0x005289a6) */
/* WARNING: Removing unreachable block (ram,0x005289b4) */
/* WARNING: Removing unreachable block (ram,0x005289c1) */
/* WARNING: Type propagation algorithm not settling */

int __cdecl core_script_cpp_CScript_step_FUN_00522350(CScript *this_ptr,float *time_remaining)

{
  char cVar1;
  SDialogEntry *pSVar2;
  CVector3f color;
  CGame *pCVar3;
  CDemonSet *pCVar4;
  int iVar5;
  CVector3f *initial_velocity;
  float z;
  float fVar6;
  CPlatform *pCVar7;
  CDoor *door_target;
  int *piVar8;
  CWeapon *actor_ptr;
  int iVar9;
  CMotionList *pCVar10;
  CBasicEnemy *pCVar11;
  CDemonActor *pCVar12;
  CHero *this_ptr_00;
  int iVar13;
  CEnemy *this_ptr_01;
  CCharacter *pCVar14;
  CDemonActor *pCVar15;
  uint uVar16;
  uint uVar17;
  char *pcVar18;
  char *pcVar19;
  char *pcVar20;
  byte bVar21;
  float y;
  float local_4dc0;
  float local_4dbc;
  float local_4db0;
  CIniFile local_4dac;
  CIniFile local_4ba8;
  char local_49a4 [500];
  char local_47b0 [500];
  char local_45bc [300];
  char local_4490 [300];
  char local_4364 [300];
  char local_4238 [260];
  char local_4134 [256];
  char local_4034 [256];
  char local_3f34 [256];
  char local_3e34 [200];
  char local_3d6c [200];
  char local_3ca4 [200];
  char local_3bdc [200];
  char local_3b14 [200];
  char local_3a4c [200];
  char local_3984 [200];
  char local_38bc [200];
  char local_37f4 [200];
  char local_372c [200];
  char local_3664 [200];
  char local_359c [200];
  char local_34d4 [200];
  char local_340c [200];
  char local_3344 [200];
  char local_327c [200];
  char local_31b4 [200];
  char local_30ec [200];
  char local_3024 [200];
  char local_2f5c [200];
  char local_2e94 [200];
  char local_2dcc [200];
  char local_2d04 [200];
  char local_2c3c [200];
  char local_2b74 [200];
  char local_2aac [200];
  char local_29e4 [200];
  char local_291c [200];
  char local_2854 [200];
  char local_278c [200];
  char local_26c4 [200];
  char local_25fc [200];
  char local_2534 [200];
  char local_246c [200];
  char local_23a4 [200];
  char local_22dc [200];
  char local_2214 [200];
  char local_214c [200];
  char local_2084 [200];
  char local_1fbc [200];
  char local_1ef4 [200];
  char local_1e2c [200];
  char local_1d64 [200];
  char local_1c9c [200];
  char local_1bd4 [200];
  char local_1b0c [200];
  char local_1a44 [200];
  char local_197c [200];
  char local_18b4 [200];
  char local_17ec [200];
  char local_1724 [200];
  char local_165c [198];
  char acStack_1596 [202];
  char local_14cc [200];
  char local_1404 [200];
  char local_133c [200];
  char local_1274 [28];
  float afStack_1258 [43];
  char local_11ac [200];
  int local_10e4 [30];
  char local_106c [100];
  char local_1008 [100];
  char local_fa4 [100];
  char local_f40 [100];
  char local_edc [100];
  char local_e78 [100];
  char local_e14 [100];
  char local_db0 [100];
  char local_d4c [100];
  char local_ce8 [100];
  char local_c84 [100];
  char local_c20 [100];
  char local_bbc [100];
  char local_b58 [100];
  char local_af4 [100];
  char local_a90 [100];
  char local_a2c [100];
  char local_9c8 [100];
  char local_964 [100];
  char local_900 [100];
  char local_89c [100];
  char local_838 [100];
  char local_7d4 [100];
  char local_770 [100];
  char local_70c [100];
  char local_6a8 [100];
  char local_644 [100];
  char local_5e0 [100];
  char local_57c [52];
  char local_548 [52];
  char local_514 [52];
  char local_4e0 [52];
  char local_4ac [52];
  char local_478 [52];
  char local_444 [52];
  char local_410 [52];
  char local_3dc [52];
  char local_3a8 [52];
  char local_374 [52];
  char local_340 [52];
  char local_30c [52];
  char local_2d8 [52];
  CMatrix3x3f local_2a4;
  CVector3f local_27c;
  CVector3f local_270;
  CVector3f local_264;
  float local_258;
  float local_254 [2];
  CVector3f local_24c;
  CVector3f local_240;
  CVector3f local_234;
  CVector3f local_228;
  CVector3f local_21c;
  int local_210;
  int local_20c;
  int local_208;
  int local_204;
  CDemonLight *local_200;
  int local_1fc;
  C3DSLight *local_1f8;
  int local_1f4;
  int local_1f0;
  char *local_1ec;
  char *local_1e8;
  int local_1e4;
  char *local_1e0;
  char *local_1dc;
  int local_1d8;
  int local_1d4;
  CCharacter *local_1d0;
  CBodyPart *local_1cc;
  char *local_1c8;
  int local_1c4;
  int local_1c0;
  int local_1bc;
  int local_1b8;
  int local_1b4;
  int local_1b0;
  CEnemy *local_1ac;
  int local_1a8;
  int local_1a4;
  int local_1a0;
  uint local_19c;
  int local_198;
  float local_194;
  int local_190;
  int local_18c;
  int local_188;
  int local_184;
  int local_180;
  int local_17c;
  CDemonActor *local_178;
  uint local_174;
  int local_170;
  int local_16c;
  int local_168;
  int local_164;
  int local_160;
  CWeapon *local_15c;
  float local_158;
  int local_154;
  uint local_150;
  int local_14c;
  int local_148;
  int local_144;
  int local_140;
  int local_13c;
  int local_138;
  int local_134;
  int local_130;
  int local_12c;
  int local_128;
  int local_124;
  int local_120;
  float local_11c;
  float local_118;
  float local_114;
  int local_110;
  int local_10c;
  char *local_108;
  float local_104;
  float local_100;
  float local_fc;
  int local_f8;
  int local_f4;
  float local_f0;
  float local_ec;
  float local_e8;
  float local_e4;
  float local_e0;
  float local_dc;
  int local_d8;
  int local_d4;
  int local_d0;
  int local_cc;
  int local_c8;
  float local_c4;
  float local_c0;
  float local_bc;
  uint local_b8;
  float local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  float local_a0;
  int local_9c;
  int local_98;
  int local_94;
  float local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  float local_74;
  int local_70;
  int local_6c;
  float local_68;
  int local_64;
  int local_60;
  int local_5c;
  float local_58;
  int local_54;
  uint local_50;
  int local_4c;
  CDemonActor *local_48;
  int local_44;
  int local_40;
  int local_3c;
  float local_38;
  int local_34;
  int local_30;
  float local_2c;
  float local_28;
  float local_24;
  int local_20;
  uint local_1c;
  char *local_18;
  float local_14;
  
  bVar21 = 0;
  if ((this_ptr->next_cmd < 0) || (this_ptr->parsed_line_count <= this_ptr->next_cmd)) {
    g_CurrentFilename = "..\\core\\script.cpp";
    g_CurrentLineNumber = 1150;
    core_main_c_displayErrorAndQuit_FUN_004e4500("CScript::step - Invalid instruction pointer!\n(This is an internal script processing error,\nand doesn't mean there's anything wrong with the\nscript file.)");
  }
  pcVar18 = "(no error message provided)";
  pcVar20 = g_CHAR_ARRAY_01e65100;
  do {
    cVar1 = *pcVar18;
    *pcVar20 = cVar1;
    if (cVar1 == '\0') break;
    cVar1 = pcVar18[1];
    pcVar18 = pcVar18 + 2;
    pcVar20[1] = cVar1;
    pcVar20 = pcVar20 + 2;
  } while (cVar1 != '\0');
  pcVar18 = this_ptr->parsed_lines[this_ptr->next_cmd].text;
  local_204 = this_ptr->parsed_lines[this_ptr->next_cmd].line_number;
  local_208 = this_ptr->next_cmd;
  local_210 = 1;
  this_ptr->next_cmd = local_208 + 1;
  cVar1 = *pcVar18;
  if ((cVar1 == '{') || (cVar1 == '}')) {
    local_1ec = &g_CHAR_005e3182;
  }
  else if (cVar1 == ':') {
    local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 1);
    if (g_ScriptEventsEnabled != 0) {
      cVar1 = *local_1ec;
      for (pcVar18 = local_1ec;
          (cVar1 != '\0' &&
          (((g_CharacterClassificationTable[(byte)(*pcVar18 + 1)] & 0xe0) != 0 || (*pcVar18 == '_'))
          )); pcVar18 = pcVar18 + 1) {
        cVar1 = pcVar18[1];
      }
      if (*pcVar18 != '\0') {
        pcVar18 = "Invalid label \"%s\" on line";
        goto LAB_005224bf;
      }
      iVar5 = core_script_cpp_CScript_findLabelIndex_FUN_005299b0(this_ptr,local_1ec);
      if (iVar5 < 0) {
        g_CurrentFilename = "..\\core\\script.cpp";
        g_CurrentLineNumber = 1200;
        core_main_c_displayErrorAndQuit_FUN_004e4500("Internal script error checking for duplicate label.");
      }
      if (iVar5 != local_208) {
        _sprintf(g_CHAR_ARRAY_01e65100,"Duplicate label %s on lines %d and %d");
        return -1;
      }
    }
    local_1ec = &g_CHAR_005e320b;
  }
  else {
    iVar5 = _strnicmp(pcVar18,"syntaxCheckOn",0xd);
    if ((iVar5 == 0) && ((g_CharacterClassificationTable[(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) {
      if (g_ScriptEventsEnabled != 0) {
        g_ScriptEventsEnabled = 1;
      }
      local_1ec = &g_CHAR_005e321a;
    }
    else {
      iVar5 = _strnicmp(pcVar18,"syntaxCheckOff",0xe);
      if ((iVar5 == 0) && ((g_CharacterClassificationTable[(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0))
      {
        if (g_ScriptEventsEnabled != 0) {
          g_ScriptEventsEnabled = 2;
        }
        local_1ec = &g_CHAR_005e322a;
      }
      else if (g_ScriptEventsEnabled != 2) {
        iVar5 = _strnicmp(pcVar18,"activateGadget",0xe);
        if ((((((((((iVar5 == 0) &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) ||
                  ((iVar5 = _strnicmp
                                      (pcVar18,"activatePuzzle",0xe), iVar5 == 0 &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)))) ||
                 ((iVar5 = _strnicmp
                                     (pcVar18,"addFieldNotesTask",0x11), iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[0x11] + 1)] & 0xe0) == 0)))) ||
                ((iVar5 = _strnicmp
                                    (pcVar18,"advanceLightFilter",0x12), iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0x12] + 1)] & 0xe0) == 0)))) ||
               ((((iVar5 = _strnicmp
                                     (pcVar18,"beginCarryItem",0xe), iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) ||
                 ((iVar5 = _strnicmp
                                     (pcVar18,"completeFieldNotesTask",0x16), iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[0x16] + 1)] & 0xe0) == 0)))) ||
                ((iVar5 = _strnicmp
                                    (pcVar18,"createExplosion",0xf), iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0xf] + 1)] & 0xe0) == 0)))))) ||
              ((iVar5 = _strnicmp(pcVar18,"deleteActor",0xb),
               iVar5 == 0 &&
               ((g_CharacterClassificationTable[(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)))) ||
             (((((iVar5 = _strnicmp(pcVar18,"displayBitmap",0xd),
                 iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) ||
                ((iVar5 = _strnicmp
                                    (pcVar18,"displayFieldNotes",0x11), iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0x11] + 1)] & 0xe0) == 0)))) ||
               ((((iVar5 = _strnicmp(pcVar18,"dropItem",8),
                  iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[8] + 1)] & 0xe0) == 0)) ||
                 ((iVar5 = _strnicmp(pcVar18,"hurtCharacter",0xd)
                  , iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)))) ||
                ((((iVar5 = _strnicmp(pcVar18,"incCounter",10),
                   iVar5 == 0 &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) ||
                  ((iVar5 = _strnicmp
                                      (pcVar18,"enableFieldNotesEntry",0x15), iVar5 == 0 &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[0x15] + 1)] & 0xe0) == 0)))) ||
                 ((iVar5 = _strnicmp
                                     (pcVar18,"enableFieldNotesAnnotation",0x1a), iVar5 == 0
                  && ((g_CharacterClassificationTable[(byte)(pcVar18[0x1a] + 1)] & 0xe0) == 0)))))))
               ) || ((iVar5 = _strnicmp(pcVar18,"fadeSfx",7),
                     iVar5 == 0 &&
                     ((g_CharacterClassificationTable[(byte)(pcVar18[7] + 1)] & 0xe0) == 0)))))) ||
            ((((((iVar5 = _strnicmp
                                    (pcVar18,"fadeAmbientSound",0x10), iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0x10] + 1)] & 0xe0) == 0)) ||
                ((iVar5 = _strnicmp(pcVar18,"flagOn",6),
                 iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[6] + 1)] & 0xe0) == 0)))) ||
               ((((iVar5 = _strnicmp(pcVar18,"flagOff",7),
                  iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) ||
                 (((iVar5 = _strnicmp(pcVar18,"gameFlagOn",10),
                   iVar5 == 0 &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) ||
                  ((((iVar5 = _strnicmp
                                        (pcVar18,"gameFlagOff",0xb), iVar5 == 0 &&
                     ((g_CharacterClassificationTable[(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)) ||
                    ((iVar5 = _strnicmp
                                        (pcVar18,"killCharacter",0xd), iVar5 == 0 &&
                     ((g_CharacterClassificationTable[(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)))) ||
                   ((iVar5 = _strnicmp(pcVar18,"killHero",8),
                    iVar5 == 0 &&
                    ((g_CharacterClassificationTable[(byte)(pcVar18[8] + 1)] & 0xe0) == 0)))))))) ||
                ((iVar5 = _strnicmp(pcVar18,"killSfx",7),
                 iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[7] + 1)] & 0xe0) == 0)))))) ||
              ((((((iVar5 = _strnicmp(pcVar18,"lightning",9),
                   iVar5 == 0 &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) ||
                  ((iVar5 = _strnicmp(pcVar18,"playSfx",7),
                   iVar5 == 0 &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[7] + 1)] & 0xe0) == 0)))) ||
                 ((iVar5 = _strnicmp(pcVar18,"resetGore",9),
                  iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[9] + 1)] & 0xe0) == 0)))) ||
                ((iVar5 = _strnicmp(pcVar18,"setActorBool",0xc),
                 iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)))) ||
               ((((iVar5 = _strnicmp
                                     (pcVar18,"setCameraAmbient",0x10), iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[0x10] + 1)] & 0xe0) == 0)) ||
                 ((iVar5 = _strnicmp(pcVar18,"setCounter",10),
                  iVar5 == 0 &&
                  ((g_CharacterClassificationTable[(byte)(pcVar18[10] + 1)] & 0xe0) == 0)))) ||
                ((iVar5 = _strnicmp(pcVar18,"setDoorState",0xc),
                 iVar5 == 0 &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)))))))) ||
             ((iVar5 = _strnicmp(pcVar18,"setGroupAmbient",0xf),
              iVar5 == 0 && ((g_CharacterClassificationTable[(byte)(pcVar18[0xf] + 1)] & 0xe0) == 0)
              ))))) ||
           ((((iVar5 = _strnicmp
                                 (pcVar18,"setLightFilterFrame",0x13), iVar5 == 0 &&
              ((g_CharacterClassificationTable[(byte)(pcVar18[0x13] + 1)] & 0xe0) == 0)) ||
             ((iVar5 = _strnicmp(pcVar18,"setLeverState",0xd),
              iVar5 == 0 && ((g_CharacterClassificationTable[(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)
              ))) || (((((iVar5 = _strnicmp
                                            (pcVar18,"setModelState",0xd), iVar5 == 0 &&
                         ((g_CharacterClassificationTable[(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0))
                        || ((iVar5 = _strnicmp
                                               (pcVar18,"setSunlight",0xb), iVar5 == 0 &&
                            ((g_CharacterClassificationTable[(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)
                            ))) ||
                       (((((iVar5 = _strnicmp
                                              (pcVar18,"setTimer",8), iVar5 == 0 &&
                           ((g_CharacterClassificationTable[(byte)(pcVar18[8] + 1)] & 0xe0) == 0))
                          || ((iVar5 = _strnicmp
                                                 (pcVar18,"setWeather",10), iVar5 == 0 &&
                              ((g_CharacterClassificationTable[(byte)(pcVar18[10] + 1)] & 0xe0) == 0
                              )))) ||
                         ((iVar5 = _strnicmp
                                             (pcVar18,"shakeScreen",0xb), iVar5 == 0 &&
                          ((g_CharacterClassificationTable[(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)))
                         ) || ((iVar5 = _strnicmp
                                                  (pcVar18,"slamModelToMotion",0x11),
                               iVar5 == 0 &&
                               ((g_CharacterClassificationTable[(byte)(pcVar18[0x11] + 1)] & 0xe0)
                                == 0)))))) ||
                      (((iVar5 = _strnicmp
                                           (pcVar18,"turnToFieldNotesEntry",0x15),
                        iVar5 == 0 &&
                        ((g_CharacterClassificationTable[(byte)(pcVar18[0x15] + 1)] & 0xe0) == 0))
                       || ((iVar5 = _strnicmp(pcVar18,"warpTo",6)
                           , iVar5 == 0 &&
                           ((g_CharacterClassificationTable[(byte)(pcVar18[6] + 1)] & 0xe0) == 0))))
                      )))))) {
          if (g_ScriptEventsEnabled == 0) {
            core_event_cpp_CEventList_executeCommands_FUN_004894f0(g_CEventListPtr,pcVar18);
          }
          else {
            pcVar18 = core_event_cpp_CEventList_validateCommands_FUN_0048e3e0
                                (g_CEventListPtr,pcVar18);
            if (pcVar18 != (char *)0x0) goto LAB_00523d13;
          }
          local_1ec = &g_CHAR_005e346e;
        }
        else {
          iVar5 = _strnicmp(pcVar18,"addItemToInventory",0x12);
          if ((iVar5 == 0) &&
             ((g_CharacterClassificationTable[(byte)(pcVar18[0x12] + 1)] & 0xe0) == 0)) {
            local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0x12);
            local_160 = -1;
            sscanf(local_1ec," ( %[^,], %[^)])%n");
            if (local_160 < 3) {
              _sprintf(g_CHAR_ARRAY_01e65100,"Error parsing addItemToInventory command parms");
              return -1;
            }
            local_1ec = local_1ec + local_160;
            core_script_cpp_trimString_FUN_00521110(local_291c);
            core_script_cpp_trimString_FUN_00521110(local_1e2c);
            pCVar15 = core_script_cpp_getActor_FUN_00521290
                                (local_291c,g_CHeroClassInfo.name_hash,&g_CHeroClassInfo);
            if ((pCVar15 == (CDemonActor *)0x0) ||
               (pCVar12 = core_script_cpp_getActor_FUN_00521290
                                    (local_1e2c,g_CDemonActorClassInfo.name_hash,
                                     &g_CDemonActorClassInfo), pCVar12 == (CDemonActor *)0x0))
            goto joined_r0x0052419d;
            if (g_ScriptEventsEnabled == 0) {
              core_inv_cpp_CInventory_addItem_FUN_004dadb0
                        ((CInventory *)&pCVar15[0xd6].process_disabled,pCVar12,0,0);
            }
          }
          else {
            iVar5 = _strnicmp(pcVar18,"addLightFilter",0xe);
            if ((iVar5 == 0) &&
               ((g_CharacterClassificationTable[(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
              local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0xe);
              local_64 = -1;
              sscanf(local_1ec,"( %[^,], %[^,], %f )%n");
              if (local_64 < 5) {
                _sprintf(g_CHAR_ARRAY_01e65100,"Error parsing addLightFilter command parms");
                return -1;
              }
              local_1ec = local_1ec + local_64;
              core_set_cpp_CDemonSet_addLightFilter_FUN_00534770
                        (g_CDemonSetPtr,local_e14,&local_1f8,&local_200);
              if (local_1f8 == (C3DSLight *)0x0) {
                _sprintf(g_CHAR_ARRAY_01e65100,"Light \"%s\" does not exist");
                return -1;
              }
              iVar5 = engine_dosio_cpp_getFileSize_FUN_00460aa0("art",local_770);
              if (iVar5 < 1) {
                _sprintf(g_CHAR_ARRAY_01e65100,"Can't open filter \"%s\"");
                return -1;
              }
              if (g_ScriptEventsEnabled == 0) {
                core_setutil_cpp_C3DSLight_addFilter_FUN_0053bbc0(local_1f8,local_770,local_158,0);
              }
            }
            else {
              iVar5 = _strnicmp(pcVar18,"allowEnemyAttack",0x10);
              if ((iVar5 == 0) &&
                 ((g_CharacterClassificationTable[(byte)(pcVar18[0x10] + 1)] & 0xe0) == 0)) {
                local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0x10);
                pcVar18 = core_script_cpp_parseConditionExpr_FUN_00521250(&local_1ec,local_70c);
                if (pcVar18 != (char *)0x0) {
LAB_00523d13:
                  pcVar20 = g_CHAR_ARRAY_01e65100;
                  do {
                    cVar1 = *pcVar18;
                    *pcVar20 = cVar1;
                    if (cVar1 == '\0') {
                      return -1;
                    }
                    cVar1 = pcVar18[1];
                    pcVar18 = pcVar18 + 2;
                    pcVar20[1] = cVar1;
                    pcVar20 = pcVar20 + 2;
                  } while (cVar1 != '\0');
                  return -1;
                }
                if (g_ScriptEventsEnabled == 0) {
                  iVar5 = core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                    (g_CEventListPtr,local_70c);
                  g_CGamePtr->allow_enemy_attack_flag = iVar5;
                }
              }
              else {
                iVar5 = _strnicmp
                                  (pcVar18,"allowHeroControls",0x11);
                if ((iVar5 == 0) &&
                   ((g_CharacterClassificationTable[(byte)(pcVar18[0x11] + 1)] & 0xe0) == 0)) {
                  local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0x11);
                  pcVar18 = core_script_cpp_parseConditionExpr_FUN_00521250(&local_1ec,local_edc);
                  if (pcVar18 != (char *)0x0) goto LAB_00523d13;
                  if (g_ScriptEventsEnabled == 0) {
                    iVar5 = core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                      (g_CEventListPtr,local_edc);
                    g_INT_01e65904 = (int)(iVar5 == 0);
                    g_CGamePtr->hero_controls_blocked = g_INT_01e65904;
                  }
                }
                else {
                  iVar5 = _strnicmp
                                    (pcVar18,"allowHeroDamage",0xf);
                  if ((iVar5 == 0) &&
                     ((g_CharacterClassificationTable[(byte)(pcVar18[0xf] + 1)] & 0xe0) == 0)) {
                    local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0xf);
                    pcVar18 = core_script_cpp_parseConditionExpr_FUN_00521250(&local_1ec,local_5e0);
                    if (pcVar18 != (char *)0x0) goto LAB_00523d13;
                    if (g_ScriptEventsEnabled == 0) {
                      iVar5 = core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                        (g_CEventListPtr,local_5e0);
                      g_CGamePtr->allow_damage_flag = iVar5;
                    }
                  }
                  else {
                    iVar5 = _strnicmp
                                      (pcVar18,"attachActorToPlatform",0x15);
                    if ((iVar5 == 0) &&
                       ((g_CharacterClassificationTable[(byte)(pcVar18[0x15] + 1)] & 0xe0) == 0)) {
                      local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0x15);
                      local_1fc = -1;
                      sscanf(local_1ec,"(%[^,], %[^)])%n");
                      if (local_1fc < 2) {
                        _sprintf(g_CHAR_ARRAY_01e65100,"Error parsing attachActorToPlatform command parms");
                        return -1;
                      }
                      local_1ec = local_1ec + local_1fc;
                      core_script_cpp_trimString_FUN_00521110(local_133c);
                      core_script_cpp_trimString_FUN_00521110(local_3664);
                      pCVar7 = (CPlatform *)
                               core_script_cpp_getActor_FUN_00521290
                                         (local_3664,g_CPlatformClassInfo.name_hash,
                                          &g_CPlatformClassInfo);
                      if ((pCVar7 == (CPlatform *)0x0) ||
                         (pCVar15 = core_script_cpp_getActor_FUN_00521290
                                              (local_133c,g_CDemonActorClassInfo.name_hash,
                                               &g_CDemonActorClassInfo),
                         pCVar15 == (CDemonActor *)0x0)) goto joined_r0x0052419d;
                      if (g_ScriptEventsEnabled == 0) {
                        core_platfrm_cpp_CPlatform_attachActor_FUN_00519a60(pCVar7,pCVar15);
                      }
                    }
                    else {
                      iVar5 = _strnicmp
                                        (pcVar18,"beginFadeIn",0xb);
                      if ((iVar5 == 0) &&
                         ((g_CharacterClassificationTable[(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)) {
                        local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0xb);
                        if (g_ScriptEventsEnabled == 0) {
                          core_game_cpp_CGame_beginFadeIn_FUN_004bb240(g_CGamePtr);
                        }
                      }
                      else {
                        iVar5 = _strnicmp
                                          (pcVar18,"beginFadeOut",0xc);
                        if ((iVar5 == 0) &&
                           ((g_CharacterClassificationTable[(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0))
                        {
                          local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 0xc);
                          if (g_ScriptEventsEnabled == 0) {
                            core_game_cpp_CGame_beginFadeOut_FUN_004bb280(g_CGamePtr);
                          }
                        }
                        else {
                          iVar5 = _strnicmp
                                            (pcVar18,"breakPoint",10);
                          if ((iVar5 == 0) &&
                             ((g_CharacterClassificationTable[(byte)(pcVar18[10] + 1)] & 0xe0) == 0)
                             ) {
                            local_1ec = core_script_cpp_skipWhitespace_FUN_00521180(pcVar18 + 10);
                            if (g_ScriptEventsEnabled == 0) {
                              _sprintf(local_c84,"Script breakpoint reached at line %d");
                              core_game_cpp_CGame_displayMessage_FUN_004b31a0
                                        (g_CGamePtr,local_c84,5.0);
                              this_ptr->script_state = 2;
                            }
                          }
                          else {
                            iVar5 = _strnicmp
                                              (pcVar18,"cancelCameraHold",0x10);
                            if ((iVar5 == 0) &&
                               ((g_CharacterClassificationTable[(byte)(pcVar18[0x10] + 1)] & 0xe0)
                                == 0)) {
                              local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                    (pcVar18 + 0x10);
                              if (g_ScriptEventsEnabled == 0) {
                                core_setdir_cpp_CDemonSet_clearCameraSwitchCooldown_FUN_00539840
                                          (g_CDemonSetPtr);
                              }
                            }
                            else {
                              iVar5 = _strnicmp
                                                (pcVar18,"cancelWalkTo",0xc);
                              if ((iVar5 == 0) &&
                                 ((g_CharacterClassificationTable[(byte)(pcVar18[0xc] + 1)] & 0xe0)
                                  == 0)) {
                                local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                      (pcVar18 + 0xc);
                                pcVar18 = core_script_cpp_parseArgument_FUN_005211a0
                                                    (&local_1ec,local_1a44,200);
                                if (pcVar18 != (char *)0x0) {
                                  pcVar20 = g_CHAR_ARRAY_01e65100;
                                  do {
                                    cVar1 = *pcVar18;
                                    *pcVar20 = cVar1;
                                    if (cVar1 == '\0') {
                                      return -1;
                                    }
                                    cVar1 = pcVar18[1];
                                    pcVar18 = pcVar18 + 2;
                                    pcVar20[1] = cVar1;
                                    pcVar20 = pcVar20 + 2;
                                  } while (cVar1 != '\0');
                                  return -1;
                                }
                                iVar5 = _stricmp
                                                  (local_1a44,"all");
                                if (iVar5 == 0) {
                                  if (g_ScriptEventsEnabled == 0) {
                                    iVar13 = 0;
                                    for (iVar5 = 0; iVar5 < g_CDemonSetPtr->actor_count;
                                        iVar5 = iVar5 + 1) {
                                      pCVar14 = (CCharacter *)
                                                core_actor_cpp_castToClassHash_FUN_0040c8f0
                                                          (*(CDemonActor **)
                                                            ((int)g_CDemonSetPtr->actors + iVar13),
                                                           g_CCharacterClassInfo.name_hash);
                                      if (pCVar14 != (CCharacter *)0x0) {
                                        (*(((pCVar14->base).vtable._uc)->_uc).setWalkTarget)
                                                  (pCVar14,(CDemonActor *)0x0,0.0,0.0);
                                      }
                                      iVar13 = iVar13 + 4;
                                    }
                                  }
                                }
                                else {
                                  pCVar14 = (CCharacter *)
                                            core_script_cpp_getActor_FUN_00521290
                                                      (local_1a44,g_CCharacterClassInfo.name_hash,
                                                       &g_CCharacterClassInfo);
                                  if (pCVar14 == (CCharacter *)0x0) goto joined_r0x0052419d;
                                  if (g_ScriptEventsEnabled == 0) {
                                    (*(((pCVar14->base).vtable._uc)->_uc).setWalkTarget)
                                              (pCVar14,(CDemonActor *)0x0,0.0,0.0);
                                  }
                                }
                              }
                              else {
                                iVar5 = _strnicmp
                                                  (pcVar18,"chainToMission",0xe);
                                if ((iVar5 == 0) &&
                                   ((g_CharacterClassificationTable[(byte)(pcVar18[0xe] + 1)] & 0xe0
                                    ) == 0)) {
                                  local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                        (pcVar18 + 0xe);
                                  pcVar18 = core_script_cpp_parseArgument_FUN_005211a0
                                                      (&local_1ec,local_3a4c,200);
                                  if (pcVar18 != (char *)0x0) {
LAB_00524455:
                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                    do {
                                      cVar1 = *pcVar18;
                                      *pcVar20 = cVar1;
                                      if (cVar1 == '\0') {
                                        return -1;
                                      }
                                      cVar1 = pcVar18[1];
                                      pcVar18 = pcVar18 + 2;
                                      pcVar20[1] = cVar1;
                                      pcVar20 = pcVar20 + 2;
                                    } while (cVar1 != '\0');
                                    return -1;
                                  }
                                  core_script_cpp_trimString_FUN_00521110(local_3a4c);
                                  iVar5 = g_ScriptEventsEnabled;
                                  if (g_ScriptEventsEnabled == 0) {
                                    core_mission_cpp_CDemonMission_setMissionName_FUN_004fccd0
                                              (g_CDemonMission_PTR_00618170,local_3a4c);
                                    this_ptr->mission_ended = 1;
                                    local_210 = iVar5;
                                  }
                                }
                                else {
                                  iVar5 = _strnicmp
                                                    (pcVar18,"changeSetFilename",0x11);
                                  if ((iVar5 == 0) &&
                                     ((g_CharacterClassificationTable[(byte)(pcVar18[0x11] + 1)] &
                                      0xe0) == 0)) {
                                    local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                          (pcVar18 + 0x11);
                                    local_1f0 = -1;
                                    sscanf(local_1ec,"(%d , %[^)])%n");
                                    if (local_1f0 < 2) {
                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                 "Error parsing changeSetFilename command parms");
                                      return -1;
                                    }
                                    local_1ec = local_1ec + local_1f0;
                                    core_script_cpp_trimString_FUN_00521110(local_4034);
                                    if ((local_1f4 < 0) ||
                                       (g_CDemonMission_PTR_00618170->num_sets <= local_1f4)) {
                                      _sprintf(g_CHAR_ARRAY_01e65100,"Invalid set index")
                                      ;
                                      return -1;
                                    }
                                    engine_dosio_cpp_splitPath_FUN_00461070
                                              (local_4034,(char *)0x0,(char *)0x0,(char *)0x0,
                                               local_4134);
                                    if (local_4134[0] == '\0') {
                                      pcVar20 = g_CHAR_ARRAY_005e36b1;
                                      iVar5 = -1;
                                      pcVar18 = local_4034;
                                      do {
                                        pcVar19 = pcVar18;
                                        if (iVar5 == 0) break;
                                        iVar5 = iVar5 + -1;
                                        pcVar19 = pcVar18 + (uint)bVar21 * -2 + 1;
                                        cVar1 = *pcVar18;
                                        pcVar18 = pcVar19;
                                      } while (cVar1 != '\0');
                                      pcVar19 = pcVar19 + -1;
                                      do {
                                        cVar1 = *pcVar20;
                                        *pcVar19 = cVar1;
                                        if (cVar1 == '\0') break;
                                        cVar1 = pcVar20[1];
                                        pcVar20 = pcVar20 + 2;
                                        pcVar19[1] = cVar1;
                                        pcVar19 = pcVar19 + 2;
                                      } while (cVar1 != '\0');
                                    }
                                    iVar5 = engine_dosio_cpp_getFileSize_FUN_00460aa0
                                                      (g_CHAR_ARRAY_005e36b1 + 5,local_4034);
                                    if (iVar5 < 1) {
                                      _sprintf(g_CHAR_ARRAY_01e65100,g_CHAR_ARRAY_005e36b1 + 0xc);
                                      return -1;
                                    }
                                    if (g_ScriptEventsEnabled == 0) {
                                      core_mission_cpp_CDemonMission_changeSetName_FUN_004fc5a0
                                                (g_CDemonMission_PTR_00618170,local_1f4,local_4034);
                                    }
                                  }
                                  else {
                                    iVar5 = _strnicmp
                                                      (pcVar18,g_CHAR_ARRAY_005e36b1 + 0x29,5);
                                    if ((iVar5 == 0) &&
                                       ((g_CharacterClassificationTable[(byte)(pcVar18[5] + 1)] &
                                        0xe0) == 0)) {
                                      local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 5);
                                      local_1e8 = (char *)0xffffffff;
                                      sscanf
                                                (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x2f);
                                      if ((int)local_1e8 < 3) {
                                        _sprintf(g_CHAR_ARRAY_01e65100,
                                                   g_CHAR_ARRAY_005e36b1 + 0x39);
                                        return -1;
                                      }
                                      core_script_cpp_trimString_FUN_00521110(local_644);
                                      local_1ec = local_1ec + (int)local_1e8;
                                      iVar5 = core_script_cpp_CScript_findDialogEntry_FUN_00529f90
                                                        (this_ptr,local_644);
                                      if (iVar5 < 0) {
                                        local_108 = local_3984;
                                        local_18 = g_CHAR_ARRAY_005e36b1 + 0x57;
                                        _sprintf(local_3984,g_CHAR_ARRAY_005e36b1 + 0x59);
                                        shape_edittool_cpp_CStrList_add_FUN_00480e70
                                                  (&g_ScriptPickList.base,local_3984);
                                      }
                                      else {
                                        pSVar2 = this_ptr->dialog_entries;
                                        local_18 = pSVar2[iVar5].speaker;
                                        local_108 = pSVar2[iVar5].text;
                                        pcVar20 = local_644;
                                        pcVar18 = pSVar2[iVar5].sound_filename;
                                        do {
                                          cVar1 = *pcVar18;
                                          *pcVar20 = cVar1;
                                          if (cVar1 == '\0') break;
                                          cVar1 = pcVar18[1];
                                          pcVar18 = pcVar18 + 2;
                                          pcVar20[1] = cVar1;
                                          pcVar20 = pcVar20 + 2;
                                        } while (cVar1 != '\0');
                                      }
                                      if (this_ptr->dialog_wav_time < 0.0) {
                                        local_14 = 
                                                  core_script_cpp_CScript_startDialogLine_FUN_00529750
                                                            (this_ptr,local_18,local_644,local_108);
                                        this_ptr->dialog_wav_time = local_14;
                                        if (this_ptr->dialog_wav_time < 0.0) {
                                          return -1;
                                        }
                                      }
                                      if ((g_ScriptEventsEnabled == 0) &&
                                         (local_210 = 
                                                  core_script_cpp_CScript_processTimer_FUN_00529910
                                                            (this_ptr,this_ptr->dialog_wav_time,
                                                             time_remaining), 0 < local_210)) {
                                        core_script_cpp_CScript_setSpeaker_FUN_00529990
                                                  (this_ptr,this_ptr->who_is_speaking);
                                      }
                                    }
                                    else {
                                      iVar5 = _strnicmp
                                                        (pcVar18,g_CHAR_ARRAY_005e36b1 + 0x75,10);
                                      if ((iVar5 == 0) &&
                                         ((g_CharacterClassificationTable[(byte)(pcVar18[10] + 1)] &
                                          0xe0) == 0)) {
                                        local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                              (pcVar18 + 10);
                                        local_1e4 = -1;
                                        sscanf
                                                  (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x80);
                                        if (local_1e4 < 3) {
                                          _sprintf(g_CHAR_ARRAY_01e65100,
                                                     g_CHAR_ARRAY_005e36b1 + 0x8a);
                                          return -1;
                                        }
                                        core_script_cpp_trimString_FUN_00521110(local_a90);
                                        local_1ec = local_1ec + local_1e4;
                                        iVar5 = core_script_cpp_CScript_findDialogEntry_FUN_00529f90
                                                          (this_ptr,local_a90);
                                        if (iVar5 < 0) {
                                          local_1dc = local_2d04;
                                          local_1e0 = g_CHAR_ARRAY_005e36b1 + 0xa8;
                                          _sprintf(local_2d04,g_CHAR_ARRAY_005e36b1 + 0xaa);
                                          shape_edittool_cpp_CStrList_add_FUN_00480e70
                                                    (&g_ScriptPickList.base,local_2d04);
                                        }
                                        else {
                                          pSVar2 = this_ptr->dialog_entries;
                                          local_1e0 = pSVar2[iVar5].speaker;
                                          local_1dc = pSVar2[iVar5].text;
                                          pcVar20 = local_a90;
                                          pcVar18 = pSVar2[iVar5].sound_filename;
                                          do {
                                            cVar1 = *pcVar18;
                                            *pcVar20 = cVar1;
                                            if (cVar1 == '\0') break;
                                            cVar1 = pcVar18[1];
                                            pcVar18 = pcVar18 + 2;
                                            pcVar20[1] = cVar1;
                                            pcVar20 = pcVar20 + 2;
                                          } while (cVar1 != '\0');
                                        }
                                        local_14 = 
                                                  core_script_cpp_CScript_startDialogLine_FUN_00529750
                                                            (this_ptr,local_1e0,local_a90,local_1dc)
                                        ;
                                        this_ptr->dialog_wav_time = local_14;
                                        fVar6 = this_ptr->dialog_wav_time;
joined_r0x00528f4d:
                                        if (fVar6 < 0.0) {
                                          return -1;
                                        }
                                      }
                                      else {
                                        iVar5 = _strnicmp
                                                          (pcVar18,g_CHAR_ARRAY_005e36b1 + 0xc6,0xe)
                                        ;
                                        if ((iVar5 == 0) &&
                                           ((g_CharacterClassificationTable
                                             [(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
                                          local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                                (pcVar18 + 0xe);
                                          local_1d8 = -1;
                                          sscanf
                                                    (local_1ec,g_CHAR_ARRAY_005e36b1 + 0xd5);
                                          if (local_1d8 < 3) {
                                            _sprintf(g_CHAR_ARRAY_01e65100,
                                                       g_CHAR_ARRAY_005e36b1 + 0xe3);
                                            return -1;
                                          }
                                          core_script_cpp_trimString_FUN_00521110(local_db0);
                                          local_1ec = local_1ec + local_1d8;
                                          iVar5 = core_script_cpp_CScript_findDialogEntry_FUN_00529f90
                                                            (this_ptr,local_db0);
                                          if (iVar5 < 0) {
                                            local_1c8 = local_23a4;
                                            _sprintf(local_23a4,g_CHAR_ARRAY_005e36b1 + 0x10a);
                                          }
                                          else {
                                            local_1c8 = this_ptr->dialog_entries[iVar5].text;
                                            pcVar20 = local_db0;
                                            pcVar18 = this_ptr->dialog_entries[iVar5].sound_filename
                                            ;
                                            do {
                                              cVar1 = *pcVar18;
                                              *pcVar20 = cVar1;
                                              if (cVar1 == '\0') break;
                                              cVar1 = pcVar18[1];
                                              pcVar18 = pcVar18 + 2;
                                              pcVar20[1] = cVar1;
                                              pcVar20 = pcVar20 + 2;
                                            } while (cVar1 != '\0');
                                          }
                                          if (g_ScriptEventsEnabled == 0) {
                                            pcVar18 = this_ptr->current_message;
                                            pcVar20 = local_1c8;
                                            do {
                                              cVar1 = *pcVar20;
                                              *pcVar18 = cVar1;
                                              if (cVar1 == '\0') break;
                                              cVar1 = pcVar20[1];
                                              pcVar20 = pcVar20 + 2;
                                              pcVar18[1] = cVar1;
                                              pcVar18 = pcVar18 + 2;
                                            } while (cVar1 != '\0');
                                            local_210 = 
                                                  core_script_cpp_CScript_processTimer_FUN_00529910
                                                            (this_ptr,local_194,time_remaining);
                                            if (0 < local_210) {
                                              this_ptr->current_message[0] = '\0';
                                            }
                                          }
                                        }
                                        else {
                                          iVar5 = _strnicmp
                                                            (pcVar18,g_CHAR_ARRAY_005e36b1 + 0x126,5
                                                            );
                                          if ((iVar5 == 0) &&
                                             ((g_CharacterClassificationTable
                                               [(byte)(pcVar18[5] + 1)] & 0xe0) == 0)) {
                                            local_1ec = core_script_cpp_skipWhitespace_FUN_00521180
                                                                  (pcVar18 + 5);
                                            pcVar18 = core_script_cpp_parseArgument_FUN_005211a0
                                                                (&local_1ec,local_4490,300);
                                            if (pcVar18 != (char *)0x0) goto LAB_00524455;
                                            if (g_ScriptEventsEnabled == 0) {
                                              shape_edittool_cpp_CEditorTools_showMessage_FUN_0047bda0
                                                        (g_CEditorToolsPtr,
                                                         g_CHAR_ARRAY_005e36b1 + 300);
                                            }
                                          }
                                          else {
                                            iVar5 = _strnicmp
                                                              (pcVar18,g_CHAR_ARRAY_005e36b1 + 0x150
                                                               ,9);
                                            if ((iVar5 == 0) &&
                                               ((g_CharacterClassificationTable
                                                 [(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) {
                                              local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 9);
                                              local_1d4 = -1;
                                              sscanf
                                                        (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x15a);
                                              if (local_1d4 < 5) {
                                                _sprintf(g_CHAR_ARRAY_01e65100,
                                                           g_CHAR_ARRAY_005e36b1 + 0x16b);
                                                return -1;
                                              }
                                              local_1ec = local_1ec + local_1d4;
                                              core_script_cpp_trimString_FUN_00521110(local_29e4);
                                              core_script_cpp_trimString_FUN_00521110(local_340c);
                                              local_1d0 = (CCharacter *)
                                                          core_script_cpp_getActor_FUN_00521290
                                                                    (local_29e4,
                                                                     g_CCharacterClassInfo.name_hash
                                                                     ,&g_CCharacterClassInfo);
                                              if (local_1d0 == (CCharacter *)0x0)
                                              goto joined_r0x0052419d;
                                              iVar5 = core_script_cpp_parseBodyPartMask_FUN_00521500
                                                                (local_1d0,local_340c,local_10e4);
                                              if (iVar5 == 0) {
                                                return -1;
                                              }
                                              core_actor_cpp_CVector3f_ctor_FUN_0040d340(&local_27c)
                                              ;
                                              initial_velocity = (CVector3f *)0x0;
                                              if (*local_1ec == ',') {
                                                local_1d4 = -1;
                                                sscanf
                                                          (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x191);
                                                if (local_1d4 < 5) {
                                                  _sprintf(g_CHAR_ARRAY_01e65100,
                                                             g_CHAR_ARRAY_005e36b1 + 0x1a4);
                                                  return -1;
                                                }
                                                local_1ec = local_1ec + local_1d4;
                                                if (0.0 < local_4dbc) {
                                                  fVar6 = local_4dbc * 3.141593f *
                                                          0.005555556f;
                                                  z = 
                                                  core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60
                                                            (-fVar6,fVar6);
                                                  y = 0.0;
                                                  local_14 = z;
                                                  local_14 = 
                                                  core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60
                                                            (-fVar6,fVar6);
                                                  core_charactr_cpp_makeVector_FUN_0042bef0
                                                            (local_14,y,z,&local_228);
                                                  local_21c.x = local_228.x;
                                                  *(uint *)
                                                   ((int)&local_21c + (uint)bVar21 * -8 + 4) =
                                                       *(uint *)
                                                        ((int)&local_228 + (uint)bVar21 * -8 + 4);
                                                  *(uint *)
                                                   ((int)&local_21c +
                                                   (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8) =
                                                       *(uint *)
                                                        ((int)&local_228 +
                                                        (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8);
                                                  core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_00449280
                                                            (&local_2a4,&local_21c);
                                                  core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00449530
                                                            (&local_2a4,&local_27c,&local_240);
                                                  local_234.x = local_240.x;
                                                  *(uint *)
                                                   ((int)&local_234 + (uint)bVar21 * -8 + 4) =
                                                       *(uint *)
                                                        ((int)&local_240 + (uint)bVar21 * -8 + 4);
                                                  *(uint *)
                                                   ((int)&local_234 +
                                                   (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8) =
                                                       *(uint *)
                                                        ((int)&local_240 +
                                                        (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8);
                                                  core_actor_cpp_copyVector_FUN_0040d350
                                                            (&local_27c,&local_234);
                                                }
                                                initial_velocity = &local_27c;
                                              }
                                              if (*local_1ec != ')') {
                                                _sprintf(g_CHAR_ARRAY_01e65100,
                                                           g_CHAR_ARRAY_005e36b1 + 0x1ca);
                                                return -1;
                                              }
                                              local_1ec = local_1ec + 1;
                                              if (g_ScriptEventsEnabled == 0) {
                                                iVar5 = 0;
                                                local_1cc = 
                                                  core_bodypart_cpp_createBodyPart_FUN_004154f0
                                                            (&(local_1d0->base).location.position,
                                                             &(local_1d0->base).orient,
                                                             initial_velocity,&local_1d0->base,0,0,
                                                             local_1d0->blood_type);
                                                iVar13 = 0;
                                                do {
                                                  if (*(int *)((int)local_10e4 + iVar13) != 0) {
                                                                                                        
                                                  core_charactr_cpp_CCharacter_dismemberPartInternal_FUN_004277e0
                                                            (local_1d0,local_1cc,iVar5,0);
                                                  }
                                                  iVar5 = iVar5 + 1;
                                                  iVar13 = iVar13 + 4;
                                                } while (iVar5 < 0x1e);
                                                core_bodypart_cpp_CBodyPart_finalizeGeometry_FUN_00416700
                                                          (local_1cc);
                                              }
                                            }
                                            else {
                                              iVar5 = _strnicmp
                                                                (pcVar18,g_CHAR_ARRAY_005e36b1 +
                                                                         0x1fa,7);
                                              if ((iVar5 == 0) &&
                                                 ((g_CharacterClassificationTable
                                                   [(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) {
                                                local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 7);
                                                pcVar18 = core_script_cpp_parseArgument_FUN_005211a0
                                                                    (&local_1ec,
                                                                     this_ptr->current_message,0x400
                                                                    );
                                                if (pcVar18 != (char *)0x0) {
                                                  _sprintf(g_CHAR_ARRAY_01e65100,
                                                             g_CHAR_ARRAY_005e36b1 + 0x202);
                                                  return -1;
                                                }
                                              }
                                              else {
                                                iVar5 = _strnicmp
                                                                  (pcVar18,g_CHAR_ARRAY_005e36b1 +
                                                                           0x236,4);
                                                if ((iVar5 == 0) &&
                                                   ((g_CharacterClassificationTable
                                                     [(byte)(pcVar18[4] + 1)] & 0xe0) == 0)) {
                                                  local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 4);
                                                  iVar5 = 
                                                  core_script_cpp_CScript_skipCommands_FUN_00529a10
                                                            (this_ptr,this_ptr->next_cmd,1);
                                                  if (iVar5 < 0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x23b);
                                                    return -1;
                                                  }
                                                  this_ptr->next_cmd = iVar5;
                                                }
                                                else {
                                                  iVar5 = _strnicmp
                                                                    (pcVar18,g_CHAR_ARRAY_005e36b1 +
                                                                             0x273,0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  local_88 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x280
                                                            );
                                                  if (local_88 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x291);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_88;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_22dc);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2214);
                                                  iVar5 = 
                                                  core_set_cpp_CDemonSet_findCameraByName_FUN_0052e8c0
                                                            (g_CDemonSetPtr,local_22dc);
                                                  if (iVar5 < 0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x2b2);
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    iVar13 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                                            (g_CEventListPtr,local_2214);
                                                  core_set_cpp_CDemonSet_setCameraEnabled_FUN_00534700
                                                            (g_CDemonSetPtr,iVar5,iVar13);
                                                  }
                                                  else {
                                                    pcVar18 = 
                                                  core_event_cpp_CEventList_validateCondition_FUN_0048e3a0
                                                            (g_CEventListPtr,local_2214);
                                                  if (pcVar18 != (char *)0x0) {
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x2ce,0x11);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0x11] + 1)] & 0xe0) == 0))
                                                    {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x11);
                                                  local_1c0 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x2e0
                                                            );
                                                  if (local_1c0 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x2ef);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_1c0;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_3e34);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    iVar5 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                                            (g_CEventListPtr,local_3e34);
                                                  core_set_cpp_CDemonSet_setCameraEnabledByGroup_FUN_00534720
                                                            (g_CDemonSetPtr,local_1c4,iVar5);
                                                  }
                                                  else {
                                                    pcVar18 = 
                                                  core_event_cpp_CEventList_validateCondition_FUN_0048e3a0
                                                            (g_CEventListPtr,local_3e34);
                                                  if (pcVar18 != (char *)0x0) {
LAB_00525147:
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x315,0xf);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xf] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xf);
                                                  local_1bc = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x325
                                                            );
                                                  if (local_1bc < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x336);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_1bc;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2b74);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_3ca4);
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_2b74,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  iVar5 = _stricmp
                                                                    (local_3ca4,
                                                                     g_CHAR_ARRAY_005e36b1 + 0x35a);
                                                  fVar6 = 0.0;
                                                  if (iVar5 != 0) {
                                                    iVar5 = _stricmp
                                                                      (local_3ca4,
                                                                       g_CHAR_ARRAY_005e36b1 + 0x360
                                                                      );
                                                    if (iVar5 == 0) {
                                                      fVar6 = 1.4013e-45;
                                                    }
                                                    else {
                                                      iVar5 = _stricmp
                                                                        (local_3ca4,
                                                                         g_CHAR_ARRAY_005e36b1 +
                                                                         0x365);
                                                      if (iVar5 != 0) {
                                                        _sprintf(g_CHAR_ARRAY_01e65100,
                                                                   g_CHAR_ARRAY_005e36b1 + 0x36c);
                                                        return -1;
                                                      }
                                                      fVar6 = 2.8026e-45;
                                                    }
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    pCVar15[0xd].particle_systems[4].fade_end =
                                                         fVar6;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x389,3);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[3] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 3);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    local_210 = g_ScriptEventsEnabled;
                                                    this_ptr->mission_ended = 1;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x38d,6);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[6] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 6);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    local_210 = g_ScriptEventsEnabled;
                                                    if (0.0 <= this_ptr->cmd_timer) {
                                                      uVar16 = 
                                                  core_game_cpp_CGame_fadeIn_FUN_004bb4e0
                                                            (g_CGamePtr);
                                                  if (uVar16 != 0) {
                                                    local_210 = 1;
                                                    g_CGamePtr->allow_damage_flag = 1;
                                                  }
                                                  }
                                                  else {
                                                    core_game_cpp_CGame_beginFadeIn_FUN_004bb240
                                                              (g_CGamePtr);
                                                    this_ptr->cmd_timer = 1.0;
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x394,7);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 7);
                                                  iVar5 = g_ScriptEventsEnabled;
                                                  pCVar3 = g_CGamePtr;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    g_CGamePtr->allow_damage_flag = 0;
                                                    local_210 = iVar5;
                                                    if (0.0 <= this_ptr->cmd_timer) {
                                                      uVar16 = 
                                                  core_game_cpp_CGame_fadeIn_FUN_004bb4e0(pCVar3);
                                                  if (uVar16 != 0) {
                                                    local_210 = 1;
                                                  }
                                                  }
                                                  else {
                                                    core_game_cpp_CGame_beginFadeOut_FUN_004bb280
                                                              (pCVar3);
                                                    this_ptr->cmd_timer = 1.0;
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x39c,7);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 7);
                                                  local_1b8 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x3a4
                                                            );
                                                  if (local_1b8 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x3b5);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_1b8;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_1ef4);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2aac);
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_1ef4,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    uVar16 = 
                                                  core_charactr_cpp_CCharacter_initGesture_FUN_004291b0
                                                            (pCVar14,local_2aac);
                                                  }
                                                  else {
                                                    iVar5 = 0;
                                                    pcVar18 = local_2aac;
                                                    pCVar10 = 
                                                  core_motion_cpp_CMotionController_getMotionList_FUN_00503860
                                                            (&(pCVar14->model).base);
                                                  iVar5 = 
                                                  core_motion_cpp_CMotionList_findMotionIndex_FUN_00502f10
                                                            (pCVar10,pcVar18,iVar5);
                                                  uVar16 = (uint)(-1 < iVar5);
                                                  }
                                                  if (uVar16 == 0) {
                                                                                                        
                                                  core_bugs_cpp_getDeformableModelName_FUN_004220f0
                                                            (&pCVar14->model);
                                                  _sprintf(g_CHAR_ARRAY_01e65100,
                                                             g_CHAR_ARRAY_005e36b1 + 0x3d9);
                                                  return -1;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x40d,9);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 9);
                                                  local_1b4 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x417
                                                            );
                                                  if (local_1b4 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x42a);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_1b4;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_214c);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2534);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    engine_ini_cpp_CIniFile_ctor_FUN_004d8910
                                                              (&local_4dac,
                                                               g_CHAR_ARRAY_005e36b1 + 0x455,
                                                               g_CHAR_ARRAY_005e36b1 + 0x450);
                                                    local_1b0 = 
                                                  core_event_cpp_CEventList_getCounterValue_FUN_00491510
                                                            (g_CEventListPtr,local_2534);
                                                  engine_ini_cpp_CIniFile_getInteger_FUN_004d8b20
                                                            (&local_4dac,local_214c,&local_1b0);
                                                  core_event_cpp_CEventList_setCounter_FUN_00491400
                                                            (g_CEventListPtr,local_2534,local_1b0);
                                                  engine_ini_cpp_CIniFile_dtor_FUN_004d8940
                                                            (&local_4dac,0);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x469,0xf);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xf] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xf);
                                                  local_60 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x479
                                                            );
                                                  if (local_60 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x48a);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_60;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_246c);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_3d6c);
                                                  iVar5 = 
                                                  core_script_cpp_validateActorVariableName_FUN_00520fd0
                                                            (local_246c);
                                                  if (iVar5 == 0) {
                                                    return -1;
                                                  }
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_3d6c,
                                                                       g_CTriggerClassInfo.name_hash
                                                                       ,&g_CTriggerClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_event_cpp_CEventList_setActorVariable_FUN_00491680
                                                            (g_CEventListPtr,local_246c,
                                                             (CDemonActor *)
                                                             pCVar15[1].particle_systems[1].active);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x4b6,5);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[5] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 5);
                                                  iVar5 = 
                                                  core_script_cpp_CScript_findLabelIndex_FUN_005299b0
                                                            (this_ptr,local_1ec);
                                                  if (iVar5 < 0) {
                                                    pcVar18 = g_CHAR_ARRAY_005e36b1 + 0x4bc;
LAB_005224bf:
                                                    _sprintf(g_CHAR_ARRAY_01e65100,pcVar18);
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    if (7 < this_ptr->call_stack_count) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 g_CHAR_ARRAY_005e36b1 + 0x4f2);
                                                      return -1;
                                                    }
                                                    this_ptr->call_stack[this_ptr->call_stack_count]
                                                         = this_ptr->next_cmd;
                                                    this_ptr->next_cmd = iVar5;
                                                    this_ptr->call_stack_count =
                                                         this_ptr->call_stack_count + 1;
                                                    local_1ec = g_CHAR_ARRAY_005e36b1 + 0x522;
                                                  }
                                                  else {
                                                    local_1ec = g_CHAR_ARRAY_005e36b1 + 0x522;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x523,4);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[4] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 4);
                                                  iVar5 = 
                                                  core_script_cpp_CScript_findLabelIndex_FUN_005299b0
                                                            (this_ptr,local_1ec);
                                                  if (iVar5 < 0) {
                                                    pcVar18 = g_CHAR_ARRAY_005e36b1 + 0x528;
                                                    goto LAB_005224bf;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    this_ptr->next_cmd = iVar5;
                                                    local_1ec = g_CHAR_ARRAY_005e36b1 + 0x55d;
                                                  }
                                                  else {
                                                    local_1ec = g_CHAR_ARRAY_005e36b1 + 0x55d;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x55e,4);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[4] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 4);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_4364,300);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00525147;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  shape_edittool_cpp_CEditorTools_showError_FUN_0047be40
                                                            (g_CEditorToolsPtr,
                                                             g_CHAR_ARRAY_005e36b1 + 0x563);
                                                  this_ptr->mission_ended = 1;
                                                  local_210 = 0;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x593,0xd);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xd);
                                                  local_50 = 0xffffffff;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x5a1
                                                            );
                                                  if ((int)local_50 < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x5ab);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_50;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2c3c);
                                                  local_1ac = (CEnemy *)
                                                              core_script_cpp_getActor_FUN_00521290
                                                                        (local_2c3c,
                                                                         g_CHeroClassInfo.name_hash,
                                                                         &g_CHeroClassInfo);
                                                  if (local_1ac == (CEnemy *)0x0)
                                                  goto joined_r0x0052419d;
                                                  local_1a8 = 1;
                                                  if (*local_1ec == ',') {
                                                    local_1ec = local_1ec + 1;
                                                    uVar16 = 0xffffffff;
                                                    pcVar18 = local_1ec;
                                                    do {
                                                      if (uVar16 == 0) break;
                                                      uVar16 = uVar16 - 1;
                                                      cVar1 = *pcVar18;
                                                      pcVar18 = pcVar18 + (uint)bVar21 * -2 + 1;
                                                    } while (cVar1 != '\0');
                                                    local_50 = ~uVar16 - 2;
                                                    if ((int)local_50 < 1) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 g_CHAR_ARRAY_005e36b1 + 0x5d5);
                                                      return -1;
                                                    }
                                                    pcVar18 = local_1ec;
                                                    pcVar20 = acStack_1596 + 2;
                                                    for (uVar17 = local_50 >> 2; uVar17 != 0;
                                                        uVar17 = uVar17 - 1) {
                                                      *(uint *)pcVar20 =
                                                           *(uint *)pcVar18;
                                                      pcVar18 = pcVar18 + (uint)bVar21 * -8 + 4;
                                                      pcVar20 = pcVar20 + (uint)bVar21 * -8 + 4;
                                                    }
                                                    for (uVar17 = local_50 & 3; uVar17 != 0;
                                                        uVar17 = uVar17 - 1) {
                                                      *pcVar20 = *pcVar18;
                                                      pcVar18 = pcVar18 + (uint)bVar21 * -2 + 1;
                                                      pcVar20 = pcVar20 + (uint)bVar21 * -2 + 1;
                                                    }
                                                    local_1ec = local_1ec + local_50;
                                                    acStack_1596[~uVar16] = '\0';
                                                    if (g_ScriptEventsEnabled == 0) {
                                                      local_1a8 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                                            (g_CEventListPtr,acStack_1596 + 2);
                                                  }
                                                  else {
                                                    pcVar18 = 
                                                  core_event_cpp_CEventList_validateCondition_FUN_0048e3a0
                                                            (g_CEventListPtr,acStack_1596 + 2);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00525afd;
                                                  }
                                                  }
                                                  if (*local_1ec != ')') {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x5ff);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + 1;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    (*(((local_1ac->base).base.vtable._ue)->_ue).
                                                      updateVictim)(local_1ac,
                                                                    SUB14(local_1a8 == 0,0));
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x62c,4);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[4] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 4);
                                                  local_208 = this_ptr->next_cmd;
                                                  local_210 = 0;
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x631,2);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[2] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 2);
                                                  pcVar18 = 
                                                  core_script_cpp_parseConditionExpr_FUN_00521250
                                                            (&local_1ec,local_c20);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00525afd;
                                                  if ((g_ScriptEventsEnabled == 0) &&
                                                     (iVar5 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                                            (g_CEventListPtr,local_c20), iVar5 == 0)
                                                  ) {
                                                    iVar5 = 
                                                  core_script_cpp_CScript_skipCommands_FUN_00529a10
                                                            (this_ptr,this_ptr->next_cmd,0);
                                                  if (iVar5 < 0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x634);
                                                    return -1;
                                                  }
                                                  iVar13 = _strnicmp
                                                                     (this_ptr->parsed_lines[iVar5].
                                                                      text,g_CHAR_ARRAY_005e36b1 +
                                                                           0x66a,4);
                                                  if (iVar13 == 0) {
                                                    iVar5 = iVar5 + 1;
                                                  }
                                                  this_ptr->next_cmd = iVar5;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x66f,0xb);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xb);
                                                  local_1a4 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x67b
                                                            );
                                                  iVar5 = g_ScriptEventsEnabled;
                                                  pCVar3 = g_CGamePtr;
                                                  if (local_1a4 < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x682);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_1a4;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    this_ptr->mission_ended = 1;
                                                    local_210 = iVar5;
                                                    pCVar3->act_completion_state = 1;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x6a4,9);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 9);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_ce8,100);
                                                  if (pcVar18 != (char *)0x0) {
LAB_00525afd:
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  iVar13 = -1;
                                                  iVar5 = _stricmp
                                                                    (local_ce8,
                                                                     g_CHAR_ARRAY_005e36b1 + 0x6ae);
                                                  if (iVar5 == 0) {
                                                    iVar13 = 0;
                                                  }
                                                  iVar5 = _stricmp
                                                                    (local_ce8,
                                                                     g_CHAR_ARRAY_005e36b1 + 0x6b4);
                                                  if (iVar5 == 0) {
                                                    iVar13 = 1;
                                                  }
                                                  iVar5 = _stricmp
                                                                    (local_ce8,
                                                                     g_CHAR_ARRAY_005e36b1 + 0x6b9);
                                                  pCVar3 = g_CGamePtr;
                                                  if (iVar5 == 0) {
                                                    iVar13 = 2;
                                                  }
                                                  else if (iVar13 < 0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x6c0);
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    g_CGamePtr->letterbox_mode = iVar13;
                                                    pCVar3->allow_damage_flag = (uint)(iVar13 == 0);
                                                    pCVar3->allow_enemy_attack_flag =
                                                         (uint)(pCVar3->letterbox_mode == 0);
                                                    pCVar3->hero_controls_blocked =
                                                         pCVar3->letterbox_mode;
                                                    if (pCVar3->letterbox_mode != 0) {
                                                      g_CFieldNotesPtr->is_displayed = 0;
                                                    }
                                                    pCVar3 = g_CGamePtr;
                                                    g_INT_01e65904 = 1;
                                                    this_ptr->saved_cmd_index = -1;
                                                    pCVar4 = g_CDemonSetPtr;
                                                    if ((pCVar3->goggles_active != 0) &&
                                                       (pCVar3->letterbox_mode != 0)) {
                                                      pCVar3->goggles_active = 0;
                                                      iVar5 = 
                                                  core_event_cpp_getSelectedCameraIndex_FUN_00492630
                                                            (pCVar4);
                                                  core_setdir_cpp_CDemonSet_evaluateVirtualDirector_FUN_00538d10
                                                            (g_CDemonSetPtr,
                                                             g_CScriptPtr->focus_actor,1);
                                                  pCVar4 = g_CDemonSetPtr;
                                                  g_CScriptPtr->focus_actor_changed = 0;
                                                  iVar13 = 
                                                  core_event_cpp_getSelectedCameraIndex_FUN_00492630
                                                            (pCVar4);
                                                  if (iVar5 == iVar13) {
                                                                                                        
                                                  core_set_cpp_CDemonSet_setCameraView_FUN_0052ddf0
                                                            (g_CDemonSetPtr,iVar13);
                                                  }
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x6db,0xe);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xe);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_4238,0x104);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00525afd;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_fldnotes_cpp_CFieldNotes_loadFile_FUN_004a41b0
                                                            (g_CFieldNotesPtr,local_4238,(char *)0x0
                                                            );
                                                  }
                                                  else if ((g_CDemonMission_PTR_00618170->
                                                            is_in_editor != 0) ||
                                                          (g_CFieldNotesPtr->file_name[0] == '\0'))
                                                  {
                                                    iVar5 = 
                                                  core_fldnotes_cpp_CFieldNotes_loadFile_FUN_004a41b0
                                                            (g_CFieldNotesPtr,local_4238,
                                                             g_CHAR_ARRAY_01e65100);
joined_r0x00527108:
                                                  if (iVar5 == 0) {
                                                    return -1;
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x6ea,0xe);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xe);
                                                  pcVar18 = 
                                                  core_script_cpp_parseConditionExpr_FUN_00521250
                                                            (&local_1ec,local_af4);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00525afd;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    iVar5 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                                            (g_CEventListPtr,local_af4);
                                                  this_ptr->focus_actor_locked = iVar5;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x6f9,6);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[6] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 6);
                                                  local_1a0 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x700
                                                            );
                                                  if (local_1a0 < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x70a);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_1a0;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_3024);
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_3024,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0) {
joined_r0x0052419d:
                                                    if (g_ActorLookedUpByVariable == 0) {
                                                      return -1;
                                                    }
                                                    goto LAB_00522414;
                                                  }
                                                  pCVar15 = (CDemonActor *)0x0;
                                                  if (*local_1ec == ',') {
                                                    local_1a0 = -1;
                                                    sscanf
                                                              (local_1ec,
                                                               g_CHAR_ARRAY_005e36b1 + 0x72d);
                                                    if (local_1a0 < 3) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 g_CHAR_ARRAY_005e36b1 + 0x737);
                                                      return -1;
                                                    }
                                                    local_1ec = local_1ec + local_1a0;
                                                    core_script_cpp_trimString_FUN_00521110
                                                              (local_1fbc);
                                                    pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                        (local_1fbc,
                                                                         g_CDemonActorClassInfo.
                                                                         name_hash,
                                                                         &g_CDemonActorClassInfo);
                                                    if (pCVar15 == (CDemonActor *)0x0)
                                                    goto joined_r0x0052419d;
                                                  }
                                                  if (*local_1ec != ')') {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x75a);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + 1;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_charactr_cpp_CCharacter_setLookAtTarget_FUN_00429c60
                                                            (pCVar14,pCVar15);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x780,0xd);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xd);
                                                  local_19c = 0xffffffff;
                                                  local_198 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x78e
                                                            );
                                                  if (local_198 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x79d);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_198;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2854);
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_2854,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    this_ptr->monster_vision_actor = pCVar14;
                                                    local_19c = (uint)(g_CGamePtr->
                                                                       special_view_active == 0);
                                                    (**(code **)((int)g_CGamePtr->vtable + 4))
                                                              (g_CGamePtr,local_19c);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,g_CHAR_ARRAY_005e36b1
                                                                               + 0x7c7,0xc);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  local_190 = -1;
                                                  sscanf
                                                            (local_1ec,g_CHAR_ARRAY_005e36b1 + 0x7d4
                                                            );
                                                  if (local_190 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               g_CHAR_ARRAY_005e36b1 + 0x7e8);
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_190;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2084);
                                                  pCVar7 = (CPlatform *)
                                                           core_script_cpp_getActor_FUN_00521290
                                                                     (local_2084,
                                                                      g_CPlatformClassInfo.name_hash
                                                                      ,&g_CPlatformClassInfo);
                                                  if (pCVar7 == (CPlatform *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if ((local_4db0 < 0.0) || (1.0 < local_4db0)) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Paramater must be in range 0.0 .. 1.0");
                                                    return -1;
                                                  }
                                                  if (local_4dc0 <= 0.0) {
                                                    pcVar18 = "Invalid movement rate %f";
                                                    goto LAB_005224bf;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_platfrm_cpp_CPlatform_startMovement_FUN_00518ff0
                                                            (pCVar7,local_4db0,local_4dc0);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"openDoor",8
                                                                      );
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[8] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 8);
                                                  local_18c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^)])%n");
                                                  if (local_18c < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing openDoor command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_18c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2f5c);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2e94);
                                                  door_target = (CDoor *)
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_2f5c,g_CDoorClassInfo.name_hash,
                                                             &g_CDoorClassInfo);
                                                  if ((door_target == (CDoor *)0x0) ||
                                                     (pCVar14 = (CCharacter *)
                                                                                                                                
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_2e94,
                                                             g_CCharacterClassInfo.name_hash,
                                                             &g_CCharacterClassInfo),
                                                  pCVar14 == (CCharacter *)0x0))
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    local_210 = g_ScriptEventsEnabled;
                                                    if (0.0 <= this_ptr->cmd_timer) {
                                                      iVar5 = (*(((pCVar14->base).vtable._uc)->_uc).
                                                                hasNoDoorTarget)(pCVar14);
                                                      if (iVar5 != 0) {
                                                        local_20c = 1;
                                                      }
                                                    }
                                                    else {
                                                      (*(((pCVar14->base).vtable._uc)->_uc).
                                                        setDoorTarget)(pCVar14,door_target);
                                                      this_ptr->cmd_timer = 1.0;
                                                    }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "pressButton",0xb);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xb);
                                                  local_188 = -1;
                                                  sscanf
                                                            (local_1ec,"( %[^,], %[^)])%n");
                                                  if (local_188 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing pressButton() command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_188;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_106c);
                                                  core_script_cpp_trimString_FUN_00521110(local_e78)
                                                  ;
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_106c,
                                                                       g_CHeroClassInfo.name_hash,
                                                                       &g_CHeroClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  piVar8 = 
                                                  core_script_cpp_getActionState_FUN_00521410
                                                            ((SPlayerActionState *)
                                                             &pCVar15[0x62].particle_systems[0].
                                                              fade_duration,local_e78);
                                                  iVar5 = g_ScriptEventsEnabled;
                                                  if (piVar8 == (int *)0x0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Invalid button name: %s");
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    if (g_INT_01e65904 != 0) {
                                                                                                            
                                                  core_game_cpp_CGame_resetInputAndCenterCursor_FUN_004b8250
                                                            (g_CGamePtr);
                                                  g_INT_01e65904 = iVar5;
                                                  }
                                                  *piVar8 = 1;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"raise",5);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[5] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 5);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_f40,100);
                                                  if (pcVar18 != (char *)0x0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing event expression on raise statament: %s");
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_event_cpp_CEventList_executeCommands_FUN_004894f0
                                                            (g_CEventListPtr,local_f40);
                                                  }
                                                  else {
                                                    pcVar18 = 
                                                  core_event_cpp_CEventList_validateCommands_FUN_0048e3e0
                                                            (g_CEventListPtr,local_f40);
                                                  if (pcVar18 != (char *)0x0) {
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "releaseButton",0xd);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xd);
                                                  local_184 = -1;
                                                  sscanf
                                                            (local_1ec,"( %[^,], %[^)])%n");
                                                  if (local_184 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing releaseButton() command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_184;
                                                  core_script_cpp_trimString_FUN_00521110(local_89c)
                                                  ;
                                                  core_script_cpp_trimString_FUN_00521110(local_bbc)
                                                  ;
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_89c,
                                                                       g_CHeroClassInfo.name_hash,
                                                                       &g_CHeroClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  piVar8 = 
                                                  core_script_cpp_getActionState_FUN_00521410
                                                            ((SPlayerActionState *)
                                                             &pCVar15[0x62].particle_systems[0].
                                                              fade_duration,local_bbc);
                                                  if (piVar8 == (int *)0x0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Invalid button name: %s");
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    if (g_INT_01e65904 != 0) {
                                                                                                            
                                                  core_game_cpp_CGame_resetInputAndCenterCursor_FUN_004b8250
                                                            (g_CGamePtr);
                                                  g_INT_01e65904 = 0;
                                                  }
                                                  *piVar8 = 0;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "removeAllItemsFromInventory",0x1b);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x1b] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x1b);
                                                  local_180 = -1;
                                                  sscanf
                                                            (local_1ec," ( %[^)])%n");
                                                  if (local_180 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing removeAllItemsFromInventory command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_180;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_18b4);
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_18b4,
                                                                       g_CHeroClassInfo.name_hash,
                                                                       &g_CHeroClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    core_inv_cpp_CInventory_initialize_FUN_004da900
                                                              ((CInventory *)
                                                               &pCVar15[0xd6].process_disabled);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "removeItemFromInventory",0x17);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x17] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x17);
                                                  local_17c = -1;
                                                  sscanf
                                                            (local_1ec," ( %[^,], %[^,)]%n");
                                                  if (local_17c < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing removeItemFromInventory command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_17c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_34d4);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_38bc);
                                                  local_178 = core_script_cpp_getActor_FUN_00521290
                                                                        (local_34d4,
                                                                         g_CHeroClassInfo.name_hash,
                                                                         &g_CHeroClassInfo);
                                                  if (local_178 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  iVar5 = 1;
                                                  if (*local_1ec == ',') {
                                                    local_17c = -1;
                                                    sscanf
                                                              (local_1ec,", %[^)]%n");
                                                    if (local_17c < 1) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 "Error parsing removeItemFromInventory command parms"
                                                                );
                                                      return -1;
                                                    }
                                                    local_1ec = local_1ec + local_17c;
                                                    if (g_ScriptEventsEnabled == 0) {
                                                      iVar5 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                                            (g_CEventListPtr,local_1bd4);
                                                  }
                                                  else {
                                                    pcVar18 = 
                                                  core_event_cpp_CEventList_validateCondition_FUN_0048e3a0
                                                            (g_CEventListPtr,local_1bd4);
                                                  if (pcVar18 != (char *)0x0) {
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  }
                                                  }
                                                  if (*local_1ec != ')') {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing removeItemFromInventory command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + 1;
                                                  if (((g_ScriptEventsEnabled == 0) &&
                                                      (pCVar15 = 
                                                  core_inv_cpp_CInventory_findItemByName_FUN_004db830
                                                            (g_CHero_PTR_ARRAY_01cedee4
                                                             [g_INT_01cedef4]->inventories,
                                                             local_38bc),
                                                  pCVar15 != (CDemonActor *)0x0)) &&
                                                  (core_inv_cpp_CInventory_removeItem_FUN_004db8e0
                                                             ((CInventory *)
                                                              &local_178[0xd6].process_disabled,
                                                              pCVar15,iVar5), iVar5 == 0)) {
                                                    core_event_cpp_copyQuaternion_FUN_00492610
                                                              ((CQuaternion4f *)&pCVar15->location,
                                                               (CQuaternion4f *)&local_178->location
                                                              );
                                                                                                        
                                                  core_mission_cpp_CDemonMission_addActorToList_FUN_004fc200
                                                            (g_CDemonMission_PTR_00618170,pCVar15);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"removeKeys"
                                                                       ,10);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 10);
                                                  local_170 = -1;
                                                  sscanf
                                                            (local_1ec," (%d )%n");
                                                  if (local_170 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing removeKeys() command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_170;
                                                  if (g_CNetGamePtr->connection_type !=
                                                      CONNECTION_NONE) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Can't use removeKeys command in multi-player");
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_hero_cpp_CHero_removeMatchingKeys_FUN_004d0070
                                                            (g_CHero_PTR_ARRAY_01cedee4
                                                             [g_INT_01cedef4],local_174);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"return",6);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[6] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 6);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    iVar5 = this_ptr->call_stack_count;
                                                    if (iVar5 < 1) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 "Return without gosub detected on script line %d."
                                                                );
                                                      return -1;
                                                    }
                                                    this_ptr->call_stack_count = iVar5 + -1;
                                                    this_ptr->next_cmd =
                                                         this_ptr->call_stack[iVar5 + -1];
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "rollCredits",0xb);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xb);
                                                  local_16c = -1;
                                                  sscanf
                                                            (local_1ec," ( )%n");
                                                  pCVar3 = g_CGamePtr;
                                                  if (local_16c < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing rollCredits command");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_16c;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    local_210 = g_ScriptEventsEnabled;
                                                    this_ptr->mission_ended = 1;
                                                    pCVar3->act_completion_state = 2;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"say",3);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[3] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 3);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_49a4,500);
                                                  if (pcVar18 != (char *)0x0) {
LAB_00526d4a:
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  local_168 = -1;
                                                  sscanf
                                                            (local_49a4,"%[^,], %[^,], %n");
                                                  if (local_168 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing speaker and wav arguments");
                                                    return -1;
                                                  }
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_197c);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_31b4);
                                                  if (this_ptr->dialog_wav_time < 0.0) {
                                                    pcVar18 = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (local_49a4 + local_168);
                                                  local_14 = 
                                                  core_script_cpp_CScript_startDialogLine_FUN_00529750
                                                            (this_ptr,local_197c,local_31b4,pcVar18)
                                                  ;
                                                  this_ptr->dialog_wav_time = local_14;
                                                  if (this_ptr->dialog_wav_time < 0.0) {
                                                    return -1;
                                                  }
                                                  }
                                                  if ((g_ScriptEventsEnabled == 0) &&
                                                     (local_210 = 
                                                  core_script_cpp_CScript_processTimer_FUN_00529910
                                                            (this_ptr,this_ptr->dialog_wav_time,
                                                             time_remaining), 0 < local_210)) {
                                                    core_script_cpp_CScript_setSpeaker_FUN_00529990
                                                              (this_ptr,this_ptr->who_is_speaking);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "selectWeapon",0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  local_164 = -1;
                                                  sscanf
                                                            (local_1ec," (%[^,], %[^)])%n");
                                                  if (local_164 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing selectWeapon parameters.");
                                                    return -1;
                                                  }
                                                  core_script_cpp_trimString_FUN_00521110(local_d4c)
                                                  ;
                                                  core_script_cpp_trimString_FUN_00521110(local_838)
                                                  ;
                                                  local_1ec = local_1ec + local_164;
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_d4c,
                                                                       g_CHeroClassInfo.name_hash,
                                                                       &g_CHeroClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    piVar8 = &pCVar15[0xd6].process_disabled;
                                                    local_20 = g_ScriptEventsEnabled;
                                                    actor_ptr = 
                                                  core_doc_cpp_getSelectedWeapon_FUN_0045e1b0
                                                            ((CInventory *)piVar8);
                                                  local_15c = actor_ptr;
                                                  if (actor_ptr != (CWeapon *)0x0) {
                                                    do {
                                                      if (actor_ptr == (CWeapon *)0x0) {
                                                        g_CurrentFilename =
                                                             "..\\core\\script.cpp";
                                                        g_CurrentLineNumber = 2990;
                                                        core_main_c_displayErrorAndQuit_FUN_004e4500
                                                                  (
                                                  "script selectWeapon() command - hell froze.");
                                                  }
                                                  iVar5 = core_actor_cpp_isOfClass_FUN_0040c840
                                                                    (&actor_ptr->base,local_838);
                                                  if (iVar5 != 0) goto LAB_005223fb;
                                                  core_inv_cpp_CInventory_selectWeapon_FUN_004db9d0
                                                            ((CInventory *)piVar8,(CDemonActor *)0x0
                                                             ,5,1);
                                                  actor_ptr = 
                                                  core_doc_cpp_getSelectedWeapon_FUN_0045e1b0
                                                            ((CInventory *)piVar8);
                                                  } while (actor_ptr != local_15c);
                                                  }
                                                  if (local_20 == 0) {
                                                    engine_console_cpp_CConsole_printf_FUN_00436710
                                                              (g_CConsolePtr,
                                                               "%s can't selectWeapon(%s)\n");
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setActorVariable",0x10);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x10] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x10);
                                                  local_154 = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^)])%n");
                                                  if (local_154 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setActorVariable command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_154;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_165c);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_1404);
                                                  iVar5 = 
                                                  core_script_cpp_validateActorVariableName_FUN_00520fd0
                                                            (local_165c);
                                                  if (iVar5 == 0) {
                                                    return -1;
                                                  }
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_1404,
                                                                       g_CDemonActorClassInfo.
                                                                       name_hash,
                                                                       &g_CDemonActorClassInfo);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_event_cpp_CEventList_setActorVariable_FUN_00491680
                                                            (g_CEventListPtr,local_165c,pCVar15);
                                                  }
                                                  else {
                                                    iVar5 = g_ActorLookedUpByVariable;
                                                    if (pCVar15 == (CDemonActor *)0x0)
                                                    goto joined_r0x00527108;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setAmbientSound",0xf);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xf] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xf);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_fa4,100);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00526d4a;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_sound_cpp_CSound_playAmbientSound_FUN_0055adc0
                                                            (g_CSound_PTR_0061c068,local_fa4);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setCameraGroup",0xe);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xe);
                                                  local_14c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %d)%n");
                                                  if (local_14c < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setCameragroup parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_14c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_14cc);
                                                  iVar5 = 0;
                                                  local_148 = 0;
                                                  for (iVar13 = 0;
                                                      iVar13 < g_CDemonSetPtr->camera_count;
                                                      iVar13 = iVar13 + 1) {
                                                    iVar9 = 
                                                  shape_edittool_cpp_wildcardStringMatch_FUN_00485840
                                                            (local_14cc,
                                                             g_CDemonSetPtr->cameras[0].name + iVar5
                                                             ,0);
                                                  if ((iVar9 != 0) &&
                                                     (local_148 = 1, g_ScriptEventsEnabled == 0)) {
                                                    *(uint *)
                                                     ((int)(&g_CDemonSetPtr->cameras[0].
                                                             rotation_matrix + 1) + iVar5 + 0x10) =
                                                         local_150;
                                                  }
                                                  iVar5 = iVar5 + 0x1a4;
                                                  }
                                                  if (local_148 == 0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "No cameras found matching \"%s\"");
                                                    return -1;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setCharacterModel",0x11);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x11] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x11);
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^,], %[^)])%n");
                                                  if (local_144 < 4) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setCharacterModel parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_144;
                                                  core_script_cpp_trimString_FUN_00521110(local_548)
                                                  ;
                                                  core_script_cpp_trimString_FUN_00521110(local_3a8)
                                                  ;
                                                  core_script_cpp_trimString_FUN_00521110(local_514)
                                                  ;
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_548,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    (*(((pCVar14->base).vtable._uc)->_uc).
                                                      setCharacterModel)
                                                              (pCVar14,local_3a8,local_514);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"setAIState"
                                                                       ,10);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 10);
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^)])%n");
                                                  if (local_140 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setAIState parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_140;
                                                  core_script_cpp_trimString_FUN_00521110(local_30c)
                                                  ;
                                                  core_script_cpp_trimString_FUN_00521110(local_444)
                                                  ;
                                                  pCVar11 = (CBasicEnemy *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_30c,
                                                                       g_CBasicEnemyClassInfo.
                                                                       name_hash,
                                                                       &g_CBasicEnemyClassInfo);
                                                  if (pCVar11 == (CBasicEnemy *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_basicene_cpp_CBasicEnemy_setAIState_FUN_0059e7a0
                                                            (pCVar11,local_444);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setAnimation",0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^)])%n");
                                                  if (local_13c < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setAnimation parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_13c;
                                                  core_script_cpp_trimString_FUN_00521110(local_57c)
                                                  ;
                                                  pCVar11 = (CBasicEnemy *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_57c,
                                                                       g_CBasicEnemyClassInfo.
                                                                       name_hash,
                                                                       &g_CBasicEnemyClassInfo);
                                                  if (pCVar11 == (CBasicEnemy *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    pcVar18 = local_3dc;
                                                    iVar5 = g_ScriptEventsEnabled;
                                                    pCVar10 = 
                                                  core_motion_cpp_CMotionController_getMotionList_FUN_00503860
                                                            (&(pCVar11->base).base.model.base);
                                                  iVar5 = 
                                                  core_motion_cpp_CMotionList_findStateIndex_FUN_00502fa0
                                                            (pCVar10,pcVar18,iVar5);
                                                  core_basicene_cpp_CBasicEnemy_setAnimation_FUN_0059e7c0
                                                            (pCVar11,iVar5);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"startPS",7)
                                                    ;
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 7);
                                                  sscanf
                                                            (local_1ec,"(%[^,], %i, %i)%n");
                                                  if (local_130 < 4) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing startPS");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_130;
                                                  core_script_cpp_trimString_FUN_00521110(local_340)
                                                  ;
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_340,
                                                                       g_CDemonActorClassInfo.
                                                                       name_hash,
                                                                       &g_CDemonActorClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_actor_cpp_CDemonActor_startParticleSystem_FUN_0040ce40
                                                            (pCVar15,local_138,local_134);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"stopPS",6);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[6] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 6);
                                                  sscanf
                                                            (local_1ec,"(%[^,], %i, %i)%n");
                                                  if (local_124 < 4) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing stopPS");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_124;
                                                  core_script_cpp_trimString_FUN_00521110(local_4ac)
                                                  ;
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_4ac,
                                                                       g_CDemonActorClassInfo.
                                                                       name_hash,
                                                                       &g_CDemonActorClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_actor_cpp_CDemonActor_stopParticleSystem_FUN_0040ce70
                                                            (pCVar15,local_12c,local_128);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"setPSFade",
                                                                       9);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 9);
                                                  sscanf
                                                            (local_1ec,"(%[^,], %i, %f, %f, %f)%n");
                                                  if (local_110 < 6) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setPSFade");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_110;
                                                  core_script_cpp_trimString_FUN_00521110(local_410)
                                                  ;
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_410,
                                                                       g_CDemonActorClassInfo.
                                                                       name_hash,
                                                                       &g_CDemonActorClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_actor_cpp_CDemonActor_setParticleSystemFade_FUN_0040cea0
                                                            (pCVar15,local_120,local_11c,local_118,
                                                             local_114);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "resetInitialPos",0xf);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xf] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xf);
                                                  sscanf
                                                            (local_1ec,"(%[^)])%n");
                                                  if (local_10c < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing resetInitialPos parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_10c;
                                                  core_script_cpp_trimString_FUN_00521110(local_374)
                                                  ;
                                                  pCVar11 = (CBasicEnemy *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_374,
                                                                       g_CBasicEnemyClassInfo.
                                                                       name_hash,
                                                                       &g_CBasicEnemyClassInfo);
                                                  if (pCVar11 == (CBasicEnemy *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_basicene_cpp_CBasicEnemy_resetInitialPos_FUN_005a0240
                                                            (pCVar11);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"setFade",7)
                                                    ;
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 7);
                                                  local_104 = 0.0;
                                                  local_100 = 1.0;
                                                  local_fc = 1.0;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %f, %f, %f)%n");
                                                  if (local_f8 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setFade parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_f8;
                                                  core_script_cpp_trimString_FUN_00521110(local_2d8)
                                                  ;
                                                  pCVar11 = (CBasicEnemy *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_2d8,
                                                                       g_CBasicEnemyClassInfo.
                                                                       name_hash,
                                                                       &g_CBasicEnemyClassInfo);
                                                  if (pCVar11 == (CBasicEnemy *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_basicene_cpp_CBasicEnemy_setFade_FUN_005a01a0
                                                            (pCVar11,local_104,local_100,local_fc);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"startFade",
                                                                       9);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 9);
                                                  sscanf
                                                            (local_1ec,"(%[^)])%n");
                                                  if (local_f4 < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing startFade parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_f4;
                                                  core_script_cpp_trimString_FUN_00521110(local_4e0)
                                                  ;
                                                  pCVar11 = (CBasicEnemy *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_4e0,
                                                                       g_CBasicEnemyClassInfo.
                                                                       name_hash,
                                                                       &g_CBasicEnemyClassInfo);
                                                  if (pCVar11 == (CBasicEnemy *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_basicene_cpp_CBasicEnemy_startFade_FUN_0059f570
                                                            (pCVar11);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setAlphaFade",0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  local_f0 = 0.0;
                                                  local_e4 = 0.0;
                                                  local_e0 = 0.0;
                                                  local_dc = 0.0;
                                                  local_ec = 1.0;
                                                  local_e8 = 1.0;
                                                  sscanf
                                                            (local_1ec,"(%f, %f, %f, %f, %f, %f)%n");
                                                  if (local_d8 < 7) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setAlphaFade parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_d8;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    core_game_cpp_CGame_setAlphaFade_FUN_004bb500
                                                              (g_CGamePtr,local_f0,local_ec,local_e8
                                                               ,local_e4,local_e0,local_dc,0);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "startAlphaFade",0xe);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xe);
                                                  sscanf
                                                            (local_1ec,"()%n");
                                                  if (local_d4 < 1) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing startAlphaFade parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_d4;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    core_game_cpp_CGame_startAlphaFade_FUN_004bb550
                                                              (g_CGamePtr);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "stopAlphaFade",0xd);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xd);
                                                  sscanf
                                                            (local_1ec,"()%n");
                                                  if (local_d0 < 1) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing stopAlphFade parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_d0;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    core_game_cpp_CGame_stopAlphaFade_FUN_004bb580
                                                              (g_CGamePtr);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setInventoryIndex",0x11);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x11] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x11);
                                                  local_c8 = -1;
                                                  sscanf
                                                            (local_1ec,"(%d)%n");
                                                  if (local_c8 < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setInventoryIndex parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_c8;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    (*(((g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]
                                                        ->base).base.vtable._uh)->_uh).
                                                      setInventoryIndex)
                                                              (g_CHero_PTR_ARRAY_01cedee4
                                                               [g_INT_01cedef4],local_cc);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setPhantomEyes",0xe);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xe);
                                                  local_c4 = 0.0;
                                                  local_c0 = 1.0;
                                                  local_bc = 1.0;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %d, %f, %f, %f, %f, %f, %f)%n");
                                                  if (local_a8 < 8) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setPhantomEyes parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_a8;
                                                  core_script_cpp_trimString_FUN_00521110(local_478)
                                                  ;
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_478,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    color.y = local_b0;
                                                    color.x = (float)local_b8;
                                                    color.z = local_b0;
                                                                                                        
                                                  core_charactr_cpp_CCharacter_setPhantomEyes_FUN_0042b550
                                                            (pCVar14,local_ac,local_c4,local_c0,
                                                             local_bc,color);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"selectItem"
                                                                       ,10);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 10);
                                                  local_a4 = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^)])%n");
                                                  if (local_a4 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "ERror parsing selectItem parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_a4;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_359c);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_1d64);
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_359c,
                                                                       g_CHeroClassInfo.name_hash,
                                                                       &g_CHeroClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    piVar8 = &pCVar15[0xd6].process_disabled;
                                                    pCVar15 = 
                                                  core_inv_cpp_CInventory_findItemByName_FUN_004db830
                                                            ((CInventory *)piVar8,local_1d64);
                                                  do {
                                                    if (pCVar15 == (CDemonActor *)0x0) break;
                                                    core_inv_cpp_CInventory_selectItem_FUN_004dbb50
                                                              ((CInventory *)piVar8,1);
                                                    pCVar12 = 
                                                  core_script_cpp_CInventory_getSelectedItem_FUN_0052a6a0
                                                            ((CInventory *)piVar8);
                                                  } while (pCVar12 != pCVar15);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setCharacterHealth",0x12);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x12] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x12);
                                                  local_9c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %f)%n");
                                                  if (local_9c < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setCharacterHealth parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_9c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_2dcc);
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_2dcc,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    *(float *)&pCVar15[0xd].particle_systems[4].
                                                               field_0x20 =
                                                         pCVar15[0xd].particle_systems[4].fade_start
                                                         * local_a0;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"setEyes",7)
                                                    ;
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 7);
                                                  local_8c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %d, %d, %f)%n");
                                                  if (local_8c < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setEyes parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_8c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_278c);
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_278c,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_charactr_cpp_CCharacter_setEyeFrame_FUN_00424b50
                                                            (pCVar14,0,local_98,local_90);
                                                  core_charactr_cpp_CCharacter_setEyeFrame_FUN_00424b50
                                                            (pCVar14,1,local_94,local_90);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setSwitchmap",0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_17ec,200);
                                                  if (pcVar18 != (char *)0x0) {
LAB_005281fe:
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_17ec);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_mission_cpp_CDemonMission_setVersionControlDirectory_FUN_004fd460
                                                            (g_CDemonMission_PTR_00618170,local_17ec
                                                            );
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setFieldNotesImageSuffix",0x18);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x18] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x18);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_3f34,0x100);
                                                  if (pcVar18 != (char *)0x0) goto LAB_005281fe;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_fldnotes_cpp_CFieldNotes_setImageSuffix_FUN_004a56c0
                                                            (g_CFieldNotesPtr,local_3f34);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setFocusActor",0xd);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xd);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_9c8,100);
                                                  if (pcVar18 != (char *)0x0) {
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                      (local_9c8,
                                                                       g_CDemonActorClassInfo.
                                                                       name_hash,
                                                                       &g_CDemonActorClassInfo);
                                                  if (pCVar15 == (CDemonActor *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (pCVar15 != this_ptr->focus_actor) {
                                                    this_ptr->focus_actor_changed = 1;
                                                    this_ptr->focus_actor = pCVar15;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setHeroTask",0xb);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xb] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xb);
                                                  local_84 = -1;
                                                  sscanf
                                                            (local_1ec," (%[^,], %[^)])%n");
                                                  if (local_84 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setHeroTask parameters.");
                                                    return -1;
                                                  }
                                                  core_script_cpp_trimString_FUN_00521110(local_6a8)
                                                  ;
                                                  core_script_cpp_trimString_FUN_00521110(local_a2c)
                                                  ;
                                                  local_1ec = local_1ec + local_84;
                                                  this_ptr_00 = (CHero *)
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_6a8,g_CHeroClassInfo.name_hash,
                                                             &g_CHeroClassInfo);
                                                  if (this_ptr_00 == (CHero *)0x0)
                                                  goto joined_r0x0052419d;
                                                  iVar13 = _stricmp
                                                                     (local_a2c,"stand");
                                                  iVar5 = 0;
                                                  if (iVar13 != 0) {
                                                    iVar5 = _stricmp
                                                                      (local_a2c,"follow");
                                                    if (iVar5 == 0) {
                                                      iVar5 = 1;
                                                    }
                                                    else {
                                                      iVar5 = _stricmp
                                                                        (local_a2c,"kill");
                                                      if (iVar5 == 0) {
                                                        iVar5 = 2;
                                                      }
                                                      else {
                                                        iVar5 = _stricmp
                                                                          (local_a2c,
                                                                           "guard");
                                                        if (iVar5 == 0) {
                                                          iVar5 = 3;
                                                        }
                                                        else {
                                                          iVar5 = _stricmp
                                                                            (local_a2c,
                                                                             "suspend");
                                                          if (iVar5 != 0) {
                                                            _sprintf(g_CHAR_ARRAY_01e65100,
                                                                       "Invalid Task: %s");
                                                            return -1;
                                                          }
                                                          iVar5 = 4;
                                                        }
                                                      }
                                                    }
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    core_hero_cpp_CHero_setAiTask_FUN_004d0090
                                                              (this_ptr_00,iVar5);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"setIniInt",
                                                                       9);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 9);
                                                  local_7c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %d )%n");
                                                  if (local_7c < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setIniInt command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_7c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_372c);
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    engine_ini_cpp_CIniFile_ctor_FUN_004d8910
                                                              (&local_4ba8,
                                                               "system\\nocturne.ini",
                                                               "Game");
                                                    engine_ini_cpp_CIniFile_setInteger_FUN_004d8b80
                                                              (&local_4ba8,local_372c,local_80);
                                                    engine_ini_cpp_CIniFile_dtor_FUN_004d8940
                                                              (&local_4ba8,0);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"setMouth",8
                                                                      );
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[8] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 8);
                                                  local_70 = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %d, %f)%n");
                                                  if (local_70 < 4) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setMouth parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_70;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_30ec);
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_30ec,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_charactr_cpp_CCharacter_setMouthFrame_FUN_00424b90
                                                            (pCVar14,local_78,local_74);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setSayTimeOverride",0x12);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0x12] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0x12);
                                                  local_6c = -1;
                                                  sscanf
                                                            (local_1ec," (%n %n");
                                                  if (local_6c < 1) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setSayTimeOverride parameters.");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_6c;
                                                  local_68 = -1.0;
                                                  if (*local_1ec == ')') {
                                                    local_1ec = local_1ec + 1;
                                                  }
                                                  else {
                                                    local_6c = -1;
                                                    sscanf
                                                              (local_1ec,"%f )%n");
                                                    if (local_6c < 1) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 "Error parsing setSayTimeOverride parameters."
                                                                );
                                                      return -1;
                                                    }
                                                    local_1ec = local_1ec + local_6c;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    this_ptr->message_duration = local_68;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setSkipLabel",0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_b58,100);
                                                  if (pcVar18 != (char *)0x0) {
LAB_00528804:
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  iVar5 = 
                                                  core_script_cpp_CScript_findLabelIndex_FUN_005299b0
                                                            (this_ptr,local_b58);
                                                  if (iVar5 < 0) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Undefined label '%s'");
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    this_ptr->saved_cmd_index = iVar5;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"setSpeaker"
                                                                       ,10);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 10);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_7d4,100);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00528804;
                                                  if (local_7d4[0] == '\0') {
                                                    this_ptr->who_is_speaking = (CDemonActor *)0x0;
                                                  }
                                                  else {
                                                    pCVar15 = core_script_cpp_getActor_FUN_00521290
                                                                        (local_7d4,
                                                                         g_CCharacterClassInfo.
                                                                         name_hash,
                                                                         &g_CCharacterClassInfo);
                                                    this_ptr->who_is_speaking = pCVar15;
                                                    if (pCVar15 == (CDemonActor *)0x0)
                                                    goto joined_r0x0052419d;
                                                  }
                                                  this_ptr->last_speaker = this_ptr->who_is_speaking
                                                  ;
                                                  if ((this_ptr->focus_actor_locked == 0) &&
                                                     (this_ptr->who_is_speaking !=
                                                      this_ptr->focus_actor)) {
                                                    this_ptr->focus_actor_changed = 1;
                                                    this_ptr->focus_actor =
                                                         this_ptr->who_is_speaking;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setTimeFactor",0xd);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xd] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xd);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_1008,100);
                                                  if (pcVar18 == (char *)0x0) {
                                                    sscanf
                                                              (local_1008,"%f");
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Invalid time factor %s");
                                                    return -1;
                                                  }
                                                  pcVar20 = g_CHAR_ARRAY_01e65100;
                                                  do {
                                                    cVar1 = *pcVar18;
                                                    *pcVar20 = cVar1;
                                                    if (cVar1 == '\0') {
                                                      return -1;
                                                    }
                                                    cVar1 = pcVar18[1];
                                                    pcVar18 = pcVar18 + 2;
                                                    pcVar20[1] = cVar1;
                                                    pcVar20 = pcVar20 + 2;
                                                  } while (cVar1 != '\0');
                                                  return -1;
                                                  }
                                                  iVar5 = _strnicmp
                                                                    (pcVar18,"setVictim",9)
                                                  ;
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[9] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 9);
                                                  local_5c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,)]%n");
                                                  if (local_5c < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setVictim command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_5c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_1274);
                                                  this_ptr_01 = (CEnemy *)
                                                                                                                                
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_1274,g_CEnemyClassInfo.name_hash,
                                                             &g_CEnemyClassInfo);
                                                  if (this_ptr_01 == (CEnemy *)0x0)
                                                  goto joined_r0x0052419d;
                                                  pCVar15 = (CDemonActor *)0x0;
                                                  if (*local_1ec == ',') {
                                                    local_5c = -1;
                                                    sscanf
                                                              (local_1ec,", %[^)]%n");
                                                    if (local_5c < 3) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 "Error parsing setVictim command parms")
                                                      ;
                                                      return -1;
                                                    }
                                                    local_1ec = local_1ec + local_5c;
                                                    core_script_cpp_trimString_FUN_00521110
                                                              (local_37f4);
                                                    iVar5 = _stricmp
                                                                      (local_37f4,"disable"
                                                                      );
                                                    pCVar15 = g_ScriptSentinelActor;
                                                    if ((iVar5 != 0) &&
                                                       (pCVar15 = 
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_37f4,
                                                             g_CCharacterClassInfo.name_hash,
                                                             &g_CCharacterClassInfo),
                                                  pCVar15 == (CDemonActor *)0x0))
                                                  goto joined_r0x0052419d;
                                                  }
                                                  if (*local_1ec != ')') {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Missing closing ')' in setVictim command");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + 1;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    core_enemy_cpp_CEnemy_setVictim_FUN_00488850
                                                              (this_ptr_01,pCVar15);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "setWalkTimeout",0xe);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xe] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xe);
                                                  local_54 = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %f)%n");
                                                  if (local_54 < 3) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing setWalkTimeout parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_54;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_3344);
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_3344,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if (pCVar14 == (CCharacter *)0x0)
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    (*(((pCVar14->base).vtable._uc)->_uc).
                                                      setWalkTimeout)(pCVar14,local_58);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"snapToFace"
                                                                       ,10);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 10);
                                                  local_4c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^)])%n");
                                                  if (local_4c < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error snaping turnToFace command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_4c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_1c9c);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_1b0c);
                                                  local_48 = core_script_cpp_getActor_FUN_00521290
                                                                       (local_1c9c,
                                                                        g_CDemonActorClassInfo.
                                                                        name_hash,
                                                                        &g_CDemonActorClassInfo);
                                                  if ((local_48 == (CDemonActor *)0x0) ||
                                                     (pCVar15 = 
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_1b0c,
                                                             g_CDemonActorClassInfo.name_hash,
                                                             &g_CDemonActorClassInfo),
                                                  pCVar15 == (CDemonActor *)0x0))
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    core_bodypart_cpp_subtractVector_FUN_00417b60
                                                              (&(pCVar15->location).position,
                                                               &(local_48->location).position,
                                                               &local_270);
                                                    local_24c.x = local_270.x;
                                                    *(uint *)
                                                     ((int)&local_24c + (uint)bVar21 * -8 + 4) =
                                                         *(uint *)
                                                          ((int)&local_270 + (uint)bVar21 * -8 + 4);
                                                    *(uint *)
                                                     ((int)&local_24c +
                                                     (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8) =
                                                         *(uint *)
                                                          ((int)&local_270 +
                                                          (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8)
                                                    ;
                                                                                                        
                                                  core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0
                                                            (&local_24c,&local_264);
                                                  local_258 = local_264.x;
                                                  local_254[(uint)bVar21 * -2] =
                                                       *(float *)((int)&local_264 +
                                                                 (uint)bVar21 * -8 + 4);
                                                  local_254[(uint)bVar21 * -2 +
                                                            (uint)bVar21 * -2 + 1] =
                                                       *(float *)((int)&local_264 +
                                                                 (uint)bVar21 * -8 +
                                                                 (uint)bVar21 * -8 + 8);
                                                  (local_48->orient).vec.y = local_254[0];
                                                  core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_00408ae0
                                                            (local_48);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"startSay",8
                                                                      );
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[8] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 8);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_47b0,500);
                                                  if (pcVar18 != (char *)0x0) {
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  local_44 = -1;
                                                  sscanf
                                                            (local_47b0,"%[^,], %[^,], %n");
                                                  if (local_44 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing speaker and wav arguments");
                                                    return -1;
                                                  }
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_26c4);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_3b14);
                                                  pcVar18 = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (local_47b0 + local_44);
                                                  local_14 = 
                                                  core_script_cpp_CScript_startDialogLine_FUN_00529750
                                                            (this_ptr,local_26c4,local_3b14,pcVar18)
                                                  ;
                                                  this_ptr->dialog_wav_time = local_14;
                                                  fVar6 = this_ptr->dialog_wav_time;
                                                  goto joined_r0x00528f4d;
                                                  }
                                                  iVar5 = _strnicmp
                                                                    (pcVar18,"switchCamera"
                                                                     ,0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_327c,200);
                                                  if (pcVar18 != (char *)0x0) {
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  pcVar18 = local_327c;
                                                  do {
                                                    pcVar20 = pcVar18;
                                                    if (*pcVar18 == ',') goto LAB_00528fd3;
                                                    if (*pcVar18 == '\0') break;
                                                    pcVar20 = pcVar18 + 1;
                                                    if (*pcVar20 == ',') goto LAB_00528fd3;
                                                    pcVar18 = pcVar18 + 2;
                                                  } while (*pcVar20 != '\0');
                                                  pcVar20 = (char *)0x0;
LAB_00528fd3:
                                                  pcVar19 = ",";
                                                  local_40 = -1;
                                                  local_1c = (uint)(pcVar20 != (char *)0x0);
                                                  iVar5 = -1;
                                                  pcVar18 = local_327c;
                                                  do {
                                                    pcVar20 = pcVar18;
                                                    if (iVar5 == 0) break;
                                                    iVar5 = iVar5 + -1;
                                                    pcVar20 = pcVar18 + (uint)bVar21 * -2 + 1;
                                                    cVar1 = *pcVar18;
                                                    pcVar18 = pcVar20;
                                                  } while (cVar1 != '\0');
                                                  pcVar20 = pcVar20 + -1;
                                                  do {
                                                    cVar1 = *pcVar19;
                                                    *pcVar20 = cVar1;
                                                    if (cVar1 == '\0') break;
                                                    cVar1 = pcVar19[1];
                                                    pcVar19 = pcVar19 + 2;
                                                    pcVar20[1] = cVar1;
                                                    pcVar20 = pcVar20 + 2;
                                                  } while (cVar1 != '\0');
                                                  sscanf
                                                            (local_327c,"%[^,],%n");
                                                  if (local_40 < 1) {
                                                    pcVar18 = "Error parsing out camera name";
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  core_script_cpp_trimString_FUN_00521110(local_964)
                                                  ;
                                                  iVar5 = 
                                                  core_set_cpp_CDemonSet_findCameraByName_FUN_0052e8c0
                                                            (g_CDemonSetPtr,local_964);
                                                  if ((local_1c != 0) &&
                                                     (sscanf
                                                                (local_327c + local_40,"%f")
                                                     , 99999 < 10000000000.0)) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Invalid hold time value");
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                                                                        
                                                  core_setdir_cpp_CDemonSet_setPendingCamera_FUN_00539820
                                                            (g_CDemonSetPtr,iVar5,1e+10);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,
                                                  "timedDisplay",0xc);
                                                  if ((iVar5 == 0) &&
                                                     ((g_CharacterClassificationTable
                                                       [(byte)(pcVar18[0xc] + 1)] & 0xe0) == 0)) {
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 0xc);
                                                  pcVar18 = 
                                                  core_script_cpp_parseArgument_FUN_005211a0
                                                            (&local_1ec,local_45bc,300);
                                                  if (pcVar18 != (char *)0x0) {
LAB_00529169:
                                                    pcVar20 = g_CHAR_ARRAY_01e65100;
                                                    do {
                                                      cVar1 = *pcVar18;
                                                      *pcVar20 = cVar1;
                                                      if (cVar1 == '\0') {
                                                        return -1;
                                                      }
                                                      cVar1 = pcVar18[1];
                                                      pcVar18 = pcVar18 + 2;
                                                      pcVar20[1] = cVar1;
                                                      pcVar20 = pcVar20 + 2;
                                                    } while (cVar1 != '\0');
                                                    return -1;
                                                  }
                                                  local_3c = -1;
                                                  sscanf
                                                            (local_45bc,"%f,%n");
                                                  if (local_3c < 2) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing time value");
                                                    return -1;
                                                  }
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    pcVar20 = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (local_45bc + local_3c);
                                                  pcVar18 = this_ptr->current_message;
                                                  do {
                                                    cVar1 = *pcVar20;
                                                    *pcVar18 = cVar1;
                                                    if (cVar1 == '\0') break;
                                                    cVar1 = pcVar20[1];
                                                    pcVar20 = pcVar20 + 2;
                                                    pcVar18[1] = cVar1;
                                                    pcVar18 = pcVar18 + 2;
                                                  } while (cVar1 != '\0');
                                                  local_210 = 
                                                  core_script_cpp_CScript_processTimer_FUN_00529910
                                                            (this_ptr,local_38,time_remaining);
                                                  if (0 < local_210) {
                                                    this_ptr->current_message[0] = '\0';
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"turnToFace"
                                                                       ,10);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[10] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 10);
                                                  local_34 = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^)])%n");
                                                  if (local_34 < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing turnToFace command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_34;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_11ac);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_1724);
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_11ac,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if ((pCVar14 == (CCharacter *)0x0) ||
                                                     (pCVar15 = 
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_1724,
                                                             g_CDemonActorClassInfo.name_hash,
                                                             &g_CDemonActorClassInfo),
                                                  pCVar15 == (CDemonActor *)0x0))
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    (*(((pCVar14->base).vtable._uc)->_uc).
                                                      setWalkTargetImmediate)(pCVar14,pCVar15);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"wait",4);
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[4] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 4);
                                                  local_30 = -1;
                                                  sscanf
                                                            (local_1ec,"(%f)%n");
                                                  if (local_30 < 1) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing time value on wait statament");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_30;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    local_210 = 
                                                  core_script_cpp_CScript_processTimer_FUN_00529910
                                                            (this_ptr,local_2c,time_remaining);
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"waitFor",7)
                                                    ;
                                                    if ((iVar5 == 0) &&
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[7] + 1)] & 0xe0) == 0)) {
                                                      local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 7);
                                                  pcVar18 = 
                                                  core_script_cpp_parseConditionExpr_FUN_00521250
                                                            (&local_1ec,local_900);
                                                  if (pcVar18 != (char *)0x0) goto LAB_00529169;
                                                  if ((g_ScriptEventsEnabled == 0) &&
                                                     (iVar5 = 
                                                  core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                                                            (g_CEventListPtr,local_900), iVar5 == 0)
                                                  ) {
                                                    local_210 = 0;
                                                  }
                                                  }
                                                  else {
                                                    iVar5 = _strnicmp
                                                                      (pcVar18,"walkTo",6);
                                                    if ((iVar5 != 0) ||
                                                       ((g_CharacterClassificationTable
                                                         [(byte)(pcVar18[6] + 1)] & 0xe0) != 0)) {
                                                      pcVar18 = "Unknown command on line %d: %s";
                                                      goto LAB_005224bf;
                                                    }
                                                    local_1ec = 
                                                  core_script_cpp_skipWhitespace_FUN_00521180
                                                            (pcVar18 + 6);
                                                  local_20c = -1;
                                                  sscanf
                                                            (local_1ec,"(%[^,], %[^,)] %n");
                                                  if (local_20c < 5) {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Error parsing walkTo command parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + local_20c;
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_25fc);
                                                  core_script_cpp_trimString_FUN_00521110
                                                            (local_3bdc);
                                                  local_28 = 0.0;
                                                  if (*local_1ec == ',') {
                                                    local_20c = -1;
                                                    sscanf
                                                              (local_1ec,",%f %n");
                                                    if (local_20c < 1) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 "Error parsing walkTo command parms"
                                                                );
                                                      return -1;
                                                    }
                                                    local_1ec = local_1ec + local_20c;
                                                  }
                                                  local_24 = 1e+10;
                                                  if (*local_1ec == ',') {
                                                    local_20c = -1;
                                                    sscanf
                                                              (local_1ec,",%f %n");
                                                    if (local_20c < 1) {
                                                      _sprintf(g_CHAR_ARRAY_01e65100,
                                                                 "Error parsing walkTo command parms"
                                                                );
                                                      return -1;
                                                    }
                                                    local_1ec = local_1ec + local_20c;
                                                  }
                                                  if (*local_1ec != ')') {
                                                    _sprintf(g_CHAR_ARRAY_01e65100,
                                                               "Missing closing parenthesis on walkTo parms");
                                                    return -1;
                                                  }
                                                  local_1ec = local_1ec + 1;
                                                  pCVar14 = (CCharacter *)
                                                            core_script_cpp_getActor_FUN_00521290
                                                                      (local_25fc,
                                                                       g_CCharacterClassInfo.
                                                                       name_hash,
                                                                       &g_CCharacterClassInfo);
                                                  if ((pCVar14 == (CCharacter *)0x0) ||
                                                     (pCVar15 = 
                                                  core_script_cpp_getActor_FUN_00521290
                                                            (local_3bdc,
                                                             g_CDemonActorClassInfo.name_hash,
                                                             &g_CDemonActorClassInfo),
                                                  pCVar15 == (CDemonActor *)0x0))
                                                  goto joined_r0x0052419d;
                                                  if (g_ScriptEventsEnabled == 0) {
                                                    (*(((pCVar14->base).vtable._uc)->_uc).
                                                      setWalkTarget)(pCVar14,pCVar15,local_28,
                                                                     local_24);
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
          }
        }
      }
    }
  }
LAB_005223fb:
  if ((g_ScriptEventsEnabled != 2) && (*local_1e8 != '\0')) {
    _sprintf(g_CHAR_ARRAY_01e65100,"Extra characters \"%s\" on line %d");
    return -1;
  }
LAB_00522414:
  if (local_20c == 1) {
    this_ptr->dialog_wav_time = -1.0;
    iVar5 = g_ScriptEventsEnabled;
    this_ptr->cmd_timer = -1.0;
    if ((iVar5 == 0) && (this_ptr->parsed_line_count <= this_ptr->next_cmd)) {
      _sprintf(g_CHAR_ARRAY_01e65100,"Overrun past the end of the script.");
      return -1;
    }
  }
  else if (-1 < local_20c) {
    this_ptr->next_cmd = local_204;
    return local_20c;
  }
  return local_20c;
}
