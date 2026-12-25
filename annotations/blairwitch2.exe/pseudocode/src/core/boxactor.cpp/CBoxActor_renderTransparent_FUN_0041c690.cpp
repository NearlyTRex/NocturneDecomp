// Name: core_boxactor.cpp_CBoxActor_renderTransparent_FUN_0041c690
// Address: 0041c690
// Address Range: [[0041c690, 0041c78e]]
// Convention: __cdecl
// Signature: int __cdecl core_boxactor_cpp_CBoxActor_renderTransparent_FUN_0041c690(CBoxActor *this_ptr)

#include "nocturne.h"

int __cdecl core_boxactor_cpp_CBoxActor_renderTransparent_FUN_0041c690(CBoxActor *this_ptr)

{
  CKeyFramedModel *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  byte bVar5;
  int skip_shadow_test;
  CBoundingBox3D CStack_38;
  CBoundingBox3D CStack_20;
  
  bVar5 = 0;
  pCVar1 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_0044fd20(&this_ptr->model);
  if (pCVar1->poly_count < 1) {
    return 0;
  }
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
            (g_CDemonRenderer_PTR_0060b27c,&(this_ptr->base).location.position);
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350
            (g_CDemonRenderer_PTR_0060b27c,&(this_ptr->base).orient.vec,(CVector3f *)0x0);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_38);
  pCVar3 = &CStack_38;
  pCVar4 = &CStack_20;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar4->min).x = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
  }
  iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_20,skip_shadow_test);
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
            (g_CDemonRenderer_PTR_0060b280,0xffff);
  if (this_ptr->dont_use_normals != 0) {
    g_CDemonSetPtr->disable_directional_lighting = 1;
  }
  if (iVar2 != 0) {
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
              (&this_ptr->model,this_ptr->anim_frame,-1);
  }
  if (this_ptr->dont_use_normals != 0) {
    g_CDemonSetPtr->disable_directional_lighting = 0;
  }
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(g_CDemonRenderer_PTR_0060b27c);
  return iVar2;
}
