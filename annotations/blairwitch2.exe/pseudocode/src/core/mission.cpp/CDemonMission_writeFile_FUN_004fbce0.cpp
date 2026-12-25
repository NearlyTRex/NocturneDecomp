// Name: core_mission.cpp_CDemonMission_writeFile_FUN_004fbce0
// Address: 004fbce0
// Address Range: [[004fbce0, 004fc03f]]
// Convention: __cdecl
// Signature: void __cdecl core_mission_cpp_CDemonMission_writeFile_FUN_004fbce0(CDemonMission *this_ptr,_FILE *file_handle)

#include "nocturne.h"

void __cdecl core_mission_cpp_CDemonMission_writeFile_FUN_004fbce0(CDemonMission *this_ptr,_FILE *file_handle)

{
  int *piVar1;
  CDemonActor *pCVar2;
  CDemonActor *pCVar3;
  char *pcVar4;
  char (*pacVar5) [256];
  CVector3i *pCVar6;
  int iVar7;
  int iVar8;
  
  this_ptr->mission_version_num = 7;
  _fprintf(file_handle,"// mission version, actor version\n");
  _fprintf(file_handle,"%d,%d\n",this_ptr->mission_version_num,4);
  _fprintf(file_handle,"// Root name of mission\n");
  _fprintf(file_handle,"%s\n",this_ptr->mission_name);
  _fprintf(file_handle,"// setList\n");
  iVar7 = 0;
  _fprintf(file_handle,"%d\n",this_ptr->num_sets);
  if (0 < this_ptr->num_sets) {
    pacVar5 = this_ptr->set_names;
    do {
      iVar7 = iVar7 + 1;
      _fprintf(file_handle,"%s\n",pacVar5);
      pacVar5 = pacVar5 + 1;
    } while (iVar7 < this_ptr->num_sets);
  }
  _fprintf(file_handle,"// actorTypeList\n");
  _fprintf(file_handle,"%d\n",g_NumActorClassTypes);
  core_actor_cpp_syncActorTypeIDs_FUN_0040c920();
  iVar7 = 0;
  if (0 < g_NumActorClassTypes) {
    iVar8 = 0;
    do {
      piVar1 = (int *)((int)g_ActorClassRegistrations + iVar8);
      iVar8 = iVar8 + 4;
      iVar7 = iVar7 + 1;
      _fprintf(file_handle,"%s %d\n",*piVar1,*(uint *)(*piVar1 + 0x34));
    } while (iVar7 < g_NumActorClassTypes);
  }
  _fprintf(file_handle,"// actor count\n");
  iVar7 = core_mission_cpp_CDemonMission_countActors_FUN_004fc320(this_ptr);
  _fprintf(file_handle,"%d\n",iVar7);
  iVar7 = 0;
  _fprintf(file_handle,"// inventory actor count\n");
  for (pCVar2 = this_ptr->first_actor; pCVar2 != (CDemonActor *)0x0; pCVar2 = pCVar2->next_actor) {
    pCVar3 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c8f0(pCVar2,g_CHeroClassInfo.name_hash);
    if (pCVar3 != (CDemonActor *)0x0) {
      iVar7 = iVar7 + pCVar3[0xd6].blood_effect_timer;
    }
  }
  _fprintf(file_handle,"%d\n",iVar7);
  _fprintf(file_handle,"// actor name list\n");
  pCVar2 = this_ptr->first_actor;
  this_ptr->actor_lookup_count = 0;
  for (; pCVar2 != (CDemonActor *)0x0; pCVar2 = pCVar2->next_actor) {
    pCVar3 = pCVar2;
    pcVar4 = core_actor_cpp_CDemonActor_getActorClassName_FUN_00408a50(pCVar2);
    _fprintf(file_handle,"%s \"%s\"\n",pcVar4,pCVar3);
    if (2999 < this_ptr->actor_lookup_count) {
      g_CurrentFilename = "..\\core\\mission.cpp";
      g_CurrentLineNumber = 493;
      core_main_c_displayErrorAndQuit_FUN_004e4500("Too many actors");
    }
    this_ptr->actor_lookup_table[this_ptr->actor_lookup_count] = pCVar2;
    this_ptr->actor_lookup_count = this_ptr->actor_lookup_count + 1;
  }
  for (pCVar2 = this_ptr->first_actor; pCVar2 != (CDemonActor *)0x0; pCVar2 = pCVar2->next_actor) {
    pCVar3 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c8f0(pCVar2,g_CHeroClassInfo.name_hash);
    if (pCVar3 != (CDemonActor *)0x0) {
      pCVar6 = (CVector3i *)&pCVar3[0xd6].process_disabled;
      for (iVar7 = 0; iVar7 < pCVar3[0xd6].blood_effect_timer; iVar7 = iVar7 + 1) {
        if (2999 < this_ptr->actor_lookup_count) {
          g_CurrentFilename = "..\\core\\mission.cpp";
          g_CurrentLineNumber = 504;
          core_main_c_displayErrorAndQuit_FUN_004e4500("Too many actors");
        }
        this_ptr->actor_lookup_table[this_ptr->actor_lookup_count] =
             *(CDemonActor **)((int)(pCVar6 + 1) + 8);
        pCVar6 = (CVector3i *)&pCVar6->y;
        this_ptr->actor_lookup_count = this_ptr->actor_lookup_count + 1;
      }
      core_inv_cpp_CInventory_saveItems_FUN_004dc460
                ((CInventory *)&pCVar3[0xd6].process_disabled,file_handle);
    }
  }
  _fprintf(file_handle,"// actor data list\n");
  for (pCVar2 = this_ptr->first_actor; pCVar2 != (CDemonActor *)0x0; pCVar2 = pCVar2->next_actor) {
    core_actor_cpp_CDemonActor_save_FUN_0040b0a0(pCVar2,file_handle);
  }
  core_gore_cpp_CGore_save_FUN_004c9f20(g_CGorePtr,file_handle);
  this_ptr->actor_lookup_count = 0;
  return;
}
