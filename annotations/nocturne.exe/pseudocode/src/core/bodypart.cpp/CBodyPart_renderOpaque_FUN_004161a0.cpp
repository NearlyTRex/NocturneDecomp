// Name: core_bodypart.cpp_CBodyPart_renderOpaque_FUN_004161a0
// Address: 004161a0
// Address Range: [[004161a0, 004162f7]]
// Convention: __cdecl
// Signature: int __cdecl core_bodypart_cpp_CBodyPart_renderOpaque_FUN_004161a0(CBodyPart *this_ptr)

#include "nocturne.h"

int __cdecl core_bodypart_cpp_CBodyPart_renderOpaque_FUN_004161a0(CBodyPart *this_ptr)

{
  SBodyPartModel *pSVar1;
  CBoundingBox3D *this_ptr_00;
  CVector3f *euler_angles;
  int iVar2;
  CBoundingBox3D local_20;
  SBodyPartModel *pSStack_8;
  
  if (this_ptr->render_in_background < 2) {
    g_CDemonSetPtr->disable_directional_lighting = this_ptr->dont_use_normals;
    core_actor_cpp_CDemonActor_setupRenderState_FUN_00409f20(&this_ptr->base);
    iVar2 = 0;
    this_ptr_00 = (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_20);
    iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041ceb0(this_ptr_00,iVar2);
    this_ptr->is_visible = iVar2;
    if (iVar2 != 0) {
      if ((this_ptr->transparent_geometry_flag == 0) ||
         (iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00461090
                            (g_CDemonRenderer_PTR_005ae704), iVar2 != 0)) {
        core_bodypart_cpp_CBodyPart_renderGeometry_FUN_00416030(this_ptr,-1);
      }
      iVar2 = 0;
      if (0 < this_ptr->attached_model_count) {
        pSStack_8 = this_ptr->attached_models;
        pSVar1 = this_ptr->attached_models;
        euler_angles = &this_ptr->attached_models[0].euler_angles;
        do {
          engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00460aa0
                    (g_CDemonRenderer_PTR_005ae704,euler_angles,&pSStack_8[iVar2].position_offset);
          core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004544d0
                    (&pSVar1->model,0.0,-1);
          iVar2 = iVar2 + 1;
          euler_angles = (CVector3f *)&euler_angles[0x21].z;
          pSVar1 = (SBodyPartModel *)(&pSVar1->model + 1);
          engine_drender_cpp_CDemonRenderer_matrixPop_FUN_00460bf0(g_CDemonRenderer_PTR_005ae704);
        } while (iVar2 < this_ptr->attached_model_count);
      }
    }
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_00460bf0(g_CDemonRenderer_PTR_005ae704);
    g_CDemonSetPtr->disable_directional_lighting = 0;
    return this_ptr->is_visible;
  }
  if ((this_ptr->is_visible != 0) && (0 < this_ptr->fire_count)) {
    return 1;
  }
  return 0;
}
