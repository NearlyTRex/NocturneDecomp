// Name: core_succubus.cpp_CSuccubus_renderOpaque_FUN_0056fe50
// Address: 0056fe50
// Address Range: [[0056fe50, 0056ffe6]]
// Convention: __cdecl
// Signature: int __cdecl core_succubus_cpp_CSuccubus_renderOpaque_FUN_0056fe50(CSuccubus *this_ptr)

#include "nocturne.h"

int __cdecl core_succubus_cpp_CSuccubus_renderOpaque_FUN_0056fe50(CSuccubus *this_ptr)

{
  CDeformableModelInstance *model_ptr;
  CMorph *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D CStack_3c;
  CBoundingBox3D CStack_24;
  int iStack_c;
  
  bVar4 = 0;
  iStack_c = engine_drender_cpp_CDemonRenderer_getAlphaMask_FUN_0046bc80
                       (g_CDemonRenderer_PTR_0060b280);
  if (iStack_c == 0) {
    (this_ptr->base).base.was_rendered_opaque = 0;
  }
  if ((this_ptr->base).base.render_active == 0) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0((CDemonActor *)this_ptr);
    iVar5 = 0;
    (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_3c);
    pCVar2 = &CStack_3c;
    pCVar3 = &CStack_24;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pCVar3->min).x = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_24,iVar5);
    if (iVar1 != 0) {
      model_ptr = &this_ptr->hotdemon_model;
      (this_ptr->base).base.was_rendered_opaque = 1;
      if (iStack_c == 0) {
        if (this_ptr->morph_started == 0) {
          core_charactr_cpp_CCharacter_renderCharacter_FUN_00424bd0((CCharacter *)this_ptr);
        }
        else {
          this_ptr_00 = &this_ptr->morph;
          core_morph_cpp_CMorph_updateModelFromDeformable_FUN_005b7150
                    (this_ptr_00,0,&(this_ptr->base).base.model,0);
          core_morph_cpp_CMorph_updateModelFromDeformable_FUN_005b7150(this_ptr_00,1,model_ptr,0);
          core_morph_cpp_CMorph_updateModelFromKeyframed_FUN_005b7190
                    (this_ptr_00,1,&(this_ptr->hotdemon_cloth_list).cloths[0]->model,0,1);
          core_morph_cpp_CMorph_updateModelFromKeyframed_FUN_005b7190
                    (this_ptr_00,1,&(this_ptr->hotdemon_cloth_list).cloths[0]->model,0,2);
          core_morph_cpp_CMorph_render_FUN_005b76a0
                    (this_ptr_00,this_ptr->morph_timer / 4.0f);
        }
      }
      else {
        core_skeleton_cpp_CDeformableModelInstance_renderWithOptions_FUN_00547170
                  (model_ptr,-1,0xffffffff,1,0);
        core_cloth_cpp_CClothList_render_FUN_005b17d0(&this_ptr->hotdemon_cloth_list,model_ptr);
      }
      if ((g_RenderMotionDebug != 0) &&
         (iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                            (g_CDemonRenderer_PTR_0060b280), iVar5 == 0)) {
        core_motion_cpp_CMotionController_render_FUN_005042e0
                  (&(this_ptr->base).base.model.base,(CDemonActor *)this_ptr);
        (*((this_ptr->base).base.base.vtable._ub)->renderTargetPoints)((CDemonActor *)this_ptr);
      }
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10((CDemonActor *)this_ptr);
    return iVar1;
  }
  return 0;
}
