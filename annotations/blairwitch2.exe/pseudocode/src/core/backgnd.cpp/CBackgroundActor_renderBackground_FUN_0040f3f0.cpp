// Name: core_backgnd.cpp_CBackgroundActor_renderBackground_FUN_0040f3f0
// Address: 0040f3f0
// Address Range: [[0040f3f0, 0040f47d]]
// Convention: __cdecl
// Signature: void __cdecl core_backgnd_cpp_CBackgroundActor_renderBackground_FUN_0040f3f0(CBackgroundActor *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_backgnd_cpp_CBackgroundActor_renderBackground_FUN_0040f3f0(CBackgroundActor *this_ptr,int layer_flag)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_38;
  CBoundingBox3D CStack_20;
  
  bVar4 = 0;
  if ((layer_flag != 0) &&
     ((this_ptr->cast_shadows_flag != 0 ||
      (iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                         (g_CDemonRenderer_PTR_0060b280), iVar1 == 0)))) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0(&this_ptr->base);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_20);
    pCVar2 = &CStack_20;
    pCVar3 = &CStack_38;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *(float *)pCVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_38,skip_shadow_test);
    if (iVar1 != 0) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
                (&this_ptr->model,0.0,-1);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
  }
  return;
}
