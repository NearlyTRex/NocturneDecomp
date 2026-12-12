// Name: core_vessel.cpp_CCryptVessel_renderOpaque_FUN_00576c90
// Address: 00576c90
// Address Range: [[00576c90, 00576e02]]
// Convention: __cdecl
// Signature: int __cdecl core_vessel_cpp_CCryptVessel_renderOpaque_FUN_00576c90(CCryptVessel *this_ptr)

#include "nocturne.h"

int __cdecl core_vessel_cpp_CCryptVessel_renderOpaque_FUN_00576c90(CCryptVessel *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  double dVar5;
  int skip_shadow_test;
  CBoundingBox3D CStack_48;
  CBoundingBox3D CStack_30;
  CVector3f *pCStack_14;
  
  bVar4 = 0;
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
            (g_CDemonRenderer_PTR_005f2afc,&(this_ptr->base).location.position);
  pCStack_14 = (CVector3f *)&(this_ptr->base).orient;
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
            (g_CDemonRenderer_PTR_005f2afc,pCStack_14,(CVector3f *)0x0);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_30);
  pCVar2 = &CStack_30;
  pCVar3 = &CStack_48;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_48,skip_shadow_test);
  this_ptr->is_visible = iVar1;
  engine_drender_cpp_pop_FUN_0046d080();
  if (this_ptr->is_visible == 0) {
    return this_ptr->is_visible;
  }
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
            (g_CDemonRenderer_PTR_005f2afc,pCStack_14,(CVector3f *)0x0);
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
            (g_CDemonRenderer_PTR_005f2afc,0xffff);
  if ((this_ptr->state == 3) || ((double)this_ptr->timer <= 0.0)) {
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
              (&this_ptr->model,0.0,-1);
  }
  else {
    dVar5 = round
                      (65535 - (double)this_ptr->timer * 65535);
    CStack_30.max.z = (float)(int)ROUND(dVar5);
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
              (g_CDemonRenderer_PTR_005f2afc,(int)CStack_30.max.z);
    engine_drender_cpp_CDemonRenderer_setTextureCaptureMode_FUN_0046e120
              (g_CDemonRenderer_PTR_005f2afc,0);
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540
              (&this_ptr->model,0.0,0x2e7);
    engine_drender_cpp_CDemonRenderer_processCapturedFaces_FUN_0046e4e0
              (g_CDemonRenderer_PTR_005f2afc);
  }
  engine_drender_cpp_pop_FUN_0046d080();
  return this_ptr->is_visible;
}
