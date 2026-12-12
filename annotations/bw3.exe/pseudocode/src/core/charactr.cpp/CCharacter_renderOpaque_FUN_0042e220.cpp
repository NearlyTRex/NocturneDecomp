// Name: core_charactr.cpp_CCharacter_renderOpaque_FUN_0042e220
// Address: 0042e220
// Address Range: [[0042e220, 0042e2ff]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_renderOpaque_FUN_0042e220(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_renderOpaque_FUN_0042e220(CCharacter *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D local_38;
  CBoundingBox3D local_20;
  
  bVar4 = 0;
  iVar1 = engine_drender_cpp_CDemonRenderer_getAlphaMask_FUN_0046d860(g_CDemonRenderer_PTR_005f2afc)
  ;
  if (iVar1 == 0) {
    this_ptr->was_rendered_opaque = 0;
  }
  if (this_ptr->render_active == 0) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
    iVar5 = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_38);
    pCVar2 = &local_38;
    pCVar3 = &local_20;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pCVar3->min).x = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&local_20,iVar5);
    if (iVar1 != 0) {
      this_ptr->was_rendered_opaque = 1;
      core_charactr_cpp_CCharacter_renderCharacter_FUN_0042d8e0(this_ptr);
      if (g_RenderMotionDebug != 0) {
        iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540
                          (g_CDemonRenderer_PTR_005f2afc);
        if (iVar5 == 0) {
          core_motion_cpp_CMotionController_render_FUN_004fcdc0
                    (&(this_ptr->model).base,&this_ptr->base);
          (*((this_ptr->base).vtable._ub)->renderTargetPoints)(&this_ptr->base);
        }
      }
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
    return iVar1;
  }
  return 0;
}
