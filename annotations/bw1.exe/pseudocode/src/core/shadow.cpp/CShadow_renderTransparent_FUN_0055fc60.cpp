// Name: core_shadow.cpp_CShadow_renderTransparent_FUN_0055fc60
// Address: 0055fc60
// Address Range: [[0055fc60, 0055fdfe]]
// Convention: __cdecl
// Signature: int __cdecl core_shadow_cpp_CShadow_renderTransparent_FUN_0055fc60(CShadow *this_ptr)

#include "nocturne.h"

int __cdecl core_shadow_cpp_CShadow_renderTransparent_FUN_0055fc60(CShadow *this_ptr)

{
  CDeformableModelInstance *this_ptr_00;
  CDemonRenderer *this_ptr_01;
  CEventList *this_ptr_02;
  SMotion *pSVar1;
  int iVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  CBoundingBox3D *pCVar5;
  byte bVar6;
  int iVar7;
  CBoundingBox3D CStack_3c;
  CBoundingBox3D CStack_24;
  
  bVar6 = 0;
  pSVar1 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                     (&(this_ptr->base).base.model.base);
  this_ptr_02 = g_CEventListPtr;
  iVar3 = pSVar1->state_index;
  (this_ptr->base).base.was_rendered_opaque = 0;
  iVar2 = core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                    (this_ptr_02,"heroCanSee");
  iVar7 = 0;
  if (iVar2 != 0) {
    if ((this_ptr->base).pool_me != 0) {
      return 0;
    }
    if ((((iVar3 != 0x16) && (iVar3 != 0xf)) && (iVar3 != 0x10)) &&
       ((iVar3 != 0x11 && (iVar3 != 0x12)))) {
      core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0((CCharacter *)this_ptr);
      return (this_ptr->base).base.was_rendered_opaque;
    }
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0((CDemonActor *)this_ptr);
    iVar7 = 0;
    (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_24);
    pCVar4 = &CStack_24;
    pCVar5 = &CStack_3c;
    for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
      (pCVar5->min).x = (pCVar4->min).x;
      pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
      pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar6 * -2 + 1) * 4);
    }
    iVar3 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_3c,iVar7);
    this_ptr_01 = g_CDemonRenderer_PTR_00612560;
    if (iVar3 != 0) {
      iVar3 = this_ptr->fade_alpha;
      (this_ptr->base).base.was_rendered_opaque = 1;
      engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_00483de0(this_ptr_01,iVar3);
      engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_00483dd0(g_CDemonRenderer_PTR_00612560,0);
      engine_drender_cpp_CDemonRenderer_setTextureCaptureMode_FUN_00484a40
                (g_CDemonRenderer_PTR_00612560,1);
      this_ptr_00 = &(this_ptr->base).base.model;
      core_skeleton_cpp_CDeformableModelInstance_renderWithOptions_FUN_00569810
                (this_ptr_00,-1,0x2e7,1,0);
      engine_drender_cpp_CDemonRenderer_processCapturedFaces_FUN_00484e00
                (g_CDemonRenderer_PTR_00612560);
      if (g_RenderMotionDebug != 0) {
        core_motion_cpp_CMotionController_render_FUN_005254b0
                  (&this_ptr_00->base,(CDemonActor *)this_ptr);
      }
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0((CDemonActor *)this_ptr);
    if (this_ptr->corona_added != 0) {
      core_set_cpp_CDemonSet_removeCoronaGlobe_FUN_00551990(g_CDemonSetPtr,&g_CDemonGlobe_0269cbb0);
    }
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_00483de0
              (g_CDemonRenderer_PTR_00612560,65000);
    iVar7 = (this_ptr->base).base.was_rendered_opaque;
  }
  return iVar7;
}
