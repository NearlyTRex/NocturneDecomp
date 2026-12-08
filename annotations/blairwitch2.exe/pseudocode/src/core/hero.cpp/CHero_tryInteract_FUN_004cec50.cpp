// Name: core_hero.cpp_CHero_tryInteract_FUN_004cec50
// Address: 004cec50
// Address Range: [[004cec50, 004cee85]]
// Convention: __cdecl
// Signature: int __cdecl core_hero_cpp_CHero_tryInteract_FUN_004cec50(CHero *this_ptr)

#include "nocturne.h"

int __cdecl core_hero_cpp_CHero_tryInteract_FUN_004cec50(CHero *this_ptr)

{
  CDemonSet *pCVar1;
  int iVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  int iVar6;
  byte bVar7;
  float afStackY_105c [1001];
  float fStack_a8;
  float local_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  CBoundingBox3D local_8c;
  float fStack_74;
  float afStack_70 [4];
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float afStack_50 [3];
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  CVector3f CStack_38;
  CVector3f CStack_2c;
  CDemonActor *pCStack_20;
  CWeapon *pCStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar7 = 0;
  (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&local_8c);
  pCVar4 = &local_8c;
  pfVar5 = &stack0xffffff5c;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pfVar5 = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar7 * -2 + 1) * 4);
    pfVar5 = pfVar5 + (uint)bVar7 * -2 + 1;
  }
  fStack_44 = local_a4 + fStack_98;
  fStack_40 = fStack_a0 + fStack_94;
  fStack_3c = fStack_9c + fStack_90;
  afStack_70[2] = local_a4 + fStack_98;
  afStack_70[(uint)bVar7 * -2 + 3] = afStack_70[(uint)bVar7 * -2 + 0xc];
  afStack_70[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
       afStack_70[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0xd];
  fStack_5c = afStack_70[2] * 0.5f;
  fStack_58 = afStack_70[3] * 0.5f;
  fStack_54 = fStack_60 * 0.5f;
  fStack_74 = afStack_70[2] * 0.5f;
  afStack_70[(uint)bVar7 * -2] = afStack_70[(uint)bVar7 * -2 + 6];
  afStack_70[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
       afStack_70[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 7];
  CStack_2c.y = afStack_70[0];
  CStack_2c.x = 0.0;
  CStack_2c.z = 1.5;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            ((CDemonActor *)this_ptr,&CStack_2c,&CStack_38);
  afStack_50[0] = CStack_38.x;
  afStack_70[(uint)bVar7 * -2 + 9] = *(float *)((int)&CStack_38 + (uint)bVar7 * -8 + 4);
  afStack_70[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 10] =
       *(float *)((int)&CStack_38 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
  fStack_18 = 1e+30;
  iVar3 = 0;
  for (iVar6 = 0; iVar6 < g_CDemonSetPtr->actor_count; iVar6 = iVar6 + 1) {
    pCStack_20 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + iVar3);
    pCStack_1c = (CWeapon *)
                 core_actor_cpp_castToClassHash_FUN_0040c8f0
                           (pCStack_20,g_CWeaponClassInfo.name_hash);
    fStack_a8 = -1.0;
    if (pCStack_1c == (CWeapon *)0x0) {
      iVar2 = *(int *)((int)g_CDemonSetPtr->actors + iVar3);
      fStack_a8 = (float)(**(code **)(*(int *)(iVar2 + 0x2b0) + 0x68))
                                   (iVar2,this_ptr,afStack_70 + 8,&pCStack_20);
      fStack_14 = fStack_a8;
    }
    else {
      iVar2 = core_weapon_cpp_CWeapon_isSimulating_FUN_0058a5f0(pCStack_1c);
      if ((iVar2 == 0) || (pCStack_1c == (CWeapon *)0x0)) {
        iVar2 = *(int *)((int)g_CDemonSetPtr->actors + iVar3);
        fStack_a8 = (float)(**(code **)(*(int *)(iVar2 + 0x2b0) + 0x68))
                                     (iVar2,this_ptr,afStack_70 + 8,&pCStack_20);
        fStack_14 = fStack_a8;
      }
    }
    pCVar1 = g_CDemonSetPtr;
    if ((0.0 <= fStack_a8) && (fStack_a8 < fStack_18)) {
      fStack_18 = fStack_a8;
      this_ptr->hero_action = 1;
      this_ptr->hero_action_actor = *(CDemonActor **)((int)pCVar1->actors + iVar3);
      this_ptr->hero_action_range = 0.0;
      this_ptr->hero_action_target = pCStack_20;
    }
    iVar3 = iVar3 + 4;
  }
  return (uint)(this_ptr->hero_action == 1);
}
