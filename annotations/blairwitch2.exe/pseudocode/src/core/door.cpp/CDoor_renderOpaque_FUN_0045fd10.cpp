// Name: core_door.cpp_CDoor_renderOpaque_FUN_0045fd10
// Address: 0045fd10
// Address Range: [[0045fd10, 0045fdeb]]
// Convention: __cdecl
// Signature: int __cdecl core_door_cpp_CDoor_renderOpaque_FUN_0045fd10(CDoor *this_ptr)

#include "nocturne.h"

int __cdecl core_door_cpp_CDoor_renderOpaque_FUN_0045fd10(CDoor *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D CStack_68;
  CBoundingBox3D CStack_50;
  CBoundingBox3D CStack_38;
  CBoundingBox3D CStack_20;
  
  bVar4 = 0;
  if (2 < (int)this_ptr->one_shot) {
    return 0;
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0(&this_ptr->base);
  iVar5 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_20);
  pCVar2 = &CStack_20;
  pCVar3 = &CStack_50;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_50,iVar5);
  if (iVar1 != 0) {
    if (this_ptr->plot_as_box_in_shadow != 0) {
      iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                        (g_CDemonRenderer_PTR_0060b280);
      if (iVar5 != 0) {
        (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_68);
        pCVar2 = &CStack_68;
        pCVar3 = &CStack_38;
        for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
          (pCVar3->min).x = (pCVar2->min).x;
          pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
          pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
        }
        core_box_cpp_CBoundingBox3D_render_FUN_0041b700(&CStack_38);
        goto LAB_0045fdb3;
      }
    }
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
              (&this_ptr->model,0.0,-1);
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
    return iVar1;
  }
LAB_0045fdb3:
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
  return iVar1;
}
