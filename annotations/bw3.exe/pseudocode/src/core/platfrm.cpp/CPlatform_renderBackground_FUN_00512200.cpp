// Name: core_platfrm.cpp_CPlatform_renderBackground_FUN_00512200
// Address: 00512200
// Address Range: [[00512200, 005123d0]]
// Convention: __cdecl
// Signature: void __cdecl core_platfrm_cpp_CPlatform_renderBackground_FUN_00512200(CPlatform *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_platfrm_cpp_CPlatform_renderBackground_FUN_00512200(CPlatform *this_ptr,int layer_flag)

{
  int iVar1;
  float *pfVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_2c;
  CVector3i CStack_14;
  
  bVar4 = 0;
  iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540(g_CDemonRenderer_PTR_005f2afc)
  ;
  if (iVar1 != 0) {
    return;
  }
  if (layer_flag == 0) {
    return;
  }
  if (((int)this_ptr->one_shot < 2) && (this_ptr->render_in_background_when_not_moving_flag == 0)) {
    return;
  }
  if (this_ptr->render_in_background_when_not_moving_flag != 0) {
    if ((this_ptr->state == PLATFORM_STATE_TYPE_MOVING_TO_END) ||
       (this_ptr->state == PLATFORM_STATE_TYPE_MOVING_TO_START)) {
      return;
    }
    iVar1 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,this_ptr->to_end_event);
    if (iVar1 != 0) {
      return;
    }
    iVar1 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,this_ptr->to_start_event);
    if (iVar1 != 0) {
      return;
    }
  }
  iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540(g_CDemonRenderer_PTR_005f2afc)
  ;
  if (iVar1 == 0) {
    if (this_ptr->render_in_background_when_not_moving_flag == 0) {
      this_ptr->one_shot = ONE_SHOT_DONE_IN_BACKGROUND;
    }
    else {
      this_ptr->rendered_in_background = 1;
    }
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)
            (&this_ptr->base,(CBoundingBox3D *)&stack0xffffffbc);
  pfVar2 = (float *)&stack0xffffffbc;
  pCVar3 = &CStack_2c;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = *pfVar2;
    pfVar2 = pfVar2 + (uint)bVar4 * -2 + 1;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_2c,skip_shadow_test);
  if (iVar1 != 0) {
    if ((this_ptr->recompute_fog == 0) ||
       (iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540
                          (g_CDemonRenderer_PTR_005f2afc), iVar1 != 0)) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
                (&this_ptr->model,0.0,-1);
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
      return;
    }
    g_CDemonSetPtr->per_pixel_lighting_enabled = 1;
    CStack_14.x = (int)ROUND((this_ptr->base).location.position.x * 256.0f);
    CStack_14.y = (int)ROUND((this_ptr->base).location.position.y * 256.0f);
    CStack_14.z = (int)ROUND((this_ptr->base).location.position.z * 256.0f);
    g_FlatShadingLightLevel =
         (*((g_CurrentSceneCamera->base).vtable)->getFogValueAtPosition)
                   (g_CurrentSceneCamera,&CStack_14,(SProjectedVertex *)0x0);
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
              (&this_ptr->model,0.0,-1);
    g_CDemonSetPtr->per_pixel_lighting_enabled = 0;
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
  return;
}
