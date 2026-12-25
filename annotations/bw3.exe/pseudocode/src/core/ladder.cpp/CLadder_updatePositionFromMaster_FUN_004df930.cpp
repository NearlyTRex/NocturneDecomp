// Name: core_ladder.cpp_CLadder_updatePositionFromMaster_FUN_004df930
// Address: 004df930
// Address Range: [[004df930, 004dfa66]]
// Convention: __cdecl
// Signature: void __cdecl core_ladder_cpp_CLadder_updatePositionFromMaster_FUN_004df930(CLadder *this_ptr)

#include "nocturne.h"

void __cdecl core_ladder_cpp_CLadder_updatePositionFromMaster_FUN_004df930(CLadder *this_ptr)

{
  UOrientationVector *pUVar1;
  int iVar2;
  CMatrix3x4f *pCVar3;
  CMatrix3x4f *pCVar4;
  byte bVar5;
  float afStackY_101c [965];
  CMatrix3x4f CStack_f4;
  CMatrix3x4f CStack_c4;
  CMatrix3x4f CStack_94;
  CMatrix3x4f CStack_64;
  float fStack_34;
  float afStack_30 [4];
  float fStack_20;
  CVector3f CStack_1c;
  float fStack_10;
  float afStack_c [2];
  
  bVar5 = 0;
  if (this_ptr->master_actor == (CDemonActor *)0x0) {
    return;
  }
  core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00583940
            (&CStack_c4,&this_ptr->relative_position,&this_ptr->cached_euler_angles);
  core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00583940
            (&CStack_94,&(this_ptr->master_actor->location).position,
             &(this_ptr->master_actor->orient).vec);
  core_xform_cpp_multiplyMatrix3x4_FUN_005833e0(&CStack_c4,&CStack_94,&CStack_64);
  pCVar3 = &CStack_64;
  pCVar4 = &CStack_f4;
  for (iVar2 = 0xc; iVar2 != 0; iVar2 = iVar2 + -1) {
    pCVar4->m[0].w = pCVar3->m[0].w;
    pCVar3 = (CMatrix3x4f *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
  }
  fStack_10 = CStack_f4.m[0].z;
  afStack_c[0] = CStack_f4.m[1].z;
  afStack_c[1] = CStack_f4.m[2].z;
  fStack_34 = CStack_f4.m[0].z;
  afStack_30[(uint)bVar5 * -2] = afStack_c[(uint)bVar5 * -2];
  afStack_30[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  (this_ptr->base).location.position.x = fStack_34;
  (this_ptr->base).location.position.y = afStack_30[0];
  (this_ptr->base).location.position.z = afStack_30[1];
  core_xform_cpp_matrixToEulerAngles_FUN_00583b10(&CStack_f4,&CStack_1c);
  pUVar1 = &(this_ptr->base).orient;
  afStack_30[2] = CStack_1c.x;
  afStack_30[(uint)bVar5 * -2 + 3] = *(float *)((int)&CStack_1c + (uint)bVar5 * -8 + 4);
  afStack_30[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
       *(float *)((int)&CStack_1c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  if (pUVar1 != (UOrientationVector *)(afStack_30 + 2)) {
    (pUVar1->vec).x = afStack_30[2];
    (this_ptr->base).orient.vec.y = afStack_30[3];
    (this_ptr->base).orient.vec.z = fStack_20;
  }
  core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_004088f0(&this_ptr->base);
  return;
}
