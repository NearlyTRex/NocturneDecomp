// Name: core_shadow.cpp_CShadow_renderTransparent_FUN_00545710
// Address: 00545710
// Address Range: [[00545710, 00545906]]
// Convention: __cdecl
// Signature: int __cdecl core_shadow_cpp_CShadow_renderTransparent_FUN_00545710(CShadow *this_ptr)

#include "nocturne.h"

int __cdecl core_shadow_cpp_CShadow_renderTransparent_FUN_00545710(CShadow *this_ptr)

{
  CDeformableModelInstance *this_ptr_00;
  CHero *pCVar1;
  CDemonRenderer *this_ptr_01;
  int iVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  double dVar7;
  float afStackY_101c [1000];
  CBoundingBox3D CStack_50;
  float fStack_34;
  float afStack_30 [4];
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar6 = 0;
  core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&(this_ptr->base).base.model.base)
  ;
  iVar3 = g_INT_01d5ba14;
  iVar2 = g_FastSqrtMagic;
  pCVar1 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
  if (pCVar1 != (CHero *)0x0) {
    fStack_34 = (this_ptr->base).base.base.location.position.x -
                (pCVar1->base).base.location.position.x;
    afStack_30[0] =
         (this_ptr->base).base.base.location.position.y - (pCVar1->base).base.location.position.y;
    afStack_30[1] =
         (this_ptr->base).base.base.location.position.z - (pCVar1->base).base.location.position.z;
    afStack_30[2] = fStack_34;
    afStack_30[(uint)bVar6 * -2 + 3] = afStack_30[(uint)bVar6 * -2];
    afStack_30[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
         afStack_30[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
    fStack_14 = fStack_20 * fStack_20 +
                afStack_30[2] * afStack_30[2] + afStack_30[3] * afStack_30[3];
    (this_ptr->base).base.was_rendered_opaque = 0;
    fStack_1c = (float)(((int)fStack_14 >> 1) + iVar2);
    fStack_18 = g_CHero_PTR_ARRAY_01d5ba04[iVar3]->light_radius;
    if (fStack_18 < fStack_1c) {
      this_ptr->fade_alpha = 0;
    }
    else {
      dVar7 = round
                        ((double)(((fStack_18 - fStack_1c) / fStack_18) * (float)65535))
      ;
      this_ptr->fade_alpha = (int)ROUND(dVar7);
    }
    iVar2 = (this_ptr->base).pool_me;
    if (iVar2 == 0) {
      core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0((CDemonActor *)this_ptr);
      (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_50)
      ;
      pCVar4 = &CStack_50;
      pfVar5 = (float *)&stack0xffffff98;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar5 = (pCVar4->min).x;
        pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
        pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
      }
      iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0
                        ((CBoundingBox3D *)&stack0xffffff98,iVar2);
      this_ptr_01 = g_CDemonRenderer_PTR_005f2afc;
      if (iVar2 != 0) {
        iVar2 = this_ptr->fade_alpha;
        (this_ptr->base).base.was_rendered_opaque = 1;
        engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0(this_ptr_01,iVar2);
        engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,0)
        ;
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
        core_charactr_cpp_CCharacter_renderFlames_FUN_0042f6f0((CCharacter *)this_ptr);
      }
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830((CDemonActor *)this_ptr);
      return (this_ptr->base).base.was_rendered_opaque;
    }
  }
  return 0;
}
