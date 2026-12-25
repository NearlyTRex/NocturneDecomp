// Name: core_game.cpp_CGame_saveGame_FUN_004bb9b0
// Address: 004bb9b0
// Address Range: [[004bb9b0, 004bbf66]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_saveGame_FUN_004bb9b0(CGame *this_ptr,char *save_filename)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_saveGame_FUN_004bb9b0(CGame *this_ptr,char *save_filename)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  _FILE *file;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  char *directory_path;
  char *file_extension;
  char *output_buffer;
  uint flags;
  char local_490 [260];
  char local_38c [260];
  char local_288 [260];
  char local_184 [256];
  CLZWCompress local_84;
  CInStreamFile local_44;
  COutStreamFile local_1c;
  int local_14;
  
  if (this_ptr->letterbox_mode != 0) {
    pcVar6 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Unable to save during cinematic")
    ;
    shape_edittool_cpp_CEditorTools_showError_FUN_0047be40(g_CEditorToolsPtr,pcVar6);
    return;
  }
  _remove("save\\$$SAVE$$.TMP");
  splitpath
            (g_CurrentSaveFile,(char *)0x0,(char *)0x0,(char *)0x0,local_184);
  iVar3 = _stricmp(local_184,"noc");
  if ((iVar3 == 0) ||
     (iVar3 = _stricmp(local_184,".noc"), iVar3 == 0)) {
    pcVar6 = local_490;
    pcVar4 = g_CurrentSaveFile;
    do {
      cVar2 = *pcVar4;
      *pcVar6 = cVar2;
      if (cVar2 == '\0') break;
      cVar2 = pcVar4[1];
      pcVar4 = pcVar4 + 2;
      pcVar6[1] = cVar2;
      pcVar6 = pcVar6 + 2;
    } while (cVar2 != '\0');
  }
  else {
    local_490[0] = '\0';
  }
  pcVar4 = local_490;
  output_buffer = local_490;
  pcVar6 = local_490;
  if (save_filename == (char *)0x0) {
    flags = 1;
    file_extension = "noc";
    directory_path = "save";
    pcVar4 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Save game");
    iVar3 = shape_edittool_cpp_CEditorTools_showFilenameInputDialog_FUN_0047d270
                      (g_CEditorToolsPtr,pcVar4,directory_path,file_extension,output_buffer,flags);
    if (iVar3 == 0) {
      return;
    }
    splitpath(local_490,(char *)0x0,(char *)0x0,local_38c,(char *)0x0);
    _sprintf(local_490,"%s.noc",local_38c);
  }
  else {
    do {
      cVar2 = *save_filename;
      *pcVar4 = cVar2;
      if (cVar2 == '\0') break;
      cVar2 = save_filename[1];
      save_filename = save_filename + 2;
      pcVar4[1] = cVar2;
      pcVar4 = pcVar4 + 2;
    } while (cVar2 != '\0');
  }
  _mkdir("save");
  g_IncludeCommentsWhenWriting = 1;
  local_14 = 1;
  file = _fopen("save\\$$SAVE$$.TMP","wt");
  if (file == (_FILE *)0x0) {
    pcVar6 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Warning!  Your game didn't save.")
    ;
    shape_edittool_cpp_CEditorTools_showError_FUN_0047be40(g_CEditorToolsPtr,pcVar6);
    g_IncludeCommentsWhenWriting = 0;
    return;
  }
  _fprintf(file,"// .NOC file version\n");
  _fprintf(file,"%d\n",10);
  core_mission_cpp_CDemonMission_writeFile_FUN_004fbce0(g_CDemonMission_PTR_00618170,file);
  _fprintf(file,"// Hero count, local hero index, hero list\n");
  _fprintf(file,"%d, %d\n",g_HeroCount,g_INT_01cedef4);
  iVar3 = 0;
  if (0 < g_HeroCount) {
    iVar5 = 0;
    do {
      puVar1 = (uint *)((int)g_CHero_PTR_ARRAY_01cedee4 + iVar5);
      iVar5 = iVar5 + 4;
      iVar3 = iVar3 + 1;
      _fprintf(file,"%s\n",*puVar1);
    } while (iVar3 < g_HeroCount);
  }
  core_event_cpp_CEventList_saveState_FUN_00492060(g_CEventListPtr,file);
  core_script_cpp_CScript_saveState_FUN_0052a400(g_CScriptPtr,file);
  core_fire_cpp_CFireEffect_save_FUN_0049eb00(g_CFireEffectPtr,file);
  _fprintf(file,"Light state\n");
  core_set_cpp_CDemonSet_saveMasterLightStates_FUN_005349d0
            (g_CDemonSetPtr,g_MasterLightStateSaveBuffer);
  iVar3 = 1;
  _fprintf(file,"%d\n",g_MasterLightStateSaveBuffer[0]);
  if (0 < g_MasterLightStateSaveBuffer[0]) {
    iVar5 = 4;
    do {
      puVar1 = (uint *)((int)g_MasterLightStateSaveBuffer + iVar5);
      iVar5 = iVar5 + 4;
      iVar3 = iVar3 + 1;
      _fprintf(file,"%d\n",*puVar1);
    } while (iVar3 <= g_MasterLightStateSaveBuffer[0]);
  }
  _fprintf(file,"Game stats\n");
  _fprintf(file,"%f,%f,%d,%d\n",(double)this_ptr->total_play_time,
             (double)this_ptr->total_game_time,this_ptr->damageable_enemy_count,
             this_ptr->total_kill_count);
  core_set_cpp_CDemonSet_saveStateInfo_FUN_00534a10(g_CDemonSetPtr,file);
  core_fldnotes_cpp_CFieldNotes_saveState_FUN_004a6470(g_CFieldNotesPtr,file);
  _fclose(file);
  g_IncludeCommentsWhenWriting = 0;
  if (local_14 != 0) {
    support_trstream_cpp_CInStreamFile_ctor_FUN_0057cd50(&local_44);
    support_trstream_cpp_COutStreamFile_ctor_FUN_0057db80(&local_1c);
    pcVar4 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80("Warning!  Your game didn't save.")
    ;
    iVar3 = support_trstream_cpp_CInStreamFile_open_FUN_0057d320(&local_44,"save\\$$SAVE$$.TMP")
    ;
    if (iVar3 == 0) {
      shape_edittool_cpp_CEditorTools_showError_FUN_0047be40(g_CEditorToolsPtr,pcVar4);
      support_trstream_cpp_COutStreamFile_dtor_FUN_0057dc10(&local_1c,0);
      support_trstream_cpp_CInStreamFile_dtor_FUN_0057cec0(&local_44,0);
      return;
    }
    _sprintf(local_288,"%s\\%s","save",local_490);
    iVar3 = support_trstream_cpp_COutStreamFile_open_FUN_0057dd90(&local_1c,local_288,"wb")
    ;
    if (iVar3 == 0) {
      shape_edittool_cpp_CEditorTools_showError_FUN_0047be40(g_CEditorToolsPtr,pcVar4);
      support_trstream_cpp_COutStreamFile_dtor_FUN_0057dc10(&local_1c,0);
      support_trstream_cpp_CInStreamFile_dtor_FUN_0057cec0(&local_44,0);
      return;
    }
    support_trstream_cpp_COutStreamFile_write_FUN_0057dca0(&local_1c,"EFD",4);
    support_codec_cpp_CLZWCompress_ctor_FUN_00434770(&local_84,0x8000,8);
    support_codec_cpp_CLZWCompress_init_FUN_004347c0(&local_84);
    support_codec_cpp_CLZWCompress_process_FUN_00434810(&local_84,&local_44,&local_1c);
    support_codec_cpp_CLZWCompress_finalize_FUN_00434910(&local_84,&local_1c.base);
    support_trstream_cpp_CInStreamFile_close_FUN_0057d180(&local_44);
    support_trstream_cpp_COutStreamFile_close_FUN_0057dd60(&local_1c);
    support_codec_cpp_CLZWDictionary_dtor_FUN_00434270(&local_84.dictionary,0);
    support_codec_cpp_CCodec_dtor_FUN_00433e90(&local_84.base,1);
    support_trstream_cpp_COutStreamFile_dtor_FUN_0057dc10(&local_1c,0);
    support_trstream_cpp_CInStreamFile_dtor_FUN_0057cec0(&local_44,0);
  }
  _remove("save\\$$SAVE$$.TMP");
  pcVar4 = g_CurrentSaveFile;
  do {
    cVar2 = *pcVar6;
    *pcVar4 = cVar2;
    if (cVar2 == '\0') {
      return;
    }
    cVar2 = pcVar6[1];
    pcVar6 = pcVar6 + 2;
    pcVar4[1] = cVar2;
    pcVar4 = pcVar4 + 2;
  } while (cVar2 != '\0');
  return;
}
