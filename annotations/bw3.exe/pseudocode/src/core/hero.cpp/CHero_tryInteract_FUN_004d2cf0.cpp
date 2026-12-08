// Name: core_hero.cpp_CHero_tryInteract_FUN_004d2cf0
// Address: 004d2cf0
// Address Range: [[004d2cf0, 004d2e93]]
// Convention: __cdecl
// Signature: int __cdecl core_hero_cpp_CHero_tryInteract_FUN_004d2cf0(CHero *this_ptr)

#include "nocturne.h"

int __cdecl core_hero_cpp_CHero_tryInteract_FUN_004d2cf0(CHero *this_ptr)

{
  CDemonSet *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float unaff_EDI;
  float *pfVar4;
  int iVar5;
  byte bVar6;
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
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  CVector3f CStack_44;
  CVector3f CStack_38;
  CVector3f CStack_2c;
  CDemonActor *pCStack_20;
  uint uStack_18;
  CDemonActor *pCStack_14;
  
  bVar6 = 0;
  (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&local_8c);
  pCVar3 = &local_8c;
  pfVar4 = &stack0xffffff5c;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar6 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar6 * -2 + 1;
  }
  fStack_50 = local_a4 + fStack_98;
  fStack_4c = fStack_a0 + fStack_94;
  fStack_48 = fStack_9c + fStack_90;
  afStack_70[2] = local_a4 + fStack_98;
  afStack_70[(uint)bVar6 * -2 + 3] = afStack_70[(uint)bVar6 * -2 + 9];
  afStack_70[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
       afStack_70[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 10];
  fStack_5c = afStack_70[2] * 0.5f;
  fStack_58 = afStack_70[3] * 0.5f;
  fStack_54 = fStack_60 * 0.5f;
  fStack_74 = afStack_70[2] * 0.5f;
  afStack_70[(uint)bVar6 * -2] = afStack_70[(uint)bVar6 * -2 + 6];
  afStack_70[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
       afStack_70[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7];
  CStack_44.y = afStack_70[0];
  CStack_44.x = 0.0;
  CStack_44.z = 1.5;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
            ((CDemonActor *)this_ptr,&CStack_44,&CStack_38);
  CStack_2c.x = CStack_38.x;
  *(uint *)((int)&CStack_2c + (uint)bVar6 * -8 + 4) =
       *(uint *)((int)&CStack_38 + (uint)bVar6 * -8 + 4);
  *(uint *)((int)&CStack_2c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
       *(uint *)((int)&CStack_38 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
  uStack_18 = 0x7149f2ca;
  iVar2 = 0;
  for (iVar5 = 0; iVar5 < g_CDemonSetPtr->actor_count; iVar5 = iVar5 + 1) {
    pCStack_20 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + iVar2);
    fStack_a8 = (*((pCStack_20->vtable)._ub)->evaluateTriggerCondition)
                          (pCStack_20,(CDemonActor *)this_ptr,&CStack_2c);
    pCVar1 = g_CDemonSetPtr;
    if ((0.0 <= fStack_a8) && (fStack_a8 < unaff_EDI)) {
      this_ptr->hero_action = 1;
      this_ptr->hero_action_actor = *(CDemonActor **)((int)pCVar1->actors + iVar2);
      this_ptr->hero_action_range = 0.0;
      this_ptr->hero_action_target = pCStack_14;
      unaff_EDI = fStack_a8;
    }
    iVar2 = iVar2 + 4;
  }
  return (uint)(this_ptr->hero_action == 1);
}
