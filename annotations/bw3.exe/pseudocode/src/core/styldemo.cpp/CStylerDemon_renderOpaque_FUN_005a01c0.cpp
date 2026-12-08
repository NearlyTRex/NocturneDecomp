// Name: core_styldemo.cpp_CStylerDemon_renderOpaque_FUN_005a01c0
// Address: 005a01c0
// Address Range: [[005a01c0, 005a02a1]]
// Convention: __cdecl
// Signature: int __cdecl core_styldemo_cpp_CStylerDemon_renderOpaque_FUN_005a01c0(CStylerDemon *this_ptr)

#include "nocturne.h"

int __cdecl core_styldemo_cpp_CStylerDemon_renderOpaque_FUN_005a01c0(CStylerDemon *this_ptr)

{
  CMorph *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_34;
  CBoundingBox3D CStack_1c;
  
  bVar4 = 0;
  if ((this_ptr->morph_time <= 1.0) && ((this_ptr->base).base.render_active == 0)) {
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
      if (ABS(this_ptr->morph_time) != 0.0) {
        this_ptr_00 = &this_ptr->morph;
        core_morph_cpp_CMorph_updateModelFromDeformable_FUN_004fab90
                  (this_ptr_00,0,&(this_ptr->base).base.model,0);
        core_morph_cpp_CMorph_updateModelFromDeformable_FUN_004fab90
                  (this_ptr_00,1,(CDeformableModelInstance *)(this_ptr->styler + 1),0);
        core_morph_cpp_CMorph_render_FUN_004fb0e0(this_ptr_00,this_ptr->morph_time);
        core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830((CDemonActor *)this_ptr);
        return iVar1;
      }
      core_charactr_cpp_CCharacter_renderCharacter_FUN_0042d8e0((CCharacter *)this_ptr);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830((CDemonActor *)this_ptr);
    return iVar1;
  }
  return 0;
}
