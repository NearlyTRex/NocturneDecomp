// Name: core_weapon.cpp_CWeapon_renderOpaque_FUN_0057af80
// Address: 0057af80
// Address Range: [[0057af80, 0057b020]]
// Convention: __cdecl
// Signature: int __cdecl core_weapon_cpp_CWeapon_renderOpaque_FUN_0057af80(CWeapon *this_ptr)

#include "nocturne.h"

int __cdecl core_weapon_cpp_CWeapon_renderOpaque_FUN_0057af80(CWeapon *this_ptr)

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
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
  iVar5 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_3c);
  pCVar2 = &CStack_3c;
  pCVar3 = &CStack_24;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_24,iVar5);
  if (iVar1 != 0) {
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
              (&this_ptr->model,0.0,-1);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
  this_ptr_00 = g_CDemonRenderer_PTR_005f2afc;
  this_ptr->is_rendered = 0;
  iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540(this_ptr_00);
  if ((iVar5 == 0) && (iVar1 != 0)) {
    this_ptr->is_rendered = 1;
    return iVar1;
  }
  return iVar1;
}
