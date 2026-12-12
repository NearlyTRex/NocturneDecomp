// Name: core_lever.cpp_CLever_renderOpaque_FUN_004e0690
// Address: 004e0690
// Address Range: [[004e0690, 004e072c]]
// Convention: __cdecl
// Signature: int __cdecl core_lever_cpp_CLever_renderOpaque_FUN_004e0690(CLever *this_ptr)

#include "nocturne.h"

int __cdecl core_lever_cpp_CLever_renderOpaque_FUN_004e0690(CLever *this_ptr)

{
  CKeyFramedModel *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  byte bVar5;
  int iVar6;
  CBoundingBox3D CStack_44;
  CBoundingBox3D CStack_2c;
  int iStack_14;
  
  bVar5 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
  iVar6 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_2c);
  pCVar3 = &CStack_2c;
  pCVar4 = &CStack_44;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar4->min).x = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
  }
  iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_44,iVar6);
  if (iVar2 == 0) {
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
    return 0;
  }
  iVar6 = -1;
  pCVar1 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_004625a0(&this_ptr->model);
  iStack_14 = pCVar1->frame_count + -1;
  core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
            (&this_ptr->model,(float)iStack_14 * this_ptr->param,iVar6);
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
  return iVar2;
}
