// Name: core_enemy.cpp_CEnemy_getTargetPoints_FUN_004a0680
// Address: 004a0680
// Address Range: [[004a0680, 004a076b]]
// Convention: __cdecl
// Signature: int __cdecl core_enemy_cpp_CEnemy_getTargetPoints_FUN_004a0680(CEnemy *this_ptr,CVector3f *out_points_array)

#include "nocturne.h"

int __cdecl core_enemy_cpp_CEnemy_getTargetPoints_FUN_004a0680(CEnemy *this_ptr,CVector3f *out_points_array)

{
  float fVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1030 [1005];
  CBoundingBox3D CStack_78;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float afStack_44 [2];
  CVector3f CStack_3c;
  float fStack_30;
  float afStack_2c [4];
  float fStack_1c;
  
  bVar5 = 0;
  (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_78);
  pCVar3 = &CStack_78;
  pfVar4 = &fStack_60;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  fVar1 = (float)0.29999999999999999;
  fStack_30 = fStack_60 + fStack_54;
  afStack_2c[0] = fStack_5c + fStack_50;
  afStack_2c[1] = fStack_58 + fStack_4c;
  afStack_2c[2] = fStack_60 + fStack_54;
  afStack_2c[(uint)bVar5 * -2 + 3] = afStack_2c[(uint)bVar5 * -2];
  afStack_2c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
       afStack_2c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  fStack_48 = afStack_2c[2] * 0.5f;
  afStack_44[0] = afStack_2c[3] * 0.5f;
  afStack_44[1] = fStack_1c * 0.5f;
  CStack_3c.x = afStack_2c[2] * 0.5f;
  *(float *)((int)&CStack_3c + (uint)bVar5 * -8 + 4) = afStack_44[(uint)bVar5 * -2];
  *(float *)((int)&CStack_3c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       afStack_44[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  if (out_points_array == &CStack_3c) {
    return 1;
  }
  out_points_array->x = CStack_3c.x;
  out_points_array->y = (fStack_50 - fStack_5c) * fVar1 + CStack_3c.y;
  out_points_array->z = CStack_3c.z;
  return 1;
}
