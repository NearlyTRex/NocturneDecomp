// Name: core_boxactor.cpp_CBoxActor_constrainToExtents_FUN_0041cda0
// Address: 0041cda0
// Address Range: [[0041cda0, 0041ce81]]
// Convention: __cdecl
// Signature: void __cdecl core_boxactor_cpp_CBoxActor_constrainToExtents_FUN_0041cda0(CBoxActor *this_ptr)

#include "nocturne.h"

void __cdecl core_boxactor_cpp_CBoxActor_constrainToExtents_FUN_0041cda0(CBoxActor *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  float afStackY_1034 [1002];
  CVector3f *in_point;
  CBoundingBox3D local_7c;
  CBoundingBox3D local_64;
  CVector3f local_4c;
  CVector3f CStack_40;
  CVector3f CStack_34;
  CVector3f CStack_28;
  float fStack_1c;
  float afStack_18 [2];
  CVector3f local_10;
  
  bVar4 = 0;
  if (this_ptr->constrain_extents_actor == (CDemonActor *)0x0) {
    return;
  }
  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
            (this_ptr->constrain_extents_actor,&(this_ptr->base).location.position,&local_10);
  in_point = &local_4c;
  local_4c.x = local_10.x;
  *(uint *)((int)&local_4c + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&local_10 + (uint)bVar4 * -8 + 4);
  *(uint *)((int)&local_4c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&local_10 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  (*((this_ptr->constrain_extents_actor->vtable)._ub)->getBoundingBox)
            (this_ptr->constrain_extents_actor,&local_64);
  pCVar2 = &local_64;
  pCVar3 = &local_7c;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  core_box_cpp_CBoundingBox3D_clampPoint_FUN_0041bb80(&local_7c,in_point,&CStack_28);
  CStack_40.x = CStack_28.x;
  *(uint *)((int)&CStack_40 + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&CStack_28 + (uint)bVar4 * -8 + 4);
  *(uint *)((int)&CStack_40 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&CStack_28 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  if (&local_4c != &CStack_40) {
    local_4c.x = CStack_40.x;
    local_4c.y = CStack_40.y;
    local_4c.z = CStack_40.z;
  }
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            (this_ptr->constrain_extents_actor,&local_4c,&CStack_34);
  fStack_1c = CStack_34.x;
  afStack_18[(uint)bVar4 * -2] = *(float *)((int)&CStack_34 + (uint)bVar4 * -8 + 4);
  afStack_18[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
       *(float *)((int)&CStack_34 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  (this_ptr->base).location.position.x = fStack_1c;
  (this_ptr->base).location.position.y = afStack_18[0];
  (this_ptr->base).location.position.z = afStack_18[1];
  return;
}
