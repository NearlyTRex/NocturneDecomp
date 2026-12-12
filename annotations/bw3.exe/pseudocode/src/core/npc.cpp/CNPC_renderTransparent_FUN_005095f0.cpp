// Name: core_npc.cpp_CNPC_renderTransparent_FUN_005095f0
// Address: 005095f0
// Address Range: [[005095f0, 005097fc]]
// Convention: __cdecl
// Signature: int __cdecl core_npc_cpp_CNPC_renderTransparent_FUN_005095f0(CNPC *this_ptr)

#include "nocturne.h"

int __cdecl core_npc_cpp_CNPC_renderTransparent_FUN_005095f0(CNPC *this_ptr)

{
  CDeformableModelInstance *this_ptr_00;
  float fVar1;
  float fVar2;
  CDemonRenderer *this_ptr_01;
  int iVar3;
  CNPC *pCVar4;
  CBoundingBox3D *pCVar5;
  float *pfVar6;
  byte bVar7;
  double dVar8;
  int skip_shadow_test;
  CBoundingBox3D CStack_2c;
  
  bVar7 = 0;
  if (((this_ptr->fade_state != -1) || ((this_ptr->base).is_spectral != 0)) ||
     ((this_ptr->base).additive != 0)) {
    if (((this_ptr->base).is_spectral != 0) &&
       (iVar3 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                          (g_CEventListPtr,"heroCanSee"), iVar3 == 0)) {
      return 0;
    }
    if (this_ptr->pool_me == 0) {
      if (0.0 < this_ptr->fade_timer) {
        if (this_ptr->fade_state == 0) {
          fVar1 = (this_ptr->fade_timer / this_ptr->fade_time) * 65535.0f;
        }
        else {
          fVar1 = (1.0 - this_ptr->fade_timer / this_ptr->fade_time) * (float)65535;
        }
        dVar8 = round((double)fVar1);
        this_ptr->fade_alpha = (int)ROUND(dVar8);
        iVar3 = 0;
        if (0 < (this_ptr->base).cloth_list.count) {
          fVar1 = (float)1.5873015873015899e-05;
          fVar2 = (float)-2535;
          pCVar4 = this_ptr;
          do {
            iVar3 = iVar3 + 1;
            (pCVar4->base).cloth_list.cloths[0]->weight =
                 ((float)this_ptr->fade_alpha + fVar2) * fVar1;
            pCVar4 = (CNPC *)((pCVar4->base).base.actor_name + 4);
          } while (iVar3 < (this_ptr->base).cloth_list.count);
        }
      }
      core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0((CDemonActor *)this_ptr);
      skip_shadow_test = 0;
      (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_2c);
      pCVar5 = &CStack_2c;
      pfVar6 = (float *)&stack0xffffffbc;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar6 = (pCVar5->min).x;
        pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
        pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
      }
      iVar3 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0
                        ((CBoundingBox3D *)&stack0xffffffbc,skip_shadow_test);
      this_ptr_01 = g_CDemonRenderer_PTR_005f2afc;
      if (iVar3 != 0) {
        iVar3 = this_ptr->fade_alpha;
        (this_ptr->base).was_rendered_opaque = 1;
        engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0(this_ptr_01,iVar3);
        engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0
                  (g_CDemonRenderer_PTR_005f2afc,(uint)((this_ptr->base).additive != 0));
        engine_drender_cpp_CDemonRenderer_setTextureCaptureMode_FUN_0046e120
                  (g_CDemonRenderer_PTR_005f2afc,1);
        this_ptr_00 = &(this_ptr->base).model;
        core_skeleton_cpp_CDeformableModelInstance_renderWithOptions_FUN_0054e3a0
                  (this_ptr_00,-1,0x2e7,1,0);
        engine_drender_cpp_CDemonRenderer_processCapturedFaces_FUN_0046e4e0
                  (g_CDemonRenderer_PTR_005f2afc);
        if (g_RenderMotionDebug != 0) {
          core_motion_cpp_CMotionController_render_FUN_004fcdc0
                    (&this_ptr_00->base,(CDemonActor *)this_ptr);
        }
      }
      core_cloth_cpp_CClothList_render_FUN_0043fc50
                (&(this_ptr->base).cloth_list,(CDeformableModelInstance *)0x0);
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830((CDemonActor *)this_ptr);
      return (this_ptr->base).was_rendered_opaque;
    }
  }
  return 0;
}
