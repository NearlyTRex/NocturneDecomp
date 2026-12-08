// Name: core_vampboss.cpp_CVampireBoss_getTargetPoints_FUN_005833e0
// Address: 005833e0
// Address Range: [[005833e0, 005834a9]]
// Convention: __cdecl
// Signature: int __cdecl core_vampboss_cpp_CVampireBoss_getTargetPoints_FUN_005833e0(CVampireBoss *this_ptr,CVector3f *out_points_array)

#include "nocturne.h"

int __cdecl core_vampboss_cpp_CVampireBoss_getTargetPoints_FUN_005833e0(CVampireBoss *this_ptr,CVector3f *out_points_array)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_1024 [1005];
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  CBoundingBox3D CStack_54;
  CVector3f CStack_3c;
  float fStack_30;
  float afStack_2c [4];
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  
  bVar4 = 0;
  (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_54);
  pCVar2 = &CStack_54;
  pfVar3 = &stack0xffffff94;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  fStack_30 = fStack_6c + fStack_60;
  afStack_2c[0] = fStack_68 + fStack_5c;
  afStack_2c[1] = fStack_64 + fStack_58;
  afStack_2c[2] = fStack_6c + fStack_60;
  afStack_2c[(uint)bVar4 * -2 + 3] = afStack_2c[(uint)bVar4 * -2];
  afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
       afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
  fStack_18 = afStack_2c[2] * 0.5f;
  fStack_14 = afStack_2c[3] * 0.5f;
  fStack_10 = fStack_1c * 0.5f;
  CStack_3c.x = afStack_2c[2] * 0.5f;
  *(float *)((int)&CStack_3c + (uint)bVar4 * -8 + 4) = afStack_2c[(uint)bVar4 * -2 + 6];
  *(float *)((int)&CStack_3c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7];
  if (out_points_array == &CStack_3c) {
    return 1;
  }
  out_points_array->x = CStack_3c.x;
  out_points_array->y = CStack_3c.y;
  out_points_array->z = CStack_3c.z;
  return 1;
}
