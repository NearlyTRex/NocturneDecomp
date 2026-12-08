// Name: core_hecaitmx.cpp_CHecaitomix_renderTransparent_FUN_00598480
// Address: 00598480
// Address Range: [[00598480, 00598588]]
// Convention: __cdecl
// Signature: int __cdecl core_hecaitmx_cpp_CHecaitomix_renderTransparent_FUN_00598480(CHecaitomix *this_ptr)

#include "nocturne.h"

int __cdecl core_hecaitmx_cpp_CHecaitomix_renderTransparent_FUN_00598480(CHecaitomix *this_ptr)

{
  CDeformableModelInstance *this_ptr_00;
  CDemonRenderer *this_ptr_01;
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_38;
  CBoundingBox3D CStack_20;
  
  bVar4 = 0;
  if ((this_ptr->base).pool_me != 0) {
    return 0;
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0((CDemonActor *)this_ptr);
  skip_shadow_test = 0;
  (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_20);
  pCVar2 = &CStack_20;
  pCVar3 = &CStack_38;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_38,skip_shadow_test);
  this_ptr_01 = g_CDemonRenderer_PTR_005f2afc;
  if (iVar1 != 0) {
    iVar1 = this_ptr->render_alpha;
    (this_ptr->base).base.was_rendered_opaque = 1;
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0(this_ptr_01,iVar1);
    engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,0);
    engine_drender_cpp_CDemonRenderer_setTextureCaptureMode_FUN_0046e120
              (g_CDemonRenderer_PTR_005f2afc,1);
    this_ptr_00 = &(this_ptr->base).base.model;
    core_skeleton_cpp_CDeformableModelInstance_renderWithOptions_FUN_0054e3a0
              (this_ptr_00,-1,0x2e7,1,0);
    engine_drender_cpp_CDemonRenderer_processCapturedFaces_FUN_0046e4e0
              (g_CDemonRenderer_PTR_005f2afc);
    if (g_RenderMotionDebug != 0) {
      core_motion_cpp_CMotionController_render_FUN_004fcdc0
                (&this_ptr_00->base,(CDemonActor *)this_ptr);
    }
    if (0.0 < (this_ptr->base).base.bind_time) {
      core_charactr_cpp_CCharacter_renderEthereal_FUN_0042f310((CCharacter *)this_ptr);
    }
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830((CDemonActor *)this_ptr);
  return (this_ptr->base).base.was_rendered_opaque;
}
