// Name: core_trap.cpp_CTrap_renderOpaque_FUN_0059a010
// Address: 0059a010
// Address Range: [[0059a010, 0059a0b6]]
// Convention: __cdecl
// Signature: int __cdecl core_trap_cpp_CTrap_renderOpaque_FUN_0059a010(CTrap *this_ptr)

#include "nocturne.h"

int __cdecl core_trap_cpp_CTrap_renderOpaque_FUN_0059a010(CTrap *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  float animation_frame;
  int skip_shadow_test;
  CBoundingBox3D CStack_40;
  CBoundingBox3D CStack_28;
  
  bVar4 = 0;
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_004837b0
            (g_CDemonRenderer_PTR_00612560,&(this_ptr->base).location.position);
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00483850
            (g_CDemonRenderer_PTR_00612560,&(this_ptr->base).orient.vec,(CVector3f *)0x0);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_28);
  pCVar2 = &CStack_28;
  pCVar3 = &CStack_40;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_40,skip_shadow_test);
  if (iVar1 != 0) {
    if (this_ptr->wolf_in_trap == (CWerewolf *)0x0) {
      animation_frame = 0.0;
    }
    else {
      animation_frame = 3.0;
    }
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
              (&this_ptr->model,animation_frame,-1);
  }
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
  return iVar1;
}
