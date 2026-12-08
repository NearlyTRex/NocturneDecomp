// Name: core_platfrm.cpp_CPlatform_renderOpaque_FUN_0053a3d0
// Address: 0053a3d0
// Address Range: [[0053a3d0, 0053a51c]]
// Convention: __cdecl
// Signature: int __cdecl core_platfrm_cpp_CPlatform_renderOpaque_FUN_0053a3d0(CPlatform *this_ptr)

#include "nocturne.h"

int __cdecl core_platfrm_cpp_CPlatform_renderOpaque_FUN_0053a3d0(CPlatform *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D CStack_70;
  CBoundingBox3D CStack_58;
  CBoundingBox3D CStack_40;
  CBoundingBox3D CStack_28;
  
  bVar4 = 0;
  iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60(g_CDemonRenderer_PTR_00612560)
  ;
  if ((iVar1 == 0) || (this_ptr->plot_in_shadow_flag != 0)) {
    if ((2 < (int)this_ptr->one_shot) &&
       (iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                          (g_CDemonRenderer_PTR_00612560), iVar1 == 0)) {
      return 0;
    }
    if ((((this_ptr->render_in_background_when_not_moving_flag != 0) &&
         (this_ptr->state != PLATFORM_STATE_TYPE_MOVING_TO_END)) &&
        (this_ptr->state != PLATFORM_STATE_TYPE_MOVING_TO_START)) &&
       ((this_ptr->rendered_in_background != 0 &&
        (iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                           (g_CDemonRenderer_PTR_00612560), iVar1 == 0)))) {
      return 0;
    }
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
    iVar5 = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_70);
    pCVar2 = &CStack_70;
    pCVar3 = &CStack_58;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pCVar3->min).x = *(float *)pCVar2;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_58,iVar5);
    if (iVar1 != 0) {
      if ((this_ptr->plot_as_box_in_shadow == 0) ||
         (iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                            (g_CDemonRenderer_PTR_00612560), iVar5 == 0)) {
        core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
                  (&this_ptr->model,0.0,-1);
        core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
        return iVar1;
      }
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_40);
      pCVar2 = &CStack_40;
      pCVar3 = &CStack_28;
      for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
        (pCVar3->min).x = (pCVar2->min).x;
        pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
      }
      core_box_cpp_CBoundingBox3D_render_FUN_00421670(&CStack_28);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}
