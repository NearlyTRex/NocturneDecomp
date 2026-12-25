// Name: core_game.cpp_CGame_loadGame_FUN_004bdfb0
// Address: 004bdfb0
// Address Range: [[004bdfb0, 004be8c5]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_loadGame_FUN_004bdfb0(CGame *this_ptr,char *save_filename,int load_mode)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_loadGame_FUN_004bdfb0(CGame *this_ptr,char *save_filename,int load_mode)

{
  char cVar1;
  int iVar2;
  _FILE *file_handle;
  CDemonActor *pCVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  byte *pbVar7;
  char *pcVar8;
  byte *pbVar9;
  bool bVar10;
  bool bVar11;
  byte bVar12;
  char *search_directory;
  char *file_pattern;
  uint uVar13;
  char local_578 [260];
  char local_474 [260];
  char local_370 [256];
  char local_270 [256];
  char local_170 [200];
  CLZWDecompress local_a8;
  CInStreamFile local_74;
  COutStreamFile local_48;
  int *local_40;
  byte local_3c [4];
  int local_38;
  CBitFont *local_34;
  int *local_30;
  float *local_2c;
  float *local_28;
  char *local_24;
  char *local_20;
  float *local_1c;
  long local_18;
  int local_14;
  
  bVar12 = 0;
  _remove("save\\$$SAVE$$.TMP");
  this_ptr->is_loading = 1;
  splitpath
            (g_CurrentSaveFile,(char *)0x0,(char *)0x0,(char *)0x0,local_370);
  iVar2 = _stricmp(local_370,"sav");
  if ((iVar2 == 0) ||
     (iVar2 = _stricmp(local_370,".sav"), iVar2 == 0)) {
    pcVar8 = local_578;
    pcVar6 = g_CurrentSaveFile;
    do {
      cVar1 = *pcVar6;
      *pcVar8 = cVar1;
      if (cVar1 == '\0') break;
      cVar1 = pcVar6[1];
      pcVar6 = pcVar6 + 2;
      pcVar8[1] = cVar1;
      pcVar8 = pcVar8 + 2;
    } while (cVar1 != '\0');
  }
  else {
    local_578[0] = '\0';
  }
  core_fldnotes_cpp_CFieldNotes_clear_FUN_004ab7a0(g_CFieldNotesPtr);
  local_34 = g_CBitFont_PTR_01c5b0e0;
  if (load_mode != 0) {
    g_CBitFont_PTR_01c5b0e0 = g_CBitFont_PTR_01549aa8;
  }
  local_24 = this_ptr->chapter_reload_filename;
  local_20 = this_ptr->music_name;
  local_30 = &this_ptr->total_kill_count;
  local_40 = &this_ptr->damageable_enemy_count;
  local_2c = &this_ptr->end_timer;
  local_28 = &this_ptr->total_game_time;
  local_1c = &this_ptr->total_play_time;
  do {
    pcVar8 = save_filename;
    pcVar6 = local_578;
    if (save_filename == (char *)0x0) {
      uVar13 = 1;
      file_pattern = "*.sav";
      search_directory = "save";
      pcVar8 = local_578;
      pcVar6 = support_newmsg_cpp_getLocalizedString_FUN_00508960("Select file to load");
      iVar2 = shape_edittool_cpp_CEditorTools_showFileSelectionDialog_FUN_0047db70
                        (g_CEditorToolsPtr,pcVar6,search_directory,file_pattern,pcVar8,uVar13);
      if (iVar2 == 0) {
LAB_004be478:
        g_CBitFont_PTR_01c5b0e0 = local_34;
        core_fldnotes_cpp_CFieldNotes_clear_FUN_004ab7a0(g_CFieldNotesPtr);
        this_ptr->is_loading = 0;
        _remove("save\\$$SAVE$$.TMP");
        return;
      }
    }
    else {
      do {
        cVar1 = *pcVar8;
        *pcVar6 = cVar1;
        if (cVar1 == '\0') break;
        cVar1 = pcVar8[1];
        pcVar6[1] = cVar1;
        pcVar8 = pcVar8 + 2;
        pcVar6 = pcVar6 + 2;
      } while (cVar1 != '\0');
    }
    core_event_cpp_CEventList_resetGameFlags_FUN_00494880(g_CEventListPtr);
    core_level_cpp_CLevelLoader_show_FUN_004dfc50(g_CLevelLoaderPtr,9,0,-1);
    file_handle = engine_dosio_cpp_getFile_FUN_004659c0("save",local_578,"rt");
    local_18 = _ftell(file_handle);
    iVar5 = 1;
    iVar2 = _stricmp(g_CurrentSaveFile,local_578);
    if (iVar2 != 0) {
      pcVar6 = g_CurrentSaveFile;
      pcVar8 = local_578;
      do {
        cVar1 = *pcVar8;
        *pcVar6 = cVar1;
        if (cVar1 == '\0') break;
        cVar1 = pcVar8[1];
        pcVar8 = pcVar8 + 2;
        pcVar6[1] = cVar1;
        pcVar6 = pcVar6 + 2;
      } while (cVar1 != '\0');
      iVar5 = 0;
    }
    if (load_mode == 0) {
      iVar5 = 1;
    }
    _fread(local_3c,4,1,file_handle);
    _fseek(file_handle,local_18,0);
    iVar4 = 4;
    bVar10 = false;
    iVar2 = 0;
    bVar11 = true;
    pbVar7 = local_3c;
    pbVar9 = (byte *)"EFD";
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      bVar10 = *pbVar7 < *pbVar9;
      bVar11 = *pbVar7 == *pbVar9;
      pbVar7 = pbVar7 + (uint)bVar12 * -2 + 1;
      pbVar9 = pbVar9 + (uint)bVar12 * -2 + 1;
    } while (bVar11);
    if (!bVar11) {
      iVar2 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
    }
    if (iVar2 == 0) {
LAB_004be22a:
      _fclose(file_handle);
      support_trstream_cpp_CInStreamFile_ctor_FUN_005738c0(&local_74);
      support_trstream_cpp_COutStreamFile_ctor_FUN_005747c0(&local_48);
      _sprintf(local_474,"%s\\%s","save",local_578);
      iVar2 = support_trstream_cpp_CInStreamFile_open_FUN_00573f50(&local_74,local_474,1);
      if (iVar2 == 0) {
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                           ("Can't open saved game file.");
        shape_edittool_cpp_CEditorTools_showError_FUN_0047cf40(g_CEditorToolsPtr,pcVar8);
        support_trstream_cpp_COutStreamFile_dtor_FUN_00574850(&local_48,0);
        support_trstream_cpp_CInStreamFile_dtor_FUN_00573a40(&local_74,0);
        return;
      }
      support_trstream_cpp_CInStreamFile_seek_FUN_00573cf0(&local_74,4,0);
      iVar2 = support_trstream_cpp_COutStreamFile_open_FUN_005749d0
                        (&local_48,"save\\$$SAVE$$.TMP","wb");
      if (iVar2 == 0) {
        pcVar8 = support_newmsg_cpp_getLocalizedString_FUN_00508960
                           ("Can't create temp file to load saved game file.");
        shape_edittool_cpp_CEditorTools_showError_FUN_0047cf40(g_CEditorToolsPtr,pcVar8);
        support_trstream_cpp_COutStreamFile_dtor_FUN_00574850(&local_48,0);
        support_trstream_cpp_CInStreamFile_dtor_FUN_00573a40(&local_74,0);
        return;
      }
      support_codec_cpp_CLZWDecompress_ctor_FUN_00441310(&local_a8,0x8000,8);
      support_codec_cpp_CLZWDecompress_init_FUN_00441350(&local_a8);
      support_codec_cpp_CLZWDecompress_process_FUN_00441390(&local_a8,&local_74,&local_48);
      support_codec_cpp_CLZWDecompress_finalize_FUN_004413f0(&local_a8,&local_48);
      support_trstream_cpp_CInStreamFile_close_FUN_00573db0(&local_74);
      support_trstream_cpp_COutStreamFile_close_FUN_005749a0(&local_48);
      file_handle = _fopen("save\\$$SAVE$$.TMP","rt");
      if (file_handle == (_FILE *)0x0) {
        g_CurrentFilename = "..\\core\\game.cpp";
        g_CurrentLineNumber = 4217;
        core_main_c_displayErrorAndQuit_FUN_004e4330
                  ("Can't reopen %s","save\\$$SAVE$$.TMP");
      }
      support_codec_cpp_CLZWDictionary_dtor_FUN_00440bf0(&local_a8.lzw_dict,0);
      support_codec_cpp_CCodec_dtor_FUN_00440810(&local_a8.base,1);
      support_trstream_cpp_COutStreamFile_dtor_FUN_00574850(&local_48,0);
      support_trstream_cpp_CInStreamFile_dtor_FUN_00573a40(&local_74,0);
    }
    else {
      iVar4 = 3;
      bVar10 = false;
      iVar2 = 0;
      bVar11 = true;
      pbVar7 = local_3c;
      pbVar9 = (byte *)"LZW";
      do {
        if (iVar4 == 0) break;
        iVar4 = iVar4 + -1;
        bVar10 = *pbVar7 < *pbVar9;
        bVar11 = *pbVar7 == *pbVar9;
        pbVar7 = pbVar7 + (uint)bVar12 * -2 + 1;
        pbVar9 = pbVar9 + (uint)bVar12 * -2 + 1;
      } while (bVar11);
      if (!bVar11) {
        iVar2 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
      }
      if (iVar2 == 0) goto LAB_004be22a;
    }
    _fgets(local_270,0xff,file_handle);
    iVar2 = _strnicmp(local_270,"CInventory",10);
    if (iVar2 == 0) {
      _fclose(file_handle);
      shape_edittool_cpp_CEditorTools_showMessage_FUN_0047ce80
                (g_CEditorToolsPtr,"Can't load old save game file %s.  Sorry.",local_578);
    }
    else {
      _fscanf(file_handle,"%d\n",&local_38);
      if (local_38 < 3) {
        _fclose(file_handle);
        shape_edittool_cpp_CEditorTools_showMessage_FUN_0047ce80
                  (g_CEditorToolsPtr,"Can't load old save game file %s.  Sorry.",local_578);
      }
      else {
        core_mission_cpp_CDemonMission_readMissionFile_FUN_004f5cc0
                  (g_CDemonMission_PTR_00600530,file_handle,iVar5);
        _fgets(local_270,0xff,file_handle);
        _fscanf(file_handle,"%d, %d\n",&g_HeroCount,&g_INT_01d5ba14);
        local_14 = 0;
        if (0 < g_HeroCount) {
          iVar2 = 0;
          do {
            pcVar8 = "(file corrupt)";
            pcVar6 = local_170;
            for (iVar5 = 0x32; iVar5 != 0; iVar5 = iVar5 + -1) {
              *(uint *)pcVar6 = *(uint *)pcVar8;
              pcVar8 = pcVar8 + ((uint)bVar12 * -2 + 1) * 4;
              pcVar6 = pcVar6 + ((uint)bVar12 * -2 + 1) * 4;
            }
            _fscanf(file_handle,"%[^\n]\n",local_170);
            uVar13 = g_CHeroClassInfo.name_hash;
            pCVar3 = core_mission_cpp_CDemonMission_findActorByName_FUN_004f6e90
                               (g_CDemonMission_PTR_00600530,local_170);
            pCVar3 = core_actor_cpp_castToClassHash_FUN_0040c840(pCVar3,uVar13);
            *(CDemonActor **)((int)g_CHero_PTR_ARRAY_01d5ba04 + iVar2) = pCVar3;
            if (pCVar3 == (CDemonActor *)0x0) {
              _fclose(file_handle);
              shape_edittool_cpp_CEditorTools_showError_FUN_0047cf40
                        (g_CEditorToolsPtr,"Can't find hero %s.  Sorry.",local_170);
            }
            local_14 = local_14 + 1;
            iVar2 = iVar2 + 4;
          } while (local_14 < g_HeroCount);
        }
        iVar2 = core_mission_cpp_CDemonMission_startMission_FUN_004f7590
                          (g_CDemonMission_PTR_00600530);
        if (iVar2 == 0) goto LAB_004be478;
        core_event_cpp_CEventList_loadState_FUN_00495490(g_CEventListPtr,file_handle);
        core_script_cpp_CScript_loadState_FUN_00530ad0(g_CScriptPtr,file_handle);
        if (local_38 < 4) {
          core_gore_cpp_CGore_reset_FUN_004ce560(g_CGorePtr);
        }
        else if (local_38 == 4) {
          core_gore_cpp_CGore_load_FUN_004cf010(g_CGorePtr,file_handle);
        }
        if (local_38 < 7) {
          core_fire_cpp_CFireEffect_init_FUN_004a1480(g_CFireEffect_PTR_005fc5a0);
        }
        else {
          core_fire_cpp_CFireEffect_load_FUN_004a4030(g_CFireEffect_PTR_005fc5a0,file_handle);
        }
        if (local_38 < 6) {
          g_INT_01d226c8 = 0;
        }
        else {
          _fgets(local_270,0xff,file_handle);
          iVar2 = 1;
          _fscanf(file_handle,"%d\n",g_MasterLightStateSaveBuffer);
          if (0 < g_MasterLightStateSaveBuffer[0]) {
            iVar5 = 0x1d226d0;
            do {
              iVar2 = iVar2 + 1;
              _fscanf(file_handle,"%d\n",iVar5);
              iVar5 = iVar5 + 4;
            } while (iVar2 <= g_MasterLightStateSaveBuffer[0]);
          }
          g_INT_01d226c8 = 1;
        }
        if (7 < local_38) {
          _fgets(local_270,0xff,file_handle);
          _fscanf(file_handle,"%f,%f,%f,%d,%d\n",local_1c,local_28,local_2c,local_40,local_30);
        }
        _fscanf(file_handle,"%s\n",local_20);
        if (8 < local_38) {
          core_set_cpp_CDemonSet_loadStateInfo_FUN_0053b7f0(g_CDemonSetPtr,file_handle);
        }
        if (9 < local_38) {
          core_fldnotes_cpp_CFieldNotes_loadState_FUN_004ac900(g_CFieldNotesPtr,file_handle);
        }
        core_event_cpp_CEventList_executeCommands_FUN_0048c150
                  (g_CEventListPtr,"JustLoadedGame");
        _fclose(file_handle);
        if (load_mode == 0) {
          return;
        }
        core_mission_cpp_CDemonMission_run_FUN_004f72a0(g_CDemonMission_PTR_00600530);
        if (this_ptr->need_chapter_reload == 0) goto LAB_004be478;
        save_filename = local_24;
        this_ptr->need_chapter_reload = 0;
      }
    }
  } while( true );
}
