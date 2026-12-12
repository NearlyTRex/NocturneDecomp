// Name: core_charactr.cpp_CCharacter_explode_FUN_0042ffe0
// Address: 0042ffe0
// Address Range: [[0042ffe0, 004300da]]
// Convention: __cdecl
// Signature: void __cdecl core_charactr_cpp_CCharacter_explode_FUN_0042ffe0(CCharacter *this_ptr,CVector3f *impact_point,float impact_force)

#include "nocturne.h"

void __cdecl core_charactr_cpp_CCharacter_explode_FUN_0042ffe0(CCharacter *this_ptr,CVector3f *impact_point,float impact_force)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_103c [1000];
  CFireEffect *this_ptr_00;
  CVector3f *pCVar5;
  float scale;
  float gore_multiplier;
  float radius;
  CBoundingBox3D local_84;
  float local_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  CVector3f CStack_54;
  CVector3f CStack_48;
  CVector3f CStack_3c;
  float fStack_30;
  float afStack_2c [4];
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  
  bVar4 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_84);
  pCVar2 = &local_84;
  pfVar3 = &local_6c;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  fStack_30 = local_6c + fStack_60;
  afStack_2c[0] = fStack_68 + fStack_5c;
  afStack_2c[1] = fStack_64 + fStack_58;
  fStack_18 = local_6c + fStack_60;
  afStack_2c[(uint)bVar4 * -2 + 6] = afStack_2c[(uint)bVar4 * -2];
  afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7] =
       afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
  pCVar5 = &CStack_54;
  afStack_2c[2] = fStack_18 * 0.5f;
  afStack_2c[3] = fStack_14 * 0.5f;
  fStack_1c = fStack_10 * 0.5f;
  CStack_54.x = fStack_18 * 0.5f;
  *(float *)((int)&CStack_54 + (uint)bVar4 * -8 + 4) = afStack_2c[(uint)bVar4 * -2 + 3];
  *(float *)((int)&CStack_54 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(&this_ptr->base,pCVar5,&CStack_3c);
  iVar1 = 0;
  radius = 4.0;
  gore_multiplier = 1500.0;
  pCVar5 = &CStack_48;
  scale = 2.0;
  CStack_48.x = CStack_3c.x;
  *(uint *)((int)&CStack_48 + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&CStack_3c + (uint)bVar4 * -8 + 4);
  this_ptr_00 = g_CFireEffect_PTR_005fc5a0;
  *(uint *)((int)&CStack_48 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&CStack_3c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  core_fire_cpp_CFireEffect_createExplosion_FUN_004a36e0
            (this_ptr_00,pCVar5,scale,gore_multiplier,radius,iVar1);
  core_charactr_cpp_CCharacter_dismember_FUN_004300e0(this_ptr,impact_point,impact_force,1);
  return;
}
