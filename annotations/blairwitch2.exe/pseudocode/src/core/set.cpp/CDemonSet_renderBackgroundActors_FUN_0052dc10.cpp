// Name: core_set.cpp_CDemonSet_renderBackgroundActors_FUN_0052dc10
// Address: 0052dc10
// Address Range: [[0052dc10, 0052dd78]]
// Convention: __cdecl
// Signature: void __cdecl core_set_cpp_CDemonSet_renderBackgroundActors_FUN_0052dc10(CDemonSet *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_set_cpp_CDemonSet_renderBackgroundActors_FUN_0052dc10(CDemonSet *this_ptr,int layer_flag)

{
  CDemonActor *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  int unaff_EDI;
  float *pfVar3;
  byte bVar4;
  CVector3f CStack_54;
  CBoundingBox3D local_48;
  float local_30 [3];
  CVector3f CStack_24;
  CDemonSet *local_18;
  uint local_14;
  
  bVar4 = 0;
  if (g_CDemonMission_PTR_00618170->is_in_editor != 0) {
    layer_flag = 0;
  }
  local_14 = 0;
  if (0 < this_ptr->sorted_render_actor_count) {
    local_18 = this_ptr;
    do {
      this_ptr_00 = local_18->sorted_render_actors[0];
      (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,&local_48);
      pCVar2 = &local_48;
      pfVar3 = local_30;
      for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
        *pfVar3 = (pCVar2->min).x;
        pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
        pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
      }
      if (&CStack_54 != &CStack_24) {
        CStack_54.x = CStack_24.x;
        CStack_54.y = CStack_24.y;
        CStack_54.z = CStack_24.z;
      }
      core_set_cpp_CDemonSet_setLightingParameters_FUN_00530980
                (this_ptr,&(this_ptr_00->location).position,&this_ptr_00->orient,
                 (CVector3f *)&stack0xffffffa0,&CStack_54,&this_ptr_00->orient_matrix);
      core_set_cpp_CDemonSet_setFlatColor_FUN_005344c0
                (this_ptr,(this_ptr_00->scale).x,(this_ptr_00->scale).y,(this_ptr_00->scale).z);
      engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
                (g_CDemonRenderer_PTR_0060b280,0xffff);
      (*((this_ptr_00->vtable)._ub)->renderBackground)(this_ptr_00,layer_flag);
      core_set_cpp_CDemonSet_setFlatColor_FUN_005344c0(this_ptr,0x10000,0x10000,0x10000);
      engine_drender_cpp_CDemonRenderer_enableFaceCapture_FUN_0046b920
                (g_CDemonRenderer_PTR_0060b280,1);
      unaff_EDI = unaff_EDI + 1;
    } while (unaff_EDI < this_ptr->sorted_render_actor_count);
  }
  return;
}
