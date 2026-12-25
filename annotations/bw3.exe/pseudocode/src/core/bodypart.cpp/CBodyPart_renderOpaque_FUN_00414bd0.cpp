// Name: core_bodypart.cpp_CBodyPart_renderOpaque_FUN_00414bd0
// Address: 00414bd0
// Address Range: [[00414bd0, 00414d37]]
// Convention: __cdecl
// Signature: int __cdecl core_bodypart_cpp_CBodyPart_renderOpaque_FUN_00414bd0(CBodyPart *this_ptr)

#include "nocturne.h"

int __cdecl core_bodypart_cpp_CBodyPart_renderOpaque_FUN_00414bd0(CBodyPart *this_ptr)

{
  SBodyPartModel *pSVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  CVector3f *euler_angles;
  byte bVar5;
  int skip_shadow_test;
  CBoundingBox3D CStack_38;
  CBoundingBox3D CStack_20;
  SBodyPartModel *pSStack_8;
  
  bVar5 = 0;
  if (this_ptr->render_in_background < 2) {
    g_CDemonSetPtr->disable_directional_lighting = this_ptr->dont_use_normals;
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_38);
    pCVar3 = &CStack_38;
    pCVar4 = &CStack_20;
    for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
      (pCVar4->min).x = (pCVar3->min).x;
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
      pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
    }
    iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_20,skip_shadow_test);
    this_ptr->is_visible = iVar2;
    if (iVar2 != 0) {
      if ((this_ptr->transparent_geometry_flag == 0) ||
         (iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540
                            (g_CDemonRenderer_PTR_005f2afc), iVar2 != 0)) {
        core_bodypart_cpp_CBodyPart_renderGeometry_FUN_00414a60(this_ptr,-1);
      }
      iVar2 = 0;
      if (0 < this_ptr->attached_model_count) {
        pSStack_8 = this_ptr->attached_models;
        pSVar1 = this_ptr->attached_models;
        euler_angles = &this_ptr->attached_models[0].euler_angles;
        do {
          engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
                    (g_CDemonRenderer_PTR_005f2afc,euler_angles,&pSStack_8[iVar2].position_offset);
          core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
                    (&pSVar1->model,0.0,-1);
          iVar2 = iVar2 + 1;
          euler_angles = (CVector3f *)&euler_angles[0x21].z;
          pSVar1 = (SBodyPartModel *)(&pSVar1->model + 1);
          engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
        } while (iVar2 < this_ptr->attached_model_count);
      }
    }
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
    g_CDemonSetPtr->disable_directional_lighting = 0;
    return this_ptr->is_visible;
  }
  if ((this_ptr->is_visible != 0) && (0 < this_ptr->fire_count)) {
    return 1;
  }
  return 0;
}
