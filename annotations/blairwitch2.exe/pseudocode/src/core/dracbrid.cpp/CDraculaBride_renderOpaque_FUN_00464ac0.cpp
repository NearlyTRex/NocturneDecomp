// Name: core_dracbrid.cpp_CDraculaBride_renderOpaque_FUN_00464ac0
// Address: 00464ac0
// Address Range: [[00464ac0, 00464cb3]]
// Convention: __cdecl
// Signature: int __cdecl core_dracbrid_cpp_CDraculaBride_renderOpaque_FUN_00464ac0(CDraculaBride *this_ptr)

#include "nocturne.h"

int __cdecl core_dracbrid_cpp_CDraculaBride_renderOpaque_FUN_00464ac0(CDraculaBride *this_ptr)

{
  int iVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  byte bVar5;
  uint render_flags;
  double dVar6;
  float fStack_48;
  CBoundingBox3D CStack_44;
  CBoundingBox3D CStack_2c;
  
  bVar5 = 0;
  iVar1 = engine_drender_cpp_CDemonRenderer_getAlphaMask_FUN_0046bc80(g_CDemonRenderer_PTR_0060b280)
  ;
  if (iVar1 == 0) {
    (this_ptr->base).base.was_rendered_opaque = 0;
  }
  if (this_ptr->mist_state != 2) {
    iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                      (g_CDemonRenderer_PTR_0060b280);
    if ((((iVar2 == 0) || (this_ptr->mist_state == 0)) && (iVar1 == 0)) &&
       ((this_ptr->base).base.render_active == 0)) {
      core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0((CDemonActor *)this_ptr);
      (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_2c)
      ;
      pCVar3 = &CStack_2c;
      pCVar4 = &CStack_44;
      for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
        (pCVar4->min).x = (pCVar3->min).x;
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
        pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
      }
      iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_44,iVar1);
      if (iVar1 != 0) {
        iVar2 = this_ptr->mist_state;
        (this_ptr->base).base.was_rendered_opaque = 1;
        if (iVar2 == 0) {
          if (this_ptr->exploded == 0) {
            core_charactr_cpp_CCharacter_renderCharacter_FUN_00424bd0((CCharacter *)this_ptr);
          }
        }
        else {
          if (iVar2 == 1) {
            fStack_48 = (1.0 - this_ptr->vanish_timer) / 1.0f;
          }
          else {
            fStack_48 = ((float)0.5 - this_ptr->vanish_timer) / 1.0f;
            if (fStack_48 < 0.0) {
              fStack_48 = 0.0;
            }
          }
          dVar6 = (double)fStack_48;
          if (0.0 < dVar6) {
            engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0
                      (g_CDemonRenderer_PTR_0060b280,0);
            engine_drender_cpp_CDemonRenderer_setRenderAlphaNormalized_FUN_0046b8f0
                      (g_CDemonRenderer_PTR_0060b280,fStack_48);
            engine_drender_cpp_CDemonRenderer_setTextureCaptureMode_FUN_0046c540
                      (g_CDemonRenderer_PTR_0060b280,1);
            if (dVar6 <= 0.5) {
              render_flags = 0x267;
            }
            else {
              render_flags = 0x2e7;
            }
            core_skeleton_cpp_CDeformableModelInstance_renderWithOptions_FUN_00547170
                      (&(this_ptr->base).base.model,-1,render_flags,1,0);
            engine_drender_cpp_CDemonRenderer_processCapturedFaces_FUN_0046c900
                      (g_CDemonRenderer_PTR_0060b280);
          }
        }
        if (g_RenderMotionDebug != 0) {
          iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                            (g_CDemonRenderer_PTR_0060b280);
          if (iVar2 == 0) {
            core_motion_cpp_CMotionController_render_FUN_005042e0
                      (&(this_ptr->base).base.model.base,(CDemonActor *)this_ptr);
            (*((this_ptr->base).base.base.vtable._ub)->renderTargetPoints)((CDemonActor *)this_ptr);
          }
        }
      }
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10((CDemonActor *)this_ptr);
      return iVar1;
    }
  }
  return 0;
}
