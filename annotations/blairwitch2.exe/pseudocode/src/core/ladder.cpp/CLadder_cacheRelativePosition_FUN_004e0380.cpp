// Name: core_ladder.cpp_CLadder_cacheRelativePosition_FUN_004e0380
// Address: 004e0380
// Address Range: [[004e0380, 004e04bc]]
// Convention: __cdecl
// Signature: void __cdecl core_ladder_cpp_CLadder_cacheRelativePosition_FUN_004e0380(CLadder *this_ptr)

#include "nocturne.h"

void __cdecl core_ladder_cpp_CLadder_cacheRelativePosition_FUN_004e0380(CLadder *this_ptr)

{
  int iVar1;
  CMatrix3x4f *pCVar2;
  CMatrix3x4f *pCVar3;
  byte bVar4;
  float afStackY_1024 [967];
  CMatrix3x4f local_fc;
  CMatrix3x4f local_cc;
  CMatrix3x4f local_9c;
  CMatrix3x4f local_6c;
  CVector3f local_3c;
  float local_30;
  float local_2c [4];
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  
  bVar4 = 0;
  if (this_ptr->master_actor != (CDemonActor *)0x0) {
    core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00591c10
              (&local_cc,&(this_ptr->base).location.position,&(this_ptr->base).orient.vec);
    core_xform_cpp_buildMatrixFromEulerAndPosition_FUN_00591ad0
              (&local_9c,&(this_ptr->master_actor->location).position,
               &(this_ptr->master_actor->orient).vec);
    core_xform_cpp_multiplyMatrix3x4_FUN_005916b0(&local_cc,&local_9c,&local_6c);
    pCVar2 = &local_6c;
    pCVar3 = &local_fc;
    for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
      pCVar3->m[0].w = pCVar2->m[0].w;
      pCVar2 = (CMatrix3x4f *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CMatrix3x4f *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    local_2c[2] = local_fc.m[0].z;
    local_2c[3] = local_fc.m[1].z;
    local_1c = local_fc.m[2].z;
    local_30 = local_fc.m[0].z;
    local_2c[(uint)bVar4 * -2] = local_2c[(uint)bVar4 * -2 + 3];
    local_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         local_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4];
    if (&this_ptr->relative_position != (CVector3f *)&local_30) {
      (this_ptr->relative_position).x = local_30;
      (this_ptr->relative_position).y = local_2c[0];
      (this_ptr->relative_position).z = local_2c[1];
    }
    core_xform_cpp_matrixToEulerAngles_FUN_00591de0(&local_fc,&local_3c);
    local_18 = local_3c.x;
    local_2c[(uint)bVar4 * -2 + 6] = *(float *)((int)&local_3c + (uint)bVar4 * -8 + 4);
    local_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7] =
         *(float *)((int)&local_3c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    if (&this_ptr->cached_euler_angles != (CVector3f *)(local_2c + 5)) {
      (this_ptr->cached_euler_angles).x = local_18;
      (this_ptr->cached_euler_angles).y = local_14;
      (this_ptr->cached_euler_angles).z = local_10;
      return;
    }
  }
  return;
}
