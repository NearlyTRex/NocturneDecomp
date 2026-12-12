// Name: core_prye.cpp_CPrye_canReachPickup_FUN_005267c0
// Address: 005267c0
// Address Range: [[005267c0, 00526ce8]]
// Convention: __cdecl
// Signature: int __cdecl core_prye_cpp_CPrye_canReachPickup_FUN_005267c0(CPrye *this_ptr,CDemonActor *item,int pickup_type,float *best_distance)

#include "nocturne.h"

int __cdecl core_prye_cpp_CPrye_canReachPickup_FUN_005267c0(CPrye *this_ptr,CDemonActor *item,int pickup_type,float *best_distance)

{
  float fVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  int iVar4;
  float *pfVar5;
  byte bVar6;
  float afStackY_1108 [1002];
  CVector3f *input_local_point;
  float in_stack_fffffea8;
  CVector3f *in_stack_fffffeac;
  float fStack_150;
  float fStack_14c;
  float fStack_148;
  float fStack_144;
  CBoundingBox3D CStack_140;
  CVector3f CStack_120;
  float afStack_114 [4];
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  byte auStack_f0 [8];
  float afStack_e8 [4];
  float fStack_d8;
  float afStack_d4 [7];
  uint uStack_b8;
  uint uStack_b4;
  float afStack_b0 [6];
  CVector3f CStack_98;
  CVector3f CStack_8c;
  float afStack_80 [4];
  float afStack_70 [4];
  float fStack_60;
  CVector3f CStack_5c;
  CVector3f CStack_50;
  CVector3f CStack_3c;
  float fStack_30;
  float afStack_2c [7];
  
  bVar6 = 0;
  iVar4 = 0;
  for (iVar2 = 0; iVar2 < g_CDemonMission_PTR_00600530->delete_queue_count; iVar2 = iVar2 + 1) {
    if (item == *(CDemonActor **)((int)g_CDemonMission_PTR_00600530->delete_queue_actors + iVar4)) {
      return 0;
    }
    iVar4 = iVar4 + 4;
  }
  switch(pickup_type) {
  case 1:
    if ((this_ptr->base).base.carry_hands[0].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
              (item,&(this_ptr->base).base.base.location.position,(CVector3f *)(auStack_f0 + 4));
    afStack_2c[0] = (float)auStack_f0._4_4_;
    afStack_2c[(uint)bVar6 * -2 + 1] = afStack_e8[(uint)bVar6 * -2];
    afStack_2c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 2] =
         afStack_e8[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
    afStack_2c[3] =
         SQRT(afStack_2c[2] * afStack_2c[2] +
              afStack_2c[0] * afStack_2c[0] + afStack_2c[1] * afStack_2c[1]);
    if (afStack_2c[3] <= 0.0) {
      afStack_2c[1] = 0.0;
      afStack_2c[0] = 0.0;
      afStack_2c[2] = 0.0;
    }
    else {
      fVar1 = 1.0 / afStack_2c[3];
      afStack_2c[0] = afStack_2c[0] * fVar1;
      afStack_2c[1] = afStack_2c[1] * fVar1;
      afStack_2c[2] = afStack_2c[2] * fVar1;
    }
    if (0.0 < afStack_2c[2]) {
      return 0;
    }
    afStack_b0[1] = 3.0;
    afStack_b0[2] = 2.0;
    afStack_b0[0] = 0.0;
    if (afStack_b0 + 3 != afStack_b0) {
      afStack_b0[5] = 2.0;
      afStack_b0[3] = 0.0;
      afStack_b0[4] = 3.0;
    }
    break;
  case 2:
    if ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    uStack_b8 = 0x40400000;
    uStack_b4 = 0x40000000;
    afStack_d4[6] = 0.0;
    if (afStack_b0 + 3 != afStack_e8 + 0xb) {
      afStack_b0[5] = 2.0;
      afStack_b0[4] = 3.0;
      afStack_b0[3] = 0.0;
    }
    break;
  case 3:
  case 4:
    if ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    if ((item != (CDemonActor *)0x0) &&
       (iVar2 = (*((item->vtable)._ub)->canPickup)(item,(CDemonActor *)this_ptr), iVar2 == 4)) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                (item,&(this_ptr->base).base.base.location.position,(CVector3f *)auStack_f0);
      in_stack_fffffeac = &CStack_3c;
      CStack_3c.x = (float)auStack_f0._0_4_;
      *(float *)((int)&CStack_3c + (uint)bVar6 * -8 + 4) = afStack_e8[(uint)bVar6 * -2 + -1];
      *(float *)((int)&CStack_3c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
           afStack_e8[(uint)bVar6 * -2 + (uint)bVar6 * -2];
      in_stack_fffffea8 = 7.568927e-39;
      core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250
                (in_stack_fffffeac,&CStack_120);
      fStack_30 = CStack_120.x;
      afStack_2c[(uint)bVar6 * -2] = afStack_114[(uint)bVar6 * -2 + -2];
      afStack_2c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
           afStack_114[(uint)bVar6 * -2 + (uint)bVar6 * -2 + -1];
      if ((float)20 < ABS(afStack_2c[0])) {
        return 0;
      }
    }
    afStack_80[0] = 0.0;
    afStack_80[1] = 3.0;
    afStack_80[2] = 2.0;
    if (afStack_b0 + 3 != afStack_80) {
      afStack_b0[4] = 3.0;
      afStack_b0[5] = 2.0;
      afStack_b0[3] = 0.0;
    }
    break;
  case 5:
    afStack_d4[4] = 0.0;
    afStack_d4[5] = 0.0;
    afStack_d4[3] = 0.0;
    if (afStack_b0 + 3 != afStack_e8 + 8) {
      afStack_b0[4] = 0.0;
      afStack_b0[5] = 0.0;
      afStack_b0[3] = 0.0;
    }
    break;
  default:
    goto switchD_00526cc8_default;
  }
  afStack_d4[1] = 0.0;
  afStack_d4[2] = 0.0;
  afStack_d4[0] = 0.0;
  if (afStack_b0 + 3 != afStack_e8 + 5) {
    afStack_b0[4] = 0.0;
    afStack_b0[5] = 0.0;
    afStack_b0[3] = 0.0;
  }
  (*((item->vtable)._ub)->getBoundingBox)(item,&CStack_140);
  pCVar3 = &CStack_140;
  pfVar5 = (float *)&stack0xfffffea8;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar5 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar6 * -2 + 1) * 4);
    pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
  }
  afStack_80[3] = in_stack_fffffea8 + fStack_14c;
  afStack_70[0] = (float)in_stack_fffffeac + fStack_148;
  afStack_70[1] = fStack_150 + fStack_144;
  afStack_114[1] = in_stack_fffffea8 + fStack_14c;
  afStack_114[(uint)bVar6 * -2 + 2] = afStack_70[(uint)bVar6 * -2];
  afStack_114[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 3] =
       afStack_70[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
  input_local_point = &CStack_98;
  CStack_120.y = afStack_114[1] * 0.5f;
  CStack_120.z = afStack_114[2] * 0.5f;
  afStack_114[0] = afStack_114[3] * 0.5f;
  CStack_98.x = afStack_114[1] * 0.5f;
  *(float *)((int)&CStack_98 + (uint)bVar6 * -8 + 4) = afStack_114[(uint)bVar6 * -2 + -1];
  *(float *)((int)&CStack_98 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
       afStack_114[(uint)bVar6 * -2 + (uint)bVar6 * -2];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(item,input_local_point,&CStack_50);
  CStack_8c.x = CStack_50.x;
  *(uint *)((int)&CStack_8c + (uint)bVar6 * -8 + 4) =
       *(uint *)((int)&CStack_50 + (uint)bVar6 * -8 + 4);
  *(uint *)((int)&CStack_8c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
       *(uint *)((int)&CStack_50 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
            ((CDemonActor *)this_ptr,&CStack_8c,&CStack_5c);
  afStack_70[2] = CStack_5c.x;
  afStack_70[(uint)bVar6 * -2 + 3] = *(float *)((int)&CStack_5c + (uint)bVar6 * -8 + 4);
  afStack_70[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
       *(float *)((int)&CStack_5c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
  fStack_104 = afStack_70[2] - afStack_b0[3];
  fStack_100 = afStack_70[3] - afStack_b0[4];
  fStack_fc = fStack_60 - afStack_b0[5];
  afStack_e8[2] = afStack_70[2] - afStack_b0[3];
  afStack_e8[(uint)bVar6 * -2 + 3] = afStack_114[(uint)bVar6 * -2 + 5];
  afStack_e8[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
       afStack_114[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 6];
  if ((ABS(afStack_e8[3]) <= (float)5) &&
     (((fVar1 = SQRT(afStack_e8[2] * afStack_e8[2] + fStack_d8 * fStack_d8), pickup_type == 5 ||
       (fVar1 <= 3.0f)) && (0.0 <= fStack_d8)))) {
    if (*best_distance < fVar1) {
      return 0;
    }
    *best_distance = fVar1;
    return 1;
  }
switchD_00526cc8_default:
  return 0;
}
