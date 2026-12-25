// Name: core_vessel.cpp_CCryptVessel_renderOpaque_FUN_00585810
// Address: 00585810
// Address Range: [[00585810, 00585982]]
// Convention: __cdecl
// Signature: int __cdecl core_vessel_cpp_CCryptVessel_renderOpaque_FUN_00585810(CCryptVessel *this_ptr)

#include "nocturne.h"

int __cdecl core_vessel_cpp_CCryptVessel_renderOpaque_FUN_00585810(CCryptVessel *this_ptr)

{
  CDemonRenderer *this_ptr_00;
  int iVar1;
  CVector3f *unaff_EBP;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  double dVar5;
  int skip_shadow_test;
  byte auStack_4c [28];
  CBoundingBox3D CStack_30;
  int iStack_18;
  UOrientationVector *pUStack_14;
  
  bVar4 = 0;
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
            (g_CDemonRenderer_PTR_0060b280,&(this_ptr->base).location.position);
  pUStack_14 = &(this_ptr->base).orient;
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350
            (g_CDemonRenderer_PTR_0060b280,&pUStack_14->vec,(CVector3f *)0x0);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_30);
  pCVar2 = &CStack_30;
  pfVar3 = (float *)(auStack_4c + 4);
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840
                    ((CBoundingBox3D *)(auStack_4c + 4),skip_shadow_test);
  this_ptr_00 = g_CDemonRenderer_PTR_0060b280;
  this_ptr->is_visible = iVar1;
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(this_ptr_00);
  if (this_ptr->is_visible == 0) {
    return this_ptr->is_visible;
  }
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350
            (g_CDemonRenderer_PTR_0060b280,unaff_EBP,(CVector3f *)0x0);
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
            (g_CDemonRenderer_PTR_0060b280,0xffff);
  if ((this_ptr->state == 3) ||
     (auStack_4c._0_8_ = (ulonglong)this_ptr->timer, (double)auStack_4c._0_8_ <= 0.0)) {
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
              (&this_ptr->model,0.0,-1);
  }
  else {
    dVar5 = round
                      (65535 - (double)auStack_4c._0_8_ * 65535);
    iStack_18 = (int)ROUND(dVar5);
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
              (g_CDemonRenderer_PTR_0060b280,iStack_18);
    engine_drender_cpp_CDemonRenderer_setTextureCaptureMode_FUN_0046c540
              (g_CDemonRenderer_PTR_0060b280,0);
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
              (&this_ptr->model,0.0,0x2e7);
    engine_drender_cpp_CDemonRenderer_processCapturedFaces_FUN_0046c900
              (g_CDemonRenderer_PTR_0060b280);
  }
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(g_CDemonRenderer_PTR_0060b280);
  return this_ptr->is_visible;
}
