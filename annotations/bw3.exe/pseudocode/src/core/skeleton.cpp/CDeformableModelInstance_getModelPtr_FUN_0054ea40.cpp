// Name: core_skeleton.cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40
// Address: 0054ea40
// Address Range: [[0054ea40, 0054eabb]]
// Convention: __cdecl
// Signature: CDeformableModel * __cdecl core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40(CDeformableModelInstance *this_ptr)

#include "nocturne.h"

CDeformableModel * __cdecl core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40(CDeformableModelInstance *this_ptr)

{
  if (this_ptr->model_ptr == (CDeformableModel *)0x0) {
    if (this_ptr->model_name[0] != '\0') {
      g_CurrentFilename = "..\\core\\skeleton.cpp";
      g_CurrentLineNumber = 3561;
      core_main_c_displayErrorAndQuit_FUN_004e4330
                ("Tried to do something with model %s, but modelPtr not set.  (CDeformableModelInstance::preCache not called.",this_ptr->model_name);
      return this_ptr->model_ptr;
    }
    g_CurrentFilename = "..\\core\\skeleton.cpp";
    g_CurrentLineNumber = 3559;
    core_main_c_displayErrorAndQuit_FUN_004e4330("CDeformableModelInstance::getModelPtr - modelPtr=NULL, and no name specified.");
  }
  return this_ptr->model_ptr;
}
