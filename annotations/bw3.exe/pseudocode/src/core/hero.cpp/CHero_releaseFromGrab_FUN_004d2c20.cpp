// Name: core_hero.cpp_CHero_releaseFromGrab_FUN_004d2c20
// Address: 004d2c20
// Address Range: [[004d2c20, 004d2cce]]
// Convention: __cdecl
// Signature: void __cdecl core_hero_cpp_CHero_releaseFromGrab_FUN_004d2c20(CHero *this_ptr)

#include "nocturne.h"

void __cdecl core_hero_cpp_CHero_releaseFromGrab_FUN_004d2c20(CHero *this_ptr)

{
  CDeformableModelInstance *this_ptr_00;
  CDemonActor *pCVar1;
  CMotionList *this_ptr_01;
  float fVar2;
  char *state_name;
  int iVar3;
  
  pCVar1 = (this_ptr->base).grabbed_by;
  if (pCVar1 != (CDemonActor *)0x0) {
    engine_console_cpp_CConsole_printf_FUN_00441ff0
              (g_CConsolePtr,"CHero::stopGettingGrabbed by %s, type %d\n",pCVar1,
               (this_ptr->base).grabbed_type);
  }
  if (((byte *)(this_ptr->base).base.validation_magic == &DAT_0078a123) &&
     ((this_ptr->base).model.model_ptr != (CDeformableModel *)0x0)) {
    iVar3 = 0;
    state_name = "GETGRABBED";
    this_ptr_00 = &(this_ptr->base).model;
    this_ptr_01 = core_motion_cpp_CMotionController_getMotionList_FUN_004fc310(&this_ptr_00->base);
    iVar3 = core_motion_cpp_CMotionList_findStateIndex_FUN_004fba50(this_ptr_01,state_name,iVar3);
    if (-1 < iVar3) {
      fVar2 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                        (&this_ptr_00->base,iVar3);
      if (0.0 < fVar2) {
        core_motion_cpp_CMotionController_setDesiredStateByName_FUN_004fc160
                  (&this_ptr_00->base,"STAND",1);
      }
    }
  }
  core_charactr_cpp_CCharacter_releaseFromGrab_FUN_004307c0(&this_ptr->base);
  return;
}
