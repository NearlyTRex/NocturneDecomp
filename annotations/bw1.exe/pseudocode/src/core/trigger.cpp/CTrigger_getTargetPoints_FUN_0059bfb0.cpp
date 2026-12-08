// Name: core_trigger.cpp_CTrigger_getTargetPoints_FUN_0059bfb0
// Address: 0059bfb0
// Address Range: [[0059bfb0, 0059c081]]
// Convention: __cdecl
// Signature: int __cdecl core_trigger_cpp_CTrigger_getTargetPoints_FUN_0059bfb0(CTrigger *this_ptr,CVector3f *out_points_array)

#include "nocturne.h"

int __cdecl core_trigger_cpp_CTrigger_getTargetPoints_FUN_0059bfb0(CTrigger *this_ptr,CVector3f *out_points_array)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_1020 [1004];
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  CBoundingBox3D CStack_50;
  float fStack_38;
  float afStack_34 [4];
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  CVector3f CStack_14;
  
  bVar4 = 0;
  if (this_ptr->trigger_cause != TRIGGER_CAUSE_BULLET) {
    return 0;
  }
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_50);
  pCVar2 = &CStack_50;
  pfVar3 = &stack0xffffff98;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  fStack_20 = fStack_68 + fStack_5c;
  fStack_1c = fStack_64 + fStack_58;
  fStack_18 = fStack_60 + fStack_54;
  afStack_34[2] = fStack_68 + fStack_5c;
  afStack_34[(uint)bVar4 * -2 + 3] = afStack_34[(uint)bVar4 * -2 + 6];
  afStack_34[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
       afStack_34[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7];
  fStack_38 = afStack_34[2] * 0.5f;
  afStack_34[0] = afStack_34[3] * 0.5f;
  afStack_34[1] = fStack_24 * 0.5f;
  CStack_14.x = afStack_34[2] * 0.5f;
  *(float *)((int)&CStack_14 + (uint)bVar4 * -8 + 4) = afStack_34[(uint)bVar4 * -2];
  *(float *)((int)&CStack_14 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       afStack_34[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
  if (out_points_array != &CStack_14) {
    out_points_array->x = CStack_14.x;
    out_points_array->y = CStack_14.y;
    out_points_array->z = CStack_14.z;
  }
  return 1;
}
