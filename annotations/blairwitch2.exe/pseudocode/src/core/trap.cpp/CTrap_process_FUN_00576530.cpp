// Name: core_trap.cpp_CTrap_process_FUN_00576530
// Address: 00576530
// Address Range: [[00576530, 0057674b]]
// Convention: __cdecl
// Signature: void __cdecl core_trap_cpp_CTrap_process_FUN_00576530(CTrap *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_trap_cpp_CTrap_process_FUN_00576530(CTrap *this_ptr,float delta_time)

{
  EDeathState EVar1;
  CWerewolf *pCVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  uint auStackY_100c [977];
  byte auStack_b8 [84];
  float fStack_64;
  float fStack_60;
  CBoundingBox3D CStack_5c;
  float afStack_44 [2];
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  CVector3f CStack_24;
  float fStack_18;
  int iStack_14;
  float fVar7;
  
  bVar6 = 0;
  if (this_ptr->carrier == (CDemonActor *)0x0) {
    pCVar2 = this_ptr->wolf_in_trap;
    if (pCVar2 != (CWerewolf *)0x0) {
      EVar1 = (*(((pCVar2->base).base.base.vtable._uc)->_uc).getDeathState)((CCharacter *)pCVar2);
      if (EVar1 == DEATH_STATE_ALIVE) {
        return;
      }
      this_ptr->wolf_in_trap->chain_anchor = (CDemonActor *)0x0;
      this_ptr->wolf_in_trap = (CWerewolf *)0x0;
    }
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_5c);
    fVar7 = 0.0;
    iStack_14 = 0;
    pCVar4 = &CStack_5c;
    pfVar5 = afStack_44;
    for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar5 = (pCVar4->min).x;
      pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
      pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
    }
    for (; (int)fVar7 < g_CDemonSetPtr->enemy_count; fVar7 = (float)((int)fVar7 + 1)) {
      pCVar2 = (CWerewolf *)
               core_actor_cpp_castToClassHash_FUN_0040c8f0
                         (*(CDemonActor **)((int)g_CDemonSetPtr->enemies + iStack_14),
                          g_CWerewolfClassInfo.name_hash);
      if ((pCVar2 != (CWerewolf *)0x0) && (pCVar2->chain_anchor == (CDemonActor *)0x0)) {
        core_setcolid_cpp_SCollisionInfo_ctor_FUN_00537fa0((SCollisionInfo *)(auStack_b8 + 0x34));
        (*((pCVar2->base).base.base.vtable._ub)->getCollisionType)
                  ((CDemonActor *)pCVar2,(SCollisionInfo *)(auStack_b8 + 0x34));
        if (((pCVar2->base).base.base.location.position.y <=
             (this_ptr->base).location.position.y + fStack_2c) &&
           ((this_ptr->base).location.position.y + fStack_38 <=
            (pCVar2->base).base.base.location.position.y + fStack_64)) {
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                    (&this_ptr->base,&(pCVar2->base).base.base.location.position,&CStack_24);
          fStack_18 = CStack_24.x;
          (&iStack_14)[(uint)bVar6 * -2] = *(int *)((int)&CStack_24 + (uint)bVar6 * -8 + 4);
          *(uint *)(&stack0xfffffff0 + (uint)bVar6 * -8 + (uint)bVar6 * -8) =
               *(uint *)((int)&CStack_24 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
          if ((((fStack_3c <= fStack_18 + fStack_60) && (fStack_18 - fStack_60 <= fStack_30)) &&
              (fStack_34 <= fVar7 + fStack_60)) && (fVar7 - fStack_60 <= fStack_28)) {
            this_ptr->wolf_in_trap = pCVar2;
            pCVar2->chain_length = 2.0;
            pCVar2->chain_anchor = &this_ptr->base;
            core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)auStack_b8);
            auStack_b8._4_4_ = 10.0;
            (*(((pCVar2->base).base.base.vtable._uc)->_uc).processDamage)
                      ((CCharacter *)pCVar2,(SDamageInfo *)auStack_b8);
            return;
          }
        }
      }
      iStack_14 = iStack_14 + 4;
    }
  }
  return;
}
