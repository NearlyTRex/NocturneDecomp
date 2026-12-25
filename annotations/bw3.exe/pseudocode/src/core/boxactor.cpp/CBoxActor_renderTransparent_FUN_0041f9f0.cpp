// Name: core_boxactor.cpp_CBoxActor_renderTransparent_FUN_0041f9f0
// Address: 0041f9f0
// Address Range: [[0041f9f0, 0041fb20]]
// Convention: __cdecl
// Signature: int __cdecl core_boxactor_cpp_CBoxActor_renderTransparent_FUN_0041f9f0(CBoxActor *this_ptr)

#include "nocturne.h"

int __cdecl core_boxactor_cpp_CBoxActor_renderTransparent_FUN_0041f9f0(CBoxActor *this_ptr)

{
  CKeyFramedModel *pCVar1;
  int iVar2;
  float *pfVar3;
  CBoundingBox3D *pCVar4;
  byte bVar5;
  double dVar6;
  int skip_shadow_test;
  CBoundingBox3D CStack_24;
  
  bVar5 = 0;
  pCVar1 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_004625a0(&this_ptr->model);
  if (0 < pCVar1->poly_count) {
    if (0.0 <= this_ptr->fade_timer) {
      dVar6 = round
                        ((double)((this_ptr->fade_timer / this_ptr->fade_time) * 65536.0f));
      this_ptr->fade_alpha = (int)ROUND(dVar6);
    }
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
              (g_CDemonRenderer_PTR_005f2af8,&(this_ptr->base).location.position);
    engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
              (g_CDemonRenderer_PTR_005f2af8,&(this_ptr->base).orient.vec,(CVector3f *)0x0);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)
              (&this_ptr->base,(CBoundingBox3D *)&stack0xffffffc4);
    pfVar3 = (float *)&stack0xffffffc4;
    pCVar4 = &CStack_24;
    for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
      (pCVar4->min).x = *pfVar3;
      pfVar3 = pfVar3 + (uint)bVar5 * -2 + 1;
      pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
    }
    iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_24,skip_shadow_test);
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
              (g_CDemonRenderer_PTR_005f2afc,this_ptr->fade_alpha);
    if (this_ptr->dont_use_normals != 0) {
      g_CDemonSetPtr->disable_directional_lighting = 1;
    }
    if (iVar2 != 0) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
                (&this_ptr->model,this_ptr->anim_frame,-1);
    }
    if (this_ptr->dont_use_normals != 0) {
      g_CDemonSetPtr->disable_directional_lighting = 0;
    }
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2af8);
    return iVar2;
  }
  return 0;
}
