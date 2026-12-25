// Name: core_fire.cpp_loadLeafAssets_FUN_004af120
// Address: 004af120
// Address Range: [[004af120, 004af165]]
// Convention: __cdecl
// Signature: void __cdecl core_fire_cpp_loadLeafAssets_FUN_004af120(void)

#include "nocturne.h"

void __cdecl core_fire_cpp_loadLeafAssets_FUN_004af120(void)

{
  CKeyFramedModelInstance *this_ptr;
  int iVar1;
  char local_6c [100];
  
  this_ptr = &g_CKeyFramedModelInstance_01c576a8;
  iVar1 = 0;
  do {
    iVar1 = iVar1 + 1;
    _sprintf(local_6c,"leaf%d.kfm",iVar1);
    core_dmodel_cpp_CKeyFramedModelInstance_setModelName_FUN_00468950(this_ptr,local_6c);
    core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_004688e0(this_ptr);
    this_ptr = this_ptr + 1;
  } while (iVar1 < 4);
  return;
}
