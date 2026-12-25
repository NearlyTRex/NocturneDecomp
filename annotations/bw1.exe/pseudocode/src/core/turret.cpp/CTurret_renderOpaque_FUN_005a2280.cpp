// Name: core_turret.cpp_CTurret_renderOpaque_FUN_005a2280
// Address: 005a2280
// Address Range: [[005a2280, 005a2391]]
// Convention: __cdecl
// Signature: int __cdecl core_turret_cpp_CTurret_renderOpaque_FUN_005a2280(CTurret *this_ptr)

#include "nocturne.h"

int __cdecl core_turret_cpp_CTurret_renderOpaque_FUN_005a2280(CTurret *this_ptr)

{
  CKeyFramedModel *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  byte bVar5;
  int iVar6;
  CBoundingBox3D CStack_44;
  CBoundingBox3D CStack_2c;
  float fStack_14;
  
  bVar5 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0((CDemonActor *)this_ptr);
  iVar6 = 0;
  (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_44);
  pCVar3 = &CStack_44;
  pCVar4 = &CStack_2c;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar4->min).x = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
  }
  iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_2c,iVar6);
  if (iVar2 != 0) {
    iVar6 = -1;
    fStack_14 = core_turret_cpp_CTurret_getCurFrame_FUN_005a2ae0(this_ptr,0);
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
              (&(this_ptr->base).model,fStack_14,iVar6);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0((CDemonActor *)this_ptr);
  if (iVar2 != 0) {
    pCVar1 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_00468900(&this_ptr->model);
    if (0 < pCVar1->poly_count) {
      engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_004837b0
                (g_CDemonRenderer_PTR_00612560,&(this_ptr->base).base.location.position);
      engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00483850
                (g_CDemonRenderer_PTR_00612560,&(this_ptr->home_orient).vec,(CVector3f *)0x0);
      iVar6 = -1;
      fStack_14 = core_turret_cpp_CTurret_getCurFrame_FUN_005a2ae0(this_ptr,1);
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
                (&this_ptr->model,fStack_14,iVar6);
      engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
      return iVar2;
    }
  }
  return iVar2;
}
