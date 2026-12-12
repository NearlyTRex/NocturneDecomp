// Name: core_grave.cpp_CGrave_renderBackground_FUN_004e6b50
// Address: 004e6b50
// Address Range: [[004e6b50, 004e6be3]]
// Convention: __cdecl
// Signature: void __cdecl core_grave_cpp_CGrave_renderBackground_FUN_004e6b50(CGrave *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_grave_cpp_CGrave_renderBackground_FUN_004e6b50(CGrave *this_ptr,int layer_flag)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_34;
  CBoundingBox3D CStack_1c;
  
  bVar4 = 0;
  if (layer_flag != 0) {
    if (this_ptr->animation_started == 0) {
      if (this_ptr->grave_state != 2) {
        return;
      }
      this_ptr->animation_started = 1;
    }
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_34);
    pCVar2 = &CStack_34;
    pCVar3 = &CStack_1c;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pCVar3->min).x = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_1c,skip_shadow_test);
    if (iVar1 != 0) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
                (&this_ptr->model,this_ptr->cur_frame,-1);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
  }
  return;
}
