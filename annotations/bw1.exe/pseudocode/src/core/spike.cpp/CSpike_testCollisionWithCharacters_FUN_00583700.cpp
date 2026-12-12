// Name: core_spike.cpp_CSpike_testCollisionWithCharacters_FUN_00583700
// Address: 00583700
// Address Range: [[00583700, 00583d0a]]
// Convention: __cdecl
// Signature: void __cdecl core_spike_cpp_CSpike_testCollisionWithCharacters_FUN_00583700(CSpike *this_ptr)

#include "nocturne.h"

void __cdecl core_spike_cpp_CSpike_testCollisionWithCharacters_FUN_00583700(CSpike *this_ptr)

{
  CLocation *input_world_point;
  CCharacter *this_ptr_00;
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  CVector3f *pCVar5;
  CBoundingBox3D *pCVar6;
  float *pfVar7;
  byte bVar8;
  float afStackY_10f0 [933];
  SDamageInfo *this_ptr_01;
  CVector3f aCStack_238 [8];
  byte auStack_1d0 [56];
  CSpike *pCStack_198;
  SCollisionInfo SStack_194;
  byte auStack_16c [24];
  float fStack_154;
  float fStack_150;
  float fStack_14c;
  float fStack_148;
  float fStack_144;
  CBoundingBox3D CStack_140;
  byte auStack_128 [32];
  float fStack_108;
  CVector3f CStack_104;
  CVector3f CStack_f8;
  CVector3f CStack_e4;
  float fStack_d8;
  float afStack_d4 [2];
  CVector3f CStack_cc;
  float fStack_c0;
  float afStack_bc [2];
  CVector3f CStack_b4;
  byte auStack_a8 [8];
  float afStack_a0 [4];
  CVector3f CStack_90;
  float fStack_84;
  float afStack_80 [2];
  byte auStack_78 [8];
  float afStack_70 [4];
  byte auStack_60 [8];
  float afStack_58 [2];
  CVector3f aCStack_50 [2];
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  CLocation *pCStack_24;
  ECollisionType EStack_20;
  int iStack_1c;
  uint uStack_18;
  float fStack_14;
  
  bVar8 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_140);
  pCVar6 = &CStack_140;
  pfVar7 = (float *)(auStack_16c + 0x14);
  for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
    *pfVar7 = (pCVar6->min).x;
    pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
    pfVar7 = pfVar7 + (uint)bVar8 * -2 + 1;
  }
  auStack_16c._20_4_ = (float)auStack_16c._20_4_ + -0.1f;
  fStack_154 = fStack_154 + -0.1f;
  fStack_14c = fStack_14c + 0.1f;
  fStack_148 = fStack_148 + 0.1f;
  core_box_cpp_CBoundingBox3D_reset_FUN_00421570((CBoundingBox3D *)auStack_128);
  __arrinit(aCStack_238,8,&g_CVectorTypeInfo);
  pCVar5 = aCStack_238;
  uStack_18 = 0;
  do {
    core_box_cpp_CBoundingBox3D_getCorner_FUN_00420570
              ((CBoundingBox3D *)(auStack_16c + 0x14),uStack_18,(CVector3f *)(auStack_a8 + 4));
    aCStack_50[0].x = (float)auStack_a8._4_4_;
    *(float *)((int)aCStack_50 + (uint)bVar8 * -8 + 4) = afStack_a0[(uint)bVar8 * -2];
    *(float *)((int)aCStack_50 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
         afStack_a0[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
              (&this_ptr->base,aCStack_50,(CVector3f *)(auStack_60 + 4));
    auStack_78._4_4_ = auStack_60._4_4_;
    afStack_70[(uint)bVar8 * -2] = afStack_58[(uint)bVar8 * -2];
    afStack_70[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
         afStack_58[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
    if (pCVar5 != (CVector3f *)(auStack_78 + 4)) {
      pCVar5->x = (float)auStack_78._4_4_;
      pCVar5->y = afStack_70[0];
      pCVar5->z = afStack_70[1];
    }
    core_box_cpp_CBoundingBox3D_expand_FUN_00420500((CBoundingBox3D *)auStack_128,pCVar5);
    uStack_18 = uStack_18 + 1;
    pCVar5 = pCVar5 + 1;
  } while ((int)uStack_18 < 8);
  fStack_38 = SQRT(fStack_150 * fStack_150 +
                   (float)auStack_16c._20_4_ * (float)auStack_16c._20_4_ + fStack_154 * fStack_154);
  fStack_34 = SQRT(fStack_144 * fStack_144 + fStack_148 * fStack_148 + fStack_14c * fStack_14c);
  fStack_30 = fStack_38;
  if (fStack_38 < fStack_34) {
    fStack_30 = fStack_34;
  }
  fStack_30 = fStack_30 * 2.0f + 10.0f;
  fStack_2c = fStack_30 * fStack_30;
  CStack_104.z = fStack_144 - fStack_150;
  CStack_104.x = 0.0;
  CStack_104.y = 0.0;
  fStack_14 = CStack_104.z;
  core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0(&this_ptr->base,&CStack_104,&CStack_f8);
  CStack_b4.y = CStack_f8.x;
  *(uint *)(auStack_a8 + (uint)bVar8 * -8 + -4) =
       *(uint *)((int)&CStack_f8 + (uint)bVar8 * -8 + 4);
  *(uint *)(auStack_a8 + (uint)bVar8 * -8 + (uint)bVar8 * -8) =
       *(uint *)((int)&CStack_f8 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
  pCStack_24 = &(this_ptr->base).location;
  iStack_1c = 0;
  EStack_20 = COLLISION_TYPE_NONE;
  while( true ) {
    if (g_CDemonSetPtr->character_count <= iStack_1c) break;
    this_ptr_00 = *(CCharacter **)((int)g_CDemonSetPtr->characters + EStack_20);
    input_world_point = &(this_ptr_00->base).location;
    fVar1 = (pCStack_24->position).x - (input_world_point->position).x;
    fVar3 = (pCStack_24->position).y - (this_ptr_00->base).location.position.y;
    fVar2 = (pCStack_24->position).z - (this_ptr_00->base).location.position.z;
    if (fVar2 * fVar2 + fVar3 * fVar3 + fVar1 * fVar1 <= fStack_2c) {
      core_setcolid_cpp_SCollisionInfo_ctor_FUN_005593c0((SCollisionInfo *)(auStack_1d0 + 0x34));
      auStack_1d0._52_4_ = (CSpike *)0x0;
      EStack_20 = (*((this_ptr_00->base).vtable._ub)->getCollisionType)
                            (&this_ptr_00->base,(SCollisionInfo *)(auStack_1d0 + 0x34));
      if (EStack_20 != COLLISION_TYPE_NONE) {
        SStack_194.cylinder_bottom_y = 0.0;
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  (&this_ptr->base,&input_world_point->position,(CVector3f *)auStack_60);
        CStack_e4.x = (float)auStack_60._0_4_;
        *(float *)((int)&CStack_e4 + (uint)bVar8 * -8 + 4) = afStack_58[(uint)bVar8 * -2 + -1];
        *(float *)((int)&CStack_e4 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
             afStack_58[(uint)bVar8 * -2 + (uint)bVar8 * -2];
        if (CStack_e4.x < fStack_150) {
          CStack_e4.x = fStack_150;
        }
        if (fStack_144 < CStack_e4.x) {
          CStack_e4.x = fStack_144;
        }
        if (CStack_e4.y < fStack_14c) {
          CStack_e4.y = fStack_14c;
        }
        if (CStack_140.min.x < CStack_e4.y) {
          CStack_e4.y = CStack_140.min.x;
        }
        CStack_e4.z = 0.0;
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                  (&this_ptr->base,&CStack_e4,(CVector3f *)auStack_78);
        CStack_90.x = (float)auStack_78._0_4_;
        *(uint *)((int)&CStack_90 + (uint)bVar8 * -8 + 4) =
             *(uint *)(auStack_78 + (uint)bVar8 * -8 + 4);
        *(float *)((int)&CStack_90 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
             afStack_70[(uint)bVar8 * -2 + (uint)bVar8 * -2];
        aCStack_238[0].x =
             core_actor_cpp_CDemonActor_rayIntersect_FUN_00409170
                       (&this_ptr_00->base,&CStack_90,(CVector3f *)auStack_a8,
                        (SActorRayHit *)auStack_16c,&SStack_194,EStack_20,
                        (CBoundingBox3D *)(auStack_128 + 8));
        fVar3 = CStack_90.z;
        fVar2 = CStack_90.y;
        fVar1 = CStack_90.x;
        if ((0.0 <= aCStack_238[0].x) && (aCStack_238[0].x <= 1.0)) {
          pCVar5 = &CStack_cc;
          fStack_d8 = (float)auStack_a8._0_4_ * aCStack_238[0].x;
          afStack_d4[0] = (float)auStack_a8._4_4_ * aCStack_238[0].x;
          afStack_d4[1] = afStack_a0[0] * aCStack_238[0].x;
          fStack_c0 = (float)auStack_a8._0_4_ * aCStack_238[0].x;
          afStack_bc[(uint)bVar8 * -2] = afStack_d4[(uint)bVar8 * -2];
          afStack_bc[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
               afStack_d4[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
          fStack_84 = fVar1 + fStack_c0;
          afStack_80[0] = fVar2 + afStack_bc[0];
          afStack_80[1] = fVar3 + afStack_bc[1];
          CStack_cc.x = fVar1 + fStack_c0;
          *(float *)((int)&CStack_cc + (uint)bVar8 * -8 + 4) = afStack_80[(uint)bVar8 * -2];
          *(float *)((int)&CStack_cc + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
               afStack_80[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                    (&this_ptr_00->base,pCVar5,&CStack_b4);
          this_ptr_01 = (SDamageInfo *)auStack_1d0;
          fStack_108 = CStack_b4.x;
          *(uint *)((int)&CStack_104 + (uint)bVar8 * -8) =
               *(uint *)(auStack_a8 + (uint)bVar8 * -8 + -8);
          *(uint *)((int)&CStack_104 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 4) =
               *(uint *)(auStack_a8 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -4);
          core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010(this_ptr_01);
          auStack_1d0._4_4_ = this_ptr->damage_strength;
          auStack_1d0._48_4_ = DAMAGE_TYPE_ATTACK_BLADE;
          if ((float *)(auStack_1d0 + 0x1c) != &fStack_108) {
            auStack_1d0._28_4_ = fStack_108;
            auStack_1d0._32_4_ = CStack_104.x;
            auStack_1d0._36_4_ = CStack_104.y;
          }
          auStack_1d0._52_4_ = this_ptr;
          pCStack_198 = this_ptr;
          (*(((this_ptr_00->base).vtable._uc)->_uc).processDamage)
                    (this_ptr_00,(SDamageInfo *)auStack_1d0);
        }
      }
    }
    iStack_1c = iStack_1c + 1;
    EStack_20 = EStack_20 + 4;
  }
  return;
}
