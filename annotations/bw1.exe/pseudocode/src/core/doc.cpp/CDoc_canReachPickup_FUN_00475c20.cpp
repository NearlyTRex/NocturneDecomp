// Name: core_doc.cpp_CDoc_canReachPickup_FUN_00475c20
// Address: 00475c20
// Address Range: [[00475c20, 00476079]]
// Convention: __cdecl
// Signature: int __cdecl core_doc_cpp_CDoc_canReachPickup_FUN_00475c20(CDoc *this_ptr,CDemonActor *item,int pickup_type,float *best_distance)

#include "nocturne.h"

int __cdecl core_doc_cpp_CDoc_canReachPickup_FUN_00475c20(CDoc *this_ptr,CDemonActor *item,int pickup_type,float *best_distance)

{
  float fVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_10f4 [1003];
  CVector3f *input_local_point;
  CVector3f *in_stack_fffffec4;
  float fStack_138;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  CBoundingBox3D CStack_124;
  float fStack_10c;
  float afStack_108 [2];
  CVector3f CStack_100;
  float fStack_f4;
  float afStack_f0 [4];
  float fStack_e0;
  CVector3f CStack_dc;
  CVector3f CStack_d0;
  CVector3f CStack_c4;
  float fStack_b8;
  float afStack_b4 [4];
  float fStack_a4;
  CVector3f CStack_a0;
  float fStack_8c;
  float afStack_88 [3];
  CVector3f CStack_7c;
  byte auStack_68 [8];
  float afStack_60 [4];
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  CVector3f CStack_38;
  byte auStack_2c [8];
  float afStack_24 [5];
  
  bVar5 = 0;
  switch(pickup_type) {
  case 1:
    if ((this_ptr->base).base.carry_hands[0].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
              (item,&(this_ptr->base).base.base.location.position,&CStack_dc);
    fStack_4c = CStack_dc.x;
    afStack_60[(uint)bVar5 * -2 + 6] = *(float *)((int)&CStack_dc + (uint)bVar5 * -8 + 4);
    afStack_60[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 7] =
         *(float *)((int)&CStack_dc + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
    afStack_24[2] = SQRT(fStack_44 * fStack_44 + fStack_4c * fStack_4c + fStack_48 * fStack_48);
    if (afStack_24[2] <= 0.0) {
      fStack_48 = 0.0;
      fStack_4c = 0.0;
      fStack_44 = 0.0;
    }
    else {
      fVar1 = 1.0 / afStack_24[2];
      fStack_4c = fStack_4c * fVar1;
      fStack_48 = fStack_48 * fVar1;
      fStack_44 = fStack_44 * fVar1;
    }
    if (0.0 < fStack_44) {
      return 0;
    }
    CStack_c4.x = 0.0;
    CStack_c4.y = 3.0;
    CStack_c4.z = 2.0;
    if (&CStack_100 != &CStack_c4) {
      CStack_100.y = 3.0;
      CStack_100.z = 2.0;
      CStack_100.x = 0.0;
    }
    break;
  case 2:
    if ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    CStack_a0.y = 3.0;
    CStack_a0.z = 2.0;
    CStack_a0.x = 0.0;
    if (&CStack_100 != (CVector3f *)(afStack_b4 + 5)) {
      CStack_100.y = 3.0;
      CStack_100.z = 2.0;
      CStack_100.x = 0.0;
    }
    break;
  case 3:
  case 4:
    if ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0) {
      return 0;
    }
    if ((item != (CDemonActor *)0x0) &&
       (iVar2 = (*((item->vtable)._ub)->canPickup)(item,(CDemonActor *)this_ptr), iVar2 == 4)) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                (item,&(this_ptr->base).base.base.location.position,(CVector3f *)auStack_2c);
      in_stack_fffffec4 = &CStack_38;
      CStack_38.x = (float)auStack_2c._0_4_;
      *(float *)(auStack_2c + (uint)bVar5 * -8 + -8) = afStack_24[(uint)bVar5 * -2 + -1];
      *(float *)(auStack_2c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + -4) =
           afStack_24[(uint)bVar5 * -2 + (uint)bVar5 * -2];
      core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                (in_stack_fffffec4,(CVector3f *)auStack_68);
      fStack_8c = (float)auStack_68._0_4_;
      afStack_88[(uint)bVar5 * -2] = afStack_60[(uint)bVar5 * -2 + -1];
      afStack_88[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           afStack_60[(uint)bVar5 * -2 + (uint)bVar5 * -2];
      if ((float)20 < ABS(afStack_88[0])) {
        return 0;
      }
    }
    CStack_7c.x = 0.0;
    CStack_7c.z = 2.0;
    CStack_7c.y = 3.0;
    if (&CStack_100 != (CVector3f *)(afStack_88 + 3)) {
      CStack_100.y = 3.0;
      CStack_100.z = 2.0;
      CStack_100.x = 0.0;
    }
    break;
  default:
    goto switchD_00475c3b_default;
  }
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
            ((CDemonActor *)this_ptr,&CStack_100,&CStack_d0);
  afStack_b4[2] = CStack_d0.x;
  afStack_b4[(uint)bVar5 * -2 + 3] = *(float *)((int)&CStack_d0 + (uint)bVar5 * -8 + 4);
  afStack_b4[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
       *(float *)((int)&CStack_d0 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  (*((item->vtable)._ub)->getBoundingBox)(item,&CStack_124);
  pCVar3 = &CStack_124;
  pfVar4 = (float *)&stack0xfffffec4;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  afStack_60[2] = (float)in_stack_fffffec4 + fStack_130;
  afStack_60[3] = fStack_138 + fStack_12c;
  fStack_50 = fStack_134 + fStack_128;
  afStack_88[0] = (float)in_stack_fffffec4 + fStack_130;
  afStack_88[(uint)bVar5 * -2 + 1] = afStack_60[(uint)bVar5 * -2 + 3];
  afStack_88[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 2] =
       afStack_60[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4];
  input_local_point = (CVector3f *)(auStack_68 + 4);
  fStack_b8 = afStack_88[0] * 0.5f;
  afStack_b4[0] = afStack_88[1] * 0.5f;
  afStack_b4[1] = afStack_88[2] * 0.5f;
  auStack_68._4_4_ = afStack_88[0] * 0.5f;
  afStack_60[(uint)bVar5 * -2] = afStack_b4[(uint)bVar5 * -2];
  afStack_60[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_b4[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
            (item,input_local_point,(CVector3f *)(auStack_2c + 4));
  afStack_f0[2] = (float)auStack_2c._4_4_;
  afStack_f0[(uint)bVar5 * -2 + 3] = afStack_24[(uint)bVar5 * -2];
  afStack_f0[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
       afStack_24[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  fStack_10c = afStack_f0[2] - afStack_b4[2];
  afStack_108[0] = afStack_f0[3] - afStack_b4[3];
  afStack_108[1] = fStack_e0 - fStack_a4;
  fStack_f4 = afStack_f0[2] - afStack_b4[2];
  afStack_f0[(uint)bVar5 * -2] = afStack_108[(uint)bVar5 * -2];
  afStack_f0[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_108[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  if (ABS(afStack_f0[0]) <= (float)5) {
    fVar1 = SQRT(fStack_f4 * fStack_f4 + afStack_f0[1] * afStack_f0[1]);
    if (g_CGamePtr->game_control == CONTROL_MODE_POINT_AND_CLICK) {
      if ((float)3.5 < fVar1) {
        return 0;
      }
    }
    else if ((float)1.5 < fVar1) {
      return 0;
    }
    if (*best_distance < fVar1) {
      return 0;
    }
    *best_distance = fVar1;
    return 1;
  }
switchD_00475c3b_default:
  return 0;
}
