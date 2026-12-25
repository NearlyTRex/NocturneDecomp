// Name: core_skeleton.cpp_CDeformableModelInstance_allocPointList_FUN_00544db0
// Address: 00544db0
// Address Range: [[00544db0, 00544e29]]
// Convention: __cdecl
// Signature: void __cdecl core_skeleton_cpp_CDeformableModelInstance_allocPointList_FUN_00544db0(CDeformableModelInstance *this_ptr)

#include "nocturne.h"

void __cdecl core_skeleton_cpp_CDeformableModelInstance_allocPointList_FUN_00544db0(CDeformableModelInstance *this_ptr)

{
  int iVar1;
  CDeformableModel *pCVar2;
  CVector3i *pCVar3;
  
  core_skeleton_cpp_CDeformableModelInstance_free_FUN_00544e30(this_ptr);
  pCVar2 = core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_00547810(this_ptr);
  iVar1 = pCVar2->vertex_count[0];
  pCVar3 = operator_new_array(iVar1 * 0xc);
  this_ptr->skinned_vertices_buffer = pCVar3;
  if (pCVar3 != (CVector3i *)0x0) {
    this_ptr->cached_skinned_lod_index = -1;
    return;
  }
  g_CurrentFilename = "..\\core\\skeleton.cpp";
  g_CurrentLineNumber = 2313;
  core_main_c_displayErrorAndQuit_FUN_004e4500("CDeformableModelInstance::allocPointList out of memory for %d points!",iVar1);
  this_ptr->cached_skinned_lod_index = -1;
  return;
}
