// Name: core_actor.cpp_CDemonActor_processMeleeHit_FUN_00409f60
// Address: 00409f60
// Address Range: [[00409f60, 0040ac90]]
// Convention: __cdecl
// Signature: int __cdecl core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f60(CDemonActor *this_ptr,int hit_type)

#include "nocturne.h"

int __cdecl core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f60(CDemonActor *this_ptr,int hit_type)

{
  CDemonActor *pCVar1;
  float fVar2;
  CCharacter *this_ptr_00;
  float fVar3;
  EDeathState EVar4;
  CGlass *pCVar5;
  CTrigger *pCVar6;
  CFlameCan *this_ptr_01;
  int iVar7;
  uint *puVar8;
  float *pfVar9;
  CCharacter *unaff_EDI;
  uint *puVar10;
  CBoundingBox3D *pCVar11;
  byte bVar12;
  double dVar13;
  float afStackY_1178 [79];
  CDemonActor *apCStackY_103c [802];
  CVector3f *pCVar14;
  EBloodType blood_type;
  byte auStack_378 [60];
  byte auStack_33c [60];
  byte auStack_300 [60];
  byte auStack_2c4 [60];
  byte auStack_288 [12];
  float fStack_27c;
  float fStack_278;
  float fStack_274;
  float fStack_26c;
  float fStack_268;
  float fStack_264;
  byte auStack_25c [28];
  byte auStack_240 [56];
  CBoundingBox3D CStack_208;
  byte auStack_1f0 [44];
  uint auStack_1c4 [5];
  float fStack_1b0;
  CBoundingBox3D CStack_1a8;
  byte auStack_190 [12];
  float afStack_184 [5];
  float fStack_170;
  float afStack_16c [2];
  CVector3f CStack_164;
  float fStack_158;
  float afStack_154 [5];
  float fStack_140;
  float afStack_13c [2];
  CVector3f CStack_134;
  byte auStack_128 [24];
  float fStack_110;
  CVector3f CStack_10c;
  CVector3f CStack_100;
  byte auStack_f4 [12];
  uint uStack_e8;
  uint uStack_e4;
  float fStack_e0;
  float afStack_dc [4];
  float fStack_cc;
  CVector3f CStack_c8;
  float fStack_bc;
  CVector3f CStack_b8;
  float fStack_ac;
  byte auStack_a8 [8];
  float fStack_a0;
  byte auStack_9c [16];
  float fStack_8c;
  float afStack_88 [2];
  CVector3f aCStack_80 [2];
  byte auStack_60 [12];
  float afStack_54 [2];
  CDemonActor *pCStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  CTrigger *pCStack_3c;
  CCrate *pCStack_38;
  int iStack_34;
  int iStack_30;
  CGlass *pCStack_2c;
  int iStack_28;
  CVector3f *pCStack_24;
  CDemonActor *pCStack_20;
  CCharacter *pCStack_1c;
  CTrigger *pCStack_18;
  float fStack_14;
  
  bVar12 = 0;
  iStack_48 = 0;
  iStack_44 = 0;
  CStack_c8.x = 0.0;
  CStack_c8.y = 0.0;
  (*((this_ptr->vtable)._ub)->getBoundingBox)(this_ptr,(CBoundingBox3D *)(auStack_1f0 + 0x14));
  puVar8 = (uint *)(auStack_1f0 + 0x14);
  puVar10 = auStack_1c4;
  for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar10 = *puVar8;
    puVar8 = puVar8 + (uint)bVar12 * -2 + 1;
    puVar10 = puVar10 + (uint)bVar12 * -2 + 1;
  }
  CStack_c8.z = fStack_1b0;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(this_ptr,&CStack_c8,&CStack_164);
  iVar7 = iStack_48;
  fStack_bc = CStack_164.x;
  *(uint *)((int)&CStack_b8 + (uint)bVar12 * -8) =
       *(uint *)((int)&CStack_164 + (uint)bVar12 * -8 + 4);
  *(uint *)((int)&CStack_b8 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 4) =
       *(uint *)((int)&CStack_164 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
  if (iVar7 == 1) {
    uStack_e4 = 0xc0400000;
    auStack_f4._8_4_ = 0.0;
    uStack_e8 = 0;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
              (this_ptr,(CVector3f *)(auStack_f4 + 8),aCStack_80);
    fVar2 = CStack_b8.x;
    fVar3 = fStack_bc;
    afStack_dc[2] = aCStack_80[0].x;
    afStack_dc[(uint)bVar12 * -2 + 3] = *(float *)((int)aCStack_80 + (uint)bVar12 * -8 + 4);
    afStack_dc[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4] =
         *(float *)((int)aCStack_80 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
    CStack_b8.z = fVar3 + afStack_dc[2];
    fStack_ac = fVar2 + afStack_dc[3];
    auStack_a8._0_4_ = CStack_b8.y + fStack_cc;
    fStack_170 = fVar3 + afStack_dc[2];
    afStack_16c[(uint)bVar12 * -2] = (&fStack_ac)[(uint)bVar12 * -2];
    afStack_16c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
         *(float *)(auStack_a8 + (uint)bVar12 * -8 + (uint)bVar12 * -8);
    if (&fStack_110 != &fStack_170) {
      fStack_110 = fStack_170;
      CStack_10c.x = afStack_16c[0];
      CStack_10c.y = afStack_16c[1];
    }
  }
  iVar7 = core_actor_cpp_isOfClass_FUN_0040c790(this_ptr,"CHolycross");
  if (iVar7 != 0) {
    iStack_48 = 1;
    if ((CLocation *)&fStack_110 != &this_ptr->location) {
      fStack_110 = (this_ptr->location).position.x;
      CStack_10c.x = (this_ptr->location).position.y;
      CStack_10c.y = (this_ptr->location).position.z;
    }
    auStack_128._0_4_ = 0.0;
    auStack_128._4_4_ = 2.0;
    auStack_128._8_4_ = 0.0;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
              (this_ptr,(CVector3f *)auStack_128,(CVector3f *)(auStack_a8 + 4));
    fStack_158 = (float)auStack_a8._4_4_;
    afStack_154[(uint)bVar12 * -2] = (&fStack_a0)[(uint)bVar12 * -2];
    afStack_154[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
         *(float *)(auStack_9c + (uint)bVar12 * -8 + (uint)bVar12 * -8);
    fStack_e0 = (this_ptr->location).position.x + fStack_158;
    afStack_dc[0] = (this_ptr->location).position.y + afStack_154[0];
    afStack_dc[1] = (this_ptr->location).position.z + afStack_154[1];
    fStack_8c = fStack_e0;
    afStack_88[(uint)bVar12 * -2] = afStack_dc[(uint)bVar12 * -2];
    afStack_88[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
         afStack_dc[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
    if (&fStack_bc != &fStack_8c) {
      fStack_bc = fStack_8c;
      CStack_b8.x = afStack_88[0];
      CStack_b8.y = afStack_88[1];
    }
  }
  iStack_30 = 0x40000000;
  CStack_134.x = 0.0;
  CStack_134.z = 1.0;
  CStack_134.y = 0.0;
  core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
            (this_ptr,&CStack_134,(CVector3f *)(auStack_190 + 8));
  fStack_140 = (float)auStack_190._8_4_;
  afStack_13c[(uint)bVar12 * -2] = afStack_184[(uint)bVar12 * -2];
  afStack_13c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
       afStack_184[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
  pCStack_20 = (*((this_ptr->vtable)._ub)->getCarrier)(this_ptr);
  if (iStack_44 == 0) {
    iStack_28 = iStack_44;
    for (iStack_34 = iStack_44; iStack_34 < g_CDemonSetPtr->actor_count; iStack_34 = iStack_34 + 1)
    {
      pCVar1 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + iStack_28);
      if ((pCVar1 != this_ptr) && (pCVar1 != pCStack_20)) {
        this_ptr_00 = (CCharacter *)
                      core_actor_cpp_castToClassHash_FUN_0040c840
                                (pCVar1,g_CCharacterClassInfo.name_hash);
        if (this_ptr_00 == (CCharacter *)0x0) {
          pCStack_18 = (CTrigger *)
                       core_actor_cpp_castToClassHash_FUN_0040c840
                                 (pCVar1,g_CTriggerClassInfo.name_hash);
          if (pCStack_18 == (CTrigger *)0x0) {
            pCStack_4c = core_actor_cpp_castToClassHash_FUN_0040c840
                                   (pCVar1,g_CGlassClassInfo.name_hash);
            if (pCStack_4c != (CDemonActor *)0x0) {
              pCVar5 = pCStack_2c;
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                        (pCStack_4c,&CStack_b8,(CVector3f *)auStack_190);
              pCVar1 = pCStack_4c;
              pCVar14 = (CVector3f *)auStack_f4;
              auStack_f4._0_4_ = auStack_190._0_4_;
              *(uint *)(auStack_f4 + (uint)bVar12 * -8 + 4) =
                   *(uint *)(auStack_190 + (uint)bVar12 * -8 + 4);
              *(float *)(auStack_f4 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8) =
                   afStack_184[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -1];
              (*((pCVar1->vtable)._ub)->getBoundingBox)(pCVar1,(CBoundingBox3D *)auStack_1f0);
              pfVar9 = (float *)auStack_1f0;
              pCVar11 = &CStack_1a8;
              for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
                (pCVar11->min).x = *pfVar9;
                pfVar9 = pfVar9 + (uint)bVar12 * -2 + 1;
                pCVar11 = (CBoundingBox3D *)((int)pCVar11 + ((uint)bVar12 * -2 + 1) * 4);
              }
              iVar7 = core_box_cpp_CBoundingBox3D_doesSphereIntersect_FUN_0041eed0
                                (&CStack_1a8,pCVar14,(float)pCVar5);
              if (iVar7 != 0) {
                core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)(auStack_300 + 0x2c))
                ;
                pCVar1 = pCStack_4c;
                (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                          (this_ptr,hit_type,(SDamageInfo *)(auStack_300 + 0x2c),pCStack_4c);
                (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                          (this_ptr,hit_type,(SDamageInfo *)auStack_2c4,pCVar1);
                pCVar5 = pCStack_2c;
                iVar7 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004cc5d0(pCStack_2c);
                if (iVar7 != 0) {
                  core_glass_cpp_CGlass_shatter_FUN_004cc040(pCVar5,(CVector3f *)(auStack_9c + 4));
                }
              }
            }
          }
          else {
            iVar7 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_0056ede0(pCStack_18,this_ptr);
            if (iVar7 != 0) {
              pCVar5 = pCStack_2c;
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                        (&pCStack_18->base,&CStack_b8,(CVector3f *)(auStack_60 + 8));
              pCVar6 = pCStack_18;
              pCVar14 = &CStack_100;
              CStack_100.x = (float)auStack_60._8_4_;
              *(float *)(auStack_f4 + (uint)bVar12 * -8 + -8) = afStack_54[(uint)bVar12 * -2];
              *(float *)(auStack_f4 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + -4) =
                   afStack_54[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
              (*((pCVar6->base).vtable._ub)->getBoundingBox)
                        (&pCVar6->base,(CBoundingBox3D *)(auStack_240 + 0x20));
              pfVar9 = (float *)(auStack_240 + 0x20);
              pCVar11 = &CStack_208;
              for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
                (pCVar11->min).x = *pfVar9;
                pfVar9 = pfVar9 + (uint)bVar12 * -2 + 1;
                pCVar11 = (CBoundingBox3D *)((int)pCVar11 + ((uint)bVar12 * -2 + 1) * 4);
              }
              iVar7 = core_box_cpp_CBoundingBox3D_doesSphereIntersect_FUN_0041eed0
                                (&CStack_208,pCVar14,(float)pCVar5);
              if (iVar7 != 0) {
                core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)(auStack_378 + 0x2c))
                ;
                pCVar6 = pCStack_18;
                (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                          (this_ptr,hit_type,(SDamageInfo *)(auStack_378 + 0x2c),&pCStack_18->base);
                engine_console_cpp_CConsole_printf_FUN_00441ff0
                          (g_CConsolePtr,"%s causing %5.2f damage to %s\n",this_ptr,
                           SUB84(__BITCAST_UINT64((double)(float)auStack_33c._4_4_),0),
                           (int)((ulonglong)(double)(float)auStack_33c._4_4_ >> 0x20),pCVar6);
                core_trigger_cpp_CTrigger_applyDamage_FUN_0056ee20(pCVar6,(float)auStack_33c._4_4_);
                (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                          (this_ptr,hit_type,(SDamageInfo *)auStack_33c,&pCVar6->base);
              }
            }
          }
        }
        else if (((pCStack_20 == (CDemonActor *)0x0) ||
                 (iVar7 = (*(((this_ptr_00->base).vtable._uc)->_uc).isInvulnerable)(this_ptr_00),
                 iVar7 == 0)) ||
                (iVar7 = core_actor_cpp_isOfClass_FUN_0040c790(&pCStack_1c->base,"CHero"),
                iVar7 == 0)) {
          pCStack_2c = (CGlass *)0x40000000;
          core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)auStack_25c);
          (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                    (this_ptr,hit_type,(SDamageInfo *)auStack_25c,(CDemonActor *)this_ptr_00);
          (*(((this_ptr_00->base).vtable._uc)->_uc).checkCylinderCollisionWorld)
                    (this_ptr_00,(CVector3f *)auStack_a8,2.0,(SDamageInfo *)(auStack_25c + 0x10));
          if (0.0 < (double)(float)auStack_240._8_4_) {
            blood_type = 0x40a3b1;
            dVar13 = round
                               ((double)(float)auStack_240._8_4_ * 0.5 + 1.0);
            hit_type = (int)ROUND(dVar13);
            core_gore_cpp_CGore_spawnBloodBurst_FUN_004ce9c0
                      (g_CGorePtr,(CVector3f *)auStack_9c,(CVector3f *)(auStack_128 + 8),hit_type,
                       blood_type);
            (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                      (this_ptr,hit_type,(SDamageInfo *)auStack_240,(CDemonActor *)this_ptr_00);
            fStack_14 = 1.4013e-45;
          }
        }
      }
      iStack_28 = iStack_28 + 4;
    }
  }
  if (iStack_44 == 1) {
    core_setcolid_cpp_CDemonSet_setRayType_FUN_0053ec90(g_CDemonSetPtr,1);
    core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,this_ptr);
    core_setcolid_cpp_CDemonSet_skipExactCollisions_FUN_0053ebd0(g_CDemonSetPtr);
    if (pCStack_20 != (CDemonActor *)0x0) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,pCStack_20);
    }
    iStack_30 = 0;
    pCStack_24 = &(this_ptr->location).position;
    while( true ) {
      fVar3 = core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0
                        (g_CDemonSetPtr,&CStack_10c,&CStack_b8);
      fStack_14 = fVar3;
      iVar7 = core_actor_cpp_isOfClass_FUN_0040c790(this_ptr,"CHolycross");
      if ((iVar7 != 0) && ((fVar3 < 0.0 || (1.0 < fVar3)))) {
        if (&CStack_10c != pCStack_24) {
          CStack_10c.x = pCStack_24->x;
          CStack_10c.y = pCStack_24->y;
          CStack_10c.z = pCStack_24->z;
        }
        CStack_10c.y = CStack_10c.y + -3.0f;
        fVar3 = core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0
                          (g_CDemonSetPtr,&CStack_10c,&CStack_b8);
        fStack_14 = fVar3;
      }
      if ((fVar3 < 0.0) || (1.0 < fVar3)) break;
      pCStack_1c = (CCharacter *)
                   core_actor_cpp_castToClassHash_FUN_0040c840
                             (g_CDemonSetPtr->collision_actor,g_CCharacterClassInfo.name_hash);
      if ((pCStack_1c != (CCharacter *)0x0) &&
         (EVar4 = (*(((pCStack_1c->base).vtable._uc)->_uc).getDeathState)(pCStack_1c),
         0 < (int)EVar4)) {
        pCStack_18 = (CTrigger *)0x0;
      }
      pCVar5 = (CGlass *)
               core_actor_cpp_castToClassHash_FUN_0040c840
                         (g_CDemonSetPtr->collision_actor,g_CGlassClassInfo.name_hash);
      pCVar6 = (CTrigger *)
               core_actor_cpp_castToClassHash_FUN_0040c840
                         (g_CDemonSetPtr->collision_actor,g_CTriggerClassInfo.name_hash);
      pCStack_3c = pCVar6;
      pCStack_38 = (CCrate *)
                   core_actor_cpp_castToClassHash_FUN_0040c840
                             (g_CDemonSetPtr->collision_actor,g_CCrateClassInfo.name_hash);
      this_ptr_01 = (CFlameCan *)
                    core_actor_cpp_castToClassHash_FUN_0040c840
                              (g_CDemonSetPtr->collision_actor,g_CFlameCanClassInfo.name_hash);
      pCVar1 = pCStack_20;
      if (pCStack_1c == (CCharacter *)0x0) {
        if (pCVar5 == (CGlass *)0x0) {
          if (pCVar6 == (CTrigger *)0x0) {
            if (pCStack_38 == (CCrate *)0x0) {
              if (this_ptr_01 == (CFlameCan *)0x0) {
                return iStack_40;
              }
              core_flamecan_cpp_CFlameCan_ignite_FUN_004a7110(this_ptr_01);
            }
            else {
              core_crate_cpp_CCrate_explode_FUN_004461c0(pCStack_38);
            }
          }
          else {
            iVar7 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_0056ede0(pCVar6,this_ptr);
            if (iVar7 != 0) {
              core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)(auStack_33c + 0x2c));
              (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                        (this_ptr,hit_type,(SDamageInfo *)(auStack_33c + 0x2c),(CDemonActor *)pCVar6
                        );
              engine_console_cpp_CConsole_printf_FUN_00441ff0
                        (g_CConsolePtr,"%s causing %5.2f damage to %s\n",this_ptr,
                         SUB84(__BITCAST_UINT64((double)(float)auStack_300._4_4_),0),
                         (int)((ulonglong)(double)(float)auStack_300._4_4_ >> 0x20),pCVar6);
              core_trigger_cpp_CTrigger_applyDamage_FUN_0056ee20(pCVar6,(float)auStack_300._4_4_);
              (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                        (this_ptr,hit_type,(SDamageInfo *)auStack_300,(CDemonActor *)0x0);
            }
            core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,&pCStack_3c->base);
          }
        }
        else {
          core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)&stack0xfffffc78);
          (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                    (this_ptr,hit_type,(SDamageInfo *)&stack0xfffffc78,(CDemonActor *)pCVar5);
          (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                    (this_ptr,hit_type,(SDamageInfo *)auStack_378,(CDemonActor *)pCVar5);
          iVar7 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004cc5d0(pCVar5);
          if (iVar7 == 0) {
            return iStack_40;
          }
          core_glass_cpp_CGlass_shatter_FUN_004cc040
                    (pCVar5,&g_CDemonSetPtr->collision_impact_position);
        }
      }
      else if (((pCStack_20 == (CDemonActor *)0x0) ||
               (iVar7 = (*(((pCStack_1c->base).vtable._uc)->_uc).isInvulnerable)(pCStack_1c),
               iVar7 == 0)) ||
              (iVar7 = core_actor_cpp_isOfClass_FUN_0040c790(pCVar1,"CHero"), iVar7 == 0))
      {
        core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)(auStack_2c4 + 0x2c));
        auStack_2c4._44_4_ = g_CDemonSetPtr->collision_part_index;
        (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                  (this_ptr,hit_type,(SDamageInfo *)(auStack_2c4 + 0x2c),&pCStack_1c->base);
        afStack_13c[1] = (g_CDemonSetPtr->ray_target).x - (g_CDemonSetPtr->ray_origin).x;
        CStack_134.x = (g_CDemonSetPtr->ray_target).y - (g_CDemonSetPtr->ray_origin).y;
        CStack_134.y = (g_CDemonSetPtr->ray_target).z - (g_CDemonSetPtr->ray_origin).z;
        afStack_16c[1] = afStack_13c[1];
        *(uint *)((int)&CStack_164 + (uint)bVar12 * -8) =
             *(uint *)((int)&CStack_134 + (uint)bVar12 * -8);
        *(uint *)((int)&CStack_164 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 4) =
             *(uint *)(auStack_128 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + -8);
        pCStack_38 = (CCrate *)
                     ((float)10 /
                     SQRT(CStack_164.y * CStack_164.y +
                          afStack_16c[1] * afStack_16c[1] + CStack_164.x * CStack_164.x));
        afStack_54[0] = afStack_16c[1] * (float)pCStack_38;
        afStack_54[1] = CStack_164.x * (float)pCStack_38;
        pCStack_4c = (CDemonActor *)(CStack_164.y * (float)pCStack_38);
        afStack_88[1] = afStack_16c[1] * (float)pCStack_38;
        *(float *)((int)aCStack_80 + (uint)bVar12 * -8) = afStack_54[(uint)bVar12 * -2 + 1];
        *(CDemonActor **)((int)aCStack_80 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 4) =
             (&pCStack_4c)[(uint)bVar12 * -2 + (uint)bVar12 * -2];
        if (&fStack_27c != afStack_88 + 1) {
          fStack_27c = afStack_88[1];
          fStack_278 = aCStack_80[0].x;
          fStack_274 = aCStack_80[0].y;
        }
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                  (&unaff_EDI->base,&g_CDemonSetPtr->collision_impact_position,
                   (CVector3f *)auStack_60);
        CStack_10c.y = (float)auStack_60._0_4_;
        *(uint *)((int)&CStack_10c + (uint)bVar12 * -8 + 8) =
             *(uint *)(auStack_60 + (uint)bVar12 * -8 + 4);
        *(uint *)(auStack_f4 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + -0xc) =
             *(uint *)(auStack_60 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
        if (&fStack_26c != &CStack_10c.y) {
          fStack_26c = CStack_10c.y;
          fStack_268 = CStack_10c.z;
          fStack_264 = CStack_100.x;
        }
        (*(((unaff_EDI->base).vtable._uc)->_uc).processDamage)(unaff_EDI,(SDamageInfo *)auStack_288)
        ;
        iStack_28 = 1;
        (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                  (this_ptr,hit_type,(SDamageInfo *)(auStack_288 + 8),&unaff_EDI->base);
        return (int)pCStack_18;
      }
      iStack_30 = iStack_30 + 1;
      if (3 < iStack_30) {
        return iStack_40;
      }
    }
  }
  return iStack_40;
}
