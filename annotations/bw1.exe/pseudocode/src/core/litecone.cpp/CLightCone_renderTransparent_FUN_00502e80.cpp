// Name: core_litecone.cpp_CLightCone_renderTransparent_FUN_00502e80
// Address: 00502e80
// Address Range: [[00502e80, 00502f1a]]
// Convention: __cdecl
// Signature: int __cdecl core_litecone_cpp_CLightCone_renderTransparent_FUN_00502e80(CLightCone *this_ptr)

#include "nocturne.h"

int __cdecl core_litecone_cpp_CLightCone_renderTransparent_FUN_00502e80(CLightCone *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D CStack_34;
  CBoundingBox3D CStack_1c;
  
  bVar4 = 0;
  if (this_ptr->state != 0) {
    iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                      (g_CDemonRenderer_PTR_00612560);
    if (iVar1 == 0) {
      core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
      skip_shadow_test = 0;
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_34);
      pCVar2 = &CStack_34;
      pCVar3 = &CStack_1c;
      for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
        (pCVar3->min).x = (pCVar2->min).x;
        pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
      }
      iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_1c,skip_shadow_test);
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
      if (iVar1 != 0) {
        core_dlight_cpp_renderConeLightGeometry_FUN_00465890
                  (&(this_ptr->base).location.position,&(this_ptr->base).orient.vec,this_ptr->fov,
                   this_ptr->falloff);
      }
      return iVar1;
    }
  }
  return 0;
}
