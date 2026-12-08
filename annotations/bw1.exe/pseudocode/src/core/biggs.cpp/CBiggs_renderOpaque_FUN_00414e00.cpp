// Name: core_biggs.cpp_CBiggs_renderOpaque_FUN_00414e00
// Address: 00414e00
// Address Range: [[00414e00, 00414f20]]
// Convention: __cdecl
// Signature: int __cdecl core_biggs_cpp_CBiggs_renderOpaque_FUN_00414e00(CBiggs *this_ptr)

#include "nocturne.h"

int __cdecl core_biggs_cpp_CBiggs_renderOpaque_FUN_00414e00(CBiggs *this_ptr)

{
  CMorph *this_ptr_00;
  CKeyFramedModel *model_ptr;
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  int part_index;
  CBoundingBox3D CStack_38;
  CBoundingBox3D CStack_20;
  
  bVar4 = 0;
  if ((this_ptr->base).base.render_active != 0) {
    return 0;
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0((CDemonActor *)this_ptr);
  iVar5 = 0;
  (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_38);
  pCVar2 = &CStack_38;
  pCVar3 = &CStack_20;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_20,iVar5);
  if (iVar1 != 0) {
    iVar5 = this_ptr->morphing;
    (this_ptr->base).base.was_rendered_opaque = 1;
    if (iVar5 == 0) {
      core_charactr_cpp_CCharacter_renderCharacter_FUN_0042e960((CCharacter *)this_ptr);
    }
    else {
      this_ptr_00 = &this_ptr->morph;
      core_morph_cpp_CMorph_updateModelFromDeformable_FUN_00523290
                (this_ptr_00,0,&(this_ptr->base).base.model,0);
      part_index = 0;
      iVar5 = 0;
      model_ptr = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_00468900(&this_ptr->model)
      ;
      core_morph_cpp_CMorph_updateModelFromKeyframed_FUN_005232d0
                (this_ptr_00,1,model_ptr,iVar5,part_index);
      core_morph_cpp_CMorph_render_FUN_005237e0
                (this_ptr_00,this_ptr->morph_timer / 4.0f);
    }
    if (g_RenderMotionDebug != 0) {
      iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                        (g_CDemonRenderer_PTR_00612560);
      if (iVar5 == 0) {
        core_motion_cpp_CMotionController_render_FUN_005254b0
                  (&(this_ptr->base).base.model.base,(CDemonActor *)this_ptr);
        (*((this_ptr->base).base.base.vtable._ub)->renderTargetPoints)((CDemonActor *)this_ptr);
      }
    }
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0((CDemonActor *)this_ptr);
  return iVar1;
}
