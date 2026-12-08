// Name: core_health.cpp_CHealthItem_renderOpaque_FUN_004ea3c0
// Address: 004ea3c0
// Address Range: [[004ea3c0, 004ea43e]]
// Convention: __cdecl
// Signature: int __cdecl core_health_cpp_CHealthItem_renderOpaque_FUN_004ea3c0(CHealthItem *this_ptr)

#include "nocturne.h"

int __cdecl core_health_cpp_CHealthItem_renderOpaque_FUN_004ea3c0(CHealthItem *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_3c;
  CBoundingBox3D CStack_24;
  
  bVar4 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_3c);
  pCVar2 = &CStack_3c;
  pCVar3 = &CStack_24;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_24,skip_shadow_test);
  if (iVar1 == 0) {
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
    return 0;
  }
  core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0(&this_ptr->model,0.0,-1);
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
  return iVar1;
}
