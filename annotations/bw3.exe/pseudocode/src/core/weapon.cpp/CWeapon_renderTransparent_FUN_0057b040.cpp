// Name: core_weapon.cpp_CWeapon_renderTransparent_FUN_0057b040
// Address: 0057b040
// Address Range: [[0057b040, 0057b117]]
// Convention: __cdecl
// Signature: int __cdecl core_weapon_cpp_CWeapon_renderTransparent_FUN_0057b040(CWeapon *this_ptr)

#include "nocturne.h"

int __cdecl core_weapon_cpp_CWeapon_renderTransparent_FUN_0057b040(CWeapon *this_ptr)

{
  CDemonRenderer *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D CStack_40;
  CBoundingBox3D CStack_28;
  
  bVar4 = 0;
  iVar5 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_40);
  pCVar2 = &CStack_40;
  pCVar3 = &CStack_28;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_28,iVar5);
  if (this_ptr->render_alpha == 0x10000) {
    core_actor_cpp_CDemonActor_renderTransparent_FUN_004087d0(&this_ptr->base);
  }
  else {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
    if (iVar1 != 0) {
      engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
                (g_CDemonRenderer_PTR_005f2afc,this_ptr->render_alpha);
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
                (&this_ptr->model,0.0,0x267);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
    this_ptr_00 = g_CDemonRenderer_PTR_005f2afc;
    this_ptr->is_rendered = 0;
    iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540(this_ptr_00);
    if ((iVar5 == 0) && (iVar1 != 0)) {
      this_ptr->is_rendered = 1;
      return iVar1;
    }
  }
  return iVar1;
}
