// Name: core_platfrm.cpp_CPlatform_renderBackground_FUN_004f6d90
// Address: 004f6d90
// Address Range: [[004f6d90, 004f6f4b]]
// Convention: __cdecl
// Signature: void __cdecl core_platfrm_cpp_CPlatform_renderBackground_FUN_004f6d90(CPlatform *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_platfrm_cpp_CPlatform_renderBackground_FUN_004f6d90(CPlatform *this_ptr,int layer_flag)

{
  int iVar1;
  CBoundingBox3D *this_ptr_00;
  CBoundingBox3D local_2c;
  CVector3i CStack_14;
  
  iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00461090(g_CDemonRenderer_PTR_005ae704)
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
    iVar1 = core_event_cpp_CEventList_evaluateCondition_FUN_0047dc30
                      (g_CEventListPtr,this_ptr->to_end_event);
    if (iVar1 != 0) {
      return;
    }
    iVar1 = core_event_cpp_CEventList_evaluateCondition_FUN_0047dc30
                      (g_CEventListPtr,this_ptr->to_start_event);
    if (iVar1 != 0) {
      return;
    }
  }
  iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00461090(g_CDemonRenderer_PTR_005ae704)
  ;
  if (iVar1 == 0) {
    if (this_ptr->render_in_background_when_not_moving_flag == 0) {
      this_ptr->one_shot = ONE_SHOT_DONE_IN_BACKGROUND;
    }
    else {
      this_ptr->rendered_in_background = 1;
    }
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_00409f20(&this_ptr->base);
  iVar1 = 0;
  this_ptr_00 = (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_2c);
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041ceb0(this_ptr_00,iVar1);
  if (iVar1 != 0) {
    if ((this_ptr->recompute_fog == 0) ||
       (iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00461090
                          (g_CDemonRenderer_PTR_005ae704), iVar1 != 0)) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004544d0
                (&this_ptr->model,0.0,-1);
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00409f60(&this_ptr->base);
      return;
    }
    g_CDemonSetPtr->per_pixel_lighting_enabled = 1;
    CStack_14.x = (int)ROUND((this_ptr->base).location.position.x * 256.0f);
    CStack_14.y = (int)ROUND((this_ptr->base).location.position.y * 256.0f);
    CStack_14.z = (int)ROUND((this_ptr->base).location.position.z * 256.0f);
    g_FlatShadingLightLevel =
         core_dcamera_cpp_CDemonCamera_getFogValueAtPosition_FUN_004475a0
                   (g_CurrentSceneCamera,&CStack_14,(SProjectedVertex *)0x0);
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004544d0
              (&this_ptr->model,0.0,-1);
    g_CDemonSetPtr->per_pixel_lighting_enabled = 0;
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00409f60(&this_ptr->base);
  return;
}
