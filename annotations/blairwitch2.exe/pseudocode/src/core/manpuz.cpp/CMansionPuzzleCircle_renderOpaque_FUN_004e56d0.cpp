// Name: core_manpuz.cpp_CMansionPuzzleCircle_renderOpaque_FUN_004e56d0
// Address: 004e56d0
// Address Range: [[004e56d0, 004e57e6]]
// Convention: __cdecl
// Signature: int __cdecl core_manpuz_cpp_CMansionPuzzleCircle_renderOpaque_FUN_004e56d0(CMansionPuzzleCircle *this_ptr)

#include "nocturne.h"

int __cdecl core_manpuz_cpp_CMansionPuzzleCircle_renderOpaque_FUN_004e56d0(CMansionPuzzleCircle *this_ptr)

{
  int iVar1;
  float *pfVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D CStack_30;
  CVector3i CStack_18;
  
  bVar4 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0(&this_ptr->base);
  iVar5 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)
            (&this_ptr->base,(CBoundingBox3D *)&stack0xffffffb8);
  pfVar2 = (float *)&stack0xffffffb8;
  pCVar3 = &CStack_30;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = *pfVar2;
    pfVar2 = pfVar2 + (uint)bVar4 * -2 + 1;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_30,iVar5);
  if (iVar1 != 0) {
    CStack_18.x = (int)ROUND(g_ZeroVector.x * 256.0f);
    CStack_18.y = (int)ROUND(g_ZeroVector.y * 256.0f);
    CStack_18.z = (int)ROUND(g_ZeroVector.z * 256.0f);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1000].projected_vertex,&CStack_18);
    iVar5 = 0;
    do {
      core_manpuz_cpp_CMansionPuzzleCircle_renderPanel_FUN_004e6340(this_ptr,iVar5);
      core_manpuz_cpp_CMansionPuzzleCircle_renderGem_FUN_004e63c0(this_ptr,iVar5);
      iVar5 = iVar5 + 1;
    } while (iVar5 < 0xc);
    if ((g_CDemonMission_PTR_00618170->is_in_editor != 0) &&
       (iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                          (g_CDemonRenderer_PTR_0060b280), iVar5 == 0)) {
      iVar5 = 0;
      do {
        iVar5 = iVar5 + 1;
      } while (iVar5 < 0xc);
    }
    iVar5 = 0;
    do {
      core_manpuz_cpp_CMansionPuzzleCircle_renderReflector_FUN_004e6820(this_ptr,iVar5);
      iVar5 = iVar5 + 1;
    } while (iVar5 < 2);
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
    return iVar1;
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
  return 0;
}
