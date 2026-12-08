// Name: core_pendulum.cpp_CPendulum_setup_FUN_00536130
// Address: 00536130
// Address Range: [[00536130, 0053628a]]
// Convention: __cdecl
// Signature: void __cdecl core_pendulum_cpp_CPendulum_setup_FUN_00536130(CPendulum *this_ptr)

#include "nocturne.h"

void __cdecl core_pendulum_cpp_CPendulum_setup_FUN_00536130(CPendulum *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_1024 [999];
  CBoundingBox3D CStack_84;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float afStack_38 [4];
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  
  bVar4 = 0;
  core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_004688e0(&this_ptr->model);
  core_actor_cpp_CDemonActor_setup_FUN_00408850(&this_ptr->base);
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_84);
  pCVar2 = &CStack_84;
  pfVar3 = &fStack_6c;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  if (&fStack_54 != &fStack_6c) {
    fStack_54 = fStack_6c;
    fStack_50 = fStack_68;
    fStack_4c = fStack_64;
  }
  if (&fStack_48 != &fStack_60) {
    fStack_48 = fStack_60;
    fStack_44 = fStack_5c;
    fStack_40 = fStack_58;
  }
  this_ptr->period =
       SQRT((fStack_44 - fStack_50) * (float)0.03125) * (float)6.2831853070000001;
  fStack_3c = fStack_54 + fStack_48;
  afStack_38[0] = fStack_50 + fStack_44;
  afStack_38[1] = fStack_4c + fStack_40;
  fStack_24 = fStack_54 + fStack_48;
  afStack_38[(uint)bVar4 * -2 + 6] = afStack_38[(uint)bVar4 * -2];
  afStack_38[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7] =
       afStack_38[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
  fStack_18 = fStack_24 * 0.5f;
  fStack_14 = fStack_20 * 0.5f;
  fStack_10 = fStack_1c * 0.5f;
  afStack_38[2] = fStack_24 * 0.5f;
  afStack_38[(uint)bVar4 * -2 + 3] = afStack_38[(uint)bVar4 * -2 + 9];
  afStack_38[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
       afStack_38[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 10];
  if (&this_ptr->swing_tip_local == (CVector3f *)(afStack_38 + 2)) {
    (this_ptr->swing_tip_local).y = fStack_50;
    return;
  }
  (this_ptr->swing_tip_local).x = afStack_38[2];
  (this_ptr->swing_tip_local).y = afStack_38[3];
  (this_ptr->swing_tip_local).z = fStack_28;
  (this_ptr->swing_tip_local).y = fStack_50;
  return;
}
