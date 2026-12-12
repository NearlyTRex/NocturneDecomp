// Name: core_door.cpp_CDoor_renderBackground_FUN_0045fdf0
// Address: 0045fdf0
// Address Range: [[0045fdf0, 0045fe77]]
// Convention: __cdecl
// Signature: void __cdecl core_door_cpp_CDoor_renderBackground_FUN_0045fdf0(CDoor *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_door_cpp_CDoor_renderBackground_FUN_0045fdf0(CDoor *this_ptr,int layer_flag)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_34;
  CBoundingBox3D CStack_1c;
  
  bVar4 = 0;
  if ((layer_flag != 0) && (1 < (int)this_ptr->one_shot)) {
    this_ptr->one_shot = ONE_SHOT_DONE_IN_BACKGROUND;
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0(&this_ptr->base);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_34);
    pCVar2 = &CStack_34;
    pCVar3 = &CStack_1c;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pCVar3->min).x = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_1c,skip_shadow_test);
    if (iVar1 != 0) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
                (&this_ptr->model,0.0,-1);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
    return;
  }
  return;
}
