// Name: core_boneguy.cpp_CBoneGuy_renderTransparent_FUN_00419b80
// Address: 00419b80
// Address Range: [[00419b80, 00419c47]]
// Convention: __cdecl
// Signature: int __cdecl core_boneguy_cpp_CBoneGuy_renderTransparent_FUN_00419b80(CBoneGuy *this_ptr)

#include "nocturne.h"

int __cdecl core_boneguy_cpp_CBoneGuy_renderTransparent_FUN_00419b80(CBoneGuy *this_ptr)

{
  CDemonRenderer *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  byte bVar5;
  int skip_shadow_test;
  CBoundingBox3D CStack_38;
  CBoundingBox3D CStack_20;
  
  bVar5 = 0;
  if ((this_ptr->base).base.render_active != 0) {
    return 0;
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0((CDemonActor *)this_ptr);
  skip_shadow_test = 0;
  (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_20);
  pCVar3 = &CStack_20;
  pCVar4 = &CStack_38;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar4->min).x = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
  }
  iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_38,skip_shadow_test);
  if (iVar2 != 0) {
    engine_drender_cpp_CDemonRenderer_setTextureCaptureMode_FUN_0046c540
              (g_CDemonRenderer_PTR_0060b280,0);
    pCVar1 = g_CDemonRenderer_PTR_0060b280;
    g_CDemonSetPtr->disable_directional_lighting = 1;
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0(pCVar1,0xffff);
    core_charactr_cpp_CCharacter_renderCharacter_FUN_00424bd0((CCharacter *)this_ptr);
    pCVar1 = g_CDemonRenderer_PTR_0060b280;
    g_CDemonSetPtr->disable_directional_lighting = 0;
    engine_drender_cpp_CDemonRenderer_processCapturedFaces_FUN_0046c900(pCVar1);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10((CDemonActor *)this_ptr);
  return iVar2;
}
