// Name: core_weapon.cpp_CWeapon_renderOpaque_FUN_005ad680
// Address: 005ad680
// Address Range: [[005ad680, 005ad720]]
// Convention: __cdecl
// Signature: int __cdecl core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680(CWeapon *this_ptr)

#include "nocturne.h"

int __cdecl core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680(CWeapon *this_ptr)

{
  CDemonRenderer *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D CStack_3c;
  CBoundingBox3D CStack_24;
  
  bVar4 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
  iVar5 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_3c);
  pCVar2 = &CStack_3c;
  pCVar3 = &CStack_24;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_24,iVar5);
  if (iVar1 != 0) {
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
              (&this_ptr->model,0.0,-1);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
  this_ptr_00 = g_CDemonRenderer_PTR_00612560;
  this_ptr->is_rendered = 0;
  iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60(this_ptr_00);
  if ((iVar5 == 0) && (iVar1 != 0)) {
    this_ptr->is_rendered = 1;
    return iVar1;
  }
  return iVar1;
}
