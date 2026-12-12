// Name: core_asgaya.cpp_CAsgaya_renderOpaque_FUN_005a1760
// Address: 005a1760
// Address Range: [[005a1760, 005a17d2]]
// Convention: __cdecl
// Signature: int __cdecl core_asgaya_cpp_CAsgaya_renderOpaque_FUN_005a1760(CAsgaya *this_ptr)

#include "nocturne.h"

int __cdecl core_asgaya_cpp_CAsgaya_renderOpaque_FUN_005a1760(CAsgaya *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_34;
  CBoundingBox3D CStack_1c;
  
  bVar4 = 0;
  if ((this_ptr->base).base.render_active != 0) {
    return 0;
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0((CDemonActor *)this_ptr);
  skip_shadow_test = 0;
  (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_34);
  pCVar2 = &CStack_34;
  pCVar3 = &CStack_1c;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_1c,skip_shadow_test);
  if (iVar1 != 0) {
    core_charactr_cpp_CCharacter_renderCharacter_FUN_0042d8e0((CCharacter *)this_ptr);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830((CDemonActor *)this_ptr);
  return iVar1;
}
