// Name: core_doc.cpp_CDoc_canReachPickup_FUN_0045d6d0
// Address: 0045d6d0
// Address Range: [[0045d6d0, 0045db32]]
// Convention: __cdecl
// Signature: int __cdecl core_doc_cpp_CDoc_canReachPickup_FUN_0045d6d0(CDoc *this_ptr,CDemonActor *item,int pickup_type,float *best_distance)

#include "nocturne.h"

int __cdecl core_doc_cpp_CDoc_canReachPickup_FUN_0045d6d0(CDoc *this_ptr,CDemonActor *item,int pickup_type,float *best_distance)

{
  float fVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  byte bVar5;
  float afStackY_10f4 [1003];
  CVector3f *input_local_point;
  float fStack_124;
  float fStack_120;
  float fStack_11c;
  float fStack_118;
  float fStack_114;
  float fStack_110;
  CVector3f CStack_10c;
  float fStack_f8;
  CVector3f CStack_f4;
  float fStack_e8;
  float afStack_e4 [4];
  float fStack_d4;
  CVector3f CStack_d0;
  CVector3f CStack_c4;
  float fStack_b8;
  float afStack_b4 [2];
  CVector3f CStack_ac;
  CVector3f CStack_a0;
  float fStack_94;
  float afStack_90 [4];
  CVector3f CStack_80;
  byte auStack_74 [8];
  float afStack_6c [4];
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  CVector3f CStack_4c;
  CVector3f CStack_38;
  float afStack_2c [4];
  float fStack_1c;
  
  bVar5 = 0;
  switch(pickup_type) {
  case 1:
    if ((this_ptr->base).base.carry_hands[0].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
              (item,&(this_ptr->base).base.base.location.position,&CStack_c4);
    CStack_38.y = CStack_c4.x;
    afStack_2c[(uint)bVar5 * -2 + -1] = *(float *)((int)&CStack_c4 + (uint)bVar5 * -8 + 4);
    afStack_2c[(uint)bVar5 * -2 + (uint)bVar5 * -2] =
         *(float *)((int)&CStack_c4 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
    fStack_1c = SQRT(afStack_2c[0] * afStack_2c[0] +
                     CStack_38.y * CStack_38.y + CStack_38.z * CStack_38.z);
    if (fStack_1c <= 0.0) {
      CStack_38.z = 0.0;
      CStack_38.y = 0.0;
      afStack_2c[0] = 0.0;
    }
    else {
      fVar1 = 1.0 / fStack_1c;
      CStack_38.y = CStack_38.y * fVar1;
      CStack_38.z = CStack_38.z * fVar1;
      afStack_2c[0] = afStack_2c[0] * fVar1;
    }
    if (0.0 < afStack_2c[0]) {
      return 0;
    }
    CStack_f4.x = 0.0;
    CStack_f4.y = 3.0;
    CStack_f4.z = 2.0;
    if (&CStack_a0 != &CStack_f4) {
      CStack_a0.y = 3.0;
      CStack_a0.z = 2.0;
      CStack_a0.x = 0.0;
    }
    break;
  case 2:
    if ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    CStack_ac.y = 3.0;
    CStack_ac.z = 2.0;
    CStack_ac.x = 0.0;
    if (&CStack_a0 != (CVector3f *)(afStack_b4 + 2)) {
      CStack_a0.y = 3.0;
      CStack_a0.z = 2.0;
      CStack_a0.x = 0.0;
    }
    break;
  case 3:
  case 4:
    if ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    if ((item != (CDemonActor *)0x0) &&
       (iVar2 = (*((item->vtable)._ub)->canPickup)(item,(CDemonActor *)this_ptr), iVar2 == 4)) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                (item,&(this_ptr->base).base.base.location.position,(CVector3f *)auStack_74);
      CStack_38.x = (float)auStack_74._0_4_;
      afStack_2c[(uint)bVar5 * -2 + -2] = *(float *)(auStack_74 + (uint)bVar5 * -8 + 4);
      afStack_2c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -1] =
           *(float *)(auStack_74 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      if (1.0 < ABS(CStack_38.x)) {
        return 0;
      }
      core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(&CStack_38,&CStack_80);
      fStack_f8 = CStack_80.x;
      *(uint *)((int)&CStack_f4 + (uint)bVar5 * -8) =
           *(uint *)((int)&CStack_80 + (uint)bVar5 * -8 + 4);
      *(uint *)((int)&CStack_f4 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 4) =
           *(uint *)((int)&CStack_80 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      if ((float)20 < ABS(CStack_f4.x)) {
        return 0;
      }
    }
    auStack_74._4_4_ = 0.0;
    afStack_6c[1] = 2.0;
    afStack_6c[0] = 3.0;
    if (&CStack_a0 != (CVector3f *)(auStack_74 + 4)) {
      CStack_a0.y = 3.0;
      CStack_a0.z = 2.0;
      CStack_a0.x = 0.0;
    }
    break;
  default:
    goto switchD_0045d6eb_default;
  }
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            ((CDemonActor *)this_ptr,&CStack_a0,&CStack_4c);
  fStack_b8 = CStack_4c.x;
  afStack_b4[(uint)bVar5 * -2] = *(float *)((int)&CStack_4c + (uint)bVar5 * -8 + 4);
  afStack_b4[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       *(float *)((int)&CStack_4c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  (*((item->vtable)._ub)->getBoundingBox)(item,(CBoundingBox3D *)&stack0xfffffec4);
  puVar3 = (uint *)&stack0xfffffec4;
  puVar4 = &stack0xfffffedc;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
    puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
  }
  fStack_58 = fStack_124 + fStack_118;
  fStack_54 = fStack_120 + fStack_114;
  fStack_50 = fStack_11c + fStack_110;
  afStack_6c[2] = fStack_124 + fStack_118;
  afStack_6c[(uint)bVar5 * -2 + 3] = afStack_6c[(uint)bVar5 * -2 + 6];
  afStack_6c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
       afStack_6c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 7];
  input_local_point = &CStack_d0;
  fStack_94 = afStack_6c[2] * 0.5f;
  afStack_90[0] = afStack_6c[3] * 0.5f;
  afStack_90[1] = fStack_5c * 0.5f;
  CStack_d0.x = afStack_6c[2] * 0.5f;
  *(float *)((int)&CStack_d0 + (uint)bVar5 * -8 + 4) = afStack_90[(uint)bVar5 * -2];
  *(float *)((int)&CStack_d0 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       afStack_90[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(item,input_local_point,&CStack_10c);
  afStack_2c[1] = CStack_10c.x;
  afStack_2c[(uint)bVar5 * -2 + 2] = *(float *)((int)&CStack_10c + (uint)bVar5 * -8 + 4);
  afStack_2c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 3] =
       *(float *)((int)&CStack_10c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  afStack_e4[2] = afStack_2c[1] - fStack_b8;
  afStack_e4[3] = afStack_2c[2] - afStack_b4[0];
  fStack_d4 = afStack_2c[3] - afStack_b4[1];
  fStack_e8 = afStack_2c[1] - fStack_b8;
  afStack_e4[(uint)bVar5 * -2] = afStack_e4[(uint)bVar5 * -2 + 3];
  afStack_e4[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_e4[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4];
  if ((ABS(afStack_e4[0]) <= (float)5) &&
     (fVar1 = SQRT(fStack_e8 * fStack_e8 + afStack_e4[1] * afStack_e4[1]),
     fVar1 <= (float)1.5)) {
    if (*best_distance < fVar1) {
      return 0;
    }
    *best_distance = fVar1;
    return 1;
  }
switchD_0045d6eb_default:
  return 0;
}
