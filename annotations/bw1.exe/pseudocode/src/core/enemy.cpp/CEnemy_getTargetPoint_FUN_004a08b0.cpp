// Name: core_enemy.cpp_CEnemy_getTargetPoint_FUN_004a08b0
// Address: 004a08b0
// Address Range: [[004a08b0, 004a0974]]
// Convention: __stack_esi
// Signature: CVector3f * __stack_esi core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0(CEnemy *this_ptr,CVector3f *out_point)

#include "nocturne.h"

CVector3f * __stack_esi core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0(CEnemy *this_ptr,CVector3f *out_point)

{
  float fVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1028 [1005];
  CBoundingBox3D CStack_70;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float afStack_3c [4];
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar5 = 0;
  (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_70);
  pCVar3 = &CStack_70;
  pfVar4 = &fStack_58;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  fVar1 = fStack_48 - fStack_54;
  fStack_1c = fStack_58 + fStack_4c;
  fStack_18 = fStack_54 + fStack_48;
  fStack_14 = fStack_50 + fStack_44;
  fStack_28 = fStack_58 + fStack_4c;
  afStack_3c[(uint)bVar5 * -2 + 6] = afStack_3c[(uint)bVar5 * -2 + 9];
  afStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 7] =
       afStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 10];
  afStack_3c[2] = fStack_28 * 0.5f;
  afStack_3c[3] = fStack_24 * 0.5f;
  fStack_2c = fStack_20 * 0.5f;
  fStack_40 = fStack_28 * 0.5f;
  afStack_3c[(uint)bVar5 * -2] = afStack_3c[(uint)bVar5 * -2 + 3];
  afStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4];
  afStack_3c[0] = fStack_48 - fVar1 * (float)0.16666666666666699;
  pfVar4 = (float *)((int)out_point + (uint)bVar5 * -8 + 4);
  out_point->x = fStack_40;
  *pfVar4 = afStack_3c[(uint)bVar5 * -2];
  pfVar4[(uint)bVar5 * -2 + 1] = afStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  return out_point;
}
